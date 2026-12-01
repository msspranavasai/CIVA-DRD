#include <omp.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
  int var = 0;

#pragma omp parallel num_threads(2) shared(var)
  {
    if (omp_get_thread_num() == 1) {
      var++;
    }
  }

  var++;

  fprintf(stderr, "DONE\n");
  int error = (var != 2);
  return error;
}
