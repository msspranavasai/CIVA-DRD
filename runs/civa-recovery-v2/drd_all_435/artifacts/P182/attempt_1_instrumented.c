#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main() {
  int a, b, c, d;
#pragma omp parallel
#pragma omp single
  { //phase id:1
#pragma omp task depend(out : c)
    {
      drace_write(&c, omp_get_thread_num(), 1, 8);
      c = 1; //phase id:1
    }
#pragma omp task depend(out : a)
    {
      drace_write(&a, omp_get_thread_num(), 1, 10);
      a = 2; //phase id:1
    }
#pragma omp task depend(out : b)
    {
      drace_write(&b, omp_get_thread_num(), 1, 12);
      b = 3; //phase id:1
    }
#pragma omp task depend(in : a) depend(inoutset : c)
    {
      drace_read(&a, omp_get_thread_num(), 1, 14);
      drace_read(&c, omp_get_thread_num(), 1, 14);
      drace_write(&c, omp_get_thread_num(), 1, 14);
      c += a; //phase id:1
    }
#pragma omp task depend(in : b) depend(inoutset : c)
    {
      drace_read(&b, omp_get_thread_num(), 1, 16);
      drace_read(&c, omp_get_thread_num(), 1, 16);
      drace_write(&c, omp_get_thread_num(), 1, 16);
      c += b; //phase id:1
    }
#pragma omp task depend(in : c)
    {
      drace_read(&c, omp_get_thread_num(), 1, 18);
      drace_write(&d, omp_get_thread_num(), 1, 18);
      d = c; //phase id:1
    }
  } //phase id:1
  printf("%d\n", d);
  return 0;
}
