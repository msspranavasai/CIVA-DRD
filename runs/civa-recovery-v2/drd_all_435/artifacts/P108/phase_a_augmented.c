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
      section_count++; //phase id:1

      printf("section_count %d\n", section_count); //phase id:1
    } //phase id:1
#pragma omp section
    { //phase id:1
      section_count++; //phase id:1

      printf("section_count %d\n", section_count); //phase id:1
    } //phase id:1
  } //phase id:1
  return 0;
}
