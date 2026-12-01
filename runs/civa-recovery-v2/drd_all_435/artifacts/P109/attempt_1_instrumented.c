#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main() {
  int x = 1;
#pragma omp parallel
#pragma omp single
  { //phase id:1
#pragma omp task shared(x) depend(out : x)
    {
      drace_write(&x, omp_get_thread_num(), 1, 8);
      x = 2; //phase id:1
    }
#pragma omp task shared(x) depend(in : x)
    {
      drace_read(&x, omp_get_thread_num(), 1, 10);
      printf("x + 1 = %d. ", x + 1); //phase id:1
    }
#pragma omp task shared(x) depend(in : x)
    {
      drace_read(&x, omp_get_thread_num(), 1, 12);
      printf("x + 2 = %d. ", x + 2); //phase id:1
    }
  } //phase id:1
  return 0;
}
