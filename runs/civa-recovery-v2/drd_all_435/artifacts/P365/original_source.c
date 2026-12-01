#include <pthread.h>

int global = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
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
  pthread_mutex_unlock(&mutex);
  pthread_join(id1, NULL); return 0;
}
