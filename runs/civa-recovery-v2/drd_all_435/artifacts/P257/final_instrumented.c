#include "drace_c.h"
#include <pthread.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
jmp_buf env_buffer;
int global = 0;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
void *t_fun(void *arg) { //phase id:1
  drace_write(&global, drace_tid(), 1, 9);
  global = 3; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int bar() { //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  drace_read(&global, drace_tid(), 1, 14);
  if (global == 7) { //phase id:1
    longjmp(env_buffer, 2); //phase id:1
  } else { //phase id:1
    longjmp(env_buffer, 4); //phase id:1
  } //phase id:1
  return 8; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  int n = 0; //phase id:1
  switch (setjmp(env_buffer)) { //phase id:1
  case 0: //phase id:1
    bar(); //phase id:1
    break; //phase id:1
  case 2: //phase id:1
    n = 1; //phase id:1
    pthread_mutex_unlock(&mutex1); //phase id:1
    break; //phase id:1
  default: //phase id:1
    break; //phase id:1
  } //phase id:1
  drace_write(&global, drace_tid(), 1, 36);
  global = 5; //phase id:1
  if (n == 0) { //phase id:1
    pthread_mutex_unlock(&mutex1); //phase id:1
  } //phase id:1
  pthread_join(id, NULL); //phase id:1
} //phase id:2
