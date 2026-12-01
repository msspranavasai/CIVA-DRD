#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#ifndef PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP
#ifdef PTHREAD_RECURSIVE_MUTEX_INITIALIZER
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP PTHREAD_RECURSIVE_MUTEX_INITIALIZER
#else
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP PTHREAD_MUTEX_INITIALIZER
#endif
#endif
static pthread_mutex_t helper_atomic_mutex =
    PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
void helper_atomic_begin(void) { pthread_mutex_lock(&helper_atomic_mutex); }
void helper_atomic_end(void) { pthread_mutex_unlock(&helper_atomic_mutex); }
int helper_nondet_int(void) { return 0; }
extern void abort(void);
void assume_abort_if_not(int cond) {
  if (!cond) {
    abort();
  }
}
extern void helper_atomic_begin(void);
extern void helper_atomic_end(void);
extern int helper_nondet_int(void);
extern void abort(void);
#include <assert.h>
void reach_error() { assert(0); }
#include <pthread.h>
#define assume(e) assume_abort_if_not(e)
#undef assert
#define assert(e)                                                              \
  {                                                                            \
    if (!(e)) {                                                                \
    ERROR: {                                                                   \
      reach_error();                                                           \
      abort();                                                                 \
    }                                                                          \
      (void)0;                                                                 \
    }                                                                          \
  }
volatile unsigned s = 0;
volatile unsigned t = 0;
void helper_atomic_fetch_and_inc(unsigned *l) {
  drace_read((void *)&t, drace_tid(), 0, 40);
  assume(t != -1);
  drace_read((void *)&t, drace_tid(), 0, 41);
  *l = t;
  drace_read((void *)&t, drace_tid(), 0, 42);
  drace_write((void *)&t, drace_tid(), 0, 42);
  t = t + 1;
}
#define spin_lock(l, t, s)                                                     \
  {                                                                            \
    helper_atomic_fetch_and_inc(&l);                                           \
    helper_atomic_begin();                                                     \
    while (l != s)                                                             \
      ;                                                                        \
    helper_atomic_end();                                                       \
  }
#define spin_unlock(s)                                                         \
  {                                                                            \
    helper_atomic_begin();                                                     \
    s++;                                                                       \
    helper_atomic_end();                                                       \
  }
unsigned c = 0;
void *thr1(void *arg) {
  unsigned l;
  drace_read((void *)&s, drace_tid(), 0, 61);
  spin_lock(l, t, s);
  drace_write(&c, drace_tid(), 0, 62);
  c = 1;
  drace_read(&c, drace_tid(), 0, 63);
  assert(c == 1);
  drace_write(&c, drace_tid(), 0, 64);
  c = 0;
  drace_read((void *)&s, drace_tid(), 0, 65);
  drace_write((void *)&s, drace_tid(), 0, 65);
  spin_unlock(s);
  return 0;
}
int main() {
  pthread_t t;
  while (helper_nondet_int()) {
    pthread_create(&t, 0, thr1, 0);
  }
  thr1(0);
  return 0;
}
