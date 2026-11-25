#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>

int* g;
pthread_once_t once = PTHREAD_ONCE_INIT;
pthread_mutex_t mtx;

void init0() {
  g = malloc(sizeof(int));
}

void* thread(void* arg) {
  pthread_once(&once, init0);

  pthread_mutex_lock(&mtx);
  if(g == NULL) {

    exit(42);
  }
  *g = 4711;
  pthread_mutex_unlock(&mtx);

  return NULL;
}

int main(void) {
  pthread_t id, id2;
  int top;

  pthread_create(&id, NULL, thread, NULL);
  pthread_create(&id2, NULL, thread, NULL);

  pthread_join(id, NULL);

  *g = 47;

  return 0;
}
