#include <pthread.h>

int global = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER, mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_t id1, id2, id3;

void *t1(void *arg) {
  pthread_mutex_lock(&mutex);
  global++;
  pthread_mutex_unlock(&mutex);
  return NULL;
}

void *t3(void *arg) {
  global++;
  return NULL;
}

void *t2(void *arg) {
  pthread_create(&id3, NULL, t3, NULL);
  pthread_mutex_lock(&mutex);
  pthread_mutex_unlock(&mutex);
  return NULL;
}

int main(void) {
  pthread_create(&id1, NULL, t1, NULL);
  pthread_mutex_lock(&mutex);
  pthread_mutex_unlock(&mutex);
  pthread_mutex_lock(&mutex);
  pthread_mutex_lock(&mutex1);
  pthread_create(&id2, NULL, t2, NULL);
  pthread_mutex_unlock(&mutex1);
  pthread_join(id3, NULL);
  pthread_mutex_unlock(&mutex);
  pthread_join(id1, NULL); pthread_join(id2, NULL); return 0;
}
