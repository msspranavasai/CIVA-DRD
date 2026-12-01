#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main() {
#pragma omp parallel num_threads(1)
  {
#pragma omp parallel
    printf("Hello World from thread %d\n", omp_get_thread_num()); //phase id:0
  }
  printf("omp_num_threads: %d\n", omp_get_max_threads());
#pragma omp parallel
  { //phase id:1
#pragma omp master
#pragma omp task default(none)
    { //phase id:1
      printf("%d is executing this task\n", omp_get_thread_num()); //phase id:1
    } //phase id:1
  } //phase id:1
  printf("pass\n");
  return 0;
}
