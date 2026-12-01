#include <stdio.h>
int main() {
  int j, k, jlast, klast;
#pragma omp parallel
  { //phase id:0
#pragma omp for collapse(2)
    for (k = 1; k <= 2; k++) { //phase id:1
      for (j = 1; j <= 3; j++) { //phase id:1
        jlast = j; //phase id:1
        klast = k; //phase id:1
      } //phase id:1
    } //phase id:1
#pragma omp single
    printf("%d %d\n", klast, jlast); //phase id:2
  } //phase id:2
}
