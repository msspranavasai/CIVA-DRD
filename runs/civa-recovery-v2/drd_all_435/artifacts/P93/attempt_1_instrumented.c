#include "drace_c.h"
#include <assert.h>
#include <errno.h>
#include <malloc.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#define NUM_THREADS 3
pthread_mutex_t mutexes[NUM_THREADS];
pthread_cond_t conditionVars[NUM_THREADS];
int permits[NUM_THREADS];
pthread_t tids[NUM_THREADS];
int data = 0;
void *Philosopher(void *arg) { //phase id:1
  int i; //phase id:1
  i = (int)arg; //phase id:1
  pthread_mutex_lock(&mutexes[i % NUM_THREADS]); //phase id:1
  drace_read(&permits[i % NUM_THREADS], drace_tid(), 1, 19);
  while (permits[i % NUM_THREADS] == 0) { //phase id:1
    printf("P%d : tryget F%d\n", i, i % NUM_THREADS); //phase id:1
    pthread_cond_wait(&conditionVars[i % NUM_THREADS], //phase id:1
                      &mutexes[i % NUM_THREADS]); //phase id:1
  } //phase id:1
  drace_write(&permits[i % NUM_THREADS], drace_tid(), 1, 24);
  permits[i % NUM_THREADS] = 0; //phase id:1
  printf("P%d : get F%d\n", i, i % NUM_THREADS); //phase id:1
  pthread_mutex_unlock(&mutexes[i % NUM_THREADS]); //phase id:1
  pthread_mutex_lock(&mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  drace_read(&permits[(i + 1) % NUM_THREADS], drace_tid(), 1, 28);
  while (permits[(i + 1) % NUM_THREADS] == 0) { //phase id:1
    printf("P%d : tryget F%d\n", i, (i + 1) % NUM_THREADS); //phase id:1
    pthread_cond_wait(&conditionVars[(i + 1) % NUM_THREADS], //phase id:1
                      &mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  } //phase id:1
  drace_write(&permits[(i + 1) % NUM_THREADS], drace_tid(), 1, 33);
  permits[(i + 1) % NUM_THREADS] = 0; //phase id:1
  printf("P%d : get F%d\n", i, (i + 1) % NUM_THREADS); //phase id:1
  pthread_mutex_unlock(&mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  printf("%d\n", i); //phase id:1
  fflush(stdout); //phase id:1
  pthread_mutex_lock(&mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  drace_write(&permits[(i + 1) % NUM_THREADS], drace_tid(), 1, 39);
  permits[(i + 1) % NUM_THREADS] = 1; //phase id:1
  printf("P%d : put F%d\n", i, (i + 1) % NUM_THREADS); //phase id:1
  pthread_cond_signal(&conditionVars[(i + 1) % NUM_THREADS]); //phase id:1
  pthread_mutex_unlock(&mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  pthread_mutex_lock(&mutexes[i % NUM_THREADS]); //phase id:1
  drace_write(&permits[i % NUM_THREADS], drace_tid(), 1, 44);
  permits[i % NUM_THREADS] = 1; //phase id:1
  printf("P%d : put F%d\n", i, i % NUM_THREADS); //phase id:1
  pthread_cond_signal(&conditionVars[i % NUM_THREADS]); //phase id:1
  pthread_mutex_unlock(&mutexes[i % NUM_THREADS]); //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *OddPhilosopher(void *arg) { //phase id:1
  int i; //phase id:1
  i = (int)arg; //phase id:1
  pthread_mutex_lock(&mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  drace_read(&permits[(i + 1) % NUM_THREADS], drace_tid(), 1, 54);
  while (permits[(i + 1) % NUM_THREADS] == 0) { //phase id:1
    printf("P%d : tryget F%d\n", i, (i + 1) % NUM_THREADS); //phase id:1
    pthread_cond_wait(&conditionVars[(i + 1) % NUM_THREADS], //phase id:1
                      &mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  } //phase id:1
  drace_write(&permits[(i + 1) % NUM_THREADS], drace_tid(), 1, 59);
  permits[(i + 1) % NUM_THREADS] = 0; //phase id:1
  printf("P%d : get F%d \n", i, (i + 1) % NUM_THREADS); //phase id:1
  pthread_mutex_unlock(&mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  pthread_mutex_lock(&mutexes[i % NUM_THREADS]); //phase id:1
  drace_read(&permits[i % NUM_THREADS], drace_tid(), 1, 63);
  while (permits[i % NUM_THREADS] == 0) { //phase id:1
    printf("P%d : tryget F%d\n", i, i % NUM_THREADS); //phase id:1
    pthread_cond_wait(&conditionVars[i % NUM_THREADS], //phase id:1
                      &mutexes[i % NUM_THREADS]); //phase id:1
  } //phase id:1
  drace_write(&permits[i % NUM_THREADS], drace_tid(), 1, 68);
  permits[i % NUM_THREADS] = 0; //phase id:1
  printf("P%d : get F%d \n", i, i % NUM_THREADS); //phase id:1
  pthread_mutex_unlock(&mutexes[i % NUM_THREADS]); //phase id:1
  printf("%d\n", i); //phase id:1
  fflush(stdout); //phase id:1
  pthread_mutex_lock(&mutexes[i % NUM_THREADS]); //phase id:1
  drace_write(&permits[i % NUM_THREADS], drace_tid(), 1, 74);
  permits[i % NUM_THREADS] = 1; //phase id:1
  printf("P%d : put F%d \n", i, i % NUM_THREADS); //phase id:1
  pthread_cond_signal(&conditionVars[i % NUM_THREADS]); //phase id:1
  pthread_mutex_unlock(&mutexes[i % NUM_THREADS]); //phase id:1
  pthread_mutex_lock(&mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  drace_write(&permits[(i + 1) % NUM_THREADS], drace_tid(), 1, 79);
  permits[(i + 1) % NUM_THREADS] = 1; //phase id:1
  printf("P%d : put F%d \n", i, (i + 1) % NUM_THREADS); //phase id:1
  pthread_cond_signal(&conditionVars[(i + 1) % NUM_THREADS]); //phase id:1
  pthread_mutex_unlock(&mutexes[(i + 1) % NUM_THREADS]); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  int i; //phase id:0
  for (i = 0; i < NUM_THREADS; i++) { //phase id:0
    pthread_mutex_init(&mutexes[i], NULL); //phase id:0
  } //phase id:0
  for (i = 0; i < NUM_THREADS; i++) { //phase id:0
    pthread_cond_init(&conditionVars[i], NULL); //phase id:0
  } //phase id:0
  for (i = 0; i < NUM_THREADS; i++) { //phase id:0
    permits[i] = 1; //phase id:0
  } //phase id:0
  for (i = 0; i < NUM_THREADS - 1; i++) { //phase id:0
    pthread_create(&tids[i], NULL, Philosopher, (void *)(i)); //phase id:1
  } //phase id:1
  pthread_create(&tids[NUM_THREADS - 1], NULL, OddPhilosopher, //phase id:1
                 (void *)(NUM_THREADS - 1)); //phase id:1
  for (i = 0; i < NUM_THREADS; i++) { //phase id:1
    pthread_join(tids[i], NULL); //phase id:1
  } //phase id:2
  for (i = 0; i < NUM_THREADS; i++) { //phase id:2
    pthread_mutex_destroy(&mutexes[i]); //phase id:2
  } //phase id:2
  for (i = 0; i < NUM_THREADS; i++) { //phase id:2
    pthread_cond_destroy(&conditionVars[i]); //phase id:2
  } //phase id:2
  return 0; //phase id:2
} //phase id:2
