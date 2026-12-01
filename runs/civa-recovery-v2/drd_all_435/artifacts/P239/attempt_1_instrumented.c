#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
void helper_check(int c) { (void)c; } //phase id:1
#include <pthread.h>
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int a = 0;
int b = 0;
void *f(void *d) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&a, drace_tid(), 1, 14);
  if (a < 10) { //phase id:1
    drace_read(&a, drace_tid(), 1, 15);
    drace_write(&a, drace_tid(), 1, 15);
    a++; //phase id:1
  } //phase id:1
  drace_read(&a, drace_tid(), 1, 17);
  if (a > 20) { //phase id:1
    drace_write(&b, drace_tid(), 1, 18);
    b = 1; //phase id:1
  } //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, f, NULL); //phase id:1
  drace_read(&b, drace_tid(), 1, 26);
  helper_check(!b); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
