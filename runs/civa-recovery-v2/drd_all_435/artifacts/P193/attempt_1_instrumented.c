#include "drace_c.h"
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
    drace_atomic_read(&err, omp_get_thread_num(), 1, 22);
    drace_atomic_write(&err, omp_get_thread_num(), 1, 22);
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
  { //phase id:0
    omp_sched_t n_outer_set, n_outer_get; //phase id:0
    int c_outer; //phase id:0
    int tid = omp_get_thread_num(); //phase id:0
    n_outer_set = //phase id:0
        sched_append_modifiers((omp_sched_t)(tid + 1), omp_sched_monotonic); //phase id:0
    omp_set_schedule(n_outer_set, tid); //phase id:0
#pragma omp for
    for (i = 0; i < 100; ++i) {
      drace_read(&global, omp_get_thread_num(), 1, 50);
      drace_write(&global, omp_get_thread_num(), 1, 50);
      global++;
    }
#pragma omp parallel num_threads(3) private(i) shared(n_outer_set)
    { //phase id:1
      omp_sched_t n_inner_set, n_inner_get; //phase id:1
      int c_inner_set, c_inner_get; //phase id:1
      int tid = omp_get_thread_num(); //phase id:1
      n_inner_set = (omp_sched_t)(tid + 1); //phase id:1
      c_inner_set = (int)(n_outer_set) * 10 + (int)n_inner_set; //phase id:1
      n_inner_set = sched_append_modifiers(n_inner_set, omp_sched_monotonic); //phase id:1
      omp_set_schedule(n_inner_set, c_inner_set); //phase id:1
#pragma omp for
      for (i = 0; i < 100; ++i) { //phase id:2
        drace_atomic_read(&global, omp_get_thread_num(), 2, 64);
        drace_atomic_write(&global, omp_get_thread_num(), 2, 64);
#pragma omp atomic
        global++; //phase id:2
      } //phase id:2
#pragma omp barrier
      omp_get_schedule(&n_inner_get, &c_inner_get); //phase id:3
#ifdef DEBUG
      printf("inner parallel: o_th %d, i_th %d, (%d, %d)\n", n_outer_set - 1, //phase id:3
             tid, n_inner_get, c_inner_get); //phase id:3
#endif
      check_schedule("inner", n_inner_set, c_inner_set, n_inner_get, //phase id:3
                     c_inner_get); //phase id:3
    } //phase id:3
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
