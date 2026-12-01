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
  for (i = 0; i < N; i++) { //phase id:0
    a[i] = b[i] + c[i]; //phase id:0
  } //phase id:0

#pragma omp parallel masked taskloop
  for (i = 0; i < N; i++) { //phase id:1
    b[i] = a[i] + c[i]; //phase id:1
  } //phase id:1

#pragma omp parallel masked taskloop simd
  for (i = 0; i < N; i++) { //phase id:2
    c[i] = a[i] + b[i]; //phase id:2
  } //phase id:2

  printf(" %d %d\n", c[0], c[N - 1]);
}
