#include <stdio.h>
#include <omp.h>

int main() {

#pragma omp parallel num_threads(1)
  {
#pragma omp parallel
    printf("Hello World from thread %d\n", omp_get_thread_num());
  }

  printf("omp_num_threads: %d\n", omp_get_max_threads());

#pragma omp parallel
  {
#pragma omp master
#pragma omp task default(none)
    { printf("%d is executing this task\n", omp_get_thread_num()); }
  }

  printf("pass\n");
  return 0;
}
