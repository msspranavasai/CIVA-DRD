#include "drace_c.h"
#include <pthread.h>
struct {
  int x;
  int y;
} data;
struct {
  pthread_mutex_t x;
  pthread_mutex_t y;
} m;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m.x); //phase id:1
  drace_read(&data.x, drace_tid(), 1, 12);
  drace_write(&data.x, drace_tid(), 1, 12);
  data.x++; //phase id:1
  pthread_mutex_unlock(&m.x); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_mutex_init(&m.x, NULL); //phase id:0
  pthread_mutex_init(&m.y, NULL); //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&m.x); //phase id:1
  drace_read(&data.x, drace_tid(), 1, 22);
  drace_write(&data.x, drace_tid(), 1, 22);
  data.x++; //phase id:1
  pthread_mutex_unlock(&m.x); //phase id:1
  pthread_mutex_lock(&m.y); //phase id:1
  drace_read(&data.y, drace_tid(), 1, 25);
  drace_write(&data.y, drace_tid(), 1, 25);
  data.y++; //phase id:1
  pthread_mutex_unlock(&m.y); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
