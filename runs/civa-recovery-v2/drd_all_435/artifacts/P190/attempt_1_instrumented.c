#include "drace_c.h"
#include <math.h>
#include <stdio.h>
int P[1000];
float A[1000];
float do_work(float *arr) {
  float pri;
  int i;
#pragma omp simd lastprivate(pri)
  for (i = 0; i < 999; ++i) {
    drace_read(&P[i], drace_tid(), 1, 10);
    int j = P[i];
    pri = 0.5f;
    if (j % 2 == 0) {
      drace_read(&A[j + 1], drace_tid(), 1, 13);
      pri = A[j + 1] + arr[i];
    }
    drace_write(&A[j], drace_tid(), 1, 15);
    A[j] = pri * 1.5f;
    drace_read(&A[j], drace_tid(), 1, 16);
    pri = pri + A[j];
  }
  return pri;
}
int main(void) {
  float pri, arr[1000];
  int i;
  for (i = 0; i < 1000; ++i) {
    P[i] = i;
    A[i] = i * 1.5f;
    arr[i] = i * 1.8f;
  }
  pri = do_work(&arr[0]);
  if (pri == 8237.25) {
    printf("passed: result pri = %7.2f (8237.25) \n", pri);
  } else {
    printf("failed: result pri = %7.2f (8237.25) \n", pri);
  }
  return 0;
}
