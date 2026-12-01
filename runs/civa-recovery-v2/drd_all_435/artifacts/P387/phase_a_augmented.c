#include <pthread.h>

int data;
int *p = &data, *q;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  *p = 8; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  q = p; //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  *q = 8; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
