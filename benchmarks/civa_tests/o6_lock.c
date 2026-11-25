// EXPECT: NO RACE — omp_set_lock / omp_unset_lock protects s
#include <omp.h>
#include "drace_c.h"

int s = 0;
omp_lock_t lk;

int main() {
    omp_init_lock(&lk);
    #pragma omp parallel num_threads(4)
    {
        int t = omp_get_thread_num();
        omp_set_lock(&lk);
        drace_read(&s, t, 1, 14);
        int v = s;
        drace_write(&s, t, 1, 16);
        s = v + 1;
        omp_unset_lock(&lk);
    }
    omp_destroy_lock(&lk);
    return 0;
}

