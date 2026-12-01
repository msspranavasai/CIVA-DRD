#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { return NULL; } //phase id:1
void *t_fun2(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 9);
  drace_write(&myglobal, drace_tid(), 1, 9);
  myglobal = myglobal + 1; //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id, id2; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  drace_write(&myglobal, drace_tid(), 1, 16);
  myglobal = 5; //phase id:1
  pthread_create(&id2, NULL, t_fun2, NULL); //phase id:1
  pthread_mutex_lock(&mutex2); //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 19);
  drace_write(&myglobal, drace_tid(), 1, 19);
  myglobal = myglobal + 1; //phase id:1
  pthread_mutex_unlock(&mutex2); //phase id:1
  pthread_join(id, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
