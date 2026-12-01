#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal1;
int myglobal2;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
void munge(pthread_mutex_t *m, int *v) { //phase id:1
  pthread_mutex_lock(m); //phase id:1
  drace_read(v, drace_tid(), 1, 9);
  drace_write(v, drace_tid(), 1, 9);
  *v = *v + 1; //phase id:1
  pthread_mutex_unlock(m); //phase id:1
} //phase id:1
void *t_fun(void *arg) { //phase id:1
  drace_read(&myglobal1, drace_tid(), 1, 13);
  munge(&mutex1, &myglobal1); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  drace_read(&myglobal2, drace_tid(), 1, 19);
  munge(&mutex2, &myglobal2); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
