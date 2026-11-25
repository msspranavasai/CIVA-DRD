#include <omp.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  int var = 0;

#pragma omp parallel num_threads(2)
  {}

  var++;

#pragma omp parallel num_threads(2) shared(var)
  { var++; }

  fprintf(stderr, "DONE\n");
  int error = (var != 2);
  return error;
}
