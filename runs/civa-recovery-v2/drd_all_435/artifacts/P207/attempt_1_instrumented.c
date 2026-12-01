#include "drace_c.h"
#include <omp.h>
#include <assert.h>
#include <stdio.h>
int main() {
  int i, j;
  int *ptr_i, *ptr_j;
  i = 1;
  j = 2;
  ptr_i = &i;
  ptr_j = &j;
#pragma omp parallel private(i) firstprivate(j)
  { //phase id:0
    i = 3; //phase id:0
    j = j + 2; //phase id:0
    drace_read(&ptr_i, omp_get_thread_num(), 0, 14);
    drace_read(ptr_i, omp_get_thread_num(), 0, 14);
    drace_read(&ptr_j, omp_get_thread_num(), 0, 14);
    drace_read(ptr_j, omp_get_thread_num(), 0, 14);
    assert(*ptr_i == 1 && *ptr_j == 2); //phase id:0
  } //phase id:0
  assert(i == 1 && j == 2);
  return 0;
}
