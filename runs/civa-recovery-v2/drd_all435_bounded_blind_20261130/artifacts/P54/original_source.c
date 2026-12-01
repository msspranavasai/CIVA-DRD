#include <omp.h>
#include <stdio.h>
#define NT 4
#define thrd_no omp_get_thread_num

int main() {
#pragma omp parallel for num_threads(NT)
  for (int i = 0; i < NT; i++)
    printf("thrd no %d\n", thrd_no());

#pragma omp parallel for num_threads(NT)
  for (int i = 0; i < NT; i++)
    printf("thrd no %d\n", thrd_no());

#pragma omp parallel num_threads(NT)
#pragma omp for
  for (int i = 0; i < NT; i++)
    printf("thrd no %d\n", thrd_no());

#pragma omp parallel num_threads(NT)
  {
    int no = thrd_no();
    if (no % 2) {
      printf("thrd no %d is Odd \n", no);
    } else {
      printf("thrd no %d is Even\n", no);
    }

#pragma omp for
    for (int i = 0; i < NT; i++)
      printf("thrd no %d\n", thrd_no());
  }
}
