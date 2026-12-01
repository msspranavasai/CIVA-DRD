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
#include <stdlib.h>
struct s {
  int datum;
  struct s *next;
};
struct s *new (int x) {
  struct s *p = malloc(sizeof(struct s));
  p->datum = x;
  p->next = NULL;
  return p;
}
void list_add(struct s *node, struct s *list) {
  struct s *temp = list->next;
  list->next = node;
  node->next = temp;
}
pthread_mutex_t mutex[10];
struct s *slot[10];
void *t_fun(void *arg) { //phase id:1
  int i = helper_nondet_int(); //phase id:1
  assume_abort_if_not(0 <= i && i < 10); //phase id:1
  pthread_mutex_lock(&mutex[i]); //phase id:1
  drace_read(&slot[i], drace_tid(), 1, 39);
  drace_write(&slot[i]->next, drace_tid(), 1, 39);
  list_add(new (3), slot[i]); //phase id:1
  pthread_mutex_unlock(&mutex[i]); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    pthread_mutex_init(&mutex[i], NULL); //phase id:0
    slot[i] = new (1); //phase id:0
    list_add(new (2), slot[i]); //phase id:0
  } //phase id:0
  int j = helper_nondet_int(), k = helper_nondet_int(); //phase id:0
  assume_abort_if_not(0 <= j && j < 10); //phase id:0
  assume_abort_if_not(0 <= k && k < 10); //phase id:0
  struct s *p; //phase id:0
  pthread_t t1; //phase id:0
  p = new (3); //phase id:0
  list_add(p, slot[j]); //phase id:0
  p = new (3); //phase id:0
  list_add(p, slot[k]); //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&mutex[j]); //phase id:1
  drace_read(&slot[j], drace_tid(), 1, 60);
  drace_read(&slot[j]->next, drace_tid(), 1, 60);
  p = slot[j]->next; //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 61);
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&mutex[j]); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
