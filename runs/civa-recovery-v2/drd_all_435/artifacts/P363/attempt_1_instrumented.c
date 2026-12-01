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
pthread_t id1;
void *t1(void *arg) {
  pthread_mutex_lock(&mutex);
  pthread_mutex_unlock(&mutex);
  drace_read(&global, drace_tid(), 0, 16);
  drace_write(&global, drace_tid(), 0, 16);
  global++;
  return NULL;
}
int main(void) {
  pthread_mutex_lock(&mutex);
  int maybe = helper_nondet_int();
  if (maybe) {
    pthread_create(&id1, NULL, t1, NULL);
  }
  drace_read(&global, drace_tid(), 0, 25);
  drace_write(&global, drace_tid(), 0, 25);
  global++;
  pthread_mutex_unlock(&mutex);
  return 0;
}
