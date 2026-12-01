#include "drace_c.h"
#include <omp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define N 1000
int main() {
  float *x, *y;
  float s = 2.0;
  omp_memspace_handle_t xy_memspace = omp_default_mem_space;
  omp_alloctrait_t xy_traits[1] = {omp_atk_alignment, 64};
  omp_allocator_handle_t xy_alloc =
      omp_init_allocator(xy_memspace, 1, xy_traits);
  x = (float *)omp_alloc(N * sizeof(float), xy_alloc);
  y = (float *)omp_alloc(N * sizeof(float), xy_alloc);
  if (((intptr_t)(y)) % 64 != 0 || ((intptr_t)(x)) % 64 != 0) {
    printf("ERROR: x|y not 64-Byte aligned\n");
    exit(1);
  }
#pragma omp parallel
  { //phase id:0
#pragma omp for simd simdlen(16) aligned(x, y : 64)
    for (int i = 0; i < N; i++) { //phase id:1
      drace_write(&x[i], drace_tid(), 1, 23);
      x[i] = i + 1; //phase id:1
      drace_write(&y[i], drace_tid(), 1, 24);
      y[i] = i + 1; //phase id:1
    } //phase id:1
#pragma omp for simd simdlen(16) aligned(x, y : 64)
    for (int i = 0; i < N; i++) { //phase id:2
      drace_read(&s, drace_tid(), 2, 28);
      drace_read(&x[i], drace_tid(), 2, 28);
      drace_read(&y[i], drace_tid(), 2, 28);
      drace_write(&y[i], drace_tid(), 2, 28);
      y[i] = s * x[i] + y[i]; //phase id:2
    } //phase id:2
  } //phase id:2
  printf("y[0],y[N-1]: %5.0f %5.0f\n", y[0], y[N - 1]);
  omp_free(x, xy_alloc);
  omp_free(y, xy_alloc);
  omp_destroy_allocator(xy_alloc);
  return 0;
}
