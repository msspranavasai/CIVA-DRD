#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#define N 100
int main() {
  float x[N], y[N];
  float a = 2.0;
  for (int i = 0; i < N; i++) {
    x[i] = i;
    y[i] = 0;
  }
#pragma omp parallel
  { //phase id:0
    for (int i = 0; i < N; ++i) { //phase id:0
      drace_read(&a, omp_get_thread_num(), 0, 13);
      drace_read(&x[i], omp_get_thread_num(), 0, 13);
      drace_read(&y[i], omp_get_thread_num(), 0, 13);
      drace_write(&y[i], omp_get_thread_num(), 0, 13);
      y[i] = a * x[i] + y[i]; //phase id:0
    } //phase id:0
  } //phase id:0
  if (y[N - 1] != (N - 1) * 2.0) {
    printf("Error: 2*(N-1) != y[N-1]=%f", y[N - 1]);
  }
}
