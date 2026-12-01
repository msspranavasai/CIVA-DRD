#include <pthread.h>
#include <stdio.h>

int myglobal1;
int myglobal2;

void *f1(void *arg) {
  myglobal1=42;
  return NULL;
}

void *f2(void *arg) {
  myglobal2=42;
  return NULL;
}

int main(void) {
  pthread_t t1, t2;
  pthread_create(&t1, NULL, f1, NULL);
  pthread_create(&t2, NULL, f2, NULL);
  pthread_join(t1, NULL); pthread_join(t2, NULL); return 0;
}
