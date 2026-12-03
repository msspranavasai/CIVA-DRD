// EXPECT: NO RACE — doacross depend(sink: i-1) orders iteration i after i-1
#include <omp.h>
#include "drace_c.h"

int a[16];

int main() {
    a[0] = 1;
    #pragma omp parallel for ordered(1) num_threads(4)
    for (int i = 1; i < 16; i++) {
        int t = omp_get_thread_num();
        #pragma omp ordered depend(sink: i - 1)
        drace_read(&a[i - 1], t, 1, 13);
        int prev = a[i - 1];
        drace_write(&a[i], t, 1, 15);
        a[i] = prev + 1;
        #pragma omp ordered depend(source)
    }
    return 0;
}

