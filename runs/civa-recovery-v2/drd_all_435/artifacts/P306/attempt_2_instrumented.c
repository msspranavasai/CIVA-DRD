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
int x;
void *thr1(void *_) { //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag1, drace_tid(), 1, 26);
  flag1 = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag2, drace_tid(), 1, 29);
  int f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f21 >= 3) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag2, drace_tid(), 1, 33);
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag1, drace_tid(), 1, 37);
  flag1 = 3; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag2, drace_tid(), 1, 40);
  f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  if (f21 == 1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_write(&flag1, drace_tid(), 1, 44);
    flag1 = 2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag2, drace_tid(), 1, 47);
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
    while (f21 != 4) { //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_read(&flag2, drace_tid(), 1, 51);
      f21 = flag2; //phase id:1
      helper_atomic_end(); //phase id:1
    }; //phase id:1
  } //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag1, drace_tid(), 1, 56);
  flag1 = 4; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag2, drace_tid(), 1, 59);
  f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f21 >= 2) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag2, drace_tid(), 1, 63);
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  drace_write(&x, drace_tid(), 1, 66);
  x = 0; //phase id:1
  drace_read(&x, drace_tid(), 1, 67);
  assert(x <= 0); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag2, drace_tid(), 1, 69);
  f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  while (2 <= f21 && f21 <= 3) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag2, drace_tid(), 1, 73);
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  drace_write(&flag1, drace_tid(), 1, 76);
  flag1 = 0; //phase id:1
  return 0; //phase id:1
} //phase id:1
void *thr2(void *_) { //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag2, drace_tid(), 1, 81);
  flag2 = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag1, drace_tid(), 1, 84);
  int f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f12 >= 3) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag1, drace_tid(), 1, 88);
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag2, drace_tid(), 1, 92);
  flag2 = 3; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag1, drace_tid(), 1, 95);
  f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  if (f12 == 1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_write(&flag2, drace_tid(), 1, 99);
    flag2 = 2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag1, drace_tid(), 1, 102);
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
    while (f12 != 4) { //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_read(&flag1, drace_tid(), 1, 106);
      f12 = flag1; //phase id:1
      helper_atomic_end(); //phase id:1
    }; //phase id:1
  } //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag2, drace_tid(), 1, 111);
  flag2 = 4; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag1, drace_tid(), 1, 114);
  f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f12 >= 2) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag1, drace_tid(), 1, 118);
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  drace_write(&x, drace_tid(), 1, 121);
  x = 1; //phase id:1
  drace_read(&x, drace_tid(), 1, 122);
  assert(x >= 1); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&flag1, drace_tid(), 1, 124);
  f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  while (2 <= f12 && f12 <= 3) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&flag1, drace_tid(), 1, 128);
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&flag2, drace_tid(), 1, 132);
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
