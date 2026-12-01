#include <pthread.h>
#include <stdio.h>

int global;
pthread_mutex_t gm = PTHREAD_MUTEX_INITIALIZER;

void bad() {
  global++;
}
void good() {

  global++;

}

void (*f)(void) = good;
pthread_mutex_t fm = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) {
  void (*g)(void);

  pthread_mutex_lock(&fm);
  g = f;
  pthread_mutex_unlock(&fm);

  g();
  return NULL;
}

int main() {
  pthread_t id;
  pthread_create(&id, NULL, t_fun, NULL);

  pthread_mutex_lock(&fm);
  f = good;
  pthread_mutex_unlock(&fm);

  pthread_mutex_lock(&gm);
  printf("global: %d\n", global);
  pthread_mutex_unlock(&gm);

  pthread_join(id, NULL); return 0;
}
