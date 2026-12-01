#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main(void) {
  int N = 100, M = 10;
  int i, x;
  x = 0;
#pragma omp parallel num_threads(M) reduction(task, + : x)
  { //phase id:0
    x++; //phase id:0
#pragma omp single
    { //phase id:1
      drace_read(&N, omp_get_thread_num(), 1, 10);
      for (i = 0; i < N; i++) //phase id:1
#pragma omp task in_reduction(+ : x)
        x++; //phase id:1
    } //phase id:1
  } //phase id:1
  printf("x=%d  =M+N\n", x);
  x = 0;
#pragma omp parallel for num_threads(M) reduction(task, + : x)
  for (i = 0; i < N; i++) { //phase id:2
    drace_read(&N, omp_get_thread_num(), 2, 17);
    x++; //phase id:2
    if (i % 2 == 0) { //phase id:2
#pragma omp task in_reduction(+ : x)
      x--; //phase id:2
    } //phase id:2
  } //phase id:2
  printf("x=%d  =N-N/2\n", x);
  return 0;
}
