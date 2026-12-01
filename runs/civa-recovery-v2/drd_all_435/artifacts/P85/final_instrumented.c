#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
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
int a = 0;
void task1() { //phase id:1
  my_sleep(0.5); //phase id:1
  drace_write(&a, omp_get_thread_num(), 1, 28);
  a = 10; //phase id:1
} //phase id:1
void task2() {
  drace_read(&a, omp_get_thread_num(), 1, 30);
  drace_write(&a, omp_get_thread_num(), 1, 30);
  a++; //phase id:1
}
int main(int argc, char **argv) {
#pragma omp parallel shared(argc) num_threads(2)
  { //phase id:0
#pragma omp single
    { //phase id:1
#pragma omp task depend(out : a)
      task1(); //phase id:1
#pragma omp task if (0) depend(inout : a)
      task2(); //phase id:1
    } //phase id:1
  } //phase id:1
  if (a != 11) {
    fprintf(stderr, "fail: expected 11, but a is %d\n", a);
    exit(1);
  } else {
    printf("pass\n");
  }
  return 0;
}
