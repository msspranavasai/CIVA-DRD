#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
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
int x;

void *thr1(void *_) { //phase id:1
  helper_atomic_begin(); //phase id:1
  flag1 = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  int f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f21 >= 3) { //phase id:1
    helper_atomic_begin(); //phase id:1
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  helper_atomic_begin(); //phase id:1
  flag1 = 3; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  if (f21 == 1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    flag1 = 2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
    while (f21 != 4) { //phase id:1
      helper_atomic_begin(); //phase id:1
      f21 = flag2; //phase id:1
      helper_atomic_end(); //phase id:1
    }; //phase id:1
  } //phase id:1
  helper_atomic_begin(); //phase id:1
  flag1 = 4; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f21 >= 2) { //phase id:1
    helper_atomic_begin(); //phase id:1
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1

  x = 0; //phase id:1
  assert(x <= 0); //phase id:1

  helper_atomic_begin(); //phase id:1
  f21 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  while (2 <= f21 && f21 <= 3) { //phase id:1
    helper_atomic_begin(); //phase id:1
    f21 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1

  flag1 = 0; //phase id:1

  return 0; //phase id:1
} //phase id:1

void *thr2(void *_) { //phase id:1
  helper_atomic_begin(); //phase id:1
  flag2 = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  int f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f12 >= 3) { //phase id:1
    helper_atomic_begin(); //phase id:1
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  helper_atomic_begin(); //phase id:1
  flag2 = 3; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  if (f12 == 1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    flag2 = 2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
    while (f12 != 4) { //phase id:1
      helper_atomic_begin(); //phase id:1
      f12 = flag1; //phase id:1
      helper_atomic_end(); //phase id:1
    }; //phase id:1
  } //phase id:1
  helper_atomic_begin(); //phase id:1
  flag2 = 4; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f12 >= 2) { //phase id:1
    helper_atomic_begin(); //phase id:1
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1

  x = 1; //phase id:1
  assert(x >= 1); //phase id:1

  helper_atomic_begin(); //phase id:1
  f12 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  while (2 <= f12 && f12 <= 3) { //phase id:1
    helper_atomic_begin(); //phase id:1
    f12 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
  }; //phase id:1
  helper_atomic_begin(); //phase id:1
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
