#include "drace_c.h"
#include <stdio.h>
#include <stdlib.h>
int a = 0, b = 1;
int main(int argc, char **argv) {
#pragma omp parallel
  { //phase id:0
#pragma omp sections reduction(task, + : a) reduction(task, * : b)
    { //phase id:0
#pragma omp section
      { //phase id:0
#pragma omp task in_reduction(+ : a) in_reduction(* : b)
        { //phase id:0
          a += 1; //phase id:0
          b *= 1; //phase id:0
        } //phase id:0
      } //phase id:0
#pragma omp section
      { //phase id:0
#pragma omp task in_reduction(+ : a) in_reduction(* : b)
        { //phase id:0
          a += 2; //phase id:0
          b *= 2; //phase id:0
        } //phase id:0
      } //phase id:0
#pragma omp section
      { //phase id:0
#pragma omp task in_reduction(+ : a) in_reduction(* : b)
        { //phase id:0
          a += 3; //phase id:0
          b *= 3; //phase id:0
        } //phase id:0
      } //phase id:0
#pragma omp section
      { //phase id:0
#pragma omp task in_reduction(+ : a) in_reduction(* : b)
        { //phase id:0
          a += 4; //phase id:0
          b *= 4; //phase id:0
        } //phase id:0
      } //phase id:0
#pragma omp section
      { //phase id:1
#pragma omp task in_reduction(+ : a) in_reduction(* : b)
        { //phase id:1
          a += 5; //phase id:1
          b *= 5; //phase id:1
        } //phase id:1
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
