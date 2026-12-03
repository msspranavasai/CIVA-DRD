// EXPECT: NO RACE — #pragma omp barrier separates write phase (1) from read phase (2)
#include <omp.h>
#include "drace_c.h"

int a[4];

int main() {
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        drace_write(&a[t], t, 1, 11);
        a[t] = t;
        #pragma omp barrier
        drace_read(&a[(t + 1) % 4], t, 2, 14);
        int v = a[(t + 1) % 4];
        (void)v;
    }
    return 0;
}

