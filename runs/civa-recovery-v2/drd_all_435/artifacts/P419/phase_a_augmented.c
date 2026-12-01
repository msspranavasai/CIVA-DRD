#include <pthread.h>

int g1, g2;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  g1++; //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1

  pthread_mutex_lock(&mutex2); //phase id:1
  g2++; //phase id:1
  pthread_mutex_unlock(&mutex2); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1

  pthread_mutex_lock(&mutex1); //phase id:1
  while (pthread_mutex_trylock(&mutex2)) { //phase id:1
    pthread_mutex_unlock(&mutex1); //phase id:1
    pthread_mutex_lock(&mutex1); //phase id:1
  } //phase id:1

  g1 = g2 + 1; //phase id:1

  pthread_mutex_unlock(&mutex2); //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1

  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
