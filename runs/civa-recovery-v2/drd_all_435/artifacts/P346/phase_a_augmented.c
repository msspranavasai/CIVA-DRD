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
  t = A->next; //phase id:1
  A->next = p; //phase id:1
  p->next = t; //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t t1; //phase id:0
  struct s *p = malloc(sizeof(struct s)); //phase id:0
  init(p, 9); //phase id:0

  A = malloc(sizeof(struct s)); //phase id:0
  init(A, 3); //phase id:0
  A->next = p; //phase id:0

  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1

  pthread_mutex_lock(&A_mutex); //phase id:1
  p = A->next; //phase id:1
  printf("%d\n", p->datum); //phase id:1
  pthread_mutex_unlock(&A_mutex); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
