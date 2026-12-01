#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int array_sum(int n, int *v) { //phase id:1
  int i; //phase id:1
  int res = 0; //phase id:1
#pragma omp taskloop reduction(+ : res)
  for (i = 0; i < n; ++i) { //phase id:1
    drace_read(&v[i], omp_get_thread_num(), 1, 7);
    res += v[i]; //phase id:1
  } //phase id:1
  return res; //phase id:1
} //phase id:1
int main(int argc, char *argv[]) {
  int n = 10;
  int v[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
#pragma omp parallel
#pragma omp single
  { //phase id:1
    drace_read(&n, omp_get_thread_num(), 1, 17);
    drace_read(&v, omp_get_thread_num(), 1, 17);
    int res = array_sum(n, v); //phase id:1
    printf("The result is %d\n", res); //phase id:1
  } //phase id:1
  return 0;
}
