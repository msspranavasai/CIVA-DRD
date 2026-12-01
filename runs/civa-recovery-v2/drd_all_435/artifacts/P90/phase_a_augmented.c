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

static int checker = 0;
static int err = 0;
#ifndef DELAY
#define DELAY 0.1
#endif

int mutex_task(int task_id) { //phase id:0
  int th = omp_get_thread_num(); //phase id:0
#pragma omp atomic
  ++checker; //phase id:0
  printf("task %d, th %d\n", task_id, th); //phase id:0
  if (checker != 1) { //phase id:0
    err++; //phase id:0
    printf("Error1, checker %d != 1\n", checker); //phase id:0
  } //phase id:0
  my_sleep(DELAY); //phase id:0
  if (checker != 1) { //phase id:0
    err++; //phase id:0
    printf("Error2, checker %d != 1\n", checker); //phase id:0
  } //phase id:0
#pragma omp atomic
  --checker; //phase id:0
  return 0; //phase id:0
} //phase id:0

int main() {
  int i1, i2, i3, i4;
  omp_set_num_threads(2);
#pragma omp parallel
  { //phase id:0
#pragma omp single nowait
    { //phase id:0
      int t = omp_get_thread_num(); //phase id:0
#pragma omp task depend(in : i1, i2)
      { //phase id:0
        int th = omp_get_thread_num(); //phase id:0
        printf("task 0_%d, th %d\n", t, th); //phase id:0
        my_sleep(DELAY); //phase id:0
      } //phase id:0
#pragma omp task depend(in : i1, i3)
      { //phase id:0
        int th = omp_get_thread_num(); //phase id:0
        printf("task 1_%d, th %d\n", t, th); //phase id:0
        my_sleep(DELAY); //phase id:0
      } //phase id:0
#pragma omp task depend(in : i2) depend(out : i1)
      { //phase id:0
        int th = omp_get_thread_num(); //phase id:0
        printf("task 2_%d, th %d\n", t, th); //phase id:0
        my_sleep(DELAY); //phase id:0
      } //phase id:0
#pragma omp task depend(in : i1)
      { //phase id:0
        int th = omp_get_thread_num(); //phase id:0
        printf("task 3_%d, th %d\n", t, th); //phase id:0
        my_sleep(DELAY); //phase id:0
      } //phase id:0
#pragma omp task depend(out : i2)
      { //phase id:0
        int th = omp_get_thread_num(); //phase id:0
        printf("task 4_%d, th %d\n", t, th); //phase id:0
        my_sleep(DELAY + 0.1); //phase id:0
      } //phase id:0
#pragma omp task depend(out : i3)
      { //phase id:0
        int th = omp_get_thread_num(); //phase id:0
        printf("task 5_%d, th %d\n", t, th); //phase id:0
        my_sleep(DELAY); //phase id:0
      } //phase id:0

#pragma omp task depend(mutexinoutset : i1, i4)
      { //phase id:0
        mutex_task(6); //phase id:0
      } //phase id:0
#pragma omp task depend(mutexinoutset : i1, i4)
      { //phase id:0
        mutex_task(7); //phase id:0
      } //phase id:0

#pragma omp task depend(in : i1)
      { //phase id:0
        int th = omp_get_thread_num(); //phase id:0
        printf("task 8_%d, th %d\n", t, th); //phase id:0
        my_sleep(DELAY); //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:1
  if (err == 0) {
    printf("passed\n");
    return 0;
  } else {
    printf("failed\n");
    return 1;
  }
}
