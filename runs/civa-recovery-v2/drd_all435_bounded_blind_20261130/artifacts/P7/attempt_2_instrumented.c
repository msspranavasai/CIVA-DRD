#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#ifndef MY_SLEEP_H
#define MY_SLEEP_H
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#if defined(_WIN32)
#include <windows.h>
static void my_sleep(double sleeptime) {
  DWORD ms = (DWORD)(sleeptime * 1000.0);
  Sleep(ms);
}
#else
static void my_sleep(double sleeptime) {
  struct timespec ts;
  ts.tv_sec = (time_t)sleeptime;
  ts.tv_nsec = (long)((sleeptime - (double)ts.tv_sec) * 1E9);
  nanosleep(&ts, NULL);
}
#endif
#endif
int *buf;
int foo(int n) { //phase id:0
  int ret = 0; //phase id:0
  drace_write(&ret, omp_get_thread_num(), 0, 26);
  for (int i = 0; i < n; ++i) { //phase id:0
    omp_event_handle_t event; //phase id:0
#pragma omp task detach(event) firstprivate(i, n) shared(ret)
    { //phase id:0
      for (int j = 0; j < n; ++j) { //phase id:0
#pragma omp task firstprivate(event, i, j, n) shared(ret) default(none)        \
    depend(out : ret)
        { //phase id:0
          my_sleep(.01); //phase id:0
          drace_read(&ret, omp_get_thread_num(), 0, 36);
          drace_write(&ret, omp_get_thread_num(), 0, 36);
          ret++; //phase id:0
#if _OPENMP
          if (j == n - 1) { //phase id:0
            omp_fulfill_event(event); //phase id:0
          } //phase id:0
#endif
        } //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
#pragma omp taskwait
  drace_read(&ret, omp_get_thread_num(), 0, 47);
  return ret; //phase id:0
} //phase id:0
int main() {
  int ret;
#pragma omp parallel num_threads(4)
#pragma omp master
  { //phase id:0
    drace_write(&ret, omp_get_thread_num(), 0, 54);
    ret = foo(8); //phase id:0
  } //phase id:0
  printf("%i\n", ret);
  return !(ret == 64);
}
