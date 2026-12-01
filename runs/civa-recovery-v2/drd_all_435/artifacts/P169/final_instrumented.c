#include "drace_c.h"
#include <stdio.h>
#include <stdlib.h>
int a = 0, b = 1;
int main(int argc, char **argv) {
#pragma omp parallel
  { //phase id:0
    int i; //phase id:0
#pragma omp for reduction(task, + : a) reduction(task, * : b)
    for (i = 1; i <= 5; ++i) { //phase id:1
#pragma omp task in_reduction(+ : a) in_reduction(* : b)
      { //phase id:1
        a += i; //phase id:1
        b *= i; //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
  if (a != 15) {
    fprintf(stderr, "error: a != 15. Instead a = %d\n", a);
    exit(EXIT_FAILURE);
  }
  if (b != 120) {
    fprintf(stderr, "error: b != 120. Instead b = %d\n", b);
    exit(EXIT_FAILURE);
  }
  return EXIT_SUCCESS;
}
