#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#define N 3
int num;
pthread_mutex_t m;
pthread_cond_t empty, full;
void *thread1(void *arg) { //phase id:1
  int i; //phase id:1
  i = 0; //phase id:1
  while (i < N) { //phase id:1
    pthread_mutex_lock(&m); //phase id:1
    drace_read(&num, drace_tid(), 1, 12);
    while (num > 0) { //phase id:1
      pthread_cond_wait(&empty, &m); //phase id:1
    } //phase id:1
    printf("produce ....%d\n", i); //phase id:1
    pthread_mutex_unlock(&m); //phase id:1
    drace_read(&num, drace_tid(), 1, 17);
    drace_write(&num, drace_tid(), 1, 17);
    num++; //phase id:1
    pthread_cond_signal(&full); //phase id:1
    i++; //phase id:1
  } //phase id:1
} //phase id:1
void *thread2(void *arg) { //phase id:1
  int j; //phase id:1
  j = 0; //phase id:1
  while (j < N) { //phase id:1
    pthread_mutex_lock(&m); //phase id:1
    drace_read(&num, drace_tid(), 1, 27);
    while (num == 0) { //phase id:1
      pthread_cond_wait(&full, &m); //phase id:1
    } //phase id:1
    drace_read(&num, drace_tid(), 1, 30);
    drace_write(&num, drace_tid(), 1, 30);
    num--; //phase id:1
    printf("consume ....%d\n", j); //phase id:1
    pthread_mutex_unlock(&m); //phase id:1
    pthread_cond_signal(&empty); //phase id:1
    j++; //phase id:1
  } //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1, t2; //phase id:0
  drace_write(&num, drace_tid(), 0, 39);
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
