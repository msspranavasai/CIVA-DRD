// EXPECT: NO RACE — each thread writes its own a[i]
#include <omp.h>
#include "drace_c.h"

int a[8];

int main() {
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        drace_write(&a[t], t, 1, 11);
        a[t] = t;
    }
    return 0;
}

