#include "drace_c.h"
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
int helper_nondet_int(void) { return 0; }
extern int helper_nondet_int();
#include <pthread.h>
#include <stdlib.h>
struct q {
  int x;
  int y;
};
struct s {
  int datum;
  struct q inside;
  pthread_mutex_t mutex;
} A, B;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&A.mutex); //phase id:1
  drace_write(&A.datum, drace_tid(), 1, 22);
  A.datum = 5; //phase id:1
  pthread_mutex_unlock(&A.mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_mutex_init(&A.mutex, NULL); //phase id:0
  pthread_mutex_init(&B.mutex, NULL); //phase id:0
  int x = helper_nondet_int(); //phase id:0
  pthread_t id; //phase id:0
  struct s *s; //phase id:0
  int *d; //phase id:0
  pthread_mutex_t *m; //phase id:0
  if (x) { //phase id:0
    s = &A; //phase id:0
    x++; //phase id:0
  } else { //phase id:0
    s = &B; //phase id:0
    x++; //phase id:0
  } //phase id:0
  m = &s->mutex; //phase id:0
  drace_read(&A.datum, drace_tid(), 0, 41);
  d = &s->datum; //phase id:0
  drace_read(d, drace_tid(), 0, 42);
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(m); //phase id:1
  drace_write(d, drace_tid(), 1, 45);
  *d = 8; //phase id:1
  pthread_mutex_unlock(m); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
