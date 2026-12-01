#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#define list_entry(ptr, type, member)                                          \
  ((type *)((char *)(ptr) - (unsigned long)(&((type *)0)->member)))
struct s {
  struct s *next;
  int datum;
} *A, *B;
void init(struct s *p, int x) {
  p->datum = x;
  p->next = NULL;
}
pthread_mutex_t A_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B_mutex = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  int *ip; //phase id:1
  struct s *t, *sp; //phase id:1
  struct s *p = malloc(sizeof(struct s)); //phase id:1
  init(p, 7); //phase id:1
  ip = &p->datum; //phase id:1
  sp = list_entry(ip, struct s, datum); //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A->next, drace_tid(), 1, 24);
  t = A->next; //phase id:1
  drace_write(&A->next, drace_tid(), 1, 25);
  A->next = sp; //phase id:1
  drace_write(&sp->next, drace_tid(), 1, 26);
  sp->next = t; //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1; //phase id:0
  int *ip; //phase id:0
  struct s *sp; //phase id:0
  struct s *p = malloc(sizeof(struct s)); //phase id:0
  init(p, 9); //phase id:0
  A = malloc(sizeof(struct s)); //phase id:0
  init(A, 3); //phase id:0
  A->next = p; //phase id:0
  B = malloc(sizeof(struct s)); //phase id:0
  init(B, 5); //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  ip = &p->datum; //phase id:1
  sp = list_entry(ip, struct s, datum); //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A->next, drace_tid(), 1, 45);
  sp = A->next; //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 46);
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
