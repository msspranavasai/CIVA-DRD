#include <pthread.h>

int g = 10;

void *t_fun(void *arg) {
  g++;
  return NULL;
}

void benign() {

}

int main(void) {
  int t;

  pthread_t id;
  pthread_create(&id, NULL, t_fun, NULL);

  benign();

  benign();
  g++;

  return 0;
}
