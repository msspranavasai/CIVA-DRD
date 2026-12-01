#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
int helper_nondet_int(void) { return 0; }

extern int helper_nondet_int();
extern void abort(void);
void assume_abort_if_not(int cond) {
  if(!cond) {abort();}
}

#include<pthread.h>
#include<stdio.h>

struct s {
  int datum;
  pthread_mutex_t mutex;
} a[10];

void *t_fun(void *arg) {
  int i = helper_nondet_int();
  assume_abort_if_not(0 <= i && i < 10);
  struct s *p = &a[i];
  pthread_mutex_lock(&p->mutex);
  p->datum++;
  pthread_mutex_unlock(&p->mutex);
  return NULL;
}

int main () {
  for (int i = 0; i < 10; i++)
    pthread_mutex_init(&a[i].mutex, NULL);

  int i = helper_nondet_int();
  assume_abort_if_not(0 <= i && i < 10);
  pthread_t t1;
  pthread_create(&t1, NULL, t_fun, NULL);

  pthread_mutex_lock(&a[i].mutex);
  a[i].datum++;
  pthread_mutex_unlock(&a[i].mutex);
  pthread_join(t1, NULL); return 0;
}
