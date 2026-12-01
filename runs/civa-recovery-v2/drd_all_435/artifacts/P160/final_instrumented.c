#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#define N 10
void init(int *);
int main() {
  int val_min = 2 * N, val_max = -2 * N;
  int val[N];
  init(val);
#pragma omp parallel for num_threads(2)
  for (int i = 1; i < N - 1; i++) { //phase id:0
    drace_atomic_read(&val_min, omp_get_thread_num(), 0, 11);
    drace_atomic_write(&val_min, omp_get_thread_num(), 0, 12);
#pragma omp atomic compare
    if (val[i] < val_min) { //phase id:0
      val_min = val[i]; //phase id:0
    } //phase id:0
    drace_read(&val_max, omp_get_thread_num(), 0, 14);
    drace_write(&val_max, omp_get_thread_num(), 0, 14);
    val_max = val[i] > val_max ? val[i] : val_max; //phase id:0
  } //phase id:0
  if (val_max != 2 * N || val_min != -2 * N) {
    printf("FAILED\n");
  } else {
    printf("PASSED\n");
  }
}
void init(int *val) {
  for (int i = 0; i < N; i++) {
    val[i] = i;
  }
  val[N / 2] = 2 * N;
  val[N / 2 + 1] = -2 * N;
}
