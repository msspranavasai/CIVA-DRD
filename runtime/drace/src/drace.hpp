#ifndef DRACEHPP
#define DRACEHPP

// drace: phase-based data race checker used by CIVA.
//
// Race rule: two accesses to the same address race if
//   - they are in the same phase (phase ids from the augmentation step),
//   - at least one of them is a write,
//   - they are NOT ordered by happens-before (see "contexts" below), and
//   - they do not hold a common lock.
//
// Contexts and happens-before
//   Every access belongs to a context: an OpenMP task (implicit or explicit),
//   reported by the OpenMP runtime through OMPT (drace_ompt.cpp), or, outside
//   OpenMP (e.g. Pthreads threads), one context per thread.
//   Each context has a vector clock (vc): for every context it has "seen",
//   the latest clock value of that context that happened before now.
//     - task creation: the child starts with a copy of the parent's vc
//     - taskwait: the task joins the vcs of its finished children
//     - taskgroup end: the task joins the vcs of all tasks created in the group
//     - depend: a task joins the vcs of the tasks it depends on when it starts
//     - undeferred / included tasks (if(0), final, taskwait depend):
//       the parent joins the child's vc when the child completes
//   An earlier access (ctx u, clock e) happened before the current context t
//   if t.vc[u] >= e. Accesses of the same context are always ordered.
//   Implicit tasks of the same parallel region are unordered, so OpenMP code
//   without tasks behaves as before ("different thread, same phase").
//   Pthreads threads are unordered within a phase (create/join ordering comes
//   from the phase ids), as before.
//
// Locks (lockset): drace remembers which locks each thread holds; locks are
// seen by wrapping pthread mutexes, omp critical, omp locks and omp ordered
// (drace_c.cpp). drace_atomic_read/write treat "#pragma omp atomic" accesses as
// holding a common pseudo lock (atomic vs atomic is not a race).

#include <algorithm>
#include <pthread.h>
#include <set>
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>

#define DRACE_DETECTED 80
#define DRACE_MAX_LOCKS 16
#define DRACE_MAX_ACCESSES 64   // per address and phase (oldest dropped beyond this)

extern "C" int omp_in_parallel(void) __attribute__((weak));
extern "C" int omp_get_thread_num(void) __attribute__((weak));

// ---------------- contexts (tasks / threads) ----------------
typedef std::unordered_map<int, uint32_t> DraceVC;

struct DraceCtx;
// depend clauses of the children of one task, per address (OpenMP dependence rules)
struct DraceDepState {
    std::vector<DraceCtx *> writers;      // last out / inout task
    std::vector<DraceCtx *> readers;      // in tasks since then
    std::vector<DraceCtx *> set;          // current inoutset group
    std::vector<DraceCtx *> set_preds;    // what that inoutset group depends on
    std::vector<DraceCtx *> mset;         // current mutexinoutset group
    std::vector<DraceCtx *> mset_preds;   // what that mutexinoutset group depends on
    char mkey;                            // address = pseudo lock of the mutexinoutset group
};

struct DraceCtx {
    int id;
    DraceVC vc;                                   // vc[id] = own clock
    DraceCtx *parent = nullptr;
    int flags = 0;
    bool started = false, complete = false;
    bool included = false;   // if(0) / included task: the parent waits for it to finish
    DraceCtx *joined_by = nullptr;   // finished task waited for by joined_by ...
    uint32_t joined_at = 0;          // ... when joined_by's clock was joined_at
    std::vector<DraceCtx *> after;   // finished tasks this one started after (depend)
    std::vector<void *> mutex_keys;  // mutexinoutset: pseudo locks held while the task runs
    std::vector<DraceCtx *> children;             // not yet joined by taskwait
    std::vector<DraceCtx *> preds;                // depend predecessors
    std::vector<std::vector<DraceCtx *> *> groups;     // taskgroups this task belongs to
    std::vector<std::vector<DraceCtx *> *> open_groups; // taskgroups opened by this task
    std::unordered_map<void *, DraceDepState> deps;     // depend state of this task's children
    uint32_t clock() { return vc[id]; }
    void tick() { vc[id]++; }
    void join(const DraceCtx *o) {
        for (auto &kv : o->vc) { uint32_t &x = vc[kv.first]; if (kv.second > x) x = kv.second; }
        if (o != this) after.insert(after.end(), o->after.begin(), o->after.end());
    }
};

