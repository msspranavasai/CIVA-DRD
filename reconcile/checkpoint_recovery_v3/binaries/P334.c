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
#include <stdio.h>
int myglobal;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 15);
  if (myglobal) { //phase id:1
    printf("How do you do?\n"); //phase id:1
  } //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  int k = helper_nondet_int(); //phase id:0
  drace_write(&myglobal, drace_tid(), 0, 23);
  myglobal = k; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 25);
  if (myglobal) { //phase id:1
    printf("Hello!\n"); //phase id:1
  } //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
