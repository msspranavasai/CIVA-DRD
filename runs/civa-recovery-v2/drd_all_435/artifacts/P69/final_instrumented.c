#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main(int argc, char *argv[]) {
  int var = 0;
#pragma omp parallel num_threads(5)
  { //phase id:0
    drace_write(&var, omp_get_thread_num(), 0, 7);
    var = 1; //phase id:0
  } //phase id:0
  fprintf(stderr, "DONE\n");
  int error = (var != 5);
  return error;
}
