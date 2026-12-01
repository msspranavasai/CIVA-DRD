#include "drace_c.h"
#include <pthread.h>
#include <stdlib.h>
pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
void *t_fun2(void *arg) { //phase id:1
  int *i = arg; //phase id:1
  pthread_mutex_lock(&A); //phase id:1
  drace_write((void*)&(*i), drace_tid(), 1, 7);
  *i = 10; //phase id:1
  pthread_mutex_unlock(&A); //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *t_fun(void *arg) { return NULL; } //phase id:1
int main() { //phase id:0
  pthread_t id, id2; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  int *i = alloca(sizeof(int)); //phase id:1
  drace_write((void*)&(*i), drace_tid(), 1, 16);
  *i = 5; //phase id:1
  pthread_create(&id2, NULL, t_fun2, i); //phase id:1
  pthread_join(id, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
