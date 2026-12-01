#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int test_omp_parallel_num_threads() {
  int num_failed;
  int threads;
  int nthreads;
  int max_threads = 0;
  num_failed = 0;
#pragma omp task
  {
  }
#pragma omp parallel
  { //phase id:0
#pragma omp task
    { //phase id:0
    } //phase id:0
#pragma omp master
    {
      drace_write(&max_threads, omp_get_thread_num(), 0, 18);
      max_threads = omp_get_num_threads(); //phase id:0
    }
  } //phase id:0
  for (threads = 1; threads <= max_threads; threads++) {
    nthreads = 0;
#pragma omp parallel reduction(+ : num_failed) num_threads(threads)
    { //phase id:1
#pragma omp task
      { //phase id:1
      } //phase id:1
      drace_read(&threads, omp_get_thread_num(), 1, 27);
      num_failed = num_failed + !(threads == omp_get_num_threads()); //phase id:1
      drace_read(&nthreads, omp_get_thread_num(), 1, 28);
      drace_write(&nthreads, omp_get_thread_num(), 1, 28);
      nthreads += 1; //phase id:1
    } //phase id:1
    num_failed = num_failed + !(nthreads == threads);
  }
  return (!num_failed);
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < 100; i++) {
    if (!test_omp_parallel_num_threads()) {
      num_failed++;
    }
  }
  return num_failed;
}
