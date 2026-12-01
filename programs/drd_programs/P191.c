#define NUM_THREADS_TRY 256

#include <limits.h>
#include <omp.h>
#include <stdio.h>

int main() {

  int xs = -1;
  int numThreads;
#pragma omp parallel for num_threads(NUM_THREADS_TRY)
  for (int i = 0; i < omp_get_num_threads(); ++i) {

    if (xs < i) {
      xs = i;
    }
    if (i == 0)
      numThreads = omp_get_num_threads();
  }
  printf("signed: num_threads=%d\n", numThreads);
  printf("signed: xs=%d\n", xs);

  unsigned xu = UINT_MAX;
#pragma omp parallel for num_threads(NUM_THREADS_TRY)
  for (int i = 0; i < omp_get_num_threads(); ++i) {
#pragma omp atomic compare
    if (xu > i) {
      xu = i;
    }
  }
  printf("unsigned: xu=0x%x\n", xu);
  return 0;
}
