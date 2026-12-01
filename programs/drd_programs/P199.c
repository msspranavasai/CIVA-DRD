#include <omp.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  int var = 0;

#pragma omp parallel num_threads(2)
  {
    var = 1;
  }

  fprintf(stderr, "DONE\n");

  return var;
}
