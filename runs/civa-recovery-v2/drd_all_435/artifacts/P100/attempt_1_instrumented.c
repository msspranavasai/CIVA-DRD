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
int a = 0, b = 0;
int task_grabbed = 0, task_can_proceed = 0;
int task2_grabbed = 0, task2_can_proceed = 0;
static void wait_on_flag(int *flag) { //phase id:0
  int flag_value; //phase id:0
  int timelimit = 30; //phase id:0
  int secs = 0; //phase id:0
  do { //phase id:0
#pragma omp atomic read
    flag_value = *flag; //phase id:0
    my_sleep(1.0); //phase id:0
    secs++; //phase id:0
    if (secs == timelimit) { //phase id:0
      fprintf(stderr, "error: timeout in wait_on_flag()\n"); //phase id:0
      exit(EXIT_FAILURE); //phase id:0
    } //phase id:0
  } while (flag_value == 0); //phase id:0
} //phase id:0
static void signal_flag(int *flag) { //phase id:0
#pragma omp atomic
  (*flag)++; //phase id:0
} //phase id:0
int main(int argc, char **argv) {
  int num_threads = omp_get_max_threads();
  if (num_threads < 2) {
    omp_set_num_threads(2);
  }
#pragma omp parallel shared(a)
  { //phase id:0
    int a_value; //phase id:0
    if (omp_get_num_threads() > 1) { //phase id:0
#pragma omp single nowait
      { //phase id:0
#pragma omp task
        { //phase id:0
          signal_flag(&task_grabbed); //phase id:0
          wait_on_flag(&task_can_proceed); //phase id:0
        } //phase id:0
        wait_on_flag(&task_grabbed); //phase id:0
#pragma omp task if (0) depend(inout : a)
        { //phase id:0
        } //phase id:0
        signal_flag(&task_can_proceed); //phase id:0
#pragma omp task depend(inout : b)
        { //phase id:0
          signal_flag(&task2_grabbed); //phase id:0
          wait_on_flag(&task2_can_proceed); //phase id:0
          drace_atomic_read(&b, omp_get_thread_num(), 0, 73);
          drace_atomic_write(&b, omp_get_thread_num(), 0, 73);
#pragma omp atomic
          b++; //phase id:0
        } //phase id:0
        wait_on_flag(&task2_grabbed); //phase id:0
#pragma omp task if (0) depend(inout : a)
        { //phase id:0
        } //phase id:0
        signal_flag(&task2_can_proceed); //phase id:0
#pragma omp task shared(a) depend(inout : a)
        { //phase id:0
          my_sleep(1.0); //phase id:0
          drace_atomic_read(&a, omp_get_thread_num(), 0, 84);
          drace_atomic_write(&a, omp_get_thread_num(), 0, 84);
#pragma omp atomic
          a++; //phase id:0
        } //phase id:0
#pragma omp task if (0) depend(inout : a)
        { //phase id:0
        } //phase id:0
        drace_atomic_read(&a, omp_get_thread_num(), 0, 90);
#pragma omp atomic read
        a_value = a; //phase id:0
        if (a_value != 1) { //phase id:0
          fprintf(stderr, "error: dependent task was not executed before " //phase id:0
                          "taskwait finished\n"); //phase id:0
          exit(EXIT_FAILURE); //phase id:0
        } //phase id:0
      } //phase id:0
    } //phase id:1
  } //phase id:1
  return EXIT_SUCCESS;
}
