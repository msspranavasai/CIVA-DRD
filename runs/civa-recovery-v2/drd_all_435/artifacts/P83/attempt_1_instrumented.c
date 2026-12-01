#ifndef HEADER
#define HEADER
#include "drace_c.h"
#include <cstdio>
#include <cstdlib>
int main() {
  printf("do\n");
#pragma omp parallel for collapse(3) num_threads(1)
#pragma omp tile sizes(4)
  for (int i = 0; i < 6; ++i) {
    for (int j = 0; j < 2; ++j) {
      printf("i=%d j=%d\n", i, j);
    }
  }
  printf("done\n");
  return EXIT_SUCCESS;
}
#endif
