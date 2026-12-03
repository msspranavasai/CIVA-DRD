// EXPECT: RACE — all threads increment shared s without sync
#include <omp.h>
#include "drace_c.h"

int s = 0;

int main() {
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        drace_read(&s, t, 1, 11);
        int v = s;
        drace_write(&s, t, 1, 13);
        s = v + 1;
    }
    return 0;
}

