#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
void foo() { //phase id:1
  int x = 0, y = 2; //phase id:1
  drace_write(&x, omp_get_thread_num(), 1, 3);
  drace_write(&y, omp_get_thread_num(), 1, 3);
#pragma omp task depend(inout : x) shared(x)
  {
    drace_read(&x, omp_get_thread_num(), 1, 5);
    drace_write(&x, omp_get_thread_num(), 1, 5);
    x++; //phase id:1
  }
#pragma omp task depend(in : x) depend(inout : y) shared(x, y)
  {
    drace_read(&x, omp_get_thread_num(), 1, 7);
    drace_read(&y, omp_get_thread_num(), 1, 7);
    drace_write(&y, omp_get_thread_num(), 1, 7);
    y -= x; //phase id:1
  }
#pragma omp taskwait depend(in : x)
  drace_read(&x, omp_get_thread_num(), 1, 9);
  printf("x=%d\n", x); //phase id:1
#pragma omp taskwait
  drace_read(&y, omp_get_thread_num(), 1, 11);
  printf("y=%d\n", y); //phase id:1
} //phase id:1
int main() {
#pragma omp parallel
#pragma omp single
  foo(); //phase id:1
  return 0;
}
