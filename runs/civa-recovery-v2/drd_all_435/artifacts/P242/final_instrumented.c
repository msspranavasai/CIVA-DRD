#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t *mp = &mutex1;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_t *mp1; //phase id:1
  int *p = &myglobal; //phase id:1
  mp1 = mp; //phase id:1
  pthread_mutex_lock(mp); //phase id:1
  drace_read(p, drace_tid(), 1, 12);
  drace_write(p, drace_tid(), 1, 12);
  *p = *p + 1; //phase id:1
  pthread_mutex_unlock(mp); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_mutex_t *mp1; //phase id:0
  pthread_t id; //phase id:0
  mp = &mutex1; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  mp1 = mp; //phase id:1
  pthread_mutex_lock(mp); //phase id:1
  drace_read(&myglobal, drace_tid(), 1, 23);
  drace_write(&myglobal, drace_tid(), 1, 23);
  myglobal = myglobal + 1; //phase id:1
  pthread_mutex_unlock(mp); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
