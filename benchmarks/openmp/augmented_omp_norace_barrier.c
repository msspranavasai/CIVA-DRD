#include <omp.h>
#include <stdio.h>

int buf[4];
int out[4];

int main() {
    #pragma omp parallel num_threads(4)
    { //phase id:1
        int t = omp_get_thread_num(); //phase id:1
        buf[t] = t + 10; //phase id:1
        #pragma omp barrier
        out[t] = buf[(t + 1) % 4]; //phase id:2
    } //phase id:2
    printf("out[0]=%d\n", out[0]);
    return 0;
}

