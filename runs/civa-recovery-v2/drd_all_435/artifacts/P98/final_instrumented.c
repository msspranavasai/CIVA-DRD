#include "drace_c.h"
#include <omp.h>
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
    drace_read(&b[i], omp_get_thread_num(), 0, 13);
    drace_read(&c[i], omp_get_thread_num(), 0, 13);
    drace_write(&a[i], omp_get_thread_num(), 0, 13);
    a[i] = b[i] + c[i]; //phase id:0
  } //phase id:0
#pragma omp parallel masked taskloop
  for (i = 0; i < N; i++) { //phase id:1
    drace_read(&a[i], omp_get_thread_num(), 1, 17);
    drace_read(&c[i], omp_get_thread_num(), 1, 17);
    drace_write(&b[i], omp_get_thread_num(), 1, 17);
    b[i] = a[i] + c[i]; //phase id:1
  } //phase id:1
#pragma omp parallel masked taskloop simd
  for (i = 0; i < N; i++) { //phase id:2
    drace_read(&a[i], drace_tid(), 2, 21);
    drace_read(&b[i], drace_tid(), 2, 21);
    drace_write(&c[i], drace_tid(), 2, 21);
    c[i] = a[i] + b[i]; //phase id:2
  } //phase id:2
  printf(" %d %d\n", c[0], c[N - 1]);
}
