#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
struct s {
  int datum;
  struct s *next;
} *A;
void init(struct s *p, int x) {
  p->datum = x;
  p->next = NULL;
}
pthread_mutex_t A_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B_mutex = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  struct s *p = malloc(sizeof(struct s)); //phase id:1
  struct s *t; //phase id:1
  init(p, 7); //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A, drace_tid(), 1, 19);
  drace_read(&A->next, drace_tid(), 1, 19);
  t = A->next; //phase id:1
  drace_read(&A, drace_tid(), 1, 20);
  drace_write(&A->next, drace_tid(), 1, 20);
  A->next = p; //phase id:1
  drace_write(&p->next, drace_tid(), 1, 21);
  p->next = t; //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1; //phase id:0
  struct s *p = malloc(sizeof(struct s)); //phase id:0
  init(p, 9); //phase id:0
  drace_write(&A, drace_tid(), 0, 29);
  A = malloc(sizeof(struct s)); //phase id:0
  init(A, 3); //phase id:0
  drace_read(&A, drace_tid(), 0, 31);
  drace_write(&A->next, drace_tid(), 0, 31);
  A->next = p; //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A, drace_tid(), 1, 34);
  drace_read(&A->next, drace_tid(), 1, 34);
  p = A->next; //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 35);
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