// ---------------- per-thread state ----------------
struct DraceHeld {                 // locks held by one thread (with nesting count)
    int n;                         // zero-initialized (thread_local), no init code needed
    void *lock[DRACE_MAX_LOCKS];
    int count[DRACE_MAX_LOCKS];
};

inline std::atomic<int> drace_next_tid_v{0};
inline std::atomic<int> drace_next_ctx_v{1};
inline std::atomic_flag drace_spin_flag = ATOMIC_FLAG_INIT;
inline thread_local int drace_own_tid = -1;
inline thread_local DraceHeld drace_held;
inline thread_local int drace_held_id = 0;          // interned id of drace_held (0 = no locks)
inline thread_local int drace_in_runtime = 0;       // guards against re-entry
inline thread_local DraceCtx *drace_cur = nullptr;  // current OpenMP task (set via OMPT)
inline thread_local DraceCtx *drace_thread_ctx = nullptr; // fallback: one context per thread
inline thread_local int drace_if0_pending = 0;      // inside __kmpc_omp_task_begin_if0 (a real if(0) task)

// thread id (kept for drace_tid(); the race check uses contexts)
inline int drace_self_tid() {
    // Calling libomp here can initialize OMPT from a Pthreads worker and leave
    // initial-task callbacks running during TLS teardown. Task identity comes
    // from OMPT contexts; this display ID only needs to identify the thread.
    if (drace_own_tid < 0) drace_own_tid = drace_next_tid_v.fetch_add(1);
    return drace_own_tid;
}

inline std::vector<DraceCtx *> *drace_ctxs_p = nullptr;   // id -> context
inline DraceCtx *drace_ctx_by_id(int id) {
    return (drace_ctxs_p && id >= 0 && id < (int)drace_ctxs_p->size()) ? (*drace_ctxs_p)[id] : nullptr;
}
inline DraceCtx *drace_new_ctx(const DraceCtx *from) {   // caller holds the spin lock
    DraceCtx *c = new DraceCtx();
    c->id = drace_next_ctx_v.fetch_add(1);
    if (!drace_ctxs_p) drace_ctxs_p = new std::vector<DraceCtx *>();
    if ((int)drace_ctxs_p->size() <= c->id) drace_ctxs_p->resize(c->id + 1, nullptr);
    (*drace_ctxs_p)[c->id] = c;
    if (from) { c->vc = from->vc; c->after = from->after; }
    c->vc[c->id] = 1;
    return c;
}

// A finished task C was waited for by P (taskwait, taskgroup end, if(0)).
// Instead of copying C into P's vector clock (which made clocks grow with the
// number of tasks), remember "C finished before P's clock reached joined_at".
// P still takes over what C knew about other contexts, except contexts that
// are themselves linked this way (they are reachable through the links).
inline void drace_lazy_join(DraceCtx *P, DraceCtx *C) {   // caller holds the spin lock
    if (!P || !C || C->joined_by) return;
    for (auto &kv : C->vc) {
        if (kv.first == C->id) continue;
        DraceCtx *X = drace_ctx_by_id(kv.first);
        if (X && X->joined_by) continue;
        uint32_t &x = P->vc[kv.first];
        if (kv.second > x) x = kv.second;
    }
    for (DraceCtx *A : C->after) P->after.push_back(A);   // C's depend knowledge
    C->joined_by = P;
    C->joined_at = P->vc[P->id];
}

