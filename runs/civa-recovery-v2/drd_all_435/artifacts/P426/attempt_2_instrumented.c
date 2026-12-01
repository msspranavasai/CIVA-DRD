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
int x, y;
int b1, b2;
int X;
void *thr1(void *_) { //phase id:1
  while (1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_write(&b1, drace_tid(), 1, 28);
    b1 = 1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_write(&x, drace_tid(), 1, 31);
    x = 1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&y, drace_tid(), 1, 34);
    int y1 = y; //phase id:1
    helper_atomic_end(); //phase id:1
    if (y1 != 0) { //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_write(&b1, drace_tid(), 1, 38);
      b1 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_read(&y, drace_tid(), 1, 41);
      y1 = y; //phase id:1
      helper_atomic_end(); //phase id:1
      while (y1 != 0) { //phase id:1
        helper_atomic_begin(); //phase id:1
        drace_read(&y, drace_tid(), 1, 45);
        y1 = y; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      continue; //phase id:1
    } //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_write(&y, drace_tid(), 1, 51);
    y = 1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&x, drace_tid(), 1, 54);
    int x1 = x; //phase id:1
    helper_atomic_end(); //phase id:1
    if (x1 != 1) { //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_write(&b1, drace_tid(), 1, 58);
      b1 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_read(&b2, drace_tid(), 1, 61);
      int b21 = b2; //phase id:1
      helper_atomic_end(); //phase id:1
      while (b21 >= 1) { //phase id:1
        helper_atomic_begin(); //phase id:1
        drace_read(&b2, drace_tid(), 1, 65);
        b21 = b2; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_read(&y, drace_tid(), 1, 69);
      y1 = y; //phase id:1
      helper_atomic_end(); //phase id:1
      if (y1 != 1) { //phase id:1
        helper_atomic_begin(); //phase id:1
        drace_read(&y, drace_tid(), 1, 73);
        y1 = y; //phase id:1
        helper_atomic_end(); //phase id:1
        while (y1 != 0) { //phase id:1
          helper_atomic_begin(); //phase id:1
          drace_read(&y, drace_tid(), 1, 77);
          y1 = y; //phase id:1
          helper_atomic_end(); //phase id:1
        }; //phase id:1
        continue; //phase id:1
      } //phase id:1
    } //phase id:1
    break; //phase id:1
  } //phase id:1
  drace_write(&X, drace_tid(), 1, 85);
  X = 0; //phase id:1
  drace_read(&X, drace_tid(), 1, 86);
  assert(X <= 0); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&y, drace_tid(), 1, 88);
  y = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&b1, drace_tid(), 1, 91);
  b1 = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  return 0; //phase id:1
} //phase id:1
void *thr2(void *_) { //phase id:1
  while (1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_write(&b2, drace_tid(), 1, 98);
    b2 = 1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_write(&x, drace_tid(), 1, 101);
    x = 2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&y, drace_tid(), 1, 104);
    int y2 = y; //phase id:1
    helper_atomic_end(); //phase id:1
    if (y2 != 0) { //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_write(&b2, drace_tid(), 1, 108);
      b2 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_read(&y, drace_tid(), 1, 111);
      y2 = y; //phase id:1
      helper_atomic_end(); //phase id:1
      while (y2 != 0) { //phase id:1
        helper_atomic_begin(); //phase id:1
        drace_read(&y, drace_tid(), 1, 115);
        y2 = y; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      continue; //phase id:1
    } //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_write(&y, drace_tid(), 1, 121);
    y = 2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&x, drace_tid(), 1, 124);
    int x2 = x; //phase id:1
    helper_atomic_end(); //phase id:1
    if (x2 != 2) { //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_write(&b2, drace_tid(), 1, 128);
      b2 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_read(&b1, drace_tid(), 1, 131);
      int b12 = b1; //phase id:1
      helper_atomic_end(); //phase id:1
      while (b12 >= 1) { //phase id:1
        helper_atomic_begin(); //phase id:1
        drace_read(&b1, drace_tid(), 1, 135);
        b12 = b1; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      helper_atomic_begin(); //phase id:1
      drace_read(&y, drace_tid(), 1, 139);
      y2 = y; //phase id:1
      helper_atomic_end(); //phase id:1
      if (y2 != 2) { //phase id:1
        helper_atomic_begin(); //phase id:1
        drace_read(&y, drace_tid(), 1, 143);
        y2 = y; //phase id:1
        helper_atomic_end(); //phase id:1
        while (y2 != 0) { //phase id:1
          helper_atomic_begin(); //phase id:1
          drace_read(&y, drace_tid(), 1, 147);
          y2 = y; //phase id:1
          helper_atomic_end(); //phase id:1
        }; //phase id:1
        continue; //phase id:1
      } //phase id:1
    } //phase id:1
    break; //phase id:1
  } //phase id:1
  drace_write(&X, drace_tid(), 1, 155);
  X = 1; //phase id:1
  drace_read(&X, drace_tid(), 1, 156);
  assert(X >= 1); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&y, drace_tid(), 1, 158);
  y = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_write(&b2, drace_tid(), 1, 161);
  b2 = 0; //phase id:1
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
