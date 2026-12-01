#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
void helper_check(int c) { (void)c; } //phase id:1
#include <pthread.h>
#include <stdlib.h>
pthread_mutex_t queueMutex;
int threadLimit;
static void *fun(void *arg) { //phase id:1
  pthread_mutex_lock(&queueMutex); //phase id:1
  int z = 5; //phase id:1
  drace_read(&threadLimit, drace_tid(), 1, 15);
  if (threadLimit == 0) { //phase id:1
    z = 8; //phase id:1
  } else { //phase id:1
    z = 5; //phase id:1
  } //phase id:1
  drace_read(&threadLimit, drace_tid(), 1, 20);
  if (threadLimit == 0) { //phase id:1
    z = 8; //phase id:1
  } else { //phase id:1
    z = 5; //phase id:1
  } //phase id:1
  z = 9; //phase id:1
  drace_read(&threadLimit, drace_tid(), 1, 26);
  while (threadLimit == 0) { //phase id:1
    z = 10; //phase id:1
  } //phase id:1
  pthread_mutex_unlock(&queueMutex); //phase id:1
  helper_check(1); //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t thread; //phase id:0
  pthread_create(&thread, NULL, &fun, NULL); //phase id:1
  drace_write(&threadLimit, drace_tid(), 1, 35);
  threadLimit = 10; //phase id:1
  pthread_join(thread, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
