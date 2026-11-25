#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <pthread.h>

jmp_buf env_buffer;
int global = 0;
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;

void *t_fun(void *arg) {

  global = 3;

  return NULL;
}

int bar() {
   pthread_mutex_lock(&mutex1);
   longjmp(env_buffer, 2);
   pthread_mutex_unlock(&mutex1);
   return 8;
}

int main() {
   pthread_t id;
   pthread_create(&id, NULL, t_fun, NULL);

   if(!setjmp( env_buffer )) {
      bar();
   }

   global = 5;
   pthread_mutex_unlock(&mutex1);
pthread_join(id, NULL); }
