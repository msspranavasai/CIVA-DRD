#include "drace_c.h"
#include <pthread.h>
#include <stdlib.h>
typedef struct {
  int myint;
  pthread_mutex_t mymutex;
} mystruct;
void lock(mystruct *s) { pthread_mutex_lock(&s->mymutex); } //phase id:1
void unlock(mystruct *s) { pthread_mutex_unlock(&s->mymutex); } //phase id:1
void *foo(void *arg) { //phase id:1
  mystruct *s = (mystruct *)arg; //phase id:1
  lock(s); //phase id:1
  drace_read(&s->myint, drace_tid(), 1, 12);
  drace_write(&s->myint, drace_tid(), 1, 12);
  s->myint = s->myint + 1; //phase id:1
  unlock(s); //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  mystruct *s = (mystruct *)malloc(sizeof(*s)); //phase id:0
  pthread_mutex_init(&s->mymutex, NULL); //phase id:0
  pthread_t id1, id2; //phase id:0
  pthread_create(&id1, NULL, foo, s); //phase id:1
  pthread_create(&id2, NULL, foo, s); //phase id:1
  pthread_join(id1, NULL); //phase id:1
  pthread_join(id2, NULL); //phase id:1
} //phase id:2
