#include <omp.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  int var = 0;

#pragma omp parallel num_threads(5)
  {
    var = 1;
  }

  fprintf(stderr, "DONE\n");
  int error = (var != 5);
  return error;
}
