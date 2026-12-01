#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main() {
  int x;
  x = 2;
#pragma omp parallel num_threads(2) shared(x)
  { //phase id:0
    if (omp_get_thread_num() == 0) { //phase id:0
      drace_write(&x, omp_get_thread_num(), 0, 9);
      x = 5; //phase id:0
    } else { //phase id:0
      int xval; //phase id:0
      drace_atomic_read(&x, omp_get_thread_num(), 0, 13);
#pragma omp atomic read
      xval = x; //phase id:0
      printf("1: Thread# %d: x = %d\n", omp_get_thread_num(), xval); //phase id:0
    } //phase id:0
#pragma omp barrier
    if (omp_get_thread_num() == 0) { //phase id:1
      drace_read(&x, omp_get_thread_num(), 1, 18);
      printf("2: Thread# %d: x = %d\n", omp_get_thread_num(), x); //phase id:1
    } else { //phase id:1
      drace_read(&x, omp_get_thread_num(), 1, 20);
      printf("3: Thread# %d: x = %d\n", omp_get_thread_num(), x); //phase id:1
    } //phase id:1
  } //phase id:1
  return 0;
}
