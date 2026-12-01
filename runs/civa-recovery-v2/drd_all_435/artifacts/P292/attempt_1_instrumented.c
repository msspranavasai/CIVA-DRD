#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int my_pthread_create(pthread_t *restrict thread,
                      const pthread_attr_t *restrict attr,
                      void *(*start_routine)(void *), void *restrict arg) {
  return pthread_create(thread, attr, start_routine, arg); //phase id:0
} //phase id:0
int g = 0; //phase id:0
pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER; //phase id:0
void *t_fun(void *arg) { //phase id:0
  pthread_mutex_lock(&A); //phase id:0
  drace_write(&g, drace_tid(), 0, 12);
  g = 1; //phase id:0
  pthread_mutex_unlock(&A); //phase id:0
  return NULL; //phase id:0
} //phase id:0
int main() { //phase id:0
  pthread_t id1; //phase id:0
  my_pthread_create(&id1, NULL, t_fun, 0); //phase id:0
  pthread_t id2; //phase id:0
  my_pthread_create(&id2, NULL, t_fun, 0); //phase id:0
  pthread_join(id1, NULL); //phase id:0
  drace_write(&g, drace_tid(), 0, 22);
  g = 2; //phase id:0
  pthread_join(id2, NULL); //phase id:0
  return 0; //phase id:1
} //phase id:1
