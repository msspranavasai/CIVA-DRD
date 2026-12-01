#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
pthread_mutex_t mutex, lock;
int A_count = 0, B_count = 0;
void *thread_A(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&A_count, drace_tid(), 1, 7);
  drace_write(&A_count, drace_tid(), 1, 7);
  A_count++; //phase id:1
  drace_read(&A_count, drace_tid(), 1, 8);
  if (A_count == 1) { //phase id:1
    pthread_mutex_lock(&lock); //phase id:1
  } //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&A_count, drace_tid(), 1, 13);
  drace_write(&A_count, drace_tid(), 1, 13);
  A_count--; //phase id:1
  drace_read(&A_count, drace_tid(), 1, 14);
  if (A_count == 0) { //phase id:1
    pthread_mutex_unlock(&lock); //phase id:1
  } //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
} //phase id:1
void *thread_B(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&B_count, drace_tid(), 1, 21);
  drace_write(&B_count, drace_tid(), 1, 21);
  B_count++; //phase id:1
  drace_read(&B_count, drace_tid(), 1, 22);
  if (B_count == 1) { //phase id:1
    pthread_mutex_lock(&lock); //phase id:1
  } //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&B_count, drace_tid(), 1, 27);
  drace_write(&B_count, drace_tid(), 1, 27);
  B_count--; //phase id:1
  drace_read(&B_count, drace_tid(), 1, 28);
  if (B_count == 0) { //phase id:1
    pthread_mutex_unlock(&lock); //phase id:1
  } //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_mutex_init(&mutex, NULL); //phase id:0
  pthread_mutex_init(&lock, NULL); //phase id:0
  pthread_t a1, a2, b1, b2; //phase id:0
  pthread_create(&a1, NULL, thread_A, NULL); //phase id:1
  pthread_create(&b1, NULL, thread_B, NULL); //phase id:1
  pthread_join(a1, NULL); //phase id:1
  pthread_join(b1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
