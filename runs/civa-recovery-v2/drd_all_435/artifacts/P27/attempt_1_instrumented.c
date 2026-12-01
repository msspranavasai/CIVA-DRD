#include "drace_c.h"
#include <stdio.h>
#include <stdlib.h>
#define N 45
int a[N], b[N], c[N];
#pragma omp declare simd inbranch
int fib(int n) {
  if (n <= 1) {
    return n;
  } else {
    return fib(n - 1) + fib(n - 2);
  }
}
int main(void) {
  int i;
#pragma omp simd
  for (i = 0; i < N; i++) {
    drace_write(&b[i], drace_tid(), 1, 17);
    b[i] = i;
  }
#pragma omp simd
  for (i = 0; i < N; i++) {
    drace_read(&b[i], drace_tid(), 1, 21);
    drace_write(&a[i], drace_tid(), 1, 21);
    a[i] = fib(b[i]);
  }
  printf("Done a[%d] = %d\n", N - 1, a[N - 1]);
  return 0;
}
