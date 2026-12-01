#include "drace_c.h"
#include <stdio.h>
#include <stdlib.h>
int a = 0, b = 1;
int main(int argc, char **argv) {
#pragma omp parallel
  { //phase id:0
#pragma omp single
    { //phase id:1
      int i; //phase id:1
      for (i = 1; i <= 5; ++i) { //phase id:1
#pragma omp task
        { //phase id:1
          drace_read(&a, drace_tid(), 1, 13);
          drace_write(&a, drace_tid(), 1, 13);
          a += i; //phase id:1
          drace_read(&b, drace_tid(), 1, 14);
          drace_write(&b, drace_tid(), 1, 14);
          b *= i; //phase id:1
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
