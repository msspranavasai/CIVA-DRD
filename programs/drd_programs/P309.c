#include <pthread.h>
#include <stdlib.h>

pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;

void *t_fun2(void *arg) {
  int *i = arg;
  pthread_mutex_lock(&A);
  *i = 10;
  pthread_mutex_unlock(&A);
  return NULL;
}

void *t_fun(void *arg) {
  return NULL;
}

int main() {
  pthread_t id, id2;
  pthread_create(&id, NULL, t_fun, NULL);

  int *i = alloca(sizeof(int));
  *i = 5;
  pthread_create(&id2, NULL, t_fun2, i);
  pthread_join(id, NULL); pthread_join(id2, NULL); return 0;
}
