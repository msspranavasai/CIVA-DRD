#include <omp.h>
#include <stdio.h>

int main() {
  int x = 0, y = 0;
#pragma omp parallel num_threads(2)
  { //phase id:0
    int thrd = omp_get_thread_num(); //phase id:0
    if (thrd == 0) { //phase id:0
      x = 10; //phase id:0
#pragma omp flush
#pragma omp atomic write
      y = 1; //phase id:0
    } else { //phase id:0
      int tmp = 0; //phase id:0
      while (tmp == 0) { //phase id:0
#pragma omp atomic read
        tmp = y; //phase id:0
      } //phase id:0
#pragma omp flush
      printf("x = %d\n", x); //phase id:0
    } //phase id:0
  } //phase id:0
  return 0;
}
