#define N 100
#include <omp.h>
#include <stdio.h>
#include "drace_c.h"
void p_vxv(int *v1, int *v2, int *v3, int n);
void t_vxv(int *v1, int *v2, int *v3, int n);
#pragma omp declare variant(p_vxv) match(construct = {parallel})
#pragma omp declare variant(t_vxv) match(construct = {target})
void vxv(int *v1, int *v2, int *v3, int n) {
  for (int i = 0; i < n; i++) {
    v3[i] = v1[i] * v2[i];
  }
}
void p_vxv(int *v1, int *v2, int *v3, int n) {
#pragma omp for
  for (int i = 0; i < n; i++) {
    drace_read(&v1[i], omp_get_thread_num(), 0, 16);
    drace_read(&v2[i], omp_get_thread_num(), 0, 16);
    drace_write(&v3[i], omp_get_thread_num(), 0, 16);
    v3[i] = v1[i] * v2[i] * 3;
  }
}
#pragma omp begin declare target
void t_vxv(int *v1, int *v2, int *v3, int n) {
#pragma omp distribute simd
  for (int i = 0; i < n; i++) {
    drace_read(&v1[i], drace_tid(), 1, 23);
    drace_read(&v2[i], drace_tid(), 1, 23);
    drace_write(&v3[i], drace_tid(), 1, 23);
    v3[i] = v1[i] * v2[i] * 2;
  }
}
#pragma omp end declare target
int main() {
  int v1[N], v2[N], v3[N];
  for (int i = 0; i < N; i++) {
    v1[i] = (i + 1);
    v2[i] = -(i + 1);
    v3[i] = 0;
  }
#pragma omp parallel
  { //phase id:0
    drace_read(&v1, omp_get_thread_num(), 0, 36); //phase id:0
    drace_read(&v2, omp_get_thread_num(), 0, 36); //phase id:0
    drace_read(&v3, omp_get_thread_num(), 0, 36); //phase id:0
    vxv(v1, v2, v3, N); //phase id:0
  } //phase id:0
  printf(" %d  %d\n", v3[0], v3[N - 1]);
#pragma omp target teams map(to : v1[ : N], v2[ : N]) map(from : v3[ : N])
  { //phase id:1
    drace_read(&v1, omp_get_thread_num(), 1, 41); //phase id:1
    drace_read(&v2, omp_get_thread_num(), 1, 41); //phase id:1
    drace_read(&v3, omp_get_thread_num(), 1, 41); //phase id:1
    vxv(v1, v2, v3, N); //phase id:1
  } //phase id:1
  printf(" %d  %d\n", v3[0], v3[N - 1]);
  vxv(v1, v2, v3, N);
  printf(" %d  %d\n", v3[0], v3[N - 1]);
  return 0;
}
