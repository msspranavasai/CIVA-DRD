#include <pthread.h>

int g = 10;
int h = 10;
pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) {
  g++;
  return NULL;
}

void *t_benign(void *arg) { //phase id:1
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

  g++; //phase id:2
  h++; //phase id:2

  return 0; //phase id:2
} //phase id:2
