#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int x;
  int y;
} data;

data *d;

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  d->x = 3; //phase id:1
  d->y = 8; //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t id; //phase id:0
  data *z; //phase id:0

  d = malloc(sizeof(data)); //phase id:0
  z = d; //phase id:0

  pthread_create(&id, NULL, t_fun, NULL); //phase id:1

  pthread_mutex_lock(&m); //phase id:1
  printf("%d\n", d->x); //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  printf("%d\n", z->y); //phase id:1

  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
