#ifndef HEADER
#define HEADER

#include <cstdlib>
#include <cstdio>

int main() {
  printf("do\n");
#pragma omp parallel for collapse(2) num_threads(1)
#pragma omp tile sizes(2)
#pragma omp tile sizes(4)
  for (int i = 0; i < 6; ++i)
    printf("i=%d\n", i);
  printf("done\n");
  return EXIT_SUCCESS;
}

#endif
