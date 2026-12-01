#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
static pthread_mutex_t helper_atomic_mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
void helper_atomic_begin(void) { pthread_mutex_lock(&helper_atomic_mutex); }
void helper_atomic_end(void) { pthread_mutex_unlock(&helper_atomic_mutex); }

#include <pthread.h>

extern void helper_atomic_begin();
extern void helper_atomic_end();

int myglobal;

void *t_fun(void *arg) {

  myglobal=myglobal+1;

  return NULL;
}

int main(void) {
  pthread_t id;
  pthread_create(&id, NULL, t_fun, NULL);
  helper_atomic_begin();
  myglobal=myglobal+1;
  helper_atomic_end();
  pthread_join (id, NULL);
  return 0;
}
