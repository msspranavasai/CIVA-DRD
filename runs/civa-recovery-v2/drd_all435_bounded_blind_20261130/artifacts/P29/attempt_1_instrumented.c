#include "drace_c.h"
#include <pthread.h>
#include <assert.h>
#define NUM_ITE 3
pthread_mutex_t ma;
int data;
void *thread1(void *arg) { //phase id:1
  int local1 = 0, local2 = 0; //phase id:1
  int i; //phase id:1
  for (i = 0; i < NUM_ITE; i++) { //phase id:1
    drace_read(&data, drace_tid(), 1, 10);
    drace_write(&data, drace_tid(), 1, 10);
    data += 5; //phase id:1
  } //phase id:1
} //phase id:1
void *thread2(void *arg) { //phase id:1
  int local3 = 0, local4 = 0; //phase id:1
  int j; //phase id:1
  for (j = 0; j < NUM_ITE; j++) { //phase id:1
    pthread_mutex_lock(&ma); //phase id:1
    drace_read(&data, drace_tid(), 1, 18);
    drace_write(&data, drace_tid(), 1, 18);
    data += j; //phase id:1
    drace_read(&data, drace_tid(), 1, 19);
    assert(data % 5 != 2); //phase id:1
    pthread_mutex_unlock(&ma); //phase id:1
  } //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t_cap; //phase id:0
  pthread_t t1, t2, t3; //phase id:0
  pthread_mutex_init(&ma, 0); //phase id:0
  drace_write(&data, drace_tid(), 0, 27);
  data = 10; //phase id:0
  pthread_create(&t1, 0, thread1, 0); //phase id:1
  pthread_create(&t2, 0, thread2, 0); //phase id:1
  pthread_join(t1, 0); //phase id:1
  pthread_join(t2, 0); //phase id:1
  return 0; //phase id:2
} //phase id:2
