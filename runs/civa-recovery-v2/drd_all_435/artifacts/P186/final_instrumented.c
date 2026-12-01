#ifndef HEADER
#define HEADER
#include "drace_c.h"
#include <cstdio>
#include <cstdlib>
int main() {
  printf("do\n");
#pragma omp parallel for collapse(2) num_threads(1)
#pragma omp tile sizes(2)
#pragma omp tile sizes(4)
  for (int i = 0; i < 6; ++i) { //phase id:0
    printf("i=%d\n", i); //phase id:0
  } //phase id:0
  printf("done\n");
  return EXIT_SUCCESS;
}
#endif
