#define N 100
#include "drace_c.h"
#include <stdio.h>
int main() {
  int v1[N], v2[N], v3[N];
  for (int i = 0; i < N; i++) {
    v1[i] = (i + 1);
    v2[i] = -(i + 1);
  }
#pragma omp target map(to : v1, v2) map(from : v3) device(0)
#pragma omp metadirective when(device = {arch("nvptx")} : teams loop)          \
    otherwise(parallel loop)
  for (int i = 0; i < N; i++) {
    drace_read(&v1[i], drace_tid(), 1, 13);
    civa_batch_events((const civa_memory_event[]){{&v2[i], 1, 13, 0}, {&v3[i], 1, 13, 1}}, 2);

    v3[i] = v1[i] * v2[i];
  }
  printf(" %d  %d\n", v3[0], v3[N - 1]);
  return 0;
}
