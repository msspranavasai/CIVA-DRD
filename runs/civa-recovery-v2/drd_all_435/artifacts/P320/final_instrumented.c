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
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
extern void abort(void);
extern void helper_atomic_begin(void);
extern void helper_atomic_end(void);
#include <assert.h>
void reach_error() { assert(0); }
int helper_nondet_int(void);
void ldv_assert(int expression) {
  if (!expression) {
  ERROR: {
    reach_error();
    abort();
  }
  };
  return;
}
pthread_t t1;
pthread_mutex_t mutex;
int pdev;
void *thread1(void *arg) {
  pthread_mutex_lock(&mutex);
  helper_atomic_begin();
  drace_write(&pdev, drace_tid(), 0, 37);
  pdev = 6;
  helper_atomic_end();
  pthread_mutex_unlock(&mutex);
  return 0;
}
int module_init() {
  pthread_mutex_init(&mutex, NULL);
  drace_write(&pdev, drace_tid(), 0, 44);
  pdev = 1;
  drace_read(&pdev, drace_tid(), 0, 45);
  ldv_assert(pdev == 1);
  if (helper_nondet_int()) {
    pthread_create(&t1, NULL, thread1, NULL);
    helper_atomic_begin();
    drace_write(&pdev, drace_tid(), 0, 49);
    pdev = 2;
    helper_atomic_end();
    helper_atomic_begin();
    drace_read(&pdev, drace_tid(), 0, 52);
    ldv_assert(pdev == 2);
    helper_atomic_end();
    return 0;
  }
  drace_write(&pdev, drace_tid(), 0, 56);
  pdev = 3;
  drace_read(&pdev, drace_tid(), 0, 57);
  ldv_assert(pdev == 3);
  pthread_mutex_destroy(&mutex);
  return -1;
}
void module_exit() {
  void *status;
  pthread_join(t1, &status);
  pthread_mutex_destroy(&mutex);
  drace_write(&pdev, drace_tid(), 0, 65);
  pdev = 5;
  drace_read(&pdev, drace_tid(), 0, 66);
  ldv_assert(pdev == 5);
}
int main(void) {
  if (module_init() != 0) {
    goto module_exit;
  }
  module_exit();
module_exit:
  return 0;
}
