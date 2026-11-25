#include <omp.h>
#include <stdio.h>

int shared_task_val = 0;

int main() {
    #pragma omp parallel num_threads(4)
    {
        #pragma omp single
        {
            #pragma omp task
            {
                shared_task_val = 1;
            }
            #pragma omp task
            {
                shared_task_val = 2;
            }
        }
    }
    printf("val=%d\n", shared_task_val);
    return 0;
}

