#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int f(int);
int g(int);
int main() {
  int sum1 = 0, sum2 = 0;
  const int n = 100;
#pragma omp target data map(sum1, sum2)
  {
#pragma omp target teams distribute reduction(+ : sum1)
    for (int i = 0; i < n; i++) { //phase id:1
      sum1 += f(i); //phase id:1
    } //phase id:1
#pragma omp target teams distribute map(sum1) reduction(+ : sum2)
    for (int i = 0; i < n; i++) { //phase id:3
      drace_read(&sum1, omp_get_thread_num(), 3, 15);
      sum2 += g(i) * sum1; //phase id:3
    } //phase id:3
  }
  printf("sum1 = %d, sum2 = %d\n", sum1, sum2);
  return 0;
}
int f(int res) { return res * 2; }
int g(int res) { return res * 3; }
