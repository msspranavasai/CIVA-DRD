#include <stdio.h>

void foo() {
  int x = 0, y = 2;

#pragma omp task depend(inout : x) shared(x)
  x++;

#pragma omp task depend(inout : y) shared(x, y)
  y -= x;

#pragma omp taskwait depend(in : x, y)

  printf("x=%d\n", x);
  printf("y=%d\n", y);
}

int main() {
#pragma omp parallel
#pragma omp single
  foo();

  return 0;
}
