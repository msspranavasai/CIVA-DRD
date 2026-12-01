#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#define N 1
int num;
pthread_mutex_t m;
pthread_cond_t empty, full;
void *thread1(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_read(&num, drace_tid(), 1, 9);
  while (num > 0) { //phase id:1
    pthread_cond_wait(&empty, &m); //phase id:1
    drace_read(&num, drace_tid(), 1, 9);
  } //phase id:1
  printf("producing ....\n"); //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  drace_read(&num, drace_tid(), 1, 14);
  drace_write(&num, drace_tid(), 1, 14);
  num++; //phase id:1
  pthread_cond_signal(&full); //phase id:1
} //phase id:1
void *thread2(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_read(&num, drace_tid(), 1, 19);
  while (num == 0) { //phase id:1
    pthread_cond_wait(&full, &m); //phase id:1
    drace_read(&num, drace_tid(), 1, 19);
  } //phase id:1
  drace_read(&num, drace_tid(), 1, 22);
  drace_write(&num, drace_tid(), 1, 22);
  num--; //phase id:1
  printf("consume ....\n"); //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  pthread_cond_signal(&empty); //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1, t2; //phase id:0
  drace_write(&num, drace_tid(), 0, 29);
  num = 0; //phase id:0
  pthread_mutex_init(&m, 0); //phase id:0
  pthread_cond_init(&empty, 0); //phase id:0
  pthread_cond_init(&full, 0); //phase id:0
  pthread_create(&t1, 0, thread1, 0); //phase id:1
  pthread_create(&t2, 0, thread2, 0); //phase id:1
  pthread_join(t1, 0); //phase id:1
  pthread_join(t2, 0); //phase id:1
  return 0; //phase id:2
} //phase id:2
