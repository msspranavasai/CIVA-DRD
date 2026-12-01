#include <stdio.h>
#define N 100

int main() {
  int i, a[N], b[N], c[N];

  for (int i = 0; i < N; i++) {
    b[i] = i;
    c[i] = i;
  }

#pragma omp parallel
#pragma omp masked
#pragma omp taskloop
  for (i = 0; i < N; i++) {
    a[i] = b[i] + c[i];
  }

#pragma omp parallel masked taskloop
  for (i = 0; i < N; i++) {
    b[i] = a[i] + c[i];
  }

#pragma omp parallel masked taskloop simd
  for (i = 0; i < N; i++) {
    c[i] = a[i] + b[i];
  }

  printf(" %d %d\n", c[0], c[N - 1]);
}
