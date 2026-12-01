#define _GNU_SOURCE
#include <pthread.h>

int global = 0;
#ifdef __APPLE__
pthread_mutex_t mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER;
#else
pthread_mutex_t mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
#endif
pthread_t id1;

void *t1(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  global++; //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main(void) { //phase id:0
  pthread_mutex_lock(&mutex); //phase id:0
  pthread_create(&id1, NULL, t1, NULL); //phase id:1
  global++; //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  global++; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  global++; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  global++; //phase id:1
  pthread_join(id1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
