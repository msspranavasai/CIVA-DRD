#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#ifndef MY_SLEEP_H
#define MY_SLEEP_H
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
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
int main() {
#pragma omp task
  {
#pragma omp task
    {
      my_sleep(0.1);
    }
  }
#pragma omp parallel num_threads(2)
  { //phase id:0
#pragma omp single
#pragma omp task
    { //phase id:1
#pragma omp task
      { //phase id:1
        my_sleep(0.1); //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
  printf("pass\n");
  return 0;
}
