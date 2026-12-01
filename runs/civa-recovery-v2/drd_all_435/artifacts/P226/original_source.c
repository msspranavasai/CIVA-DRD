#define _GNU_SOURCE
#include <pthread.h>

int global = 0;
#ifdef __APPLE__
pthread_mutex_t mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER;
#else
pthread_mutex_t mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
#endif
pthread_t id1;

void *t1(void *arg) {
  pthread_mutex_lock(&mutex);
  pthread_mutex_unlock(&mutex);
  global++;
  return NULL;
}

int main(void) {
  pthread_mutex_lock(&mutex);
  pthread_create(&id1, NULL, t1, NULL);
  global++;
  pthread_mutex_lock(&mutex);
  global++;
  pthread_mutex_unlock(&mutex);
  global++;
  pthread_mutex_unlock(&mutex);
  global++;
  pthread_join(id1, NULL); return 0;
}
