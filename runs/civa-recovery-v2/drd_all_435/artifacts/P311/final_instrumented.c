#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
struct s {
  int datum;
  struct s *next;
};
struct s p = {9, NULL};
struct s A = {3, &p};
struct s B = {5, &p};
pthread_mutex_t A_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B_mutex = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A.next, drace_tid(), 1, 15);
  drace_read(&A.next->datum, drace_tid(), 1, 15);
  drace_write(&A.next->datum, drace_tid(), 1, 15);
  A.next->datum++; //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  pthread_mutex_lock(&B_mutex); //phase id:1
  drace_read(&B.next, drace_tid(), 1, 18);
  drace_read(&B.next->datum, drace_tid(), 1, 18);
  drace_write(&B.next->datum, drace_tid(), 1, 18);
  B.next->datum++; //phase id:1
  pthread_mutex_unlock(&B_mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1; //phase id:0
  struct s *p; //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&A_mutex); //phase id:1
  drace_read(&A.next, drace_tid(), 1, 27);
  p = A.next; //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 28);
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  pthread_mutex_lock(&B_mutex); //phase id:1
  drace_read(&B.next, drace_tid(), 1, 31);
  p = B.next; //phase id:1
  drace_read(&p->datum, drace_tid(), 1, 32);
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&B_mutex); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
