#include "drace_c.h"
#ifndef HEADER
#define HEADER
#include <cstdio>
#include <cstdlib>
int main() {
  printf("do\n");
#pragma omp parallel for collapse(2) num_threads(1)
  for (int i = 0; i < 3; ++i) //phase id:0
#pragma omp unroll partial(2)
    for (int j = 0; j < 3; ++j) { //phase id:0
      printf("i=%d j=%d\n", i, j); //phase id:0
    } //phase id:0
  printf("done\n");
  return EXIT_SUCCESS;
}
#endif
