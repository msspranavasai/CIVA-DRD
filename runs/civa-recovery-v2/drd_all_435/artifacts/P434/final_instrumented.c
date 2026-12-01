#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
struct s {
  int datum;
  struct s *next;
} *A, *B;
struct s *new (int x) { //phase id:0
  struct s *p = malloc(sizeof(struct s)); //phase id:0
  p->datum = x; //phase id:0
  p->next = NULL; //phase id:0
  return p; //phase id:0
} //phase id:0
pthread_mutex_t A_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B_mutex = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A, drace_tid(), 1, 18);
  drace_read(&A->datum, drace_tid(), 1, 18);
  drace_write(&A->datum, drace_tid(), 1, 18);
  A->datum++; //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  pthread_mutex_lock(&B_mutex); //phase id:1
  drace_read(&B, drace_tid(), 1, 21);
  drace_read(&B->datum, drace_tid(), 1, 21);
  drace_write(&B->datum, drace_tid(), 1, 21);
  B->datum++; //phase id:1
  pthread_mutex_unlock(&B_mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1; //phase id:0
  A = new (3); //phase id:0
  B = new (5); //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  int *data; //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A, drace_tid(), 1, 32);
  data = &A->datum; //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  drace_write(data, drace_tid(), 1, 34);
  *data = 42; //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
