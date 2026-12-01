#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
int helper_nondet_int(void) { return 0; }
extern int helper_nondet_int();

#include <pthread.h>
#include <stdio.h>

int myglobal;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) {
  if (myglobal)
    printf("How do you do?\n");
  return NULL;
}

int main(void) {
  pthread_t id;

  int k = helper_nondet_int();
  myglobal = k;

  pthread_create(&id, NULL, t_fun, NULL);
  if (myglobal)
    printf("Hello!\n");
  pthread_join (id, NULL);
  return 0;
}
