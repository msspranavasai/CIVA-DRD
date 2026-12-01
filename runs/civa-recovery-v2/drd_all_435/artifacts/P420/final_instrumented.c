#include "drace_c.h"
#include <pthread.h>
int global = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER,
                mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_t id1, id2, id3;
void *t1(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  drace_read(&global, drace_tid(), 1, 8);
  drace_write(&global, drace_tid(), 1, 8);
  global++; //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *t3(void *arg) {
  drace_read(&global, drace_tid(), 1, 13);
  drace_write(&global, drace_tid(), 1, 13);
  global++;
  return NULL;
}
void *t2(void *arg) { //phase id:1
  pthread_create(&id3, NULL, t3, NULL); //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_create(&id1, NULL, t1, NULL); //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  pthread_mutex_lock(&mutex1); //phase id:1
  pthread_create(&id2, NULL, t2, NULL); //phase id:1
  pthread_mutex_unlock(&mutex1); //phase id:1
  pthread_join(id3, NULL); //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  pthread_join(id1, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
