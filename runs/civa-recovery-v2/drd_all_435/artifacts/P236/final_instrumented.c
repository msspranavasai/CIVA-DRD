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
struct cache {
  struct s *slots[10];
  pthread_mutex_t mutex[10];
} c;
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
void *t_fun(void *arg) { //phase id:1
  int i = helper_nondet_int(); //phase id:1
  assume_abort_if_not(0 <= i && i < 10); //phase id:1
  pthread_mutex_lock(&c.mutex[i]); //phase id:1
  drace_read(&c.slots[i], drace_tid(), 1, 41);
  drace_read(&c.slots[i]->next, drace_tid(), 1, 41);
  drace_write(&c.slots[i]->next, drace_tid(), 1, 41);
  list_add(new (3), c.slots[i]); //phase id:1
  pthread_mutex_unlock(&c.mutex[i]); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    pthread_mutex_init(&c.mutex[i], NULL); //phase id:0
  } //phase id:0
  int j = helper_nondet_int(); //phase id:0
  assume_abort_if_not(0 <= j && j < 10); //phase id:0
  struct s *p; //phase id:0
  pthread_t t1; //phase id:0
  for (int k = 0; k < 10; k++) { //phase id:0
    drace_write(&c.slots[k], drace_tid(), 0, 54);
    c.slots[k] = new (1); //phase id:0
    drace_read(&c.slots[k], drace_tid(), 0, 55);
    list_add(new (2), c.slots[k]); //phase id:0
  } //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&c.mutex[j]); //phase id:1
  drace_read(&c.slots[j], drace_tid(), 1, 59);
  drace_read(&c.slots[j]->next, drace_tid(), 1, 59);
  p = c.slots[j]->next; //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 60);
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&c.mutex[j]); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
