#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
int *g;
pthread_once_t once = PTHREAD_ONCE_INIT;
pthread_mutex_t mtx;
void init0() {
  drace_write(&g, drace_tid(), 1, 7);
  g = malloc(sizeof(int));
}
void *thread(void *arg) { //phase id:1
  pthread_once(&once, init0); //phase id:1
  pthread_mutex_lock(&mtx); //phase id:1
  drace_read(&g, drace_tid(), 1, 11);
  if (g == NULL) { //phase id:1
    exit(42); //phase id:1
  } //phase id:1
  drace_read(&g, drace_tid(), 1, 14);
  drace_write(g, drace_tid(), 1, 14);
  *g = 4711; //phase id:1
  pthread_mutex_unlock(&mtx); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id, id2; //phase id:0
  int top; //phase id:0
  pthread_create(&id, NULL, thread, NULL); //phase id:1
  pthread_create(&id2, NULL, thread, NULL); //phase id:1
  pthread_join(id, NULL); //phase id:1
  drace_read(&g, drace_tid(), 2, 24);
  drace_write(g, drace_tid(), 2, 24);
  *g = 47; //phase id:2
  return 0; //phase id:2
} //phase id:2
