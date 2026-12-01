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
void assume_abort_if_not(int cond) {
  if (!cond) {
    abort();
  }
}
#include <pthread.h>
#include <stdio.h>
struct s {
  int datum;
  pthread_mutex_t mutex;
} a[10];
void *t_fun(void *arg) { //phase id:1
  int i = helper_nondet_int(); //phase id:1
  assume_abort_if_not(0 <= i && i < 10); //phase id:1
  struct s *p = &a[i]; //phase id:1
  pthread_mutex_lock(&p->mutex); //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 26);
  drace_write(&p->datum, drace_tid(), 1, 26);
  p->datum++; //phase id:1
  pthread_mutex_unlock(&p->mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    pthread_mutex_init(&a[i].mutex, NULL); //phase id:0
  } //phase id:0
  int i = helper_nondet_int(); //phase id:0
  assume_abort_if_not(0 <= i && i < 10); //phase id:0
  pthread_t t1; //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&a[i].mutex); //phase id:1
  drace_read(&a[i].datum, drace_tid(), 1, 39);
  drace_write(&a[i].datum, drace_tid(), 1, 39);
  a[i].datum++; //phase id:1
  pthread_mutex_unlock(&a[i].mutex); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
