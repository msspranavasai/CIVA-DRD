#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define N 10

struct s {
  int datum;
  struct s *next;
};

struct s *new (int x) {
  struct s *p = malloc(sizeof(struct s));
  p->datum = x;
  p->next = NULL;
  return p;
}

void list_add(struct s *node, struct s *list) { //phase id:1
  struct s *temp = list->next; //phase id:1
  list->next = node; //phase id:1
  node->next = temp; //phase id:1
} //phase id:1

pthread_mutex_t mutex[N];
struct s *slot[N];

void *t_fun(void *arg) { //phase id:1
  int i; //phase id:1
  for (i = 0; i < N; i++) { //phase id:1
    pthread_mutex_lock(&mutex[i]); //phase id:1
    list_add(new (N + i), slot[i]); //phase id:1
    pthread_mutex_unlock(&mutex[i]); //phase id:1
  } //phase id:1
  return NULL; //phase id:1
} //phase id:1

int main() { //phase id:0
  int j; //phase id:0
  struct s *p; //phase id:0
  pthread_t t1; //phase id:0

  for (j = 0; j < N; j++) { //phase id:0
    pthread_mutex_init(&mutex[j], NULL); //phase id:0
    slot[j] = new (0); //phase id:0
  } //phase id:0

  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1

  for (j = 0; j < N; j++) { //phase id:1
    pthread_mutex_lock(&mutex[j]); //phase id:1
    list_add(new (j), slot[j]); //phase id:1
    p = slot[j]->next; //phase id:1
    printf("%d\n", p->datum); //phase id:1
    pthread_mutex_unlock(&mutex[j]); //phase id:1
  } //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
