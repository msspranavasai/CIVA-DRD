#ifndef HEADER
#define HEADER
#include "drace_c.h"
#include <cstdlib>
#include <cstdio>
int main() {
  printf("do\n");
#pragma omp parallel for collapse(3) num_threads(1)
#pragma omp tile sizes(4)
  for (int i = 0; i < 6; ++i) //phase id:0
    for (int j = 0; j < 2; ++j) //phase id:0
      printf("i=%d j=%d\n", i, j); //phase id:0
  printf("done\n");
  return EXIT_SUCCESS;
}
#endif
