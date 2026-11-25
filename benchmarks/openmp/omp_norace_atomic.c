#include <omp.h>
#include <stdio.h>

int total = 0;

int main() {
    #pragma omp parallel num_threads(4)
    {
        #pragma omp atomic
        total++;
    }
    printf("total=%d\n", total);
    return 0;
}

