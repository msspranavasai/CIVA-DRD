#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
static int data1;
static int data2;
static pthread_rwlock_t rwlock = PTHREAD_RWLOCK_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_rwlock_rdlock(&rwlock); //phase id:1
  drace_read(&data1, drace_tid(), 1, 8);
  drace_write(&data1, drace_tid(), 1, 8);
  data1++; //phase id:1
  drace_read(&data2, drace_tid(), 1, 9);
  printf("%d", data2); //phase id:1
  pthread_rwlock_unlock(&rwlock); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_rwlock_rdlock(&rwlock); //phase id:1
  drace_read(&data1, drace_tid(), 1, 17);
  printf("%d", data1); //phase id:1
  drace_read(&data2, drace_tid(), 1, 18);
  drace_write(&data2, drace_tid(), 1, 18);
  data2++; //phase id:1
  pthread_rwlock_unlock(&rwlock); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
