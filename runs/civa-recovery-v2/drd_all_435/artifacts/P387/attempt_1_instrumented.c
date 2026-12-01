#include "drace_c.h"
#include <pthread.h>
int data;
int *p = &data, *q;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&p, drace_tid(), 1, 7);
  drace_write(p, drace_tid(), 1, 7);
  *p = 8; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  drace_read(&p, drace_tid(), 1, 14);
  drace_write(&q, drace_tid(), 1, 14);
  q = p; //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&q, drace_tid(), 1, 16);
  drace_write(q, drace_tid(), 1, 16);
  *q = 8; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
