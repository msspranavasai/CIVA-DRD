#include <omp.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  int var = 0;

#pragma omp parallel num_threads(8) shared(var)
  { //phase id:0
#pragma omp critical
    { //phase id:0
      var++; //phase id:0
    } //phase id:0
  } //phase id:0

  fprintf(stderr, "DONE\n");
  int error = (var != 8);
  return error;
}
