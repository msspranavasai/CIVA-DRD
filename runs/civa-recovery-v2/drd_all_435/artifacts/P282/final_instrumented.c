#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#ifndef PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP PTHREAD_RECURSIVE_MUTEX_INITIALIZER
#endif
static pthread_mutex_t helper_atomic_mutex =
    PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
void helper_atomic_begin(void) { pthread_mutex_lock(&helper_atomic_mutex); }
void helper_atomic_end(void) { pthread_mutex_unlock(&helper_atomic_mutex); }
extern void abort(void);
#include <assert.h>
void reach_error() { assert(0); }
extern void helper_atomic_begin();
extern void helper_atomic_end();
#include <pthread.h>
void helper_assert(int expression) {
  if (!expression) {
  ERROR: {
    reach_error();
    abort();
  }
  };
  return;
}
int i = 1, j = 1;
#define NUM 11
void *t1(void *arg) { //phase id:1
  int k = 0; //phase id:1
  for (k = 0; k < NUM; k++) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&j, drace_tid(), 1, 32);
    drace_read(&i, drace_tid(), 1, 32);
    drace_write(&i, drace_tid(), 1, 32);
    i += j; //phase id:1
    helper_atomic_end(); //phase id:1
  } //phase id:1
  pthread_exit(NULL); //phase id:1
} //phase id:1
void *t2(void *arg) { //phase id:1
  int k = 0; //phase id:1
  for (k = 0; k < NUM; k++) { //phase id:1
    helper_atomic_begin(); //phase id:1
    drace_read(&i, drace_tid(), 1, 41);
    drace_read(&j, drace_tid(), 1, 41);
    drace_write(&j, drace_tid(), 1, 41);
    j += i; //phase id:1
    helper_atomic_end(); //phase id:1
  } //phase id:1
  pthread_exit(NULL); //phase id:1
} //phase id:1
int main(int argc, char **argv) { //phase id:0
  pthread_t id1, id2; //phase id:0
  pthread_create(&id1, NULL, t1, NULL); //phase id:1
  pthread_create(&id2, NULL, t2, NULL); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&i, drace_tid(), 1, 51);
  int condI = i > 46368; //phase id:1
  helper_atomic_end(); //phase id:1
  helper_atomic_begin(); //phase id:1
  drace_read(&j, drace_tid(), 1, 54);
  int condJ = j > 46368; //phase id:1
  helper_atomic_end(); //phase id:1
  if (condI || condJ) { //phase id:1
  ERROR: { //phase id:1
    reach_error(); //phase id:1
    abort(); //phase id:1
  } //phase id:1
  } //phase id:1
  pthread_join(id1, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
