#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal;
pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;
void *f1(void *arg) { //phase id:1
  pthread_mutex_lock(&A); //phase id:1
  drace_write(&myglobal, drace_tid(), 1, 8);
  myglobal = 1; //phase id:1
  pthread_mutex_unlock(&A); //phase id:1
  pthread_mutex_lock(&B); //phase id:1
  drace_write(&myglobal, drace_tid(), 1, 11);
  myglobal = 2; //phase id:1
  pthread_mutex_unlock(&B); //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *f2(void *arg) { //phase id:1
  pthread_mutex_lock(&A); //phase id:1
  drace_write(&myglobal, drace_tid(), 1, 17);
  myglobal = 3; //phase id:1
  pthread_mutex_unlock(&A); //phase id:1
  pthread_mutex_lock(&B); //phase id:1
  drace_write(&myglobal, drace_tid(), 1, 20);
  myglobal = 4; //phase id:1
  pthread_mutex_unlock(&B); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t t1, t2; //phase id:0
  pthread_create(&t1, NULL, f1, NULL); //phase id:1
  pthread_create(&t2, NULL, f2, NULL); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  pthread_join(t2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
