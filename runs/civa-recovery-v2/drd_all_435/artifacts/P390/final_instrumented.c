#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
struct s {
  int datum;
  struct s *next;
} *A, *B;
void init(struct s *p, int x) { //phase id:0
  p->datum = x; //phase id:0
  p->next = NULL; //phase id:0
} //phase id:0
pthread_mutex_t A_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B_mutex = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A, drace_tid(), 1, 16);
  drace_read(&A->next, drace_tid(), 1, 16);
  drace_read(&A->next->datum, drace_tid(), 1, 16);
  drace_write(&A->next->datum, drace_tid(), 1, 16);
  A->next->datum++; //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  pthread_mutex_lock(&B_mutex); //phase id:1
  drace_read(&B, drace_tid(), 1, 19);
  drace_read(&B->next, drace_tid(), 1, 19);
  drace_read(&B->next->datum, drace_tid(), 1, 19);
  drace_write(&B->next->datum, drace_tid(), 1, 19);
  B->next->datum++; //phase id:1
  pthread_mutex_unlock(&B_mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1; //phase id:0
  struct s *p = malloc(sizeof(struct s)); //phase id:0
  init(p, 9); //phase id:0
  A = malloc(sizeof(struct s)); //phase id:0
  init(A, 3); //phase id:0
  A->next = p; //phase id:0
  B = malloc(sizeof(struct s)); //phase id:0
  init(B, 5); //phase id:0
  p = malloc(sizeof(struct s)); //phase id:0
  init(p, 9); //phase id:0
  B->next = p; //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A, drace_tid(), 1, 37);
  drace_read(&A->next, drace_tid(), 1, 37);
  p = A->next; //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 38);
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  pthread_mutex_lock(&B_mutex); //phase id:1
  drace_read(&B, drace_tid(), 1, 41);
  drace_read(&B->next, drace_tid(), 1, 41);
  p = B->next; //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 42);
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&B_mutex); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
