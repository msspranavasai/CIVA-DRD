#include <stdio.h>

int main() {
  int a = 1, d = 1;

#pragma omp parallel masked num_threads(5)
  { //phase id:0
#pragma omp task
    { //phase id:0
      printf("T1\n"); //phase id:0
    } //phase id:0

#pragma omp task depend(out : a)
    { //phase id:0
      a++; //phase id:0
      printf("T2 a=%i\n", a); //phase id:0
    } //phase id:0

#pragma omp task depend(out : d)
    { //phase id:0
      d++; //phase id:0
      printf("T3 d=%i\n", d); //phase id:0
    } //phase id:0

#pragma omp task depend(inout : a)
    { //phase id:0
      a++; //phase id:0
      d++; //phase id:0
      printf("T4 a=%i d=%i\n", a, d); //phase id:0
    } //phase id:0

#pragma omp task
    { //phase id:0
      printf("T5\n"); //phase id:0
    } //phase id:0

#pragma omp task depend(in : a, d)
    { //phase id:0
      a++; //phase id:0
      d++; //phase id:0
      printf("T6 a=%i d=%i\n", a, d); //phase id:0
    } //phase id:0
  } //phase id:0
}
