#include "drace_c.h"
#include <pthread.h>
#include <stdlib.h>
#define SIZE 128
#define MAX 4
#define NUM_THREADS 13
int table[SIZE];
pthread_mutex_t cas_mutex[SIZE];
pthread_t tids[NUM_THREADS];
int cas(int *tab, int h, int val, int new_val) { //phase id:1
  int ret_val = 0; //phase id:1
  drace_read(&tab[h], drace_tid(), 1, 11);
  if (tab[h] == val) { //phase id:1
    drace_write(&tab[h], drace_tid(), 1, 12);
    tab[h] = new_val; //phase id:1
    ret_val = 1; //phase id:1
  } //phase id:1
  return ret_val; //phase id:1
} //phase id:1
void *thread_routine(void *arg) { //phase id:1
  int tid; //phase id:1
  int m = 0, w, h; //phase id:1
  tid = (int)arg; //phase id:1
  while (1) { //phase id:1
    if (m < MAX) { //phase id:1
      w = (++m) * 11 + tid; //phase id:1
    } else { //phase id:1
      pthread_exit(NULL); //phase id:1
    } //phase id:1
    h = (w * 7) % SIZE; //phase id:1
    while (cas(table, h, 0, w) == 0) { //phase id:1
      h = (h + 1) % SIZE; //phase id:1
    } //phase id:1
  } //phase id:1
} //phase id:1
int main() { //phase id:0
  int i; //phase id:0
  for (i = 0; i < SIZE; i++) { //phase id:0
    pthread_mutex_init(&cas_mutex[i], NULL); //phase id:0
  } //phase id:0
  for (i = 0; i < NUM_THREADS; i++) { //phase id:0
    pthread_create(&tids[i], NULL, thread_routine, (void *)(i)); //phase id:1
  } //phase id:1
  for (i = 0; i < NUM_THREADS; i++) { //phase id:1
    pthread_join(tids[i], NULL); //phase id:1
  } //phase id:2
  for (i = 0; i < SIZE; i++) { //phase id:2
    pthread_mutex_destroy(&cas_mutex[i]); //phase id:2
  } //phase id:2
} //phase id:2
