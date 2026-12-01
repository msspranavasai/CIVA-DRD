#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
void lock() { pthread_mutex_lock(&mutex); } //phase id:1
void unlock() { pthread_mutex_unlock(&mutex); } //phase id:1
void *t_fun(void *arg) { //phase id:1
  lock(); //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 9);
  drace_write(&myglobal, drace_tid(), 1, 9);
  myglobal++; //phase id:1
  unlock(); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  lock(); //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 17);
  drace_write(&myglobal, drace_tid(), 1, 17);
  myglobal++; //phase id:1
  unlock(); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
