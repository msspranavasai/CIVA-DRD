#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#define NT 4
int main() {
  int section_count = 0;
  omp_set_dynamic(0);
  omp_set_num_threads(NT);
#pragma omp parallel
#pragma omp sections
  { //phase id:1
#pragma omp section
    { //phase id:1
      drace_read(&section_count, omp_get_thread_num(), 1, 13);
      drace_write(&section_count, omp_get_thread_num(), 1, 13);
      section_count++; //phase id:1
      drace_read(&section_count, omp_get_thread_num(), 1, 14);
      printf("section_count %d\n", section_count); //phase id:1
    } //phase id:1
#pragma omp section
    { //phase id:1
      drace_read(&section_count, omp_get_thread_num(), 1, 18);
      drace_write(&section_count, omp_get_thread_num(), 1, 18);
      section_count++; //phase id:1
      drace_read(&section_count, omp_get_thread_num(), 1, 19);
      printf("section_count %d\n", section_count); //phase id:1
    } //phase id:1
  } //phase id:1
  return 0;
}
