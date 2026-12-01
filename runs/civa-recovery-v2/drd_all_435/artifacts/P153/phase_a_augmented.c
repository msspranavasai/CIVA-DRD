#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUMBLOCKS 26
#define NUMINODE 32
#define NUM_THREADS 26

pthread_mutex_t locki[NUMBLOCKS];
pthread_mutex_t lockb[NUMBLOCKS];
int busy[NUMBLOCKS];
int inode[NUMINODE];

pthread_t tids[NUM_THREADS];

void *thread_routine(void *arg) { //phase id:1
  int i, b; //phase id:1
  int tid; //phase id:1

  tid = (int)arg; //phase id:1

  i = tid % NUMINODE; //phase id:1
  pthread_mutex_lock(&locki[i]); //phase id:1
  if (inode[i] == 0) { //phase id:1
    b = (i * 2) % NUMBLOCKS; //phase id:1

    while (1) { //phase id:1
      if (!busy[b]) { //phase id:1
        busy[b] = 1; //phase id:1
        inode[i] = b + 1; //phase id:1
        printf("  "); //phase id:1
        break; //phase id:1
      } //phase id:1
      b = (b + 1) % NUMBLOCKS; //phase id:1
    } //phase id:1
  } //phase id:1
  pthread_mutex_unlock(&locki[i]); //phase id:1
  pthread_exit(NULL); //phase id:1
} //phase id:1

int main() { //phase id:0
  int i; //phase id:0
  for (i = 0; i < NUMBLOCKS; i++) { //phase id:0
    pthread_mutex_init(&locki[i], NULL); //phase id:0
    pthread_mutex_init(&lockb[i], NULL); //phase id:0
    busy[i] = 0; //phase id:0
  } //phase id:0

  for (i = 0; i < NUM_THREADS; i++) { //phase id:0
    pthread_create(&tids[i], NULL, thread_routine, (void *)(i)); //phase id:1
  } //phase id:1

  for (i = 0; i < NUM_THREADS; i++) { //phase id:1
    pthread_join(tids[i], NULL); //phase id:1
  } //phase id:2

  for (i = 0; i < NUMBLOCKS; i++) { //phase id:2
    pthread_mutex_destroy(&locki[i]); //phase id:2
    pthread_mutex_destroy(&lockb[i]); //phase id:2
  } //phase id:2

  return 0; //phase id:2
} //phase id:2
