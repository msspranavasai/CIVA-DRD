#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
void helper_check(int c) { (void)c; }
#include <pthread.h>
int x = 1;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  drace_read(&x, drace_tid(), 1, 13);
  if (x == 1) { //phase id:1
    return NULL; //phase id:1
  } //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  drace_write(&x, drace_tid(), 1, 17);
  x = -1; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  drace_read(&x, drace_tid(), 0, 22);
  helper_check(x == 1); //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  drace_write(&x, drace_tid(), 1, 25);
  x = 0; //phase id:1
  drace_read(&x, drace_tid(), 1, 26);
  helper_check(x == 0); //phase id:1
  drace_write(&x, drace_tid(), 1, 27);
  x = 1; //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
