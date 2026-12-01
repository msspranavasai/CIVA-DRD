#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
int helper_nondet_int(void) { return 0; }

extern int helper_nondet_int();

#include <pthread.h>

int global = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_t id1, id2;

void *t1(void *arg) {
  pthread_mutex_lock(&mutex);

  pthread_mutex_unlock(&mutex);
  global++;
  return NULL;
}

void *t2(void *arg) {
  global++;
  return NULL;
}

int main(void) {
  pthread_mutex_lock(&mutex);

  int maybe = helper_nondet_int();
  if (maybe) {
    pthread_create(&id1, NULL, t1, NULL);

    pthread_create(&id2, NULL, t2, NULL);
    pthread_join(id2, NULL);
  } else {

    pthread_create(&id2, NULL, t2, NULL);
    pthread_join(id2, NULL);

    pthread_create(&id1, NULL, t1, NULL);
  }

  pthread_mutex_unlock(&mutex);
  pthread_join(id1, NULL); return 0;
}
