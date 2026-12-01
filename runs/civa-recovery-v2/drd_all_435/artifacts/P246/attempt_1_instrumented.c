#include "drace_c.h"
#include <pthread.h>
int glob;
struct {
  pthread_mutex_t x;
  pthread_mutex_t y;
} m;
void *t_fun(void *arg) { //phase id:1
  pthread_mutex_lock(&m.x); //phase id:1
  drace_read(&glob, drace_tid(), 1, 9);
  drace_write(&glob, drace_tid(), 1, 9);
  glob++; //phase id:1
  pthread_mutex_unlock(&m.x); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_mutex_init(&m.x, NULL); //phase id:0
  pthread_mutex_init(&m.y, NULL); //phase id:0
  pthread_t id; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_mutex_lock(&m.x); //phase id:1
  drace_read(&glob, drace_tid(), 1, 19);
  drace_write(&glob, drace_tid(), 1, 19);
  glob++; //phase id:1
  pthread_mutex_unlock(&m.x); //phase id:1
  pthread_join(id, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
