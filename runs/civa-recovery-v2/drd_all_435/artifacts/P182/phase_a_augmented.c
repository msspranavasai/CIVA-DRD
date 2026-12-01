#include <stdio.h>
int main() {
  int a, b, c, d;
#pragma omp parallel
#pragma omp single
  { //phase id:1
#pragma omp task depend(out : c)
    c = 1; //phase id:1
#pragma omp task depend(out : a)
    a = 2; //phase id:1
#pragma omp task depend(out : b)
    b = 3; //phase id:1
#pragma omp task depend(in : a) depend(inoutset : c)
    c += a; //phase id:1
#pragma omp task depend(in : b) depend(inoutset : c)
    c += b; //phase id:1
#pragma omp task depend(in : c)
    d = c; //phase id:1
  } //phase id:1
  printf("%d\n", d);
  return 0;
}
