#include "drace_c.h"
#include <stdio.h>
void work(int k) { //phase id:0
#pragma omp ordered
  printf(" %d\n", k); //phase id:0
} //phase id:0
void ordered_example(int lb, int ub, int stride) {
  int i;
#pragma omp parallel for ordered schedule(dynamic)
  for (i = lb; i < ub; i += stride) { //phase id:0
    work(i); //phase id:0
  } //phase id:0
}
int main() {
  ordered_example(0, 100, 5);
  return 0;
}
