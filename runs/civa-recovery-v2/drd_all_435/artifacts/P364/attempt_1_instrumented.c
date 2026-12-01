#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int g;
pthread_once_t once = PTHREAD_ONCE_INIT;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
void fun() { g = 42; }
void *t_fun(void *arg) { //phase id:1
  pthread_once(&once, fun); //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  drace_write(&g, drace_tid(), 1, 10);
  g = 10; //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_once(&once, fun); //phase id:1
  drace_write(&g, drace_tid(), 1, 18);
  g = 11; //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
