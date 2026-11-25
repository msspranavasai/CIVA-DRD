#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
static pthread_mutex_t helper_atomic_mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
void helper_atomic_begin(void) { pthread_mutex_lock(&helper_atomic_mutex); }
void helper_atomic_end(void) { pthread_mutex_unlock(&helper_atomic_mutex); }
extern void abort(void);
void assume_abort_if_not(int cond) {
  if(!cond) {abort();}
}
extern void abort(void);
#include <assert.h>
void reach_error() { assert(0); }
extern void helper_atomic_begin(void);
extern void helper_atomic_end(void);

#include <pthread.h>
#undef assert
#define assert(e) if (!(e)) ERROR: reach_error()

int flag1 = 0, flag2 = 0;
int turn;
int x;

void *thr1(void *_) {
    helper_atomic_begin();
    flag1 = 1;
    helper_atomic_end();
    helper_atomic_begin();
    int f2 = flag2;
    helper_atomic_end();
    while (f2 >= 1) {
        helper_atomic_begin();
        int t = turn;
        helper_atomic_end();
        if (t != 0) {
            helper_atomic_begin();
            flag1 = 0;
            helper_atomic_end();
            helper_atomic_begin();
            t = turn;
            helper_atomic_end();
            while (t != 0) {
                helper_atomic_begin();
                t = turn;
                helper_atomic_end();
            };
            helper_atomic_begin();
            flag1 = 1;
            helper_atomic_end();
        }
        helper_atomic_begin();
        f2 = flag2;
        helper_atomic_end();
    }

    x = 0;
    assert(x<=0);

    helper_atomic_begin();
    turn = 1;
    helper_atomic_end();

    flag1 = 0;

    return 0;
}

void *thr2(void *_) {
    helper_atomic_begin();
    flag2 = 1;
    helper_atomic_end();
    helper_atomic_begin();
    int f1 = flag1;
    helper_atomic_end();
    while (f1 >= 1) {
        helper_atomic_begin();
        int t = turn;
        helper_atomic_end();
        if (t != 1) {
            helper_atomic_begin();
            flag2 = 0;
            helper_atomic_end();
            helper_atomic_begin();
            t = turn;
            helper_atomic_end();
            while (t != 1) {
                helper_atomic_begin();
                t = turn;
                helper_atomic_end();
            };
            helper_atomic_begin();
            flag2 = 1;
            helper_atomic_end();
        }
        helper_atomic_begin();
        f1 = flag1;
        helper_atomic_end();
    }

    x = 1;
    assert(x>=1);

    helper_atomic_begin();
    turn = 1;
    helper_atomic_end();
    helper_atomic_begin();
    flag2 = 0;
    helper_atomic_end();
    return 0;
}

int main() {
  pthread_t t1, t2;
  assume_abort_if_not(0<=turn && turn<=1);
  pthread_create(&t1, 0, thr1, 0);
  pthread_create(&t2, 0, thr2, 0);
  pthread_join(t1, 0);
  pthread_join(t2, 0);
  return 0;
}