// ---------------- shared state ----------------
struct DraceAccess {
    int ctx;          // context that made the access
    uint32_t clk;     // its clock at the (latest) access
    uint16_t ls;      // locks held on every such access (interned lockset)
    bool write;
    int line;         // callID (source line) of the latest such access
};
struct accessRecord {
    int pid;                          // phase id of the current record
    std::vector<DraceAccess> acc;     // one entry per (context, read/write)
};

inline std::unordered_map<void *, accessRecord *> *drace_table_p = nullptr;
inline std::vector<std::vector<void *>> *drace_sets_p = nullptr;      // id -> sorted locks
inline std::map<std::vector<void *>, int> *drace_set_ids_p = nullptr;  // locks -> id
// release/acquire synchronization objects (condition variables, semaphores,
// barrier generations, thread exits, doacross iterations): object -> joined vc
inline std::map<std::vector<long>, DraceVC> *drace_sync_p = nullptr;
inline void drace_init_state() {   // caller holds the spin lock
    if (drace_table_p) return;
    drace_table_p = new std::unordered_map<void *, accessRecord *>();
    drace_sets_p = new std::vector<std::vector<void *>>(1);           // id 0 = no locks
    drace_set_ids_p = new std::map<std::vector<void *>, int>();
    (*drace_set_ids_p)[std::vector<void *>()] = 0;
    drace_sync_p = new std::map<std::vector<long>, DraceVC>();
}
inline char drace_atomic_key;   // address used as the "atomic" pseudo lock

// ---------------- thread stacks (for stack address reuse) ----------------
struct DraceStack { uintptr_t lo, hi; std::set<uintptr_t> *addrs; };
inline thread_local uintptr_t drace_stack_lo = 0, drace_stack_hi = 0;
inline thread_local std::set<uintptr_t> *drace_my_stack_addrs = nullptr;
inline std::vector<DraceStack> *drace_stacks_p = nullptr;   // all threads' stacks
inline void drace_stack_init() {   // caller holds the spin lock
    if (drace_stack_lo) return;
    void *base = nullptr; size_t size = 0;
#ifdef __APPLE__
    void *top = pthread_get_stackaddr_np(pthread_self());
    size = pthread_get_stacksize_np(pthread_self());
    if (top && size) base = (void *)((uintptr_t)top - size);
#else
    pthread_attr_t at;
    if (pthread_getattr_np(pthread_self(), &at) == 0) {
        pthread_attr_getstack(&at, &base, &size);
        pthread_attr_destroy(&at);
    }
#endif
    if (!base || !size) { drace_stack_lo = 1; drace_stack_hi = 0; return; }
    drace_stack_lo = (uintptr_t)base; drace_stack_hi = (uintptr_t)base + size;
    drace_my_stack_addrs = new std::set<uintptr_t>();
    if (!drace_stacks_p) drace_stacks_p = new std::vector<DraceStack>();
    drace_stacks_p->push_back({drace_stack_lo, drace_stack_hi, drace_my_stack_addrs});
}
inline std::set<uintptr_t> &drace_stack_addrs() { return *drace_my_stack_addrs; }
// remember stack addresses (of any thread's stack) so they can be forgotten later
inline void drace_note_stack_addr(uintptr_t a) {   // caller holds the spin lock
    drace_stack_init();
    if (drace_my_stack_addrs && a >= drace_stack_lo && a < drace_stack_hi) { drace_my_stack_addrs->insert(a); return; }
    if (!drace_stacks_p) return;
    for (auto &st : *drace_stacks_p)
        if (a >= st.lo && a < st.hi) { st.addrs->insert(a); return; }
}

