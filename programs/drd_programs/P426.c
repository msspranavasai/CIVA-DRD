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
#include <assert.h>
void reach_error() { assert(0); }
extern void helper_atomic_begin(void);
extern void helper_atomic_end(void);

#include <pthread.h>
#undef assert
#define assert(e) if (!(e)) ERROR: reach_error()

int x, y;
int b1, b2;
int X;

void *thr1(void *_) {
    while (1) {
        helper_atomic_begin();
        b1 = 1;
        helper_atomic_end();
        helper_atomic_begin();
        x = 1;
        helper_atomic_end();
        helper_atomic_begin();
        int y1 = y;
        helper_atomic_end();
        if (y1 != 0) {
            helper_atomic_begin();
            b1 = 0;
            helper_atomic_end();
            helper_atomic_begin();
            y1 = y;
            helper_atomic_end();
            while (y1 != 0) {
                helper_atomic_begin();
                y1 = y;
                helper_atomic_end();
            };
            continue;
        }
        helper_atomic_begin();
        y = 1;
        helper_atomic_end();
        helper_atomic_begin();
        int x1 = x;
        helper_atomic_end();
        if (x1 != 1) {
            helper_atomic_begin();
            b1 = 0;
            helper_atomic_end();
            helper_atomic_begin();
            int b21 = b2;
            helper_atomic_end();
            while (b21 >= 1) {
                helper_atomic_begin();
                b21 = b2;
                helper_atomic_end();
            };
            helper_atomic_begin();
            y1 = y;
            helper_atomic_end();
            if (y1 != 1) {
                helper_atomic_begin();
                y1 = y;
                helper_atomic_end();
                while (y1 != 0) {
                    helper_atomic_begin();
                    y1 = y;
                    helper_atomic_end();
                };
                continue;
            }
        }
        break;
    }

    X = 0;
    assert(X <= 0);

    helper_atomic_begin();
    y = 0;
    helper_atomic_end();
    helper_atomic_begin();
    b1 = 0;
    helper_atomic_end();
    return 0;
}

void *thr2(void *_) {
    while (1) {
        helper_atomic_begin();
        b2 = 1;
        helper_atomic_end();
        helper_atomic_begin();
        x = 2;
        helper_atomic_end();
        helper_atomic_begin();
        int y2 = y;
        helper_atomic_end();
        if (y2 != 0) {
            helper_atomic_begin();
            b2 = 0;
            helper_atomic_end();
            helper_atomic_begin();
            y2 = y;
            helper_atomic_end();
            while (y2 != 0) {
                helper_atomic_begin();
                y2 = y;
                helper_atomic_end();
            };
            continue;
        }
        helper_atomic_begin();
        y = 2;
        helper_atomic_end();
        helper_atomic_begin();
        int x2 = x;
        helper_atomic_end();
        if (x2 != 2) {
            helper_atomic_begin();
            b2 = 0;
            helper_atomic_end();
            helper_atomic_begin();
            int b12 = b1;
            helper_atomic_end();
            while (b12 >= 1) {
                helper_atomic_begin();
                b12 = b1;
                helper_atomic_end();
            };
            helper_atomic_begin();
            y2 = y;
            helper_atomic_end();
            if (y2 != 2) {
                helper_atomic_begin();
                y2 = y;
                helper_atomic_end();
                while (y2 != 0) {
                    helper_atomic_begin();
                    y2 = y;
                    helper_atomic_end();
                };
                continue;
            }
        }
        break;
    }

    X = 1;
    assert(X >= 1);

    helper_atomic_begin();
    y = 0;
    helper_atomic_end();
    helper_atomic_begin();
    b2 = 0;
    helper_atomic_end();
    return 0;
}

int main() {
  pthread_t t1, t2;
  pthread_create(&t1, 0, thr1, 0);
  pthread_create(&t2, 0, thr2, 0);
  pthread_join(t1, 0);
  pthread_join(t2, 0);
  return 0;
}
