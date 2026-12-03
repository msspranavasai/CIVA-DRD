#include "drace_c.h"
#include <assert.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define NTIMES 2
void test_tasks() { //phase id:0
  for (int i = 0; i < 100; ++i) //phase id:0
#pragma omp task
  { //phase id:0
    int tid = omp_get_thread_num(); //phase id:0
  } //phase id:0
} //phase id:0
void test_base(int nthreads) {
#ifdef VERBOSE
#pragma omp master
  printf("    test_base(%d)\n", nthreads);
#endif
#pragma omp parallel num_threads(nthreads)
  { //phase id:0
    test_tasks(); //phase id:0
  } //phase id:0
}
void test_nest(int first, int second) {
#ifdef VERBOSE
#pragma omp master
  printf("   test_nest(%d, %d)\n", first, second);
#endif
#pragma omp parallel num_threads(first)
  {
    for (int i = 0; i < 100; ++i)
#pragma omp task
    {
      int tid = omp_get_thread_num();
    }
    test_base(second);
  }
}
template <typename... Args>
void run_ntimes(int n, void (*func)(Args...), Args... args) {
  for (int i = 0; i < n; ++i) {
    func(args...);
  }
}
int main() {
  omp_set_max_active_levels(5);
  for (int i = 0; i < 100; ++i) {
    run_ntimes(NTIMES, test_nest, 4, 3);
    run_ntimes(NTIMES, test_nest, 2, 1);
  }
  printf("PASS\n");
  return EXIT_SUCCESS;
}
