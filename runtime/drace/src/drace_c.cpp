#include "drace_c.h"
#include "drace.hpp"
#include <dlfcn.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <mach-o/loader.h>
#include <cstring>
#include <errno.h>
#else
#include <link.h>
#endif
#include <pthread.h>
#include <stdint.h>
#include <atomic>
#include <map>

// Only lock calls made by the program itself are tracked. Libraries (e.g. the
// OpenMP runtime) also call pthread_mutex_lock internally; those are ignored.
static uintptr_t exe_lo = 0, exe_hi = 0;

#ifdef __APPLE__
static void drace_init_exe_bounds() {
    if (exe_hi) return;
    for (uint32_t img = 0; img < _dyld_image_count(); img++) {
        const struct mach_header_64 *hdr = (const struct mach_header_64 *)_dyld_get_image_header(img);
        if (!hdr || hdr->magic != MH_MAGIC_64 || hdr->filetype != MH_EXECUTE) continue;
        intptr_t slide = _dyld_get_image_vmaddr_slide(img);
        const uint8_t *cmd_ptr = (const uint8_t *)(hdr + 1);
        for (uint32_t i = 0; i < hdr->ncmds; i++) {
            const struct load_command *lc = (const struct load_command *)cmd_ptr;
            if (lc->cmd == LC_SEGMENT_64) {
                const struct segment_command_64 *seg = (const struct segment_command_64 *)cmd_ptr;
                if (seg->vmsize > 0 && strncmp(seg->segname, "__PAGEZERO", 10) != 0) {
                    uintptr_t lo = (uintptr_t)seg->vmaddr + slide;
                    uintptr_t hi = lo + (uintptr_t)seg->vmsize;
                    if (!exe_lo || lo < exe_lo) exe_lo = lo;
                    if (hi > exe_hi) exe_hi = hi;
                }
            }
            cmd_ptr += lc->cmdsize;
        }
        break;
    }
}
__attribute__((constructor)) static void drace_find_program() { drace_init_exe_bounds(); }
#else
static int find_exe(struct dl_phdr_info *info, size_t, void *) {
    for (int i = 0; i < info->dlpi_phnum; i++) {      // first entry = the executable
        const ElfW(Phdr) &ph = info->dlpi_phdr[i];
        if (ph.p_type != PT_LOAD) continue;
        uintptr_t lo = info->dlpi_addr + ph.p_vaddr, hi = lo + ph.p_memsz;
        if (!exe_lo || lo < exe_lo) exe_lo = lo;
        if (hi > exe_hi) exe_hi = hi;
    }
    return 1;
}
static void drace_init_exe_bounds() {
    if (exe_hi) return;
    dl_iterate_phdr(find_exe, nullptr);
}
__attribute__((constructor)) static void drace_find_program() { drace_init_exe_bounds(); }
#endif

static inline bool from_program(const void *ra) {
    if (!exe_hi) drace_init_exe_bounds();
    uintptr_t a = (uintptr_t)ra;
    return a >= exe_lo && a < exe_hi;
}

Drace drace;

