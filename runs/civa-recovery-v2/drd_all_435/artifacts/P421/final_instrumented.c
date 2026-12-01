#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal;
int debug;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 9);
  drace_write(&myglobal, drace_tid(), 1, 9);
  myglobal = myglobal + 1; //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  drace_write(&debug, drace_tid(), 0, 15);
  debug = 0; //phase id:0
  drace_read(&myglobal, drace_tid(), 0, 16);
  drace_write(&myglobal, drace_tid(), 0, 16);
  myglobal = myglobal + 1; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  drace_read(&debug, drace_tid(), 1, 18);
  drace_write(&debug, drace_tid(), 1, 18);
  debug++; //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
