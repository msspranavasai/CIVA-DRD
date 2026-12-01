#include <stdio.h>
int main() {
  int x = 1;
#pragma omp parallel
#pragma omp single
  { //phase id:1
#pragma omp task shared(x) depend(in : x)
    printf("x = %d\n", x); //phase id:1
#pragma omp task shared(x) depend(out : x)
    x = 2; //phase id:1
  } //phase id:1
  return 0;
}
