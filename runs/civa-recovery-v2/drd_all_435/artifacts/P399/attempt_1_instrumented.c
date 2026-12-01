#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int f1() { return 4; }
int f2() { return 5; }
int (*fp)(void) = f1;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  drace_write(&fp, drace_tid(), 1, 10);
  fp = f2; //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&mutex2); //phase id:1
  drace_read(&fp, drace_tid(), 1, 18);
  fp(); //phase id:1
  pthread_mutex_unlock(&mutex2); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
