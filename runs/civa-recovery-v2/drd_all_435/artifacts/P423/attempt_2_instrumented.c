#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int myglobal1;
int myglobal2;
void *f1(void *arg) { //phase id:1
  drace_write((void *)&myglobal1, drace_tid(), 1, 1);
  myglobal1 = 42; //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *f2(void *arg) { //phase id:1
  drace_write((void *)&myglobal2, drace_tid(), 1, 2);
  myglobal2 = 42; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t t1, t2; //phase id:0
  pthread_create(&t1, NULL, f1, NULL); //phase id:1
  pthread_create(&t2, NULL, f2, NULL); //phase id:1
  pthread_join(t1, NULL); //phase id:1
  pthread_join(t2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
