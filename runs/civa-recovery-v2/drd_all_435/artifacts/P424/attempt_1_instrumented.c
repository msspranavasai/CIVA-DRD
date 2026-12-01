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
#include <stdlib.h>
struct list_head {
  struct list_head *next;
  struct list_head *prev;
};
struct s {
  int datum;
  struct list_head list;
};
struct cache {
  struct list_head slot[10];
  pthread_mutex_t slots_mutex[10];
};
struct cache c;
static inline void INIT_LIST_HEAD(struct list_head *list) { //phase id:0
  list->next = list; //phase id:0
  list->prev = list; //phase id:0
} //phase id:0
struct s *new (int x) { //phase id:0
  struct s *p = malloc(sizeof(struct s)); //phase id:0
  p->datum = x; //phase id:0
  INIT_LIST_HEAD(&p->list); //phase id:0
  return p; //phase id:0
} //phase id:0
static inline void list_add(struct list_head *new, struct list_head *head) { //phase id:0
  struct list_head *next = head->next; //phase id:0
  next->prev = new; //phase id:0
  new->next = next; //phase id:0
  new->prev = head; //phase id:0
  head->next = new; //phase id:0
} //phase id:0
inline static struct list_head *lookup1(int d) { //phase id:0
  int hvalue1 = helper_nondet_int(); //phase id:0
  assume_abort_if_not(0 <= hvalue1 && hvalue1 < 10); //phase id:0
  struct list_head *p; //phase id:0
  p = c.slot[hvalue1].next; //phase id:0
  return p; //phase id:0
} //phase id:0
inline static struct list_head *lookup2(int d) { //phase id:0
  int hvalue2 = helper_nondet_int(); //phase id:0
  assume_abort_if_not(0 <= hvalue2 && hvalue2 < 10); //phase id:0
  struct list_head *p; //phase id:0
  p = c.slot[hvalue2].next; //phase id:0
  return p; //phase id:0
} //phase id:0
void *f(void *arg) { //phase id:1
  struct s *pos; //phase id:1
  int j = helper_nondet_int(); //phase id:1
  assume_abort_if_not(0 <= j); //phase id:1
  struct list_head const *p; //phase id:1
  struct list_head const *q; //phase id:1
  while (j < 10) { //phase id:1
    pthread_mutex_lock(&c.slots_mutex[j]); //phase id:1
    drace_read(&c.slot[j].next, drace_tid(), 1, 69);
    p = c.slot[j].next; //phase id:1
    pos = (struct s *)((char *)p - (size_t)(&((struct s *)0)->list)); //phase id:1
    while (&pos->list != &c.slot[j]) { //phase id:1
      drace_read(&pos->datum, drace_tid(), 1, 72);
      drace_write(&pos->datum, drace_tid(), 1, 72);
      pos->datum++; //phase id:1
      drace_read(&pos->list.next, drace_tid(), 1, 73);
      q = pos->list.next; //phase id:1
      pos = (struct s *)((char *)q - (size_t)(&((struct s *)0)->list)); //phase id:1
    } //phase id:1
    pthread_mutex_unlock(&c.slots_mutex[j]); //phase id:1
    j++; //phase id:1
  } //phase id:1
  return 0; //phase id:1
} //phase id:1
int main() { //phase id:0
  int x = helper_nondet_int(); //phase id:0
  struct list_head *pp; //phase id:0
  pthread_t t1, t2; //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    INIT_LIST_HEAD(&c.slot[i]); //phase id:0
    pthread_mutex_init(&c.slots_mutex[i], NULL); //phase id:0
    for (int j = 0; j < 30; j++) { //phase id:0
      list_add(&new (j * i)->list, &c.slot[i]); //phase id:0
    } //phase id:0
  } //phase id:0
  if (x) { //phase id:0
    pp = lookup1(7); //phase id:0
  } else { //phase id:0
    pp = lookup2(7); //phase id:0
  } //phase id:0
  pthread_create(&t1, NULL, f, NULL); //phase id:1
  pthread_create(&t2, NULL, f, NULL); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  pthread_join(t2, NULL); //phase id:1
  return ((long)pp); //phase id:2
} //phase id:2
