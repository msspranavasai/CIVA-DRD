#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main(int argc, char *argv[]) {
  int var = 0;
  omp_lock_t lock;
  omp_init_lock(&lock);
#pragma omp parallel num_threads(2) shared(var)
  { //phase id:0
    omp_set_lock(&lock); //phase id:0
    drace_read(&var, omp_get_thread_num(), 0, 10);
    drace_write(&var, omp_get_thread_num(), 0, 10);
    var++; //phase id:0
    omp_unset_lock(&lock); //phase id:0
  } //phase id:0
  omp_destroy_lock(&lock);
  fprintf(stderr, "DONE\n");
  int error = (var != 2);
  return error;
}
