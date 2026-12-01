#include "drace_c.h"
#include <assert.h>
int A[2][2] = {1, 2, 3, 4};
void f(int n, int B[n][n], int C[]) {
  int D[2][2] = {1, 2, 3, 4};
  int E[n][n];
  assert(n >= 2);
  E[1][1] = 4;
#pragma omp parallel firstprivate(B, C, D, E)
  { //phase id:0
    assert(sizeof(B) == sizeof(int (*)[n])); //phase id:0
    assert(sizeof(C) == sizeof(int *)); //phase id:0
    assert(sizeof(D) == 4 * sizeof(int)); //phase id:0
    assert(sizeof(E) == n * n * sizeof(int)); //phase id:0
    assert(&B[1][1] == &A[1][1]); //phase id:0
    assert(&C[3] == &A[1][1]); //phase id:0
    assert(D[1][1] == 4); //phase id:0
    assert(E[1][1] == 4); //phase id:0
  } //phase id:0
}
int main() {
  f(2, A, A[0]);
  return 0;
}
