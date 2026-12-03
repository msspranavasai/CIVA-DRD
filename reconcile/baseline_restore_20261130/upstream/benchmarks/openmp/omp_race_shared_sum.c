#include <omp.h>
#include <stdio.h>

int shared_sum = 0;

int main() {
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        int local = shared_sum;
        shared_sum = local + t + 1;
    }
    printf("sum=%d\n", shared_sum);
    return 0;
}

