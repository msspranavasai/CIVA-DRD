#include <omp.h>
#include <stdio.h>

#define NUM_THREADS 2

int main(int argc, char *argv[]) {
  int var = 0;
  int i;

#pragma omp parallel for ordered num_threads(NUM_THREADS) shared(var)
  for (i = 0; i < NUM_THREADS; i++) { //phase id:0
#pragma omp ordered
    { //phase id:0
      var++; //phase id:0
    } //phase id:0
  } //phase id:0

  fprintf(stderr, "DONE\n");
  int error = (var != 2);
  return error;
}
