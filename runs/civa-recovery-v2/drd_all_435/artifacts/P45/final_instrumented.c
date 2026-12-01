#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int array_sum(int n, int *v) { //phase id:1
  int i; //phase id:1
  int res = 0; //phase id:1
#pragma omp taskgroup task_reduction(+ : res)
  { //phase id:1
    if (n > 0) { //phase id:1
#pragma omp task in_reduction(+ : res)
      {
        drace_read(&v[0], omp_get_thread_num(), 1, 9);
        res = res + v[0]; //phase id:1
      }
#pragma omp taskloop in_reduction(+ : res) nogroup
      for (i = 1; i < n; ++i) { //phase id:1
        drace_read(&v[i], omp_get_thread_num(), 1, 12);
        res += v[i]; //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
  return res; //phase id:1
} //phase id:1
int main() {
  int n = 10;
  int v[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
#pragma omp parallel
#pragma omp single
  { //phase id:1
    drace_read(&n, omp_get_thread_num(), 1, 24);
    drace_read(&v, omp_get_thread_num(), 1, 24);
    int res = array_sum(n, v); //phase id:1
    printf("The result is %d\n", res); //phase id:1
  } //phase id:1
  return 0;
}
