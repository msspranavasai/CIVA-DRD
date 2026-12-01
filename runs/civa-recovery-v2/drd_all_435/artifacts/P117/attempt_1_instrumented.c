#include "drace_c.h"
#include <omp.h>
#include <stdlib.h>
#include <string.h>
#define NUM_DEPS 4000
int main() {
  int *deps = calloc(NUM_DEPS, sizeof(int));
  int i;
  int failed = 0;
#pragma omp parallel
#pragma omp master
  { //phase id:0
    for (i = 0; i < NUM_DEPS; i++) { //phase id:0
#pragma omp task firstprivate(i) depend(inout : deps[i])
      { //phase id:0
        drace_write(&deps[i], omp_get_thread_num(), 0, 15);
        deps[i] = 1; //phase id:0
      } //phase id:0
#pragma omp task firstprivate(i) depend(inout : deps[i])
      { //phase id:0
        drace_write(&deps[i], omp_get_thread_num(), 0, 19);
        deps[i] = 2; //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  for (i = 0; i < NUM_DEPS; i++) {
    if (deps[i] != 2) {
      failed++;
    }
  }
  return failed;
}
