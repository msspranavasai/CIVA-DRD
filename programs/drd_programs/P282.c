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

extern void helper_atomic_begin();
extern void helper_atomic_end();

#include <pthread.h>

void helper_assert(int expression) { if (!expression) { ERROR: {reach_error();abort();}}; return; }

int i=1, j=1;

#define NUM 11

void *
t1(void* arg)
{
  int k = 0;

  for (k = 0; k < NUM; k++) {
    helper_atomic_begin();
    i+=j;
    helper_atomic_end();
  }
  pthread_exit(NULL);
}

void *
t2(void* arg)
{
  int k = 0;

  for (k = 0; k < NUM; k++) {
    helper_atomic_begin();
    j+=i;
    helper_atomic_end();
  }
  pthread_exit(NULL);
}

int
main(int argc, char **argv)
{
  pthread_t id1, id2;

  pthread_create(&id1, NULL, t1, NULL);
  pthread_create(&id2, NULL, t2, NULL);

  helper_atomic_begin();
  int condI = i > 46368;
  helper_atomic_end();

  helper_atomic_begin();
  int condJ = j > 46368;
  helper_atomic_end();

  if (condI || condJ) {
    ERROR: {reach_error();abort();}
  }

  pthread_join(id1, NULL); pthread_join(id2, NULL); return 0;
}
