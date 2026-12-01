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

int foo(int n) {
  int ret = 0;
  for (int i = 0; i < n; ++i) {
    omp_event_handle_t event;
#pragma omp task detach(event) firstprivate(i, n) shared(ret)
    {
      for (int j = 0; j < n; ++j) {
#pragma omp task firstprivate(event, i, j, n) shared(ret) default(none)        \
    depend(out : ret)
        {

          my_sleep(.01);
          ret++;
#if _OPENMP
          if (j == n - 1) {

            omp_fulfill_event(event);
          }
#endif
        }
      }
    }
  }

#pragma omp taskwait

  return ret;
}

int main() {
  int ret;
#pragma omp parallel num_threads(4)
#pragma omp master
  { ret = foo(8); }
  printf("%i\n", ret);
  return !(ret == 64);
}
