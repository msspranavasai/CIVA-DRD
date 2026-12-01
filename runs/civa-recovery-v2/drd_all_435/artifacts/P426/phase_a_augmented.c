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

int x, y;
int b1, b2;
int X;

void *thr1(void *_) { //phase id:1
  while (1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    b1 = 1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    x = 1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    int y1 = y; //phase id:1
    helper_atomic_end(); //phase id:1
    if (y1 != 0) { //phase id:1
      helper_atomic_begin(); //phase id:1
      b1 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      y1 = y; //phase id:1
      helper_atomic_end(); //phase id:1
      while (y1 != 0) { //phase id:1
        helper_atomic_begin(); //phase id:1
        y1 = y; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      continue; //phase id:1
    } //phase id:1
    helper_atomic_begin(); //phase id:1
    y = 1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    int x1 = x; //phase id:1
    helper_atomic_end(); //phase id:1
    if (x1 != 1) { //phase id:1
      helper_atomic_begin(); //phase id:1
      b1 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      int b21 = b2; //phase id:1
      helper_atomic_end(); //phase id:1
      while (b21 >= 1) { //phase id:1
        helper_atomic_begin(); //phase id:1
        b21 = b2; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      helper_atomic_begin(); //phase id:1
      y1 = y; //phase id:1
      helper_atomic_end(); //phase id:1
      if (y1 != 1) { //phase id:1
        helper_atomic_begin(); //phase id:1
        y1 = y; //phase id:1
        helper_atomic_end(); //phase id:1
        while (y1 != 0) { //phase id:1
          helper_atomic_begin(); //phase id:1
          y1 = y; //phase id:1
          helper_atomic_end(); //phase id:1
        }; //phase id:1
        continue; //phase id:1
      } //phase id:1
    } //phase id:1
    break; //phase id:1
  } //phase id:1

  X = 0; //phase id:1
  assert(X <= 0); //phase id:1

  helper_atomic_begin(); //phase id:1
  y = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  b1 = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  return 0; //phase id:1
} //phase id:1

void *thr2(void *_) { //phase id:1
  while (1) { //phase id:1
    helper_atomic_begin(); //phase id:1
    b2 = 1; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    x = 2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    int y2 = y; //phase id:1
    helper_atomic_end(); //phase id:1
    if (y2 != 0) { //phase id:1
      helper_atomic_begin(); //phase id:1
      b2 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      y2 = y; //phase id:1
      helper_atomic_end(); //phase id:1
      while (y2 != 0) { //phase id:1
        helper_atomic_begin(); //phase id:1
        y2 = y; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      continue; //phase id:1
    } //phase id:1
    helper_atomic_begin(); //phase id:1
    y = 2; //phase id:1
    helper_atomic_end(); //phase id:1
    helper_atomic_begin(); //phase id:1
    int x2 = x; //phase id:1
    helper_atomic_end(); //phase id:1
    if (x2 != 2) { //phase id:1
      helper_atomic_begin(); //phase id:1
      b2 = 0; //phase id:1
      helper_atomic_end(); //phase id:1
      helper_atomic_begin(); //phase id:1
      int b12 = b1; //phase id:1
      helper_atomic_end(); //phase id:1
      while (b12 >= 1) { //phase id:1
        helper_atomic_begin(); //phase id:1
        b12 = b1; //phase id:1
        helper_atomic_end(); //phase id:1
      }; //phase id:1
      helper_atomic_begin(); //phase id:1
      y2 = y; //phase id:1
      helper_atomic_end(); //phase id:1
      if (y2 != 2) { //phase id:1
        helper_atomic_begin(); //phase id:1
        y2 = y; //phase id:1
        helper_atomic_end(); //phase id:1
        while (y2 != 0) { //phase id:1
          helper_atomic_begin(); //phase id:1
          y2 = y; //phase id:1
          helper_atomic_end(); //phase id:1
        }; //phase id:1
        continue; //phase id:1
      } //phase id:1
    } //phase id:1
    break; //phase id:1
  } //phase id:1

  X = 1; //phase id:1
  assert(X >= 1); //phase id:1

  helper_atomic_begin(); //phase id:1
  y = 0; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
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
