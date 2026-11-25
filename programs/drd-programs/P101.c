#include <stdio.h>

int main() {
  int a = 1, d = 1;

#pragma omp parallel masked num_threads(5)
  {
#pragma omp task
    {
      printf("T1\n");
    }

#pragma omp task depend(out : a)
    {
      a++;
      printf("T2 a=%i\n", a);
    }

#pragma omp task depend(out : d)
    {
      d++;
      printf("T3 d=%i\n", d);
    }

#pragma omp task depend(inout : a)
    {
      a++;
      d++;
      printf("T4 a=%i d=%i\n", a, d);
    }

#pragma omp task
    {
      printf("T5\n");
    }

#pragma omp task depend(in : a, d)
    {
      a++;
      d++;
      printf("T6 a=%i d=%i\n", a, d);
    }
  }
}
