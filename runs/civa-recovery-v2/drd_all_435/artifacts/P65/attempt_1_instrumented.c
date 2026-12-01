#include "drace_c.h"
#include <omp.h>

#define N 10
int arr[N][N][N];
int collapsed(int mp) {
  int Cnt = 0;
#pragma omp for collapse(3)
  for (int j = 0; j < mp; ++j) {
    for (int i = j; i < mp; ++i) {
      for (int i0 = 0; i0 < N; ++i0) {
        drace_write(&arr[j][i][i0], omp_get_thread_num(), 1, 9);
        arr[j][i][i0] = 1;
        drace_read(&Cnt, omp_get_thread_num(), 1, 10);
        drace_write(&Cnt, omp_get_thread_num(), 1, 10);
        ++Cnt;
      }
    }
  }
  return Cnt;
}
int test(int mp) {
  int Failed = 0;
  for (int j = 0; j < mp; ++j) {
    for (int i = 0; i < mp; ++i) {
      for (int i0 = 0; i0 < N; ++i0) {
        if ((i < j && arr[j][i][i0] == 0) || (i >= j && arr[j][i][i0] == 1)) {
          continue;
        }
        ++Failed;
      }
    }
  }
  return Failed;
}
int main() {
  int Res = collapsed(N);
  return Res == N * (N + 1) && test(N) == 0;
}
