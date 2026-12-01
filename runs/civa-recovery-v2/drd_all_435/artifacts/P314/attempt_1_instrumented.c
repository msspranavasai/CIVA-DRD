#include "drace_c.h"
#include <pthread.h>
int i;
void *thread1(void *arg) { //phase id:1
  drace_atomic_write(&i, drace_tid(), 1, 4);
  __atomic_store_n(&i, 12, __ATOMIC_RELAXED); //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *thread2(void *arg) { //phase id:1
  drace_write(&i, drace_tid(), 1, 8);
  i = 7; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_t id, id2; //phase id:0
  pthread_create(&id, NULL, thread1, NULL); //phase id:1
  pthread_create(&id2, NULL, thread2, NULL); //phase id:1
  pthread_join(id, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
