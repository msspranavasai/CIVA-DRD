#include "drace_c.h"
extern void abort(void);
#include <assert.h>
void reach_error() { assert(0); } //phase id:2
#include <pthread.h>
pthread_mutex_t ma, mb;
int data1, data2;
void *thread1(void *arg) { //phase id:1
  pthread_mutex_lock(&ma); //phase id:1
  drace_read(&data1, drace_tid(), 1, 9);
  drace_write(&data1, drace_tid(), 1, 9);
  data1++; //phase id:1
  pthread_mutex_unlock(&ma); //phase id:1
  pthread_mutex_lock(&ma); //phase id:1
  drace_read(&data2, drace_tid(), 1, 12);
  drace_write(&data2, drace_tid(), 1, 12);
  data2++; //phase id:1
  pthread_mutex_unlock(&ma); //phase id:1
  return 0; //phase id:1
} //phase id:1
void *thread2(void *arg) { //phase id:1
  drace_read(&data1, drace_tid(), 1, 17);
  drace_write(&data1, drace_tid(), 1, 17);
  data1 += 5; //phase id:1
  pthread_mutex_lock(&ma); //phase id:1
  drace_read(&data2, drace_tid(), 1, 19);
  drace_write(&data2, drace_tid(), 1, 19);
  data2 -= 6; //phase id:1
  pthread_mutex_unlock(&ma); //phase id:1
  return 0; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t t1, t2; //phase id:0
  pthread_mutex_init(&ma, 0); //phase id:0
  pthread_mutex_init(&mb, 0); //phase id:0
  drace_write(&data1, drace_tid(), 0, 27);
  data1 = 10; //phase id:0
  drace_write(&data2, drace_tid(), 0, 28);
  data2 = 10; //phase id:0
  pthread_create(&t1, 0, thread1, 0); //phase id:1
  pthread_create(&t2, 0, thread2, 0); //phase id:1
  pthread_join(t1, 0); //phase id:1
  pthread_join(t2, 0); //phase id:1
  drace_read(&data1, drace_tid(), 2, 33);
  drace_read(&data2, drace_tid(), 2, 33);
  if (data1 != 16 && data2 != 5) { //phase id:2
  ERROR: { //phase id:2
    reach_error(); //phase id:2
    abort(); //phase id:2
  }; //phase id:2
  } //phase id:2
  return 0; //phase id:2
} //phase id:2
