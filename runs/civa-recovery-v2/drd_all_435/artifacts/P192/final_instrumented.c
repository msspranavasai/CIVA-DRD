#include "drace_c.h"
#include <stdio.h>
#define N 100
int main(void) {
  int a[N], b[N];
  int x = 0;
  for (int k = 0; k < N; k++) {
    a[k] = k + 1;
  }
#pragma omp parallel for simd reduction(inscan, + : x)
  for (int k = 0; k < N; k++) { //phase id:0
    drace_write(&b[k], drace_tid(), 0, 11);
    b[k] = x; //phase id:0
#pragma omp scan exclusive(x)
    drace_read(&a[k], drace_tid(), 0, 13);
    x += a[k]; //phase id:0
  } //phase id:0
  printf("x = %d, b[0:3] = %d %d %d\n", x, b[0], b[1], b[2]);
  return 0;
}
