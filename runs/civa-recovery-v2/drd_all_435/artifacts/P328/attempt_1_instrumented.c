#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define list_entry(ptr, type, member)                                          \
  ((type *)((char *)(ptr) - (unsigned long)(&((type *)0)->member)))
struct s {
  int datum;
  pthread_mutex_t mutex;
  int list;
} *A;
void init(struct s *p, int x) { //phase id:0
  p->datum = x; //phase id:0
  pthread_mutex_init(&p->mutex, NULL); //phase id:0
} //phase id:0
void update(int *p) { //phase id:1
  struct s *s = list_entry(p, struct s, list); //phase id:1
  pthread_mutex_lock(&s->mutex); //phase id:1
  drace_read(&s->datum, drace_tid(), 1, 18);
  drace_write(&s->datum, drace_tid(), 1, 18);
  s->datum++; //phase id:1
  pthread_mutex_unlock(&s->mutex); //phase id:1
} //phase id:1
void *t_fun(void *arg) { //phase id:1
  drace_read(&A, drace_tid(), 1, 22);
  update(&A->list); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1; //phase id:0
  A = malloc(sizeof(struct s)); //phase id:0
  init(A, 666); //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  drace_read(&A, drace_tid(), 1, 30);
  update(&A->list); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
