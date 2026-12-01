#include "drace_c.h"
#include <pthread.h>
int g = 10;
void *t_fun(void *arg) { //phase id:1
  drace_read(&g, drace_tid(), 1, 4);
  drace_write(&g, drace_tid(), 1, 4);
  g++; //phase id:1
  return NULL; //phase id:1
} //phase id:1
void benign() {} //phase id:1
int main(void) { //phase id:0
  int t; //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  benign(); //phase id:1
  benign(); //phase id:1
  drace_read(&g, drace_tid(), 1, 14);
  drace_write(&g, drace_tid(), 1, 14);
  g++; //phase id:1
  return 0; //phase id:1
} //phase id:1
