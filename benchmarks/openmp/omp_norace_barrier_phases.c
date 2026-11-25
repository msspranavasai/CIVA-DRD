#include <omp.h>
#include <stdio.h>

int buf[4];
int out[4];

int main() {
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        buf[t] = t + 10;
        #pragma omp barrier
        out[t] = buf[(t + 1) % 4];
    }
    printf("out[0]=%d\n", out[0]);
    return 0;
}

