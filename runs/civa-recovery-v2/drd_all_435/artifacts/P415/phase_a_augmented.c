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
void assume_abort_if_not(int cond) { //phase id:0
  if (!cond) { //phase id:0
    abort(); //phase id:0
  } //phase id:0
} //phase id:0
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
  flag1 = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  int f2 = flag2; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f2 >= 1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    int t = turn; //phase id:1
    helper_atomic_end(); //phase id:1
    if (t != 0) { //phase id:1
      helper_atomic_begin(); //phase id:1
      flag1 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      t = turn; //phase id:1
      helper_atomic_end(); //phase id:1
      while (t != 0) { //phase id:1
        helper_atomic_begin(); //phase id:1
        t = turn; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      helper_atomic_begin(); //phase id:1
      flag1 = 1; //phase id:1
      helper_atomic_end(); //phase id:1
    } //phase id:1
    helper_atomic_begin(); //phase id:1
    f2 = flag2; //phase id:1
    helper_atomic_end(); //phase id:1
  } //phase id:1

  x = 0; //phase id:1
  assert(x <= 0); //phase id:1

  helper_atomic_begin(); //phase id:1
  turn = 1; //phase id:1
  helper_atomic_end(); //phase id:1

  flag1 = 0; //phase id:1

  return 0; //phase id:1
} //phase id:1

void *thr2(void *_) { //phase id:1
  helper_atomic_begin(); //phase id:1
  flag2 = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  int f1 = flag1; //phase id:1
  helper_atomic_end(); //phase id:1
  while (f1 >= 1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    int t = turn; //phase id:1
    helper_atomic_end(); //phase id:1
    if (t != 1) { //phase id:1
      helper_atomic_begin(); //phase id:1
      flag2 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      t = turn; //phase id:1
      helper_atomic_end(); //phase id:1
      while (t != 1) { //phase id:1
        helper_atomic_begin(); //phase id:1
        t = turn; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      helper_atomic_begin(); //phase id:1
      flag2 = 1; //phase id:1
      helper_atomic_end(); //phase id:1
    } //phase id:1
    helper_atomic_begin(); //phase id:1
    f1 = flag1; //phase id:1
    helper_atomic_end(); //phase id:1
  } //phase id:1

  x = 1; //phase id:1
  assert(x >= 1); //phase id:1

  helper_atomic_begin(); //phase id:1
  turn = 1; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  flag2 = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  return 0; //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t t1, t2; //phase id:0
  assume_abort_if_not(0 <= turn && turn <= 1); //phase id:0
  pthread_create(&t1, 0, thr1, 0); //phase id:1
  pthread_create(&t2, 0, thr2, 0); //phase id:1
  pthread_join(t1, 0); //phase id:1
  pthread_join(t2, 0); //phase id:1
  return 0; //phase id:2
} //phase id:2
