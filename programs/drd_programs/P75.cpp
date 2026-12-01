#ifndef HEADER
#define HEADER

#include <cstdlib>
#include <cstdio>

int main() {
  printf("do\n");
#pragma omp parallel for collapse(3) num_threads(1)
  for (int i = 0; i < 3; ++i)
#pragma omp tile sizes(3, 3)
    for (int j = 0; j < 4; ++j)
      for (int k = 0; k < 5; ++k)
        printf("i=%d j=%d k=%d\n", i, j, k);
  printf("done\n");
  return EXIT_SUCCESS;
}

#endif
