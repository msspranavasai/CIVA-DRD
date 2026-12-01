#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main(void) {
  omp_display_affinity(NULL);
#pragma omp parallel num_threads(omp_get_num_procs())
  { //phase id:0
    if (omp_get_thread_num() == 0) { //phase id:0
      printf("1st Parallel Region -- Affinity Reported \n"); //phase id:0
    } //phase id:0
  } //phase id:0
#pragma omp parallel num_threads(omp_get_num_procs())
  { //phase id:1
    if (omp_get_thread_num() == 0) { //phase id:1
      printf("%s%s\n", "Same Affinity as in Previous Parallel Region", //phase id:1
             " -- no Affinity Reported\n"); //phase id:1
    } //phase id:1
  } //phase id:1
#pragma omp parallel num_threads(omp_get_num_procs() / 2)
  { //phase id:2
    if (omp_get_thread_num() == 0) { //phase id:2
      printf("Report Affinity for using 1/2 of max threads.\n"); //phase id:2
    } //phase id:2
  } //phase id:2
  return 0;
}
