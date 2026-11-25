#include <stdio.h>
#define N 100

int main() {
  int i, a[N], asum = 0;

  for (i = 0; i < N; i++)
    a[i] = i;

#pragma omp parallel masked
#pragma omp taskloop reduction(+ : asum)
  for (i = 0; i < N; i++) {
    asum += a[i];
  }

#pragma omp parallel reduction(task, + : asum)
  {
#pragma omp masked
#pragma omp task in_reduction(+ : asum)
    for (i = 0; i < N; i++) {
      asum += a[i];
    }

#pragma omp masked taskloop in_reduction(+ : asum)
    for (i = 0; i < N; i++) {
      asum += a[i];
    }
  }

#pragma omp parallel masked
#pragma omp taskloop simd reduction(+ : asum)
  for (i = 0; i < N; i++) {
    asum += a[i];
  }

#pragma omp parallel reduction(task, + : asum)
  {
#pragma omp masked
#pragma omp task in_reduction(+ : asum)
    for (i = 0; i < N; i++) {
      asum += a[i];
    }

#pragma omp masked taskloop simd in_reduction(+ : asum)
    for (i = 0; i < N; i++) {
      asum += a[i];
    }
  }

  printf("asum=%d \n", asum);
}
