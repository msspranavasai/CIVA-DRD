#include "drace_c.h"
#include <pthread.h>
struct {
  int x;
  int y;
} data;
void *t_fun(void *arg) { //phase id:1
  drace_read(&data.x, drace_tid(), 1, 7);
  drace_write(&data.x, drace_tid(), 1, 7);
  data.x++; //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t id, id2; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_create(&id2, NULL, t_fun, NULL); //phase id:1
  drace_read(&data.y, drace_tid(), 1, 14);
  drace_write(&data.y, drace_tid(), 1, 14);
  data.y++; //phase id:1
  pthread_join(id, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
