#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <errno.h>
#include <sys/types.h>
#include <assert.h>

#define NUM_THREADS 2

pthread_mutex_t mutexes[NUM_THREADS];
pthread_cond_t conditionVars[NUM_THREADS];
int permits[NUM_THREADS];
pthread_t tids[NUM_THREADS];

int data = 0;

void *Philosopher(void *arg) {
  int i;
  i = (int)arg;

  pthread_mutex_lock(&mutexes[i % NUM_THREADS]);
  while (permits[i % NUM_THREADS] == 0) {

    pthread_cond_wait(&conditionVars[i % NUM_THREADS],
                      &mutexes[i % NUM_THREADS]);
  }

  pthread_mutex_unlock(&mutexes[i % NUM_THREADS]);
  permits[i % NUM_THREADS] = 0;

  pthread_mutex_lock(&mutexes[(i + 1) % NUM_THREADS]);
  while (permits[(i + 1) % NUM_THREADS] == 0) {

    pthread_cond_wait(&conditionVars[(i + 1) % NUM_THREADS],
                      &mutexes[(i + 1) % NUM_THREADS]);
  }
  permits[(i + 1) % NUM_THREADS] = 0;

  pthread_mutex_unlock(&mutexes[(i + 1) % NUM_THREADS]);

  printf("philosopher %d thinks \n", i);

  fflush(stdout);

  pthread_mutex_lock(&mutexes[(i + 1) % NUM_THREADS]);
  permits[(i + 1) % NUM_THREADS] = 1;

  pthread_cond_signal(&conditionVars[(i + 1) % NUM_THREADS]);
  pthread_mutex_unlock(&mutexes[(i + 1) % NUM_THREADS]);

  pthread_mutex_lock(&mutexes[i % NUM_THREADS]);
  permits[i % NUM_THREADS] = 1;

  pthread_cond_signal(&conditionVars[i % NUM_THREADS]);
  pthread_mutex_unlock(&mutexes[i % NUM_THREADS]);

  return NULL;
}

void *OddPhilosopher(void *arg) {
  int i;
  i = (int)arg;

  pthread_mutex_lock(&mutexes[(i + 1) % NUM_THREADS]);
  while (permits[(i + 1) % NUM_THREADS] == 0) {

    pthread_cond_wait(&conditionVars[(i + 1) % NUM_THREADS],
                      &mutexes[(i + 1) % NUM_THREADS]);
  }
  permits[(i + 1) % NUM_THREADS] = 0;

  pthread_mutex_unlock(&mutexes[(i + 1) % NUM_THREADS]);

  pthread_mutex_lock(&mutexes[i % NUM_THREADS]);
  while (permits[i % NUM_THREADS] == 0) {

    pthread_cond_wait(&conditionVars[i % NUM_THREADS],
                      &mutexes[i % NUM_THREADS]);
  }
  permits[i % NUM_THREADS] = 0;

  pthread_mutex_unlock(&mutexes[i % NUM_THREADS]);

  printf("philosopher %d thinks\n", i);
  fflush(stdout);

  pthread_mutex_lock(&mutexes[i % NUM_THREADS]);
  permits[i % NUM_THREADS] = 1;

  pthread_cond_signal(&conditionVars[i % NUM_THREADS]);
  pthread_mutex_unlock(&mutexes[i % NUM_THREADS]);

  pthread_mutex_lock(&mutexes[(i + 1) % NUM_THREADS]);
  permits[(i + 1) % NUM_THREADS] = 1;

  pthread_cond_signal(&conditionVars[(i + 1) % NUM_THREADS]);
  pthread_mutex_unlock(&mutexes[(i + 1) % NUM_THREADS]);

  return NULL;
}

int main() {
  int i;

  for (i = 0; i < NUM_THREADS; i++)
    pthread_mutex_init(&mutexes[i], NULL);
  for (i = 0; i < NUM_THREADS; i++)
    pthread_cond_init(&conditionVars[i], NULL);
  for (i = 0; i < NUM_THREADS; i++)
    permits[i] = 1;

  for (i = 0; i < NUM_THREADS - 1; i++) {
    pthread_create(&tids[i], NULL, Philosopher, (void *)(i));
  }

  pthread_create(&tids[NUM_THREADS - 1], NULL, OddPhilosopher,
                 (void *)(NUM_THREADS - 1));

  for (i = 0; i < NUM_THREADS; i++) {
    pthread_join(tids[i], NULL);
  }

  for (i = 0; i < NUM_THREADS; i++) {
    pthread_mutex_destroy(&mutexes[i]);
  }
  for (i = 0; i < NUM_THREADS; i++) {
    pthread_cond_destroy(&conditionVars[i]);
  }

  return 0;
}
