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
  pthread_t t1, t2; //phase id:0
  drace_write(&myglobal, drace_tid(), 0, 10);
  myglobal = 1; //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  drace_write(&myglobal, drace_tid(), 2, 13);
  myglobal = 2; //phase id:2
  pthread_create(&t2, NULL, t_fun, NULL); //phase id:3
  pthread_join(t2, NULL); //phase id:3
  drace_write(&myglobal, drace_tid(), 4, 16);
  myglobal = 3; //phase id:4
  return 0; //phase id:4
} //phase id:4
