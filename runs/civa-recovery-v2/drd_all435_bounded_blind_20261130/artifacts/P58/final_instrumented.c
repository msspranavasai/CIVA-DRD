#include "drace_c.h"
#include <stdio.h>
int main() {
  int x = 1;
#pragma omp parallel
#pragma omp single
  { //phase id:1
#pragma omp task shared(x) depend(in : x)
    {
      drace_read(&x, drace_tid(), 1, 8);
      printf("x = %d\n", x); //phase id:1
    }
#pragma omp task shared(x) depend(out : x)
    {
      drace_write(&x, drace_tid(), 1, 10);
      x = 2; //phase id:1
    }
  } //phase id:1
  return 0;
}
