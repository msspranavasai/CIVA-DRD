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
int a, b;
void mutexinoutset_task() { //phase id:1
  drace_read(&b, omp_get_thread_num(), 1, 27);
  if (b != 0) { //phase id:1
    fprintf(stderr, "mutexinoutset_task: b != 0 at start of task\n"); //phase id:1
    exit(EXIT_FAILURE); //phase id:1
  } //phase id:1
  drace_read(&b, omp_get_thread_num(), 1, 31);
  drace_write(&b, omp_get_thread_num(), 1, 31);
  b++; //phase id:1
  drace_read(&b, omp_get_thread_num(), 1, 32);
  if (b != 1) { //phase id:1
    fprintf(stderr, "mutexinoutset_task: b != 1\n"); //phase id:1
    exit(EXIT_FAILURE); //phase id:1
  } //phase id:1
  my_sleep(0.1); //phase id:1
  drace_read(&b, omp_get_thread_num(), 1, 37);
  drace_write(&b, omp_get_thread_num(), 1, 37);
  b--; //phase id:1
  drace_read(&b, omp_get_thread_num(), 1, 38);
  if (b != 0) { //phase id:1
    fprintf(stderr, "mutexinoutset_task: b != 0 at end of task\n"); //phase id:1
    exit(EXIT_FAILURE); //phase id:1
  } //phase id:1
} //phase id:1
int main(int argc, char **argv) {
  omp_depend_t dep_a_in;
  omp_depend_t dep_a_out;
  omp_depend_t dep_a_inout;
  omp_depend_t dep_a_mutexinoutset;
  a = 0;
  b = 0;
#pragma omp depobj(dep_a_in) depend(in : a)
#pragma omp depobj(dep_a_out) depend(out : a)
#pragma omp depobj(dep_a_inout) depend(inout : a)
#pragma omp depobj(dep_a_mutexinoutset) depend(mutexinoutset : a)
#pragma omp parallel
  { //phase id:0
#pragma omp single
    { //phase id:1
#pragma omp task depend(depobj : dep_a_out)
      { //phase id:1
        my_sleep(0.1); //phase id:1
        drace_write(&a, omp_get_thread_num(), 1, 61);
        a = 10; //phase id:1
      } //phase id:1
#pragma omp task depend(depobj : dep_a_inout)
      { //phase id:1
        my_sleep(0.1); //phase id:1
        drace_read(&a, omp_get_thread_num(), 1, 66);
        drace_write(&a, omp_get_thread_num(), 1, 66);
        a++; //phase id:1
      } //phase id:1
#pragma omp task depend(depobj : dep_a_mutexinoutset)
      mutexinoutset_task(); //phase id:1
#pragma omp task depend(depobj : dep_a_mutexinoutset)
      mutexinoutset_task(); //phase id:1
#pragma omp task depend(depobj : dep_a_mutexinoutset)
      mutexinoutset_task(); //phase id:1
#pragma omp task depend(depobj : dep_a_mutexinoutset)
      mutexinoutset_task(); //phase id:1
#pragma omp task depend(depobj : dep_a_mutexinoutset)
      mutexinoutset_task(); //phase id:1
#pragma omp task depend(depobj : dep_a_in)
      { //phase id:1
        drace_read(&a, omp_get_thread_num(), 1, 80);
        drace_write(&a, omp_get_thread_num(), 1, 80);
        a += 10; //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
  if (a != 21) {
    fprintf(stderr, "a (%d) != 21\n", a);
    exit(EXIT_FAILURE);
  }
#pragma omp depobj(dep_a_in) destroy
#pragma omp depobj(dep_a_out) destroy
#pragma omp depobj(dep_a_inout) destroy
#pragma omp depobj(dep_a_mutexinoutset) destroy
  return EXIT_SUCCESS;
}
