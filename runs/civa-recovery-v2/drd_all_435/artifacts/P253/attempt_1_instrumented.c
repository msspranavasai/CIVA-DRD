#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
int helper_nondet_int(void) { return 0; }
extern int helper_nondet_int();
extern void abort(void);
void assume_abort_if_not(int cond) { //phase id:0
  if (!cond) { //phase id:0
    abort(); //phase id:0
  } //phase id:0
} //phase id:0
#include <pthread.h>
int data[10];
pthread_mutex_t m[10];
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m[4]); //phase id:1
  drace_read(&data[4], drace_tid(), 1, 20);
  drace_write(&data[4], drace_tid(), 1, 20);
  data[4]++; //phase id:1
  pthread_mutex_unlock(&m[4]); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    pthread_mutex_init(&m[i], NULL); //phase id:0
  } //phase id:0
  int i = helper_nondet_int(); //phase id:0
  assume_abort_if_not(0 <= i && i < 10); //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&m[i]); //phase id:1
  drace_read(&data[4], drace_tid(), 1, 33);
  drace_write(&data[4], drace_tid(), 1, 33);
  data[4]++; //phase id:1
  pthread_mutex_unlock(&m[i]); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
