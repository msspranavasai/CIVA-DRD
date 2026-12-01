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
void reach_error() { assert(0); } //phase id:2

#include <pthread.h>
#include <stdlib.h>
#include <string.h>

extern void helper_atomic_begin(void);
extern void helper_atomic_end(void);
void helper_assert(int expression) { //phase id:2
  if (!expression) { //phase id:2
  ERROR: { //phase id:2
    reach_error(); //phase id:2
    abort(); //phase id:2
  } //phase id:2
  }; //phase id:2
  return; //phase id:2
} //phase id:2

char *v;

void *thread1(void *arg) {
  v = malloc(sizeof(char));
  return 0;
}

void *thread2(void *arg) {
  helper_atomic_begin();
  v[0] = 'X';
  helper_atomic_end();
  return 0;
}

void *thread3(void *arg) {
  helper_atomic_begin();
  v[0] = 'Y';
  helper_atomic_end();
  return 0;
}

void *thread0(void *arg) { //phase id:1
  pthread_t t1, t2, t3, t4, t5; //phase id:1

  pthread_create(&t1, 0, thread1, 0); //phase id:1
  pthread_join(t1, 0); //phase id:1
  pthread_create(&t2, 0, thread2, 0); //phase id:1
  pthread_create(&t3, 0, thread3, 0); //phase id:1
  pthread_create(&t4, 0, thread2, 0); //phase id:1
  pthread_create(&t5, 0, thread2, 0); //phase id:1
  pthread_join(t2, 0); //phase id:1
  pthread_join(t3, 0); //phase id:1
  pthread_join(t4, 0); //phase id:1
  pthread_join(t5, 0); //phase id:1

  return 0; //phase id:1
} //phase id:1

int main(void) { //phase id:0
  pthread_t t; //phase id:0

  pthread_create(&t, 0, thread0, 0); //phase id:1
  pthread_join(t, 0); //phase id:1

  helper_assert(v[0] == 'X' || v[0] == 'Y'); //phase id:2

  return 0; //phase id:2
} //phase id:2
