#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
void my_func(int *M, int *v);
#define N_ROWS 20
#define N_COLS 20
#define NUM_VS 5
#define ROWS_PER_TASK 5
int M[N_ROWS * N_COLS], v[NUM_VS][N_COLS];
int main() {
  for (int i = 0; i < N_ROWS * N_COLS; i++) {
    M[i] = 1;
  }
  for (int i = 0; i < NUM_VS; i++) {
    for (int j = 0; j < N_COLS; j++) {
      v[i][j] = 2;
    }
  }
#pragma omp parallel
#pragma omp single
  { //phase id:1
    for (int h = 0; h < NUM_VS; h++) { //phase id:1
#pragma omp task depend(inout : M)
      {
        drace_read(&M, omp_get_thread_num(), 1, 23);
        drace_read(&v[h], omp_get_thread_num(), 1, 23);
        my_func(M, v[h]); //phase id:1
      }
    } //phase id:1
  } //phase id:1
  int check_value = 1;
  for (int i = 0; i < NUM_VS; i++) {
    check_value *= 2;
  }
  for (int i = 0; i < N_ROWS * N_COLS; i++) {
    if (M[i] != check_value) {
      return 1;
    }
  }
  return 0;
}
void my_func(int *M, int *v) {
  for (int i = 0; i < N_ROWS; i += ROWS_PER_TASK) {
#pragma omp task
    for (int j = 0; j < ROWS_PER_TASK; j++) {
      for (int k = 0; k < N_COLS; k++) {
        drace_read(&v[k], omp_get_thread_num(), 1, 42);
        drace_read(&M[(i + j) * N_COLS + k], omp_get_thread_num(), 1, 42);
        drace_write(&M[(i + j) * N_COLS + k], omp_get_thread_num(), 1, 42);
        M[(i + j) * N_COLS + k] *= v[k];
      }
    }
  }
#pragma omp taskwait
}
