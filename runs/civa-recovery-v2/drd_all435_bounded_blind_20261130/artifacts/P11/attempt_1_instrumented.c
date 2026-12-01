#include "drace_c.h"
#include <stdio.h>
#include <omp.h>
int main() {
  enum { ITERS = 500 };
  enum { SIZE = 5 };
  int err = 0;
#pragma omp parallel num_threads(2) reduction(+ : err)
  { //phase id:0
    int r = 0; //phase id:0
    int i; //phase id:0
#pragma omp taskloop grainsize(SIZE) shared(r) nogroup
    for (i = 0; i < ITERS; i++) { //phase id:0
      drace_atomic_read(&r, omp_get_thread_num(), 0, 14);
      drace_atomic_write(&r, omp_get_thread_num(), 0, 14);
#pragma omp atomic
      ++r; //phase id:0
    } //phase id:0
#pragma omp taskwait
    drace_read(&r, omp_get_thread_num(), 0, 17);
    printf("%d\n", r); //phase id:0
    drace_read(&r, omp_get_thread_num(), 0, 18);
    if (r != ITERS) { //phase id:0
      err++; //phase id:0
    } //phase id:0
  } //phase id:0
  if (err != 0) {
    printf("failed, err = %d\n", err);
    return 1;
  } else {
    printf("passed\n");
    return 0;
  }
}
