#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#define NT 4
#define thrd_no omp_get_thread_num
int main() {
#pragma omp parallel for num_threads(NT)
  for (int i = 0; i < NT; i++) { //phase id:0
    printf("thrd no %d\n", thrd_no()); //phase id:0
  } //phase id:0
#pragma omp parallel for num_threads(NT)
  for (int i = 0; i < NT; i++) { //phase id:1
    printf("thrd no %d\n", thrd_no()); //phase id:1
  } //phase id:1
#pragma omp parallel num_threads(NT)
#pragma omp for
  for (int i = 0; i < NT; i++) { //phase id:3
    printf("thrd no %d\n", thrd_no()); //phase id:3
  } //phase id:3
#pragma omp parallel num_threads(NT)
  { //phase id:4
    int no = thrd_no(); //phase id:4
    if (no % 2) { //phase id:4
      printf("thrd no %d is Odd \n", no); //phase id:4
    } else { //phase id:4
      printf("thrd no %d is Even\n", no); //phase id:4
    } //phase id:4
#pragma omp for
    for (int i = 0; i < NT; i++) { //phase id:5
      printf("thrd no %d\n", thrd_no()); //phase id:5
    } //phase id:5
  } //phase id:5
}
