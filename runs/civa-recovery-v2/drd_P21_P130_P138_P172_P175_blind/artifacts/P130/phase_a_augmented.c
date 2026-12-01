#include <stdio.h>
#include <omp.h>

#define NT 16
#define N 100

int main() {
  int a[N];
  int b[N];
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < N; i++) {
    b[i] = i;
  }

#pragma omp target thread_limit(NT) map(to : count1, count2) map(a) map(to : b)
#pragma omp metadirective when(                                                \
        device = {kind(nohost)} : parallel num_threads(NT) safesync)           \
    otherwise(parallel num_threads(NT))
  { //phase id:0
    int t, u; //phase id:0
#pragma omp atomic capture
    t = count1++; //phase id:0
    do { //phase id:0
#pragma omp atomic read acquire
      u = count2; //phase id:0
    } while (u < t); //phase id:0

    for (int i = 0; i < N; i++) { //phase id:0
      a[i] += b[i]; //phase id:0
    } //phase id:0

#pragma omp atomic release
    count2++; //phase id:0
  } //phase id:0

  for (int i = 0; i < N; i++) {
    if (a[i] != NT * b[i]) {
      printf("\ta[%d] = %d, b[%d] = %d\n", i, a[i], i, b[i]);
      return 1;
    }
  }

  return 0;
}
