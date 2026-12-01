#include <stdio.h>
#ifndef __INTEL_COMPILER
#define _OMPIMP
#endif

#define NO_MODIFIERS ((omp_sched_t)0)

#include "omp.h"

int global = 0;
int err = 0;

omp_sched_t sched_append_modifiers(omp_sched_t sched, omp_sched_t modifiers) {
  return (omp_sched_t)((int)sched | (int)modifiers);
}

omp_sched_t sched_without_modifiers(omp_sched_t sched) {
  return (omp_sched_t)((int)sched & ~((int)omp_sched_monotonic));
}

int sched_has_modifiers(omp_sched_t sched, omp_sched_t modifiers) {
  return (((int)sched & ((int)omp_sched_monotonic)) > 0);
}

void check_schedule(const char *extra, const omp_sched_t sched, int chunk,
                    omp_sched_t hope_sched, int hope_chunk) {

  if (sched != hope_sched || chunk != hope_chunk) {
#pragma omp atomic
    ++err;
    printf("Error: %s: schedule: (%d, %d) is not equal to (%d, %d)\n", extra,
           (int)hope_sched, hope_chunk, (int)sched, chunk);
  }
}

int main() {
  int i;
  int chunk;
  omp_sched_t sched0;

  omp_set_dynamic(0);
  omp_set_nested(1);

  omp_get_schedule(&sched0, &chunk);
#ifdef DEBUG
  printf("initial: (%d, %d)\n", sched0, chunk);
#endif
  check_schedule("initial", omp_sched_static, 0, sched0, chunk);

  omp_set_schedule(
      sched_append_modifiers(omp_sched_dynamic, omp_sched_monotonic), 3);

#pragma omp parallel num_threads(3) private(i)
  {
    omp_sched_t n_outer_set, n_outer_get;
    int c_outer;
    int tid = omp_get_thread_num();

    n_outer_set =
        sched_append_modifiers((omp_sched_t)(tid + 1), omp_sched_monotonic);

    omp_set_schedule(n_outer_set, tid);

#pragma omp for
    for (i = 0; i < 100; ++i) {

      global++;
    }

#pragma omp parallel num_threads(3) private(i) shared(n_outer_set)
    {
      omp_sched_t n_inner_set, n_inner_get;
      int c_inner_set, c_inner_get;
      int tid = omp_get_thread_num();

      n_inner_set = (omp_sched_t)(tid + 1);
      c_inner_set = (int)(n_outer_set) * 10 + (int)n_inner_set;
      n_inner_set = sched_append_modifiers(n_inner_set, omp_sched_monotonic);

      omp_set_schedule(n_inner_set, c_inner_set);

#pragma omp for
      for (i = 0; i < 100; ++i) {
#pragma omp atomic
        global++;
      }

#pragma omp barrier
      omp_get_schedule(&n_inner_get, &c_inner_get);
#ifdef DEBUG
      printf("inner parallel: o_th %d, i_th %d, (%d, %d)\n", n_outer_set - 1,
             tid, n_inner_get, c_inner_get);
#endif
      check_schedule("inner", n_inner_set, c_inner_set, n_inner_get,
                     c_inner_get);
    }

    omp_get_schedule(&n_outer_get, &c_outer);
#ifdef DEBUG
    printf("outer parallel: thread %d, (%d, %d)\n", tid, n_outer_get, c_outer);
#endif
    check_schedule("outer", n_outer_set, tid, n_outer_get, c_outer);
  }

  omp_get_schedule(&sched0, &chunk);
#ifdef DEBUG
  printf("after parallels: (%d, %d)\n", sched0, chunk);
#endif
  check_schedule("after parallels",
                 sched_append_modifiers(omp_sched_dynamic, omp_sched_monotonic),
                 3, sched0, chunk);

  if (err > 0) {
    printf("Failed\n");
    return 1;
  }
  printf("Passed\n");
  return 0;
}
