#include <pthread.h>
#include <stdio.h>

int g;
void init0();

void* initp = &init0;
pthread_once_t once = PTHREAD_ONCE_INIT;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;

void init0() {
  g++;
}

void init1() {
  g++;
}

void* thread(void* arg) {
  pthread_once(&once, initp);
  return NULL;
}

int main(void) {
  pthread_t id;
  int top;

  if(top) { initp = &init1; }

  pthread_create(&id, NULL, thread, NULL);

  pthread_once(&once, initp);

  return 0;
}
