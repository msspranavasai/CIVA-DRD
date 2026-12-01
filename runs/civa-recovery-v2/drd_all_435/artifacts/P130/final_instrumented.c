#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#define NT 16
#define N 100
int main() {
  int a[N];
  int b[N];
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < N; i++) {
    b[i] = i;
  }
#pragma omp target thread_limit(NT) map(to : count1, count2) map(a) map(to : b)
#pragma omp metadirective when(                                                \
        device = {kind(nohost)} : parallel num_threads(NT) safesync)           \
    otherwise(parallel num_threads(NT))
  {
    int t, u;
    drace_atomic_read(&count1, omp_get_thread_num(), 1, 20);
    drace_atomic_write(&count1, omp_get_thread_num(), 1, 20);
#pragma omp atomic capture
    t = count1++;
    do {
      drace_atomic_read(&count2, omp_get_thread_num(), 1, 23);
#pragma omp atomic read acquire
      u = count2;
    } while (u < t);
    for (int i = 0; i < N; i++) {
      drace_read(&b[i], omp_get_thread_num(), 1, 26);
      drace_read(&a[i], omp_get_thread_num(), 1, 26);
      drace_write(&a[i], omp_get_thread_num(), 1, 26);
      a[i] += b[i];
    }
    drace_atomic_read(&count2, omp_get_thread_num(), 1, 29);
    drace_atomic_write(&count2, omp_get_thread_num(), 1, 29);
#pragma omp atomic release
    count2++;
  }
  for (int i = 0; i < N; i++) {
    if (a[i] != NT * b[i]) {
      printf("\ta[%d] = %d, b[%d] = %d\n", i, a[i], i, b[i]);
      return 1;
    }
  }
  return 0;
}
