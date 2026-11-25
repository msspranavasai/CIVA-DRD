#include <omp.h>
#include <stdio.h>

int arr[8];

int main() {
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        arr[t] = t * 2;
    }
    printf("arr[0]=%d\n", arr[0]);
    return 0;
}

