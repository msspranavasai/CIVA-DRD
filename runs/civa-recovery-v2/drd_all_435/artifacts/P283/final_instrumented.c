#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
struct cache_entry {
  int refs;
  pthread_mutex_t refs_mutex;
} cache[10];
void cache_entry_addref(struct cache_entry *entry) { //phase id:1
  pthread_mutex_lock(&entry->refs_mutex); //phase id:1
  drace_read(&entry->refs, drace_tid(), 1, 9);
  drace_write(&entry->refs, drace_tid(), 1, 9);
  entry->refs++; //phase id:1
  drace_read(&(*entry).refs, drace_tid(), 1, 10);
  drace_write(&(*entry).refs, drace_tid(), 1, 10);
  (*entry).refs++; //phase id:1
  drace_read(&entry[0].refs, drace_tid(), 1, 11);
  drace_write(&entry[0].refs, drace_tid(), 1, 11);
  entry[0].refs++; //phase id:1
  pthread_mutex_unlock(&entry->refs_mutex); //phase id:1
} //phase id:1
void *t_fun(void *arg) { //phase id:1
  int i; //phase id:1
  for (i = 0; i < 10; i++) { //phase id:1
    cache_entry_addref(&cache[i]); //phase id:1
  } //phase id:1
  return NULL; //phase id:1
} //phase id:1
int main() { //phase id:0
  for (int i = 0; i < 10; i++) { //phase id:0
    pthread_mutex_init(&cache[i].refs_mutex, NULL); //phase id:0
  } //phase id:0
  int i; //phase id:0
  pthread_t t1; //phase id:0
  pthread_create(&t1, NULL, t_fun, NULL); //phase id:1
  for (i = 0; i < 10; i++) { //phase id:1
    cache_entry_addref(&cache[i]); //phase id:1
  } //phase id:1
  pthread_join(t1, NULL); //phase id:1
  return 0; //phase id:2
} //phase id:2
