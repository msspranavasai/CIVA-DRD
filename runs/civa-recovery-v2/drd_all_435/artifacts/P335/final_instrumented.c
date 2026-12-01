#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "drace_c.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
int helper_nondet_int(void) { return 0; }
void helper_check(int c) { (void)c; }
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define offsetof(TYPE, MEMBER) ((unsigned long)&((TYPE *)0)->MEMBER)
#define container_of(ptr, type, member)                                        \
  ({                                                                           \
    const typeof(((type *)0)->member) *__mptr = (ptr);                         \
    (type *)((char *)__mptr - offsetof(type, member));                         \
  })
extern void abort(void);
void reach_error() { helper_check(0); }
int helper_nondet_int(void);
void ldv_assert(int expression) {
  if (!expression) {
  ERROR: {
    reach_error();
    abort();
  }
  };
  return;
}
pthread_t t1, t2;
struct device {};
struct A {
  int a;
  int b;
};
struct my_data {
  pthread_mutex_t lock;
  struct device dev;
  struct A shared;
};
void *my_callback(void *arg) { //phase id:0
  struct device *dev = (struct device *)arg; //phase id:0
  struct my_data *data; //phase id:0
  data = container_of(dev, struct my_data, dev); //phase id:0
  pthread_mutex_lock(&data->lock); //phase id:0
  drace_write(&data->shared.a, drace_tid(), 0, 47);
  data->shared.a = 1; //phase id:0
  drace_read(&data->shared.b, drace_tid(), 0, 48);
  drace_write(&data->shared.b, drace_tid(), 0, 48);
  data->shared.b = data->shared.b + 1; //phase id:0
  pthread_mutex_unlock(&data->lock); //phase id:0
  return 0; //phase id:0
} //phase id:0
int my_drv_probe(struct my_data *data) {
  struct device *d = &data->dev;
  pthread_mutex_init(&data->lock, NULL);
  data->shared.a = 0;
  data->shared.b = 0;
  int res = helper_nondet_int();
  if (res) {
    goto exit;
  }
  pthread_create(&t1, NULL, my_callback, (void *)d); //phase id:0
  pthread_create(&t2, NULL, my_callback, (void *)d); //phase id:0
  return 0; //phase id:0
exit: //phase id:0
  pthread_mutex_destroy(&data->lock); //phase id:0
  return -1; //phase id:0
} //phase id:0
void my_drv_disconnect(struct my_data *data) { //phase id:0
  void *status; //phase id:0
  pthread_join(t1, &status); //phase id:0
  drace_write(&data->shared.a, drace_tid(), 0, 71);
  data->shared.a = 3; //phase id:0
  drace_write(&data->shared.b, drace_tid(), 0, 72);
  data->shared.b = 3; //phase id:0
  drace_read(&data->shared.a, drace_tid(), 0, 73);
  ldv_assert(data->shared.a == 3); //phase id:0
  drace_read(&data->shared.b, drace_tid(), 0, 74);
  ldv_assert(data->shared.b == 3); //phase id:0
  pthread_join(t2, &status); //phase id:0
  pthread_mutex_destroy(&data->lock); //phase id:1
} //phase id:1
int my_drv_init(void) { return 0; } //phase id:1
void my_drv_cleanup(void) { return; } //phase id:1
int main(void) { //phase id:1
  int ret = my_drv_init(); //phase id:1
  if (ret == 0) { //phase id:1
    int probe_ret; //phase id:1
    struct my_data data; //phase id:1
    probe_ret = my_drv_probe(&data); //phase id:1
    if (probe_ret == 0) { //phase id:1
      my_drv_disconnect(&data); //phase id:1
      drace_read(&data.shared.a, drace_tid(), 1, 88);
      ldv_assert(data.shared.a == 1); //phase id:1
      drace_read(&data.shared.b, drace_tid(), 1, 89);
      ldv_assert(data.shared.b == 2); //phase id:1
    } //phase id:1
    my_drv_cleanup(); //phase id:1
    drace_write(&data.shared.a, drace_tid(), 1, 92);
    data.shared.a = -1; //phase id:1
    drace_write(&data.shared.b, drace_tid(), 1, 93);
    data.shared.b = -1; //phase id:1
    drace_read(&data.shared.a, drace_tid(), 1, 94);
    ldv_assert(data.shared.a == -1); //phase id:1
    drace_read(&data.shared.b, drace_tid(), 1, 95);
    ldv_assert(data.shared.b == -1); //phase id:1
  } //phase id:1
  return 0; //phase id:1
} //phase id:1
