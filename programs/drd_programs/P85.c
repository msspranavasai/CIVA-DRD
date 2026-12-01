#include <stdio.h>
#include <stdlib.h>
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

int a = 0;

void task1() {
  my_sleep(0.5);
  a = 10;
}

void task2() { a++; }

int main(int argc, char **argv) {
#pragma omp parallel shared(argc) num_threads(2)
  {
#pragma omp single
    {
#pragma omp task depend(out : a)
      task1();

#pragma omp task if (0) depend(inout : a)
      task2();
    }
  }
  if (a != 11) {
    fprintf(stderr, "fail: expected 11, but a is %d\n", a);
    exit(1);
  } else {
    printf("pass\n");
  }
  return 0;
}
