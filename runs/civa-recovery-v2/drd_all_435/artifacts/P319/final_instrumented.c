#include "drace_c.h"
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
void helper_check(int c) { (void)c; } //phase id:1
#include <pthread.h>
int data;
pthread_mutex_t m[10];
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m[4]); //phase id:1
  drace_read(&data, drace_tid(), 1, 13);
  drace_write(&data, drace_tid(), 1, 13);
  data++; //phase id:1
  drace_read(&data, drace_tid(), 1, 14);
  drace_write(&data, drace_tid(), 1, 14);
  data--; //phase id:1
  pthread_mutex_unlock(&m[4]); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    pthread_mutex_init(&m[i], NULL); //phase id:0
  } //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&m[4]); //phase id:1
  drace_read(&data, drace_tid(), 1, 25);
  helper_check(data == 0); //phase id:1
  pthread_mutex_unlock(&m[4]); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
