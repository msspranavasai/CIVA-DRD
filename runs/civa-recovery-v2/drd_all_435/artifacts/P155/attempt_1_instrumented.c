#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main(void) {
  omp_set_nested(1);
  omp_set_dynamic(0);
#pragma omp parallel
  {
#pragma omp parallel
    { //phase id:0
#pragma omp single
      { //phase id:1
        printf("Inner: num_thds=%d\n", omp_get_num_threads()); //phase id:1
      } //phase id:1
    } //phase id:1
#pragma omp barrier
    omp_set_nested(0);
#pragma omp parallel
    { //phase id:2
#pragma omp single
      { //phase id:3
        printf("Inner: num_thds=%d\n", omp_get_num_threads()); //phase id:3
      } //phase id:3
    } //phase id:4
#pragma omp barrier
#pragma omp single
    {
      printf("Outer: num_thds=%d\n", omp_get_num_threads());
    }
  }
  return 0;
}
