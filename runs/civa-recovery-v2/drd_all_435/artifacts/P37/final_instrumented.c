#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main(void) {
  omp_set_nested(1);
  omp_set_max_active_levels(8);
  omp_set_dynamic(0);
  omp_set_num_threads(2);
#pragma omp parallel
  {
    omp_set_num_threads(3);
#pragma omp parallel
    { //phase id:0
      omp_set_num_threads(4); //phase id:0
#pragma omp single
      { //phase id:1
        printf("Inner: max_act_lev=%d, num_thds=%d, max_thds=%d\n", //phase id:1
               omp_get_max_active_levels(), omp_get_num_threads(), //phase id:1
               omp_get_max_threads()); //phase id:1
      } //phase id:1
    } //phase id:1
#pragma omp barrier
#pragma omp single
    {
      printf("Outer: max_act_lev=%d, num_thds=%d, max_thds=%d\n",
             omp_get_max_active_levels(), omp_get_num_threads(),
             omp_get_max_threads());
    }
  }
  return 0;
}
