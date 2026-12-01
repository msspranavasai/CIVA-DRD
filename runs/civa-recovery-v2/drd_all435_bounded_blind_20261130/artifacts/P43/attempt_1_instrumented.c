#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#define N 100
int main() {
  int i, a[N], asum = 0;
  for (i = 0; i < N; i++) {
    a[i] = i;
  }
#pragma omp parallel masked
#pragma omp taskloop reduction(+ : asum)
  for (i = 0; i < N; i++) { //phase id:0
    drace_read(&a[i], omp_get_thread_num(), 0, 11);
    asum += a[i]; //phase id:0
  } //phase id:0
#pragma omp parallel reduction(task, + : asum)
  { //phase id:1
#pragma omp masked
#pragma omp task in_reduction(+ : asum)
    for (i = 0; i < N; i++) { //phase id:1
      drace_read(&a[i], omp_get_thread_num(), 1, 18);
      asum += a[i]; //phase id:1
    } //phase id:1
#pragma omp masked taskloop in_reduction(+ : asum)
    for (i = 0; i < N; i++) { //phase id:1
      drace_read(&a[i], omp_get_thread_num(), 1, 22);
      asum += a[i]; //phase id:1
    } //phase id:1
  } //phase id:1
#pragma omp parallel masked
#pragma omp taskloop simd reduction(+ : asum)
  for (i = 0; i < N; i++) { //phase id:2
    drace_read(&a[i], drace_tid(), 2, 28);
    asum += a[i]; //phase id:2
  } //phase id:2
#pragma omp parallel reduction(task, + : asum)
  { //phase id:3
#pragma omp masked
#pragma omp task in_reduction(+ : asum)
    for (i = 0; i < N; i++) { //phase id:3
      drace_read(&a[i], omp_get_thread_num(), 3, 35);
      asum += a[i]; //phase id:3
    } //phase id:3
#pragma omp masked taskloop simd in_reduction(+ : asum)
    for (i = 0; i < N; i++) { //phase id:3
      drace_read(&a[i], drace_tid(), 3, 39);
      asum += a[i]; //phase id:3
    } //phase id:3
  } //phase id:3
  printf("asum=%d \n", asum);
}
