/* pthread_barrier_t for macOS, which does not provide POSIX barriers.
 *
 * Added with -include only when compiling on macOS and only for sources that use
 * pthread_barrier_* (fixes.darwin_pthread_barrier). The benchmark source is not
 * edited. Semantics follow POSIX: the last thread to arrive releases the others
 * and receives PTHREAD_BARRIER_SERIAL_THREAD; a generation counter prevents a
 * fast thread from passing the next round early.
 */
#ifndef CIVA_PTHREAD_BARRIER_DARWIN_H
#define CIVA_PTHREAD_BARRIER_DARWIN_H
#if defined(__APPLE__) || defined(CIVA_BARRIER_SHIM_TEST)
#include <errno.h>
#include <pthread.h>

#ifndef PTHREAD_BARRIER_SERIAL_THREAD
#define PTHREAD_BARRIER_SERIAL_THREAD (-1)
#endif

typedef int civa_pthread_barrierattr_t;
typedef struct {
  pthread_mutex_t mutex;
  pthread_cond_t cond;
  unsigned count;
  unsigned waiting;
  unsigned long generation;
} civa_pthread_barrier_t;

static inline int civa_pthread_barrier_init(civa_pthread_barrier_t *b, const civa_pthread_barrierattr_t *attr,
                                            unsigned count) {
  (void)attr;
  if (count == 0) return EINVAL;
  int rc = pthread_mutex_init(&b->mutex, 0);
  if (rc) return rc;
  rc = pthread_cond_init(&b->cond, 0);
  if (rc) { pthread_mutex_destroy(&b->mutex); return rc; }
  b->count = count;
  b->waiting = 0;
  b->generation = 0;
  return 0;
}

static inline int civa_pthread_barrier_destroy(civa_pthread_barrier_t *b) {
  pthread_cond_destroy(&b->cond);
  return pthread_mutex_destroy(&b->mutex);
}

static inline int civa_pthread_barrier_wait(civa_pthread_barrier_t *b) {
  pthread_mutex_lock(&b->mutex);
  unsigned long generation = b->generation;
  if (++b->waiting == b->count) {
    b->waiting = 0;
    b->generation++;
    pthread_cond_broadcast(&b->cond);
    pthread_mutex_unlock(&b->mutex);
    return PTHREAD_BARRIER_SERIAL_THREAD;
  }
  while (generation == b->generation) pthread_cond_wait(&b->cond, &b->mutex);
  pthread_mutex_unlock(&b->mutex);
  return 0;
}

static inline int civa_pthread_barrierattr_init(civa_pthread_barrierattr_t *a) { *a = 0; return 0; }
static inline int civa_pthread_barrierattr_destroy(civa_pthread_barrierattr_t *a) { (void)a; return 0; }

#define pthread_barrierattr_t civa_pthread_barrierattr_t
#define pthread_barrier_t civa_pthread_barrier_t
#define pthread_barrier_init civa_pthread_barrier_init
#define pthread_barrier_destroy civa_pthread_barrier_destroy
#define pthread_barrier_wait civa_pthread_barrier_wait
#define pthread_barrierattr_init civa_pthread_barrierattr_init
#define pthread_barrierattr_destroy civa_pthread_barrierattr_destroy
#endif
#endif
