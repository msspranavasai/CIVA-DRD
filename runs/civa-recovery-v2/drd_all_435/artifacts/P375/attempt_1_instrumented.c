#include "drace_c.h"
#include <pthread.h>
int g = 10;
int h = 10;
pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) {
  drace_read(&g, drace_tid(), 1, 6);
  drace_write(&g, drace_tid(), 1, 6);
  g++;
  return NULL;
}
void *t_benign(void *arg) { //phase id:1
  drace_read(&h, drace_tid(), 1, 10);
  drace_write(&h, drace_tid(), 1, 10);
  h++; //phase id:1
  pthread_t id2; //phase id:1
  pthread_create(&id2, NULL, t_fun, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  int t; //phase id:0
  pthread_t id2; //phase id:0
  pthread_create(&id2, NULL, t_benign, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  drace_read(&g, drace_tid(), 2, 21);
  drace_write(&g, drace_tid(), 2, 21);
  g++; //phase id:2
  drace_read(&h, drace_tid(), 2, 22);
  drace_write(&h, drace_tid(), 2, 22);
  h++; //phase id:2
  return 0; //phase id:2
} //phase id:2
