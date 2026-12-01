#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
int *d;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_read(&d, drace_tid(), 1, 8);
  drace_write(&d[2], drace_tid(), 1, 8);
  d[2] = 3; //phase id:1
  drace_read(&d, drace_tid(), 1, 9);
  drace_write(&d[3], drace_tid(), 1, 9);
  d[3] = 8; //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t id; //phase id:0
  drace_write(&d, drace_tid(), 0, 15);
  d = calloc(10, sizeof(int)); //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_read(&d, drace_tid(), 1, 18);
  drace_read(&d[2], drace_tid(), 1, 18);
  printf("%d\n", d[2]); //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  drace_read(&d, drace_tid(), 1, 20);
  drace_read(&d[3], drace_tid(), 1, 20);
  printf("%d\n", d[3]); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
