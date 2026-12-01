#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 6);
  drace_write(&myglobal, drace_tid(), 1, 6);
  myglobal = myglobal + 1; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 13);
  drace_write(&myglobal, drace_tid(), 1, 13);
  myglobal = myglobal + 1; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  pthread_join(id, NULL); //phase id:1
  drace_read(&myglobal, drace_tid(), 2, 16);
  drace_write(&myglobal, drace_tid(), 2, 16);
  myglobal = myglobal + 1; //phase id:2
  return 0; //phase id:2
} //phase id:2
