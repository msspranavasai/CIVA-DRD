#include "drace_c.h"
#include <pthread.h>
int global = 0;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER,
                mutex2 = PTHREAD_MUTEX_INITIALIZER;
pthread_t id1;
void *t1(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  drace_read(&global, drace_tid(), 1, 9);
  drace_write(&global, drace_tid(), 1, 9);
  global++; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_mutex_lock(&mutex1); //phase id:0
  pthread_mutex_lock(&mutex2); //phase id:0
  pthread_create(&id1, NULL, t1, NULL); //phase id:1
  pthread_mutex_unlock(&mutex2); //phase id:1
  drace_read(&global, drace_tid(), 1, 17);
  drace_write(&global, drace_tid(), 1, 17);
  global++; //phase id:1
  return 0; //phase id:1
} //phase id:1