class Drace {
public:
    static void lock() {
        while (drace_spin_flag.test_and_set(std::memory_order_acquire)) { }
        drace_init_state();
    }
    static void unlock() { drace_spin_flag.clear(std::memory_order_release); }

private:
    static int intern(std::vector<void *> v) {   // caller holds the spin lock
        std::sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end()), v.end());
        auto it = drace_set_ids_p->find(v);
        if (it != drace_set_ids_p->end()) return it->second;
        int id = (int)drace_sets_p->size();
        if (id > 65535) return 0;
        drace_sets_p->push_back(v);
        drace_set_ids_p->emplace(v, id);
        return id;
    }
    static int intersect(int a, int b) {
        if (a == b) return a;
        if (a == 0 || b == 0) return 0;
        const auto &x = (*drace_sets_p)[a], &y = (*drace_sets_p)[b];
        std::vector<void *> r;
        std::set_intersection(x.begin(), x.end(), y.begin(), y.end(), std::back_inserter(r));
        return intern(r);
    }
    static bool common(int a, int b) { return intersect(a, b) != 0; }

    static void held_changed(bool have_lock = false) {
        if (drace_held.n == 0) { drace_held_id = 0; return; }
        std::vector<void *> v(drace_held.lock, drace_held.lock + drace_held.n);
        if (have_lock) { drace_held_id = intern(v); return; }
        lock(); drace_held_id = intern(v); unlock();
    }

    static DraceCtx *current() {   // caller holds the spin lock
        if (drace_cur) return drace_cur;
        if (!drace_thread_ctx) drace_thread_ctx = drace_new_ctx(nullptr);
        return drace_thread_ctx;
    }
    // does context N (with its vector clock) know that access (ctx u, clock e) happened before?
    static bool knows(DraceCtx *N, int u, uint32_t e) {
        if (u == N->id) return true;
        auto it = N->vc.find(u);
        if (it != N->vc.end() && it->second >= e) return true;
        // follow "finished before P's clock c" links (taskwait / taskgroup / if(0))
        DraceCtx *U = drace_ctx_by_id(u);
        while (U && U->complete && U->joined_by) {
            DraceCtx *P = U->joined_by;
            if (P == N) return true;
            auto jt = N->vc.find(P->id);
            if (jt != N->vc.end() && jt->second >= U->joined_at) return true;
            U = P;
        }
        return false;
    }
    // did access a happen before the current context? Also searches the
    // finished tasks the current context started after (depend), transitively.
    static bool hb(const DraceAccess &a, DraceCtx *cur) {
        if (knows(cur, a.ctx, a.clk)) return true;
        if (cur->after.empty()) return false;
        std::vector<DraceCtx *> todo(cur->after.begin(), cur->after.end());
        std::unordered_map<int, bool> seen;
        while (!todo.empty()) {
            DraceCtx *N = todo.back(); todo.pop_back();
            if (seen[N->id]) continue;
            seen[N->id] = true;
            if (knows(N, a.ctx, a.clk)) return true;   // N finished before cur
            for (DraceCtx *A : N->after) todo.push_back(A);
        }
        return false;
    }

    static void access(void *addr, int phase, bool isWrite, bool isAtomic, int line) {
        drace_in_runtime++;
        lock();
        DraceCtx *cur = current();
        int held = drace_held_id;
        if (isAtomic) {
            std::vector<void *> v = (*drace_sets_p)[held];
            v.push_back(&drace_atomic_key);
            held = intern(v);
        }
        drace_note_stack_addr((uintptr_t)addr);
        accessRecord *&r = (*drace_table_p)[addr];
        if (!r) { r = new accessRecord(); r->pid = phase; }
        // A Pthreads source phase can advance while another worker is still
        // live. Preserve its accesses; create/join/lock HB decides their order.
        if (drace_cur && r->pid != phase) { r->pid = phase; r->acc.clear(); }
        for (const DraceAccess &a : r->acc) {
            if ((a.write || isWrite) && !hb(a, cur) && !common(a.ls, held)) {
                std::cout << "datarace detected at parallel region: " << phase
                          << " (line " << a.line << " and line " << line << ")\n";
                std::cout.flush();
                _Exit(DRACE_DETECTED);
            }
        }
        // remember this access: one entry per (context, read/write)
        uint32_t clk = cur->clock();
        bool found = false;
        for (DraceAccess &a : r->acc)
            if (a.ctx == cur->id && a.write == isWrite) {
                a.clk = clk; a.ls = (uint16_t)intersect(a.ls, held); a.line = line; found = true; break;
            }
        if (!found) {
            if (r->acc.size() >= DRACE_MAX_ACCESSES) r->acc.erase(r->acc.begin());
            r->acc.push_back({cur->id, clk, (uint16_t)held, isWrite, line});
        }
        unlock();
        drace_in_runtime--;
    }

