#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
int *x;
int *y;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_write(x, drace_tid(), 1, 9);
  *x = 3; //phase id:1
  drace_write(y, drace_tid(), 1, 10);
  *y = 8; //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t id; //phase id:0
  int *z; //phase id:0
  drace_write(&x, drace_tid(), 0, 17);
  x = malloc(sizeof(int)); //phase id:0
  drace_write(&y, drace_tid(), 0, 18);
  y = malloc(sizeof(int)); //phase id:0
  drace_read(&y, drace_tid(), 0, 19);
  z = y; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_read(x, drace_tid(), 1, 22);
  printf("%d\n", *x); //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  drace_read(z, drace_tid(), 1, 24);
  printf("%d\n", *z); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
