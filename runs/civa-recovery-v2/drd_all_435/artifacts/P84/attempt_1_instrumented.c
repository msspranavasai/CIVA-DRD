#include "drace_c.h"
#include <math.h>
#include <stdio.h>
#define N 1000
#pragma omp begin declare target
void exp_pi_diff(double *d, double my_pi) {
#pragma omp metadirective when(construct = {target} : distribute parallel for) \
                                   otherwise(parallel for simd)
  for (int i = 0; i < N; i++) {
    drace_write(&d[i], drace_tid(), 1, 9);
    d[i] = exp((M_PI - my_pi) * i);
  }
}
#pragma omp end declare target
int main() {
  double d[N];
  double my_pi = 3.14159265358979e0;
#pragma omp target teams map(tofrom : d[0 : N])
  exp_pi_diff(d, my_pi);
  printf("d[N-1] = %20.14f\n", d[N - 1]);
  exp_pi_diff(d, my_pi);
  printf("d[N-1] = %20.14f\n", d[N - 1]);
}
