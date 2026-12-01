#include "drace_c.h"
#include <omp.h>
void base_saxpy(int, float, float *, float *);
void avx512_saxpy(int, float, float *, float *);
#pragma omp declare variant(avx512_saxpy) match(device = {isa("core-avx512")})
void base_saxpy(int n, float s, float *x, float *y) {
#pragma omp parallel
  for (int i = 0; i < n; i++) { //phase id:0
    drace_read(&s, omp_get_thread_num(), 0, 8);
    drace_read(&x[i], omp_get_thread_num(), 0, 8);
    drace_read(&y[i], omp_get_thread_num(), 0, 8);
    drace_write(&y[i], omp_get_thread_num(), 0, 8);
    y[i] = s * x[i] + y[i]; //phase id:0
  } //phase id:0
}
void avx512_saxpy(int n, float s, float *x, float *y) {
#pragma omp parallel for simd simdlen(16) aligned(x, y : 64)
  for (int i = 0; i < n; i++) {
    y[i] = s * x[i] + y[i];
  }
}
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define N 1000
int main() {
  static float x[N], y[N] __attribute__((aligned(64)));
  float s = 2.0;
  if (((intptr_t)y) % 64 != 0 || ((intptr_t)x) % 64 != 0) {
    printf("ERROR: x|y not 64-Byte aligned\n");
    exit(1);
  }
  for (int i = 0; i < N; i++) {
    x[i] = i + 1;
    y[i] = i + 1;
  }
  base_saxpy(N, s, x, y);
  printf("y[0],y[N-1]: %5.0f %5.0f\n", y[0], y[N - 1]);
  return 0;
}
