// EXPECT: NO RACE — #pragma omp atomic update
#include <omp.h>
#include "drace_c.h"

int s = 0;

int main() {
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        drace_atomic_read(&s, t, 1, 12);
        drace_atomic_write(&s, t, 1, 12);
        #pragma omp atomic
        s++;
    }
    return 0;
}

