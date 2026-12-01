#include "drace_c.h"
#include <pthread.h>
int global = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_t id1, id2;
void *t1(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&global, drace_tid(), 1, 7);
  drace_write(&global, drace_tid(), 1, 7);
  global++; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *t2(void *arg) { //phase id:1
  drace_read(&global, drace_tid(), 1, 12);
  drace_write(&global, drace_tid(), 1, 12);
  global++; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_create(&id1, NULL, t1, NULL); //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  pthread_create(&id2, NULL, t2, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  pthread_create(&id2, NULL, t2, NULL); //phase id:2
  pthread_mutex_unlock(&mutex); //phase id:2
  pthread_join(id2, NULL); //phase id:2
  pthread_join(id1, NULL); //phase id:2
  return 0; //phase id:3
} //phase id:3
