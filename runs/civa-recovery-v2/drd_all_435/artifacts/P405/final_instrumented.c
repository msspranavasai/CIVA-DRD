#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  int *p = (int *)arg; //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  drace_read(p, drace_tid(), 1, 8);
  drace_write(p, drace_tid(), 1, 8);
  (*p)++; //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  int i; //phase id:0
  pthread_create(&id, NULL, t_fun, (void *)&i); //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  drace_read(&i, drace_tid(), 1, 17);
  drace_write(&i, drace_tid(), 1, 17);
  i++; //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
