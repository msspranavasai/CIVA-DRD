#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#define N 100
int main(void) {
  float a[N], b[N / 2];
  int i, j;
  for (i = 0; i < N; i++) {
    a[i] = i + 1;
  }
  j = 0;
#pragma omp parallel
#pragma omp for
  for (i = 0; i < N; i += 2) { //phase id:1
    drace_read(&a[i], omp_get_thread_num(), 1, 13);
    drace_read(&j, omp_get_thread_num(), 1, 13);
    drace_write(&b[j], omp_get_thread_num(), 1, 13);
    b[j] = a[i] * 2.0f; //phase id:1
    drace_read(&j, omp_get_thread_num(), 1, 14);
    drace_write(&j, omp_get_thread_num(), 1, 14);
    j++; //phase id:1
  } //phase id:1
  printf("%d %f %f\n", j, b[0], b[j - 1]);
  return 0;
}
