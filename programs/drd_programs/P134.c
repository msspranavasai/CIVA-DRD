#include <stdio.h>
int main() {
  int x = 0;
#pragma omp parallel
#pragma omp single
  {

#pragma omp task shared(x) depend(out : x)
    x = 1;

#pragma omp task shared(x) depend(inout : x) if (0)
    x = 2;

    printf("x = %d\n", x);
  }
  return 0;
}
