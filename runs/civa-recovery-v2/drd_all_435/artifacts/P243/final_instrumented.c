#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
int helper_nondet_int(void) { return 0; }
extern int helper_nondet_int();
#include <pthread.h>
int global = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_t id1, id2;
void *t1(void *arg) { //phase id:3
  pthread_mutex_lock(&mutex); //phase id:3
  pthread_mutex_unlock(&mutex); //phase id:3
  drace_read(&global, drace_tid(), 3, 16);
  drace_write(&global, drace_tid(), 3, 16);
  global++; //phase id:3
  return NULL; //phase id:3
} //phase id:3
void *t2(void *arg) { //phase id:1
  drace_read(&global, drace_tid(), 1, 20);
  drace_write(&global, drace_tid(), 1, 20);
  global++; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_mutex_lock(&mutex); //phase id:0
  int maybe = helper_nondet_int(); //phase id:0
  if (maybe) { //phase id:0
    pthread_create(&id1, NULL, t1, NULL); //phase id:0
    pthread_create(&id2, NULL, t2, NULL); //phase id:0
    pthread_join(id2, NULL); //phase id:0
  } else { //phase id:0
    pthread_create(&id2, NULL, t2, NULL); //phase id:1
    pthread_join(id2, NULL); //phase id:1
    pthread_create(&id1, NULL, t1, NULL); //phase id:3
  } //phase id:3
  pthread_mutex_unlock(&mutex); //phase id:3
  pthread_join(id1, NULL); //phase id:3
  return 0; //phase id:4
} //phase id:4
