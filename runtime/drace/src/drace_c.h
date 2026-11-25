#ifndef DRACE_C_H
#define DRACE_C_H

#ifdef __APPLE__
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#ifndef PTHREAD_BARRIER_SERIAL_THREAD
#define PTHREAD_BARRIER_SERIAL_THREAD -1
typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    unsigned int count;
    unsigned int trip_count;
    unsigned int generation;
} pthread_barrier_t;
typedef int pthread_barrierattr_t;
#ifdef __cplusplus
extern "C" {
#endif
int pthread_barrier_init(pthread_barrier_t *b, const pthread_barrierattr_t *a, unsigned int count);
int pthread_barrier_wait(pthread_barrier_t *b);
int pthread_barrier_destroy(pthread_barrier_t *b);
int sem_timedwait(sem_t *s, const struct timespec *ts);
#ifdef __cplusplus
}
#endif
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif
#define DRACE_DETECTED 80
void drace_read(void* addr, int tid, int phase, int callID);
void drace_write(void* addr, int tid, int phase, int callID);
/* for accesses inside #pragma omp atomic: atomic vs atomic is not a race */
void drace_atomic_read(void* addr, int tid, int phase, int callID);
void drace_atomic_write(void* addr, int tid, int phase, int callID);
/* thread id that works for both OpenMP and Pthreads (optional to use:
   drace computes it internally, the tid argument above is ignored) */
int drace_tid(void);
#ifdef __cplusplus
}
#endif
#endif

