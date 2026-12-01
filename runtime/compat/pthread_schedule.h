/* Optional schedule exploration. Yielding the creator after a successful
 * pthread_create gives the child a chance to run; it creates no join, lock,
 * condition or other application happens-before edge. */
#ifndef CIVA_PTHREAD_SCHEDULE_H
#define CIVA_PTHREAD_SCHEDULE_H
#include <pthread.h>
#include <stdlib.h>
#include <sched.h>
#include <time.h>
#include <errno.h>
static __attribute__((always_inline, artificial)) inline int
civa_schedule_pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                            void *(*start)(void *), void *argument) {
    int rc = pthread_create(thread, attr, start, argument);
    int saved_errno = errno;
    if (rc == 0 && getenv("CIVA_EXPLORE_PTHREAD_SCHEDULE")) {
        /* Unlike usleep(), sched_yield/clock_gettime introduce no new deferred
         * cancellation point into the application. */
        struct timespec begin, now;
        if (clock_gettime(CLOCK_MONOTONIC, &begin) == 0) {
            do {
                sched_yield();
                if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) break;
            } while ((now.tv_sec-begin.tv_sec)*1000000000LL + now.tv_nsec-begin.tv_nsec < 1000000LL);
        } else sched_yield();
    }
    errno = saved_errno;
    return rc;
}
#define pthread_create(...) civa_schedule_pthread_create(__VA_ARGS__)
#endif
