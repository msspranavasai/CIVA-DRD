#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal;
void *t_fun(void *arg) { //phase id:1
  drace_write(&myglobal, drace_tid(), 1, 5);
  myglobal = 40; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
