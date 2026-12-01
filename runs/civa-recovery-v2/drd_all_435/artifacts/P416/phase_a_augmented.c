#include <pthread.h>

int i;

void *t_fun(void *arg) { //phase id:1

  __atomic_store_n(&i, 12, __ATOMIC_RELAXED); //phase id:1
  __atomic_fetch_add(&i, 1, __ATOMIC_RELAXED); //phase id:1
  __atomic_add_fetch(&i, 1, __ATOMIC_RELAXED); //phase id:1
  __sync_fetch_and_add(&i, 1); //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main(void) { //phase id:0
  pthread_t id, id2; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_create(&id2, NULL, t_fun, NULL); //phase id:1
  pthread_join(id, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
