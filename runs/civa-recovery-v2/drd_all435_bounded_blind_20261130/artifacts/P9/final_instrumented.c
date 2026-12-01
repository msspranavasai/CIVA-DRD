#include "drace_c.h"
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
int main() {
  int res;
  res = omp_in_explicit_task();
  if (res) {
    printf("error: omp_in_explicit_task: serial1 returned %d\n", res);
    return 1;
  }
#pragma omp parallel num_threads(2)
  { //phase id:0
    int r = omp_in_explicit_task(); //phase id:0
    if (r) { //phase id:0
      printf("error: omp_in_explicit_task: par #%d returned %d\n", //phase id:0
             omp_get_thread_num(), r); //phase id:0
      exit(1); //phase id:0
    } //phase id:0
#pragma omp task
    { //phase id:0
      int r = omp_in_explicit_task(); //phase id:0
      if (!r) { //phase id:0
        printf("error: omp_in_explicit_task: task1 #%d returned %d\n", //phase id:0
               omp_get_thread_num(), r); //phase id:0
        exit(1); //phase id:0
      } //phase id:0
    } //phase id:0
#pragma omp task
    { //phase id:0
      int r = omp_in_explicit_task(); //phase id:0
      if (!r) { //phase id:0
        printf("error: omp_in_explicit_task: task2 #%d returned %d\n", //phase id:0
               omp_get_thread_num(), r); //phase id:0
        exit(1); //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  res = omp_in_explicit_task();
  if (res) {
    printf("error: omp_in_explicit_task: serial2 returned %d\n", res);
    return 1;
  }
  printf("passed\n");
  return 0;
}
