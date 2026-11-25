// EXPECT: NO RACE — #pragma omp critical protects s
#include <omp.h>
#include "drace_c.h"

int s = 0;

int main() {
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        #pragma omp critical
        {
            drace_read(&s, t, 1, 13);
            int v = s;
            drace_write(&s, t, 1, 15);
            s = v + 1;
        }
    }
    return 0;
}

