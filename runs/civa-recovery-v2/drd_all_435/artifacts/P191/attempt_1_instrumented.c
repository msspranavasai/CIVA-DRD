#include "drace_c.h"
#define NUM_THREADS_TRY 256
#include <limits.h>
#include <omp.h>
#include <stdio.h>
int main() {
  int xs = -1;
  int numThreads;
#pragma omp parallel for num_threads(NUM_THREADS_TRY)
  for (int i = 0; i < omp_get_num_threads(); ++i) { //phase id:0
    drace_read(&xs, omp_get_thread_num(), 0, 10);
    if (xs < i) { //phase id:0
      drace_write(&xs, omp_get_thread_num(), 0, 11);
      xs = i; //phase id:0
    } //phase id:0
    if (i == 0) { //phase id:0
      drace_write(&numThreads, omp_get_thread_num(), 0, 14);
      numThreads = omp_get_num_threads(); //phase id:0
    } //phase id:0
  } //phase id:0
  printf("signed: num_threads=%d\n", numThreads);
  printf("signed: xs=%d\n", xs);
  unsigned xu = UINT_MAX;
#pragma omp parallel for num_threads(NUM_THREADS_TRY)
  for (int i = 0; i < omp_get_num_threads(); ++i) { //phase id:1
    drace_atomic_read(&xu, omp_get_thread_num(), 1, 23);
    drace_atomic_write(&xu, omp_get_thread_num(), 1, 24);
#pragma omp atomic compare
    if (xu > i) { //phase id:1
      xu = i; //phase id:1
    } //phase id:1
  } //phase id:1
  printf("unsigned: xu=0x%x\n", xu);
  return 0;
}
