#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int *x;
int *y;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  *x = 3; //phase id:1
  *y = 8; //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t id; //phase id:0
  int *z; //phase id:0

  x = malloc(sizeof(int)); //phase id:0
  y = malloc(sizeof(int)); //phase id:0
  z = y; //phase id:0

  pthread_create(&id, NULL, t_fun, NULL); //phase id:1

  pthread_mutex_lock(&m); //phase id:1
  printf("%d\n", *x); //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  printf("%d\n", *z); //phase id:1

  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
