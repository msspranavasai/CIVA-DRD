#include <pthread.h>

struct {
  int x;
  int y;
} data;

void *t_fun(void *arg) { //phase id:1
  data.x++; //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  pthread_t id, id2; //phase id:0
  pthread_create(&id, NULL, t_fun, NULL); //phase id:1
  pthread_create(&id2, NULL, t_fun, NULL); //phase id:1
  data.y++; //phase id:1
  pthread_join(id, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
