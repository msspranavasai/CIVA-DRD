#include <omp.h>
#include <stdio.h>

int counter = 0;

int main() {
    #pragma omp parallel num_threads(4)
    {
        #pragma omp critical
        {
            int v = counter;
            counter = v + 1;
        }
    }
    printf("counter=%d\n", counter);
    return 0;
}

