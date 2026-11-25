// EXPECT: RACE — reads a[i-1] WITHOUT depend(sink), only posts source
#include <omp.h>
#include "drace_c.h"

int a[16];

int main() {
    #pragma omp parallel for ordered(1) num_threads(4)
    for (int i = 1; i < 16; i++) {
        int t = omp_get_thread_num();
        drace_read(&a[i - 1], t, 1, 11);
        int prev = a[i - 1];
        drace_write(&a[i], t, 1, 13);
        a[i] = prev + 1;
        #pragma omp ordered depend(source)
    }
    return 0;
}