public:
    // Stack reuse: everything below the current stack pointer on this thread's
    // stack is dead (frames already returned). Called when a task starts or
    // finishes; forgets records of those addresses so a new variable at the same
    // address is not mistaken for the old one. Caller holds the spin lock.
    static void purge_dead_stack(uintptr_t sp) {
        drace_stack_init();
        if (!drace_my_stack_addrs || !drace_stack_lo || sp <= drace_stack_lo || sp > drace_stack_hi) return;
        auto &own = drace_stack_addrs();
        auto it = own.lower_bound(drace_stack_lo);
        while (it != own.end() && *it < sp) {
            auto rt = drace_table_p->find((void *)*it);
            if (rt != drace_table_p->end()) { delete rt->second; drace_table_p->erase(rt); }
            it = own.erase(it);
        }
    }

    // happens-before through a synchronization object identified by key:
    // release: everything the current context did so far is published to key;
    // acquire: the current context is now after everything published to key.
    static void release(const std::vector<long> &key) {
        drace_in_runtime++; lock();
        DraceCtx *cur = current();
        DraceVC &acc = (*drace_sync_p)[key];
        for (auto &kv : cur->vc) { uint32_t &x = acc[kv.first]; if (kv.second > x) x = kv.second; }
        cur->tick();
        unlock(); drace_in_runtime--;
    }
    static void acquire(const std::vector<long> &key, bool erase = false) {
        drace_in_runtime++; lock();
        DraceCtx *cur = current();
        auto it = drace_sync_p->find(key);
        if (it != drace_sync_p->end()) {
            for (auto &kv : it->second) { uint32_t &x = cur->vc[kv.first]; if (kv.second > x) x = kv.second; }
            if (erase) drace_sync_p->erase(it);
        }
        unlock(); drace_in_runtime--;
    }
    // thread start: the new thread begins after everything published to key
    static void start_thread(const std::vector<long> &key) {
        drace_in_runtime++; lock();
        DraceCtx c; auto it = drace_sync_p->find(key);
        if (it != drace_sync_p->end()) { c.vc = it->second; drace_sync_p->erase(it); }
        drace_thread_ctx = drace_new_ctx(&c);
        unlock(); drace_in_runtime--;
    }

    static inline void read(void *addr, int32_t tid, int32_t phase, int callID) {
        (void)tid; access(addr, phase, false, false, callID);
    }
    static inline void write(void *addr, int tid, int phase, int callID) {
        (void)tid; access(addr, phase, true, false, callID);
    }
    static inline void atomic_read(void *addr, int phase, int line) {
        acquire({9, (long)addr});
        access(addr, phase, false, true, line);
    }
    static inline void atomic_write(void *addr, int phase, int line) {
        access(addr, phase, true, true, line);
        release({9, (long)addr});
    }

    // called from the lock wrappers (nested locks are counted)
    static inline void on_lock(void *m, bool have_lock = false) {
        for (int i = 0; i < drace_held.n; i++)
            if (drace_held.lock[i] == m) { drace_held.count[i]++; return; }
        if (drace_held.n == DRACE_MAX_LOCKS) return;
        drace_held.lock[drace_held.n] = m; drace_held.count[drace_held.n] = 1; drace_held.n++;
        held_changed(have_lock);
    }
    static inline void on_unlock(void *m, bool have_lock = false) {
        for (int i = 0; i < drace_held.n; i++)
            if (drace_held.lock[i] == m) {
                if (--drace_held.count[i] > 0) return;
                drace_held.n--;
                drace_held.lock[i] = drace_held.lock[drace_held.n];
                drace_held.count[i] = drace_held.count[drace_held.n];
                held_changed(have_lock);
                return;
            }
    }
};

#endif

