#include <pthread.h>

int data[10];
pthread_mutex_t m[10];

void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m[4]); //phase id:1
  data[4]++; //phase id:1
  pthread_mutex_unlock(&m[4]); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    pthread_mutex_init(&m[i], NULL); //phase id:0
  } //phase id:0

  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&m[3]); //phase id:1
  data[3]++; //phase id:1
  pthread_mutex_unlock(&m[3]); //phase id:1

  data[4]++; //phase id:1

  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
