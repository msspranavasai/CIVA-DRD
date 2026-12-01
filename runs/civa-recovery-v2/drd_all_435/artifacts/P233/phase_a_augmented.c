#include <pthread.h>
#include <stdio.h>

int g;
pthread_once_t once = PTHREAD_ONCE_INIT;
pthread_once_t once1 = PTHREAD_ONCE_INIT;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;

void fun() {
  g++;
  g++;
}

void *thread(void *arg) { //phase id:1
  pthread_once(&once, fun); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main(void) { //phase id:0
  pthread_t id; //phase id:0

  pthread_create(&id, NULL, thread, NULL); //phase id:1
  pthread_once(&once1, fun); //phase id:1

  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
