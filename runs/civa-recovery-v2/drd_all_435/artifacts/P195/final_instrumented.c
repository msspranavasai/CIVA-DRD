#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#define N 200
#define C 20
int main() {
  int i, l0 = 0, l1 = 0;
#pragma omp parallel num_threads(8)
  { //phase id:0
#pragma omp for schedule(nonmonotonic : dynamic, C) nowait
    for (i = 0; i < N; ++i) { //phase id:0
      drace_atomic_read(&l0, omp_get_thread_num(), 0, 12);
      drace_atomic_write(&l0, omp_get_thread_num(), 0, 12);
#pragma omp atomic
      l0++; //phase id:0
    } //phase id:0
#pragma omp for schedule(nonmonotonic : dynamic, C) nowait
    for (i = 0; i < N * N; ++i) { //phase id:0
      drace_atomic_read(&l1, omp_get_thread_num(), 0, 17);
      drace_atomic_write(&l1, omp_get_thread_num(), 0, 17);
#pragma omp atomic
      l1++; //phase id:0
    } //phase id:0
  } //phase id:1
  if (l0 != N || l1 != N * N) {
    printf("failed l0 = %d, l1 = %d, should be %d %d\n", l0, l1, N, N * N);
    return 1;
  } else {
    printf("passed\n");
    return 0;
  }
}
