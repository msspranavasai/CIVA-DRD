#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
int a;
void inc_a() { //phase id:0
#pragma omp task
  { //phase id:0
    drace_read(&a, omp_get_thread_num(), 0, 8);
    drace_write(&a, omp_get_thread_num(), 0, 8);
    a++; //phase id:0
  } //phase id:0
} //phase id:0
int main() {
  int n;
  int nth_outer;
  omp_set_max_active_levels(2);
  omp_set_dynamic(0);
  for (n = 0; n < 200; ++n) {
    a = 0;
#pragma omp parallel num_threads(8)
    {
      if (omp_get_thread_num() == 0) {
        nth_outer = omp_get_num_threads();
      }
#pragma omp parallel num_threads(2)
      { //phase id:0
        int i; //phase id:0
#pragma omp master
        for (i = 0; i < 50; ++i) { //phase id:0
          inc_a(); //phase id:0
        } //phase id:0
      } //phase id:0
    }
    if (a != nth_outer * 50) {
      fprintf(stderr, "error: a (%d) != %d\n", a, nth_outer * 50);
      return EXIT_FAILURE;
    }
  }
  return EXIT_SUCCESS;
}
