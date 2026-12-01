#ifndef HEADER
#define HEADER
#include "drace_c.h"
#include <cstdio>
#include <cstdlib>
int main() {
  printf("do\n");
#pragma omp parallel for collapse(3) num_threads(1)
  for (int i = 0; i < 3; ++i) //phase id:0
#pragma omp tile sizes(3, 3)
    for (int j = 0; j < 4; ++j) { //phase id:0
      for (int k = 0; k < 5; ++k) { //phase id:0
        printf("i=%d j=%d k=%d\n", i, j, k); //phase id:0
      } //phase id:0
    } //phase id:0
  printf("done\n");
  return EXIT_SUCCESS;
}
#endif
