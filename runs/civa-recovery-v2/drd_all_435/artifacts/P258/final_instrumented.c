#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal;
void *t_fun(void *arg) { //phase id:1
  drace_write(&myglobal, drace_tid(), 1, 5);
  myglobal = 42; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id[10]; //phase id:0
  int i; //phase id:0
  for (i = 0; i < 10; i++) { //phase id:0
    pthread_create(&id[i], NULL, t_fun, NULL); //phase id:1
  } //phase id:1
  for (i = 0; i < 10; i++) { //phase id:1
    pthread_join(id[i], NULL); //phase id:1
  } //phase id:2
  return 0; //phase id:2
} //phase id:2
