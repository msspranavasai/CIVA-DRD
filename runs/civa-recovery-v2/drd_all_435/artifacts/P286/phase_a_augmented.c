#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int *d;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  d[2] = 3; //phase id:1
  d[3] = 8; //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t id; //phase id:0
  d = calloc(10, sizeof(int)); //phase id:0

  pthread_create(&id, NULL, t_fun, NULL); //phase id:1

  pthread_mutex_lock(&m); //phase id:1
  printf("%d\n", d[2]); //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  printf("%d\n", d[3]); //phase id:1

  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
