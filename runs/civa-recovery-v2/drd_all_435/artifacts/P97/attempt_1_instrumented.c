#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main() {
  int x;
#pragma omp parallel
#pragma omp single
  { //phase id:1
#pragma omp task shared(x) depend(out : x)
    { //phase id:1
      drace_write(&x, omp_get_thread_num(), 1, 8);
      x = 1; //phase id:1
    }
#pragma omp task shared(x) depend(out : x)
    { //phase id:1
      drace_write(&x, omp_get_thread_num(), 1, 10);
      x = 2; //phase id:1
    }
    drace_read(&x, omp_get_thread_num(), 1, 11);
    printf("x = %d\n", x); //phase id:1
  } //phase id:1
  return 0;
}
