#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
int g;
void init0();
void *initp = &init0;
pthread_once_t once = PTHREAD_ONCE_INIT;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
void init0() {
  drace_read(&g, drace_tid(), 1, 8);
  drace_write(&g, drace_tid(), 1, 8);
  g++;
}
void init1() {
  drace_read(&g, drace_tid(), 1, 9);
  drace_write(&g, drace_tid(), 1, 9);
  g++;
}
void *thread(void *arg) { //phase id:1
  drace_read(&initp, drace_tid(), 1, 11);
  pthread_once(&once, initp); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id; //phase id:0
  int top; //phase id:0
  if (top) { //phase id:0
    drace_write(&initp, drace_tid(), 0, 18);
    initp = &init1; //phase id:0
  } //phase id:0
  pthread_create(&id, NULL, thread, NULL); //phase id:1
  drace_read(&initp, drace_tid(), 1, 21);
  pthread_once(&once, initp); //phase id:1
  return 0; //phase id:1
} //phase id:1
