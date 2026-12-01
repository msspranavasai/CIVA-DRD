#include "drace_c.h"
#include <stdio.h>
#define N 1024
int x[N][N];
int y[N], z[N];
void foo() { //phase id:0
#pragma omp loop bind(teams)
  for (int i = 0; i < N; i++) { //phase id:0
#pragma omp loop
    for (int j = 0; j < N; j++) { //phase id:0
      drace_read(&y[i], drace_tid(), 0, 10);
      drace_read(&z[i], drace_tid(), 0, 10);
      drace_read(&x[i][j], drace_tid(), 0, 10);
      drace_write(&x[i][j], drace_tid(), 0, 10);
      x[i][j] += y[i] * z[i]; //phase id:0
    } //phase id:0
  } //phase id:0
} //phase id:0
int main() {
  int error = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      x[i][j] = 0;
    }
  }
  for (int i = 0; i < N; i++) {
    y[i] = i;
    z[i] = i + 1;
  }
#pragma omp teams num_teams(4)
  { //phase id:0
    foo(); //phase id:0
  } //phase id:0
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (x[i][j] != i * (i + 1)) {
        error++;
      }
    }
  }
  if (error) {
    printf("FAILED\n");
    return 1;
  }
  printf("PASSED\n");
  return 0;
}
