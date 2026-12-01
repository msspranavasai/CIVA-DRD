#include <stdio.h>

void foo() { //phase id:1
  int x = 0, y = 2; //phase id:1

#pragma omp task depend(inout : x) shared(x)
  x++; //phase id:1

#pragma omp task depend(in : x) depend(inout : y) shared(x, y)
  y -= x; //phase id:1

#pragma omp taskwait depend(in : x)

  printf("x=%d\n", x); //phase id:1

#pragma omp taskwait

  printf("y=%d\n", y); //phase id:1
} //phase id:1

int main() {
#pragma omp parallel
#pragma omp single
  foo(); //phase id:1

  return 0;
}
