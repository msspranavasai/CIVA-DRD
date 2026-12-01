#include "drace_c.h"
#include <pthread.h>
int data[10];
pthread_mutex_t mutexes[10];
void safe_inc(int i) { //phase id:1
  pthread_mutex_lock(&mutexes[i]); //phase id:1
  drace_read(&data[i], drace_tid(), 1, 6);
  drace_write(&data[i], drace_tid(), 1, 6);
  data[i]++; //phase id:1
  pthread_mutex_unlock(&mutexes[i]); //phase id:1
} //phase id:1
void *t_fun(void *arg) { //phase id:1
  safe_inc(3); //phase id:1
  safe_inc(4); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    pthread_mutex_init(&mutexes[i], NULL); //phase id:0
  } //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&mutexes[4]); //phase id:1
  drace_read(&data[3], drace_tid(), 1, 21);
  drace_write(&data[3], drace_tid(), 1, 21);
  data[3]++; //phase id:1
  drace_read(&data[4], drace_tid(), 1, 22);
  drace_write(&data[4], drace_tid(), 1, 22);
  data[4]++; //phase id:1
  pthread_mutex_unlock(&mutexes[4]); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
