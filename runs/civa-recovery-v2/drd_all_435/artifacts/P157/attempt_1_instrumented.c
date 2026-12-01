#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main(int argc, char *argv[]) {
  int var = 0, i;
  int sum1 = 0;
  int sum2 = 0;
#pragma omp parallel num_threads(5) reduction(+ : var)
  { //phase id:0
#pragma omp for schedule(static) nowait
    for (i = 0; i < 5; i++) { //phase id:0
      drace_read(&sum1, omp_get_thread_num(), 0, 11);
      drace_write(&sum1, omp_get_thread_num(), 0, 11);
      sum1 += i; //phase id:0
    } //phase id:0
#pragma omp for schedule(static) reduction(+ : sum2)
    for (i = 0; i < 5; i++) { //phase id:1
      sum2 += i; //phase id:1
    } //phase id:1
    drace_read(&sum1, omp_get_thread_num(), 1, 17);
    drace_read(&sum2, omp_get_thread_num(), 1, 17);
    var = sum1 + sum2; //phase id:1
  } //phase id:1
  fprintf(stderr, "DONE\n");
  int error = (var != 100);
  return error;
}
