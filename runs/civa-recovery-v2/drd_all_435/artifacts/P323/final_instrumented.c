#include "drace_c.h"
#include <pthread.h>
int global = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_t id_main_child, id_main_grand_child, id_1, id_1_child,
    id_1_grand_child;
void *t1_grand_child_fun(void *arg) {
  drace_read(&global, drace_tid(), 0, 7);
  drace_write(&global, drace_tid(), 0, 7);
  global++;
  return NULL;
}
void *t1_child_fun(void *arg) {
  pthread_create(&id_1_grand_child, NULL, t1_grand_child_fun, NULL);
  pthread_join(id_1_grand_child, NULL);
  return NULL;
}
void *t1_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  pthread_create(&id_1_child, NULL, t1_child_fun, NULL); //phase id:1
  pthread_join(id_1_child, NULL); //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  return NULL; //phase id:1
} //phase id:1
void *tmain_grand_child_fun(void *arg) {
  drace_read(&global, drace_tid(), 0, 23);
  drace_write(&global, drace_tid(), 0, 23);
  global++;
  return NULL;
}
void *tmain_child_fun(void *arg) { //phase id:1
  pthread_create(&id_main_grand_child, NULL, tmain_grand_child_fun, NULL); //phase id:1
  pthread_join(id_main_grand_child, NULL); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main(void) { //phase id:0
  pthread_create(&id_1, NULL, t1_fun, NULL); //phase id:1
  pthread_mutex_lock(&mutex); //phase id:1
  pthread_create(&id_main_child, NULL, tmain_child_fun, NULL); //phase id:1
  pthread_join(id_main_child, NULL); //phase id:1
  pthread_mutex_unlock(&mutex); //phase id:1
  pthread_join(id_1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
