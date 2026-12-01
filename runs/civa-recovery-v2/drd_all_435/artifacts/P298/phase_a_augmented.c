#include <pthread.h>
#include <stdio.h>

int global;
pthread_mutex_t gm = PTHREAD_MUTEX_INITIALIZER;

void bad() { global++; }
void good() { global++; }

void (*f)(void) = good;
pthread_mutex_t fm = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) { //phase id:1
  void (*g)(void); //phase id:1

  pthread_mutex_lock(&fm); //phase id:1
  g = f; //phase id:1
  pthread_mutex_unlock(&fm); //phase id:1

  g(); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1

  pthread_mutex_lock(&fm); //phase id:1
  f = good; //phase id:1
  pthread_mutex_unlock(&fm); //phase id:1

  pthread_mutex_lock(&gm); //phase id:1
  printf("global: %d\n", global); //phase id:1
  pthread_mutex_unlock(&gm); //phase id:1

  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
