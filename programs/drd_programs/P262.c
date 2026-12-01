#include <pthread.h>

int global = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_t id_main_child, id_1, id_1_child;

void *t1_child_fun(void *arg) {
  global++;
  return NULL;
}

void *tmain_child_fun(void *arg) {
  global++;
  return NULL;
}

void *t1_fun(void *arg) {
  pthread_mutex_lock(&mutex);
  pthread_create(&id_1_child, NULL, t1_child_fun, NULL);
  pthread_join(id_1_child, NULL);
  pthread_mutex_unlock(&mutex);
  return NULL;
}

int main(void) {
  pthread_create(&id_1, NULL, t1_fun, NULL);
  pthread_mutex_lock(&mutex);
  pthread_create(&id_main_child, NULL, tmain_child_fun, NULL);
  pthread_join(id_main_child, NULL);
  pthread_mutex_unlock(&mutex);
  pthread_join(id_1, NULL); return 0;
}
