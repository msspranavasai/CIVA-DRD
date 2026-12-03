#include <omp.h>
#include <stdio.h>

int shared_sum = 0;

int main() {
    #pragma omp parallel num_threads(4)
    { //phase id:1
        int t = omp_get_thread_num(); //phase id:1
        int local = shared_sum; //phase id:1
        shared_sum = local + t + 1; //phase id:1
    } //phase id:1
    printf("sum=%d\n", shared_sum);
    return 0;
}

