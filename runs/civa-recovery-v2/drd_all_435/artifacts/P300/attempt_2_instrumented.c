#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#ifndef PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP PTHREAD_RECURSIVE_MUTEX_INITIALIZER
#endif
#include <stdio.h>
#include <stdlib.h>
static pthread_mutex_t helper_atomic_mutex =
    PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
void helper_atomic_begin(void) { pthread_mutex_lock(&helper_atomic_mutex); }
void helper_atomic_end(void) { pthread_mutex_unlock(&helper_atomic_mutex); }
extern void abort(void);
#include <assert.h>
void reach_error() { assert(0); }
extern void helper_atomic_begin(void);
extern void helper_atomic_end(void);
#include <pthread.h>
#undef assert
#define assert(e)                                                              \
  if (!(e))                                                                    \
  ERROR:                                                                       \
    reach_error()
int flag1 = 0, flag2 = 0;
int turn;
int x;
void *thr1(void *_) { //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag1, drace_tid(), 1, 27);
  flag1 = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&turn, drace_tid(), 1, 30);
  turn = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag2, drace_tid(), 1, 33);
  int f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&turn, drace_tid(), 1, 36);
  int t1 = turn; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f21 == 1 && t1 == 1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag2, drace_tid(), 1, 40);
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&turn, drace_tid(), 1, 43);
    t1 = turn; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  drace_write(&x, drace_tid(), 1, 46);
  x = 0; //phase id:1
  drace_read(&x, drace_tid(), 1, 47);
  assert(x <= 0); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag1, drace_tid(), 1, 49);
  flag1 = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  return 0; //phase id:1
} //phase id:1
void *thr2(void *_) { //phase id:1
  drace_write(&flag2, drace_tid(), 1, 54);
  flag2 = 1; //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&turn, drace_tid(), 1, 56);
  turn = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag1, drace_tid(), 1, 59);
  int f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&turn, drace_tid(), 1, 62);
  int t2 = turn; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f12 == 1 && t2 == 0) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag1, drace_tid(), 1, 66);
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&turn, drace_tid(), 1, 69);
    t2 = turn; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  drace_write(&x, drace_tid(), 1, 72);
  x = 1; //phase id:1
  drace_read(&x, drace_tid(), 1, 73);
  assert(x >= 1); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag2, drace_tid(), 1, 75);
  flag2 = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  return 0; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1, t2; //phase id:0
  pthread_create(&t1, 0, thr1, 0); //phase id:1
  pthread_create(&t2, 0, thr2, 0); //phase id:1
  pthread_join(t1, 0); //phase id:1
  pthread_join(t2, 0); //phase id:1
  return 0; //phase id:2
} //phase id:2
