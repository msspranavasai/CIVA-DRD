#include "drace_c.h"
#include <pthread.h>
#include <stdlib.h>
void *t_fun(void *arg) { //phase id:1
  int *x; //phase id:1
  x = malloc(sizeof(int)); //phase id:1
  *x = 3; //phase id:1
  (*x)++; //phase id:1
  free(x); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  pthread_t id1, id2; //phase id:0
  pthread_create(&id1, NULL, t_fun, NULL); //phase id:1
  pthread_create(&id2, NULL, t_fun, NULL); //phase id:1
  pthread_join(id1, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
