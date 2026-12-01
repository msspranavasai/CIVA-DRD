#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
void helper_check(int c) { (void)c; }
#include<pthread.h>

int x = 1;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) {

  if (x == 1) {

    return NULL;
  }
  pthread_mutex_unlock(&mutex1);
  x = -1;
  return NULL;
}

int main(void) {
  pthread_t id;
  helper_check(x == 1);
  pthread_create(&id, NULL, t_fun, NULL);
  pthread_mutex_lock(&mutex1);
  x = 0;
  helper_check(x == 0);
  x = 1;
  pthread_mutex_unlock(&mutex1);
  pthread_join (id, NULL);
  return 0;
}
