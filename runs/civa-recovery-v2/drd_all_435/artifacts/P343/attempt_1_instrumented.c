#include "drace_c.h"
#include <pthread.h>
#include <stdlib.h>
int glob;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&glob, drace_tid(), 1, 7);
  drace_write(&glob, drace_tid(), 1, 7);
  glob++; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  drace_read(&glob, drace_tid(), 1, 14);
  drace_write(&glob, drace_tid(), 1, 14);
  glob++; //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
