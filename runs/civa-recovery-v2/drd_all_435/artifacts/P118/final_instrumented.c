#ifndef HEADER
#define HEADER
#include "drace_c.h"
#include <cstdio>
#include <cstdlib>
int main() {
  printf("full4\n");
#pragma omp parallel for collapse(4) num_threads(1)
#pragma omp tile sizes(2, 2)
  for (int i = 0; i < 3; ++i) { //phase id:0
    for (int j = 0; j < 3; ++j) { //phase id:0
      printf("i=%d j=%d\n", i, j); //phase id:0
    } //phase id:0
  } //phase id:0
  printf("part3\n");
#pragma omp parallel for collapse(3) num_threads(1)
#pragma omp tile sizes(2, 2)
  for (int i = 0; i < 3; ++i) { //phase id:1
    for (int j = 0; j < 4; ++j) { //phase id:1
      printf("i=%d j=%d\n", i, j); //phase id:1
    } //phase id:1
  } //phase id:1
  printf("done\n");
  return EXIT_SUCCESS;
}
#endif
