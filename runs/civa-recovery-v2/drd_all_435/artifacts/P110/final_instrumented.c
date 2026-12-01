#include "drace_c.h"
#include <pthread.h>
pthread_mutex_t x, y;
void *thread1(void *arg) { //phase id:1
  pthread_mutex_lock(&x); //phase id:1
  pthread_mutex_unlock(&x); //phase id:1
  pthread_mutex_lock(&x); //phase id:1
  pthread_mutex_unlock(&x); //phase id:1
  pthread_mutex_lock(&y); //phase id:1
  pthread_mutex_unlock(&y); //phase id:1
  pthread_mutex_lock(&y); //phase id:1
  pthread_mutex_unlock(&y); //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_mutex_init(&x, NULL); //phase id:0
  pthread_mutex_init(&y, NULL); //phase id:0
  pthread_t t1, t2; //phase id:0
  pthread_create(&t1, 0, thread1, 0); //phase id:1
  pthread_create(&t2, 0, thread1, 0); //phase id:1
  pthread_join(t1, 0); //phase id:1
  pthread_join(t2, 0); //phase id:1
  return 0; //phase id:2
} //phase id:2
