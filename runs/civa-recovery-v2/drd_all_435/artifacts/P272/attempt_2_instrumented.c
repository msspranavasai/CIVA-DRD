#include "drace_c.h"
#include <pthread.h>
int g;
int g2;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t n = PTHREAD_MUTEX_INITIALIZER;
void *fun0(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_read(&g2, drace_tid(), 1, 8);
  int x = g2; //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  return NULL;
} //phase id:1
void *fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_read(&g, drace_tid(), 1, 13);
  if (g < 100) { //phase id:1
    drace_read(&g, drace_tid(), 1, 14);
    drace_write(&g, drace_tid(), 1, 14);
    g++; //phase id:1
  }; //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  pthread_mutex_lock(&n); //phase id:1
  drace_read(&g2, drace_tid(), 1, 18);
  int x = g2; //phase id:1
  pthread_mutex_unlock(&n); //phase id:1
  return NULL;
} //phase id:1
int main() { //phase id:0
  pthread_t t1; //phase id:0
  pthread_t t0; //phase id:0
  pthread_create(&t0, 0, fun0, 0); //phase id:1
  drace_read(&g, drace_tid(), 1, 25);
  drace_write(&g, drace_tid(), 1, 25);
  g++; //phase id:1
  pthread_create(&t1, 0, fun, 0); //phase id:1
  pthread_mutex_lock(&m); //phase id:1
  drace_read(&g, drace_tid(), 1, 28);
  if (g < 100) { //phase id:1
    drace_read(&g, drace_tid(), 1, 29);
    drace_write(&g, drace_tid(), 1, 29);
    g++; //phase id:1
  }; //phase id:1
  pthread_mutex_unlock(&m); //phase id:1
  pthread_join(t1, 0); //phase id:1
  drace_read(&g, drace_tid(), 1, 33);
  drace_write(&g, drace_tid(), 1, 33);
  g++; //phase id:1
  pthread_join(t0, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
