#include <stdio.h>
#include <omp.h>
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

static int checker = 0;
static int err = 0;
#ifndef DELAY
#define DELAY 0.1
#endif

int mutex_task(int task_id) {
  int th = omp_get_thread_num();
#pragma omp atomic
  ++checker;
  printf("task %d, th %d\n", task_id, th);
  if (checker != 1) {
    err++;
    printf("Error1, checker %d != 1\n", checker);
  }
  my_sleep(DELAY);
  if (checker != 1) {
    err++;
    printf("Error2, checker %d != 1\n", checker);
  }
#pragma omp atomic
  --checker;
  return 0;
}

int main() {
  int i1, i2, i3, i4;
  omp_set_num_threads(2);
#pragma omp parallel
  {
#pragma omp single nowait
    {
      int t = omp_get_thread_num();
#pragma omp task depend(in : i1, i2)
      {
        int th = omp_get_thread_num();
        printf("task 0_%d, th %d\n", t, th);
        my_sleep(DELAY);
      }
#pragma omp task depend(in : i1, i3)
      {
        int th = omp_get_thread_num();
        printf("task 1_%d, th %d\n", t, th);
        my_sleep(DELAY);
      }
#pragma omp task depend(in : i2) depend(out : i1)
      {
        int th = omp_get_thread_num();
        printf("task 2_%d, th %d\n", t, th);
        my_sleep(DELAY);
      }
#pragma omp task depend(in : i1)
      {
        int th = omp_get_thread_num();
        printf("task 3_%d, th %d\n", t, th);
        my_sleep(DELAY);
      }
#pragma omp task depend(out : i2)
      {
        int th = omp_get_thread_num();
        printf("task 4_%d, th %d\n", t, th);
        my_sleep(DELAY + 0.1);
      }
#pragma omp task depend(out : i3)
      {
        int th = omp_get_thread_num();
        printf("task 5_%d, th %d\n", t, th);
        my_sleep(DELAY);
      }

#pragma omp task depend(mutexinoutset : i1, i4)
      { mutex_task(6); }
#pragma omp task depend(mutexinoutset : i1, i4)
      { mutex_task(7); }

#pragma omp task depend(in : i1)
      {
        int th = omp_get_thread_num();
        printf("task 8_%d, th %d\n", t, th);
        my_sleep(DELAY);
      }
    }
  }
  if (err == 0) {
    printf("passed\n");
    return 0;
  } else {
    printf("failed\n");
    return 1;
  }
}
