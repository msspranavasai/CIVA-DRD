/* Optional schedule exploration. Delays affect scheduling only; no application
 * join, mutex, condition or cancellation point is added. */
#ifndef CIVA_PTHREAD_SCHEDULE_H
#define CIVA_PTHREAD_SCHEDULE_H
#include <pthread.h>
#include <stdlib.h>
#include <sched.h>
#include <time.h>
#include <errno.h>
#include <string.h>
static inline void civa_schedule_pause(long duration_ns) {
    struct timespec begin, now;
    if (clock_gettime(CLOCK_MONOTONIC, &begin) == 0) {
        do {
            sched_yield();
            if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) break;
        } while ((now.tv_sec-begin.tv_sec)*1000000000LL + now.tv_nsec-begin.tv_nsec < duration_ns);
    } else sched_yield();
}
struct civa_schedule_payload {
    void *(*start)(void *);
    void *argument;
    int copied;
};
static __thread struct civa_schedule_payload civa_schedule_slot;
static void *civa_schedule_delayed_start(void *raw) {
    struct civa_schedule_payload *payload = (struct civa_schedule_payload *)raw;
    void *(*start)(void *) = payload->start;
    void *argument = payload->argument;
    int saved_errno = errno;
    /* Only private metadata is handed back, before any application code runs.
     * The creator may then reuse its TLS slot; no heap allocator is involved. */
    __atomic_store_n(&payload->copied, 1, __ATOMIC_RELEASE);
    civa_schedule_pause(10000000L);
    errno = saved_errno;
    return start(argument);
}
static __attribute__((always_inline, artificial)) inline int
civa_schedule_pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                            void *(*start)(void *), void *argument) {
    int entry_errno = errno;
    const char *mode = getenv("CIVA_EXPLORE_PTHREAD_SCHEDULE");
    int delay_child = mode && strcmp(mode, "child") == 0;
    errno = entry_errno;
    struct civa_schedule_payload *payload = &civa_schedule_slot;
    int rc;
    if (delay_child) {
        payload->start = start;
        payload->argument = argument;
        __atomic_store_n(&payload->copied, 0, __ATOMIC_RELAXED);
        rc = pthread_create(thread, attr, civa_schedule_delayed_start, payload);
    } else rc = pthread_create(thread, attr, start, argument);
    int saved_errno = errno;
    if (rc == 0 && delay_child) {
        while (!__atomic_load_n(&payload->copied, __ATOMIC_ACQUIRE)) sched_yield();
    } else if (rc == 0 && mode) {
        civa_schedule_pause(1000000L);
    }
    errno = saved_errno;
    return rc;
}
#define pthread_create(...) civa_schedule_pthread_create(__VA_ARGS__)
#endif
