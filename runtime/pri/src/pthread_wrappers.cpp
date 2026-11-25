#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <dlfcn.h>
#include <pthread.h>
#include <semaphore.h>
#include <errno.h>
#include <map>
#include <mutex>
#include <string>
#include "ompt_globals.hpp"
#include "ompt_util.hpp"

extern "C" void ensure_init();

typedef int (*real_pthread_create_t)(pthread_t *, const pthread_attr_t *, void *(*)(void *), void *);
typedef int (*real_pthread_join_t)(pthread_t, void **);

extern "C" int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                              void *(*start_routine)(void *), void *arg) {
    static real_pthread_create_t real_fn =
        (real_pthread_create_t)dlsym(RTLD_NEXT, "pthread_create");

    ensure_init();

    int tid = get_current_thread_id();
    int call_line = resolve_line_info(__builtin_return_address(0));
    int func_line = resolve_line_info((const void *)start_routine, true);

    if (call_line > 0) {
        event_map[tid] += "T" + std::to_string(tid) + "-CS" + std::to_string(call_line) + ",";
    }
    if (func_line > 0) {
        event_map[tid] += "T" + std::to_string(tid) + "-TF" + std::to_string(func_line) + ",";
    }

    return real_fn(thread, attr, start_routine, arg);
}

extern "C" int pthread_join(pthread_t thread, void **retval) {
    static real_pthread_join_t real_fn =
        (real_pthread_join_t)dlsym(RTLD_NEXT, "pthread_join");

    ensure_init();

    int rc = real_fn(thread, retval);

    int tid = get_current_thread_id();
    int call_line = resolve_line_info(__builtin_return_address(0));

    if (call_line > 0) {
        event_map[tid] += "T" + std::to_string(tid) + "-JN" + std::to_string(call_line) + ",";
    }

    return rc;
}

#ifdef __APPLE__
// Provide POSIX barrier & unnamed semaphore shims on macOS so Phase A (pri.so) can also run Pthreads barrier/sem programs
#ifndef PTHREAD_BARRIER_SERIAL_THREAD
#define PTHREAD_BARRIER_SERIAL_THREAD -1
typedef struct { int pshared; } pthread_barrierattr_t;
typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    unsigned int trip_count;
    unsigned int count;
    unsigned int generation;
} pthread_barrier_t;
#endif

extern "C" int pthread_barrier_init(pthread_barrier_t *b, const pthread_barrierattr_t *a, unsigned int count) {
    (void)a;
    if (!b || count == 0) { errno = EINVAL; return EINVAL; }
    pthread_mutex_init(&b->mutex, nullptr);
    pthread_cond_init(&b->cond, nullptr);
    b->trip_count = count;
    b->count = 0;
    b->generation = 0;
    return 0;
}

extern "C" int pthread_barrier_destroy(pthread_barrier_t *b) {
    if (!b) return EINVAL;
    pthread_mutex_destroy(&b->mutex);
    pthread_cond_destroy(&b->cond);
    return 0;
}

extern "C" int pthread_barrier_wait(pthread_barrier_t *b) {
    if (!b) return EINVAL;
    pthread_mutex_lock(&b->mutex);
    unsigned int gen = b->generation;
    if (++b->count >= b->trip_count) {
        b->generation++;
        b->count = 0;
        pthread_cond_broadcast(&b->cond);
        pthread_mutex_unlock(&b->mutex);
        return PTHREAD_BARRIER_SERIAL_THREAD;
    }
    while (gen == b->generation) {
        pthread_cond_wait(&b->cond, &b->mutex);
    }
    pthread_mutex_unlock(&b->mutex);
    return 0;
}
#endif
