#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int counter;
pthread_mutex_t g_mutex;
void *thread1(void *arg) { //phase id:1
  pthread_mutex_lock(&g_mutex); //phase id:1
  drace_read(&counter, drace_tid(), 1, 7);
  drace_write(&counter, drace_tid(), 1, 7);
  counter++; //phase id:1
  pthread_mutex_unlock(&g_mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *thread2(void *arg) { //phase id:1
  pthread_mutex_lock(&g_mutex); //phase id:1
  drace_read(&counter, drace_tid(), 1, 13);
  drace_write(&counter, drace_tid(), 1, 13);
  counter++; //phase id:1
  pthread_mutex_unlock(&g_mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1, t2, t3; //phase id:0
  pthread_mutex_init(&g_mutex, NULL); //phase id:0
  pthread_create(&t1, NULL, thread1, NULL); //phase id:1
  pthread_create(&t2, NULL, thread2, NULL); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  pthread_join(t2, NULL); //phase id:1
  pthread_mutex_destroy(&g_mutex); //phase id:2
  return 0; //phase id:2
} //phase id:2
