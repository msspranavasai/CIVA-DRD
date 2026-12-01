#include <pthread.h>
#include <stdio.h>

int myglobal;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  myglobal = myglobal + 1; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main(void) { //phase id:0
  pthread_t id[10]; //phase id:0
  int i; //phase id:0
  for (i = 0; i < 10; i++) { //phase id:0
    pthread_create(&id[i], NULL, t_fun, NULL); //phase id:1
  } //phase id:1

  myglobal = myglobal + 1; //phase id:1

  for (i = 0; i < 10; i++) { //phase id:1
    pthread_join(id[i], NULL); //phase id:1
  } //phase id:2
  myglobal = myglobal + 1; //phase id:2
  return 0; //phase id:2
} //phase id:2
