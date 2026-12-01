#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
void helper_check(int c) { (void)c; }

#include <pthread.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int a = 0;
int b = 0;

void* f(void *d) {
  pthread_mutex_lock(&mutex);
  if (a < 10) {
    a++;
  }
  if (a > 20) {
    b = 1;
  }
  pthread_mutex_unlock(&mutex);
  return NULL;
}

int main(void) {
  pthread_t id;
  pthread_create(&id, NULL, f, NULL);
  helper_check(!b);
  pthread_join(id, NULL); return 0;
}
