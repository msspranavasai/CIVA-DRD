#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main(int argc, char *argv[]) {
  int var = 0;
#pragma omp parallel num_threads(2) shared(var)
  { //phase id:0
    if (omp_get_thread_num() == 0) { //phase id:0
      drace_read(&var, omp_get_thread_num(), 0, 8);
      drace_write(&var, omp_get_thread_num(), 0, 8);
      var++; //phase id:0
    } //phase id:0
#pragma omp barrier
    if (omp_get_thread_num() == 1) { //phase id:1
      drace_read(&var, omp_get_thread_num(), 1, 12);
      drace_write(&var, omp_get_thread_num(), 1, 12);
      var++; //phase id:1
    } //phase id:1
  } //phase id:1
  fprintf(stderr, "DONE\n");
  int error = (var != 2);
  return error;
}