extern "C" {
void drace_read(void* addr, int tid, int phase, int callID) {
    Drace::read(addr, tid, phase, callID);
}
void drace_write(void* addr, int tid, int phase, int callID) {
    Drace::write(addr, tid, phase, callID);
}
void drace_atomic_read(void* addr, int tid, int phase, int callID) {
    (void)tid; Drace::atomic_read(addr, phase, callID);
}
void drace_atomic_write(void* addr, int tid, int phase, int callID) {
    (void)tid; Drace::atomic_write(addr, phase, callID);
}
int drace_tid(void) { return drace_self_tid(); }

// ---------------------------------------------------------------------------
// Lock wrappers. libdrace.so is linked before libc and the OpenMP runtime, so
// the program's calls land here first; we call the real function and record
// which locks the thread holds.
// ---------------------------------------------------------------------------
// plain (unguarded) static: resolved on first call; a C++ init guard could itself take a lock
#define REAL(name, type) static type real_##name; if (!real_##name) real_##name = (type)dlsym(RTLD_NEXT, #name)
#define TRACK_LOCK(k)   do { if (!drace_in_runtime && from_program(__builtin_return_address(0))) Drace::on_lock(k); } while (0)
#define TRACK_UNLOCK(k) do { if (!drace_in_runtime && from_program(__builtin_return_address(0))) Drace::on_unlock(k); } while (0)
// Synchronization keys use distinct namespaces to avoid collisions.
// These helpers are invoked directly in wrappers so the caller check is
// evaluated before any nested helper call changes the return address.
#define SYNC_ACQUIRE(kind, key) do { if (!drace_in_runtime && from_program(__builtin_return_address(0))) Drace::acquire({kind, (long)(key)}); } while (0)
#define SYNC_RELEASE(kind, key) do { if (!drace_in_runtime && from_program(__builtin_return_address(0))) Drace::release({kind, (long)(key)}); } while (0)

// ---- Pthreads mutexes ----
typedef int (*mfn)(pthread_mutex_t *);
int pthread_mutex_lock(pthread_mutex_t *m) {
    REAL(pthread_mutex_lock, mfn);
    int rc = real_pthread_mutex_lock(m);
    if (rc == 0) {
        TRACK_LOCK(m);
        if (!drace_in_runtime && from_program(__builtin_return_address(0))) Drace::acquire({3, (long)m});
    }
    return rc;
}
int pthread_mutex_trylock(pthread_mutex_t *m) {
    REAL(pthread_mutex_trylock, mfn);
    int rc = real_pthread_mutex_trylock(m);
    if (rc == 0) {
        TRACK_LOCK(m);
        if (!drace_in_runtime && from_program(__builtin_return_address(0))) Drace::acquire({3, (long)m});
    }
    return rc;
}
int pthread_mutex_unlock(pthread_mutex_t *m) {
    REAL(pthread_mutex_unlock, mfn);
    // Publish before releasing the underlying mutex. Only instrument
    // direct application calls, consistent with pthread_mutex_lock.
    SYNC_RELEASE(3, m);
    TRACK_UNLOCK(m);
    return real_pthread_mutex_unlock(m);
}

// ---- OpenMP critical: each critical name is its own lock ----
typedef void (*crit_fn)(void *, int32_t, void *);
typedef void (*crith_fn)(void *, int32_t, void *, uint32_t);
void __kmpc_critical(void *loc, int32_t gtid, void *crit) {
    REAL(__kmpc_critical, crit_fn);
    real___kmpc_critical(loc, gtid, crit);
    SYNC_ACQUIRE(5, crit);
    TRACK_LOCK(crit);
}
void __kmpc_critical_with_hint(void *loc, int32_t gtid, void *crit, uint32_t hint) {
    REAL(__kmpc_critical_with_hint, crith_fn);
    real___kmpc_critical_with_hint(loc, gtid, crit, hint);
    SYNC_ACQUIRE(5, crit);
    TRACK_LOCK(crit);
}
void __kmpc_end_critical(void *loc, int32_t gtid, void *crit) {
    REAL(__kmpc_end_critical, crit_fn);
    SYNC_RELEASE(5, crit);
    TRACK_UNLOCK(crit);
    real___kmpc_end_critical(loc, gtid, crit);
}

// ---- OpenMP ordered: one shared pseudo lock ----
static char drace_ordered_key;
typedef void (*ord_fn)(void *, int32_t);
void __kmpc_ordered(void *loc, int32_t gtid) {
    REAL(__kmpc_ordered, ord_fn);
    real___kmpc_ordered(loc, gtid);
    SYNC_ACQUIRE(6, &drace_ordered_key);
    TRACK_LOCK(&drace_ordered_key);
}
void __kmpc_end_ordered(void *loc, int32_t gtid) {
    REAL(__kmpc_end_ordered, ord_fn);
    SYNC_RELEASE(6, &drace_ordered_key);
    TRACK_UNLOCK(&drace_ordered_key);
    real___kmpc_end_ordered(loc, gtid);
}

// ---- OpenMP locks (simple and nested) ----
typedef void (*lk_fn)(void *);
typedef int (*tlk_fn)(void *);
void omp_set_lock(void *l)        { REAL(omp_set_lock, lk_fn); real_omp_set_lock(l); SYNC_ACQUIRE(4, l); TRACK_LOCK(l); }
void omp_unset_lock(void *l)      { REAL(omp_unset_lock, lk_fn); SYNC_RELEASE(4, l); TRACK_UNLOCK(l); real_omp_unset_lock(l); }
int  omp_test_lock(void *l)       { REAL(omp_test_lock, tlk_fn); int r = real_omp_test_lock(l); if (r) { SYNC_ACQUIRE(4, l); TRACK_LOCK(l); } return r; }
void omp_set_nest_lock(void *l)   { REAL(omp_set_nest_lock, lk_fn); real_omp_set_nest_lock(l); TRACK_LOCK(l); }
void omp_unset_nest_lock(void *l) { REAL(omp_unset_nest_lock, lk_fn); TRACK_UNLOCK(l); real_omp_unset_nest_lock(l); }
int  omp_test_nest_lock(void *l)  { REAL(omp_test_nest_lock, tlk_fn); int r = real_omp_test_nest_lock(l); if (r) TRACK_LOCK(l); return r; }

// ---- OpenMP if(0) tasks ----
// The compiler calls __kmpc_omp_task_begin_if0 only for a real if(0) task. The
// OMPT task_create callback for it happens inside this call, so drace can tell
// an if(0) task (parent waits) from a task libomp merely runs right away.
typedef void (*if0_fn)(void *, int32_t, void *);
void __kmpc_omp_task_begin_if0(void *loc, int32_t gtid, void *task) {
    REAL(__kmpc_omp_task_begin_if0, if0_fn);
    drace_if0_pending++;
    real___kmpc_omp_task_begin_if0(loc, gtid, task);
    drace_if0_pending--;
}

// ---------------------------------------------------------------------------
// Pthreads synchronization as happens-before (only calls made by the program).
// Keys: {kind, object address[, generation]}.
// ---------------------------------------------------------------------------
#include <semaphore.h>
enum { K_THREAD_START = 1, K_THREAD_END, K_COND, K_SEM, K_BARRIER };
#define FROM_PROGRAM() (!drace_in_runtime && from_program(__builtin_return_address(0)))

// pthread_create: the new thread starts after everything its creator did so far.
// pthread_join: the joiner continues after everything the thread did.
struct drace_start { void *(*fn)(void *); void *arg; long id; };
static std::atomic<long> drace_start_ids{1};
static __thread long drace_my_start_id = 0;
static void *drace_trampoline(void *p) {
    drace_start s = *(drace_start *)p; delete (drace_start *)p;
    drace_my_start_id = s.id;
    Drace::start_thread({K_THREAD_START, s.id});
    void *ret = s.fn(s.arg);
    Drace::release({K_THREAD_END, s.id});
    return ret;
}
static std::map<pthread_t, long> *drace_threads;   // pthread_t -> start id (under drace_thr_mtx)
static std::atomic_flag drace_thr_mtx = ATOMIC_FLAG_INIT;
typedef int (*create_fn)(pthread_t *, const pthread_attr_t *, void *(*)(void *), void *);
int pthread_create(pthread_t *t, const pthread_attr_t *attr, void *(*fn)(void *), void *arg) {
    REAL(pthread_create, create_fn);
    if (!FROM_PROGRAM()) return real_pthread_create(t, attr, fn, arg);
    long id = drace_start_ids.fetch_add(1);
    Drace::release({K_THREAD_START, id});
    int rc = real_pthread_create(t, attr, drace_trampoline, new drace_start{fn, arg, id});
    if (rc == 0) {
        while (drace_thr_mtx.test_and_set()) { }
        if (!drace_threads) drace_threads = new std::map<pthread_t, long>();
        (*drace_threads)[*t] = id;
        drace_thr_mtx.clear();
    }
    return rc;
}
typedef int (*join_fn)(pthread_t, void **);
int pthread_join(pthread_t t, void **ret) {
    REAL(pthread_join, join_fn);
    bool prog = FROM_PROGRAM();
    int rc = real_pthread_join(t, ret);
    if (prog && rc == 0) {
        long id = 0;
        while (drace_thr_mtx.test_and_set()) { }
        if (drace_threads) { auto it = drace_threads->find(t); if (it != drace_threads->end()) { id = it->second; drace_threads->erase(it); } }
        drace_thr_mtx.clear();
        if (id) Drace::acquire({K_THREAD_END, id}, true);
    }
    return rc;
}

// condition variables: a wait that returns is after the signals before it
typedef int (*cs_fn)(pthread_cond_t *);
typedef int (*cw_fn)(pthread_cond_t *, pthread_mutex_t *);
typedef int (*ctw_fn)(pthread_cond_t *, pthread_mutex_t *, const struct timespec *);
int pthread_cond_signal(pthread_cond_t *c) {
    REAL(pthread_cond_signal, cs_fn);
    if (FROM_PROGRAM()) {
        Drace::release({K_COND, (long)c});
        for (int i = 0; i < drace_held.n; i++) Drace::release({K_COND, (long)drace_held.lock[i]});
    }
    return real_pthread_cond_signal(c);
}
int pthread_cond_broadcast(pthread_cond_t *c) {
    REAL(pthread_cond_broadcast, cs_fn);
    if (FROM_PROGRAM()) {
        Drace::release({K_COND, (long)c});
        for (int i = 0; i < drace_held.n; i++) Drace::release({K_COND, (long)drace_held.lock[i]});
    }
    return real_pthread_cond_broadcast(c);
}
int pthread_cond_wait(pthread_cond_t *c, pthread_mutex_t *m) {
    REAL(pthread_cond_wait, cw_fn);
    bool prog = FROM_PROGRAM();
    int rc = real_pthread_cond_wait(c, m);
    if (prog && rc == 0) Drace::acquire({K_COND, (long)c});
    return rc;
}
int pthread_cond_timedwait(pthread_cond_t *c, pthread_mutex_t *m, const struct timespec *ts) {
    REAL(pthread_cond_timedwait, ctw_fn);
    bool prog = FROM_PROGRAM();
    int rc = real_pthread_cond_timedwait(c, m, ts);
    if (prog && rc == 0) Drace::acquire({K_COND, (long)c});
    return rc;
}

// semaphores: sem_wait returns after the sem_post that allowed it
#ifdef __APPLE__
struct DraceMacSem {
    pthread_mutex_t mtx;
    pthread_cond_t cv;
    unsigned int val;
};
static std::map<sem_t *, DraceMacSem *> *drace_mac_sems;
static DraceMacSem *get_mac_sem(sem_t *s, bool create = false, unsigned int init_val = 0) {
    while (drace_thr_mtx.test_and_set()) { }
    if (!drace_mac_sems) drace_mac_sems = new std::map<sem_t *, DraceMacSem *>();
    auto it = drace_mac_sems->find(s);
    DraceMacSem *ms = (it != drace_mac_sems->end()) ? it->second : nullptr;
    if (!ms && create) {
        ms = new DraceMacSem();
        pthread_mutex_init(&ms->mtx, nullptr);
        pthread_cond_init(&ms->cv, nullptr);
        ms->val = init_val;
        (*drace_mac_sems)[s] = ms;
    }
    drace_thr_mtx.clear();
    return ms;
}
int sem_init(sem_t *s, int pshared, unsigned int value) {
    (void)pshared;
    get_mac_sem(s, true, value);
    return 0;
}
int sem_post(sem_t *s) {
    REAL(pthread_mutex_lock, mfn);
    REAL(pthread_mutex_unlock, mfn);
    REAL(pthread_cond_signal, cs_fn);
    if (FROM_PROGRAM()) Drace::release({K_SEM, (long)s});
    DraceMacSem *ms = get_mac_sem(s, true, 0);
    real_pthread_mutex_lock(&ms->mtx);
    ms->val++;
    real_pthread_cond_signal(&ms->cv);
    real_pthread_mutex_unlock(&ms->mtx);
    return 0;
}
int sem_wait(sem_t *s) {
    REAL(pthread_mutex_lock, mfn);
    REAL(pthread_mutex_unlock, mfn);
    REAL(pthread_cond_wait, cw_fn);
    bool prog = FROM_PROGRAM();
    DraceMacSem *ms = get_mac_sem(s, true, 0);
    real_pthread_mutex_lock(&ms->mtx);
    while (ms->val == 0) real_pthread_cond_wait(&ms->cv, &ms->mtx);
    ms->val--;
    real_pthread_mutex_unlock(&ms->mtx);
    if (prog) Drace::acquire({K_SEM, (long)s});
    return 0;
}
int sem_trywait(sem_t *s) {
    REAL(pthread_mutex_lock, mfn);
    REAL(pthread_mutex_unlock, mfn);
    bool prog = FROM_PROGRAM();
    DraceMacSem *ms = get_mac_sem(s, true, 0);
    real_pthread_mutex_lock(&ms->mtx);
    int rc = -1;
    if (ms->val > 0) { ms->val--; rc = 0; }
    else errno = EAGAIN;
    real_pthread_mutex_unlock(&ms->mtx);
    if (prog && rc == 0) Drace::acquire({K_SEM, (long)s});
    return rc;
}
int sem_timedwait(sem_t *s, const struct timespec *ts) {
    REAL(pthread_mutex_lock, mfn);
    REAL(pthread_mutex_unlock, mfn);
    REAL(pthread_cond_timedwait, ctw_fn);
    bool prog = FROM_PROGRAM();
    DraceMacSem *ms = get_mac_sem(s, true, 0);
    real_pthread_mutex_lock(&ms->mtx);
    int rc = 0;
    while (ms->val == 0 && rc == 0) rc = real_pthread_cond_timedwait(&ms->cv, &ms->mtx, ts);
    if (rc == 0) ms->val--;
    real_pthread_mutex_unlock(&ms->mtx);
    if (prog && rc == 0) Drace::acquire({K_SEM, (long)s});
    return rc;
}
#else
typedef int (*sem_fn)(sem_t *);
typedef int (*semt_fn)(sem_t *, const struct timespec *);
int sem_post(sem_t *s) {
    REAL(sem_post, sem_fn);
    if (FROM_PROGRAM()) Drace::release({K_SEM, (long)s});
    return real_sem_post(s);
}
int sem_wait(sem_t *s) {
    REAL(sem_wait, sem_fn);
    bool prog = FROM_PROGRAM();
    int rc = real_sem_wait(s);
    if (prog && rc == 0) Drace::acquire({K_SEM, (long)s});
    return rc;
}
int sem_trywait(sem_t *s) {
    REAL(sem_trywait, sem_fn);
    bool prog = FROM_PROGRAM();
    int rc = real_sem_trywait(s);
    if (prog && rc == 0) Drace::acquire({K_SEM, (long)s});
    return rc;
}
int sem_timedwait(sem_t *s, const struct timespec *ts) {
    REAL(sem_timedwait, semt_fn);
    bool prog = FROM_PROGRAM();
    int rc = real_sem_timedwait(s, ts);
    if (prog && rc == 0) Drace::acquire({K_SEM, (long)s});
    return rc;
}
#endif

// barriers: everyone leaving generation g is after everyone who arrived in g
static std::map<pthread_barrier_t *, std::pair<long, long>> *drace_barriers;  // count, arrivals
#ifdef __APPLE__
int pthread_barrier_init(pthread_barrier_t *b, const pthread_barrierattr_t *a, unsigned int count) {
    (void)a;
    if (!b || count == 0) { errno = EINVAL; return EINVAL; }
    pthread_mutex_init(&b->mutex, nullptr);
    pthread_cond_init(&b->cond, nullptr);
    b->trip_count = count;
    b->count = 0;
    b->generation = 0;
    while (drace_thr_mtx.test_and_set()) { }
    if (!drace_barriers) drace_barriers = new std::map<pthread_barrier_t *, std::pair<long, long>>();
    (*drace_barriers)[b] = {(long)count, 0};
    drace_thr_mtx.clear();
    return 0;
}
int pthread_barrier_destroy(pthread_barrier_t *b) {
    if (!b) return EINVAL;
    pthread_mutex_destroy(&b->mutex);
    pthread_cond_destroy(&b->cond);
    return 0;
}
int pthread_barrier_wait(pthread_barrier_t *b) {
    REAL(pthread_mutex_lock, mfn);
    REAL(pthread_mutex_unlock, mfn);
    REAL(pthread_cond_wait, cw_fn);
    REAL(pthread_cond_broadcast, cs_fn);
    bool prog = FROM_PROGRAM();
    long gen = -1;
    if (prog) {
        while (drace_thr_mtx.test_and_set()) { }
        if (drace_barriers) {
            auto it = drace_barriers->find(b);
            if (it != drace_barriers->end() && it->second.first > 0) gen = it->second.second++ / it->second.first;
        }
        drace_thr_mtx.clear();
        if (gen >= 0) Drace::release({K_BARRIER, (long)b, gen});
    }
    real_pthread_mutex_lock(&b->mutex);
    unsigned int my_gen = b->generation;
    b->count++;
    int rc = 0;
    if (b->count >= b->trip_count) {
        b->count = 0;
        b->generation++;
        real_pthread_cond_broadcast(&b->cond);
        rc = PTHREAD_BARRIER_SERIAL_THREAD;
    } else {
        while (my_gen == b->generation) {
            real_pthread_cond_wait(&b->cond, &b->mutex);
        }
        rc = 0;
    }
    real_pthread_mutex_unlock(&b->mutex);
    if (prog && gen >= 0) Drace::acquire({K_BARRIER, (long)b, gen});
    return rc;
}
#else
typedef int (*bi_fn)(pthread_barrier_t *, const pthread_barrierattr_t *, unsigned);
typedef int (*bw_fn)(pthread_barrier_t *);
int pthread_barrier_init(pthread_barrier_t *b, const pthread_barrierattr_t *a, unsigned count) {
    REAL(pthread_barrier_init, bi_fn);
    int rc = real_pthread_barrier_init(b, a, count);
    if (rc == 0) {
        while (drace_thr_mtx.test_and_set()) { }
        if (!drace_barriers) drace_barriers = new std::map<pthread_barrier_t *, std::pair<long, long>>();
        (*drace_barriers)[b] = {(long)count, 0};
        drace_thr_mtx.clear();
    }
    return rc;
}
int pthread_barrier_wait(pthread_barrier_t *b) {
    REAL(pthread_barrier_wait, bw_fn);
    if (!FROM_PROGRAM()) return real_pthread_barrier_wait(b);
    long gen = -1;
    while (drace_thr_mtx.test_and_set()) { }
    if (drace_barriers) {
        auto it = drace_barriers->find(b);
        if (it != drace_barriers->end() && it->second.first > 0) gen = it->second.second++ / it->second.first;
    }
    drace_thr_mtx.clear();
    if (gen >= 0) Drace::release({K_BARRIER, (long)b, gen});
    int rc = real_pthread_barrier_wait(b);
    if (gen >= 0) Drace::acquire({K_BARRIER, (long)b, gen});
    return rc;
}
#endif

// ---------------------------------------------------------------------------
// OpenMP doacross loops: "ordered depend(source)" publishes the current
// iteration, "ordered depend(sink: vec)" waits for iteration vec, so the waiting
// iteration is after the posting one. Keys: {K_DOACROSS, loop instance, vec...}.
// Every thread of the team runs the same sequence of doacross loops, so a
// per-thread loop counter identifies the loop instance.
// ---------------------------------------------------------------------------
enum { K_DOACROSS = 100 };
static __thread long drace_doacross_loop = 0;
static __thread int drace_doacross_dims = 0;
typedef void (*dinit_fn)(void *, int32_t, int32_t, const void *);
typedef void (*dvec_fn)(void *, int32_t, const int64_t *);
typedef void (*dfini_fn)(void *, int32_t);
static std::vector<long> doacross_key(const int64_t *vec) {
    std::vector<long> k = {K_DOACROSS, drace_doacross_loop};
    for (int i = 0; i < drace_doacross_dims; i++) k.push_back((long)vec[i]);
    return k;
}
void __kmpc_doacross_init(void *loc, int32_t gtid, int32_t num_dims, const void *dims) {
    REAL(__kmpc_doacross_init, dinit_fn);
    drace_doacross_loop++;
    drace_doacross_dims = num_dims;
    real___kmpc_doacross_init(loc, gtid, num_dims, dims);
}
void __kmpc_doacross_post(void *loc, int32_t gtid, const int64_t *vec) {
    REAL(__kmpc_doacross_post, dvec_fn);
    if (drace_doacross_dims > 0) Drace::release(doacross_key(vec));
    real___kmpc_doacross_post(loc, gtid, vec);
}
void __kmpc_doacross_wait(void *loc, int32_t gtid, const int64_t *vec) {
    REAL(__kmpc_doacross_wait, dvec_fn);
    real___kmpc_doacross_wait(loc, gtid, vec);   // returns once iteration vec has posted
    if (drace_doacross_dims > 0) Drace::acquire(doacross_key(vec));
}
void __kmpc_doacross_fini(void *loc, int32_t gtid) {
    REAL(__kmpc_doacross_fini, dfini_fn);
    real___kmpc_doacross_fini(loc, gtid);
    drace_doacross_dims = 0;
}
}
