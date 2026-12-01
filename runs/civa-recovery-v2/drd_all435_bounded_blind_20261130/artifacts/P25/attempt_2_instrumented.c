#include "drace_c.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#ifndef POLYBENCH_H
#define POLYBENCH_H
#include <stdlib.h>
#ifndef POLYBENCH_PADDING_FACTOR
#define POLYBENCH_PADDING_FACTOR 0
#endif
#ifdef POLYBENCH_USE_C99_PROTO
#define POLYBENCH_C99_SELECT(x, y) y
#else
#define POLYBENCH_C99_SELECT(x, y) x
#endif
#ifdef POLYBENCH_USE_SCALAR_LB
#define POLYBENCH_LOOP_BOUND(x, y) x
#else
#define POLYBENCH_LOOP_BOUND(x, y) y
#endif
#ifndef POLYBENCH_STACK_ARRAYS
#define POLYBENCH_ARRAY(x) *x
#define POLYBENCH_FREE_ARRAY(x) free((void *)x);
#define POLYBENCH_DECL_VAR(x) (*x)
#else
#define POLYBENCH_ARRAY(x) x
#define POLYBENCH_FREE_ARRAY(x)
#define POLYBENCH_DECL_VAR(x) x
#endif
#define POLYBENCH_1D(var, dim1, ddim1)                                         \
  var[POLYBENCH_C99_SELECT(dim1, ddim1) + POLYBENCH_PADDING_FACTOR]
#define POLYBENCH_2D(var, dim1, dim2, ddim1, ddim2)                            \
  var[POLYBENCH_C99_SELECT(dim1, ddim1) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim2, ddim2) + POLYBENCH_PADDING_FACTOR]
#define POLYBENCH_3D(var, dim1, dim2, dim3, ddim1, ddim2, ddim3)               \
  var[POLYBENCH_C99_SELECT(dim1, ddim1) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim2, ddim2) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim3, ddim3) + POLYBENCH_PADDING_FACTOR]
#define POLYBENCH_4D(var, dim1, dim2, dim3, dim4, ddim1, ddim2, ddim3, ddim4)  \
  var[POLYBENCH_C99_SELECT(dim1, ddim1) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim2, ddim2) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim3, ddim3) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim4, ddim4) + POLYBENCH_PADDING_FACTOR]
#define POLYBENCH_5D(var, dim1, dim2, dim3, dim4, dim5, ddim1, ddim2, ddim3,   \
                     ddim4, ddim5)                                             \
  var[POLYBENCH_C99_SELECT(dim1, ddim1) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim2, ddim2) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim3, ddim3) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim4, ddim4) + POLYBENCH_PADDING_FACTOR]            \
     [POLYBENCH_C99_SELECT(dim5, ddim5) + POLYBENCH_PADDING_FACTOR]
#define POLYBENCH_ALLOC_1D_ARRAY(n1, type)                                     \
  (type(*)[n1 + POLYBENCH_PADDING_FACTOR])                                     \
      polybench_alloc_data(n1 + POLYBENCH_PADDING_FACTOR, sizeof(type))
#define POLYBENCH_ALLOC_2D_ARRAY(n1, n2, type)                                 \
  (type(*)[n1 + POLYBENCH_PADDING_FACTOR][n2 + POLYBENCH_PADDING_FACTOR])      \
      polybench_alloc_data((n1 + POLYBENCH_PADDING_FACTOR) *                   \
                               (n2 + POLYBENCH_PADDING_FACTOR),                \
                           sizeof(type))
#define POLYBENCH_ALLOC_3D_ARRAY(n1, n2, n3, type)                             \
  (type(*)[n1 + POLYBENCH_PADDING_FACTOR][n2 + POLYBENCH_PADDING_FACTOR]       \
          [n3 + POLYBENCH_PADDING_FACTOR])                                     \
      polybench_alloc_data((n1 + POLYBENCH_PADDING_FACTOR) *                   \
                               (n2 + POLYBENCH_PADDING_FACTOR) *               \
                               (n3 + POLYBENCH_PADDING_FACTOR),                \
                           sizeof(type))
#define POLYBENCH_ALLOC_4D_ARRAY(n1, n2, n3, n4, type)                         \
  (type(*)[n1 + POLYBENCH_PADDING_FACTOR][n2 + POLYBENCH_PADDING_FACTOR]       \
          [n3 + POLYBENCH_PADDING_FACTOR][n4 + POLYBENCH_PADDING_FACTOR])      \
      polybench_alloc_data((n1 + POLYBENCH_PADDING_FACTOR) *                   \
                               (n2 + POLYBENCH_PADDING_FACTOR) *               \
                               (n3 + POLYBENCH_PADDING_FACTOR) *               \
                               (n4 + POLYBENCH_PADDING_FACTOR),                \
                           sizeof(type))
#define POLYBENCH_ALLOC_5D_ARRAY(n1, n2, n3, n4, n5, type)                     \
  (type(*)[n1 + POLYBENCH_PADDING_FACTOR][n2 + POLYBENCH_PADDING_FACTOR]       \
          [n3 + POLYBENCH_PADDING_FACTOR][n4 + POLYBENCH_PADDING_FACTOR]       \
          [n5 + POLYBENCH_PADDING_FACTOR])                                     \
      polybench_alloc_data((n1 + POLYBENCH_PADDING_FACTOR) *                   \
                               (n2 + POLYBENCH_PADDING_FACTOR) *               \
                               (n3 + POLYBENCH_PADDING_FACTOR) *               \
                               (n4 + POLYBENCH_PADDING_FACTOR) *               \
                               (n5 + POLYBENCH_PADDING_FACTOR),                \
                           sizeof(type))
#ifndef POLYBENCH_STACK_ARRAYS
#define POLYBENCH_1D_ARRAY_DECL(var, type, dim1, ddim1)                        \
  type POLYBENCH_1D(POLYBENCH_DECL_VAR(var), dim1, ddim1);                     \
  var = POLYBENCH_ALLOC_1D_ARRAY(POLYBENCH_C99_SELECT(dim1, ddim1), type);
#define POLYBENCH_2D_ARRAY_DECL(var, type, dim1, dim2, ddim1, ddim2)           \
  type POLYBENCH_2D(POLYBENCH_DECL_VAR(var), dim1, dim2, ddim1, ddim2);        \
  var = POLYBENCH_ALLOC_2D_ARRAY(POLYBENCH_C99_SELECT(dim1, ddim1),            \
                                 POLYBENCH_C99_SELECT(dim2, ddim2), type);
#define POLYBENCH_3D_ARRAY_DECL(var, type, dim1, dim2, dim3, ddim1, ddim2,     \
                                ddim3)                                         \
  type POLYBENCH_3D(POLYBENCH_DECL_VAR(var), dim1, dim2, dim3, ddim1, ddim2,   \
                    ddim3);                                                    \
  var = POLYBENCH_ALLOC_3D_ARRAY(POLYBENCH_C99_SELECT(dim1, ddim1),            \
                                 POLYBENCH_C99_SELECT(dim2, ddim2),            \
                                 POLYBENCH_C99_SELECT(dim3, ddim3), type);
#define POLYBENCH_4D_ARRAY_DECL(var, type, dim1, dim2, dim3, dim4, ddim1,      \
                                ddim2, ddim3, ddim4)                           \
  type POLYBENCH_4D(POLYBENCH_DECL_VAR(var), dim1, dim2, , dim3, dim4, ddim1,  \
                    ddim2, ddim3, ddim4);                                      \
  var = POLYBENCH_ALLOC_4D_ARRAY(POLYBENCH_C99_SELECT(dim1, ddim1),            \
                                 POLYBENCH_C99_SELECT(dim2, ddim2),            \
                                 POLYBENCH_C99_SELECT(dim3, ddim3),            \
                                 POLYBENCH_C99_SELECT(dim4, ddim4), type);
#define POLYBENCH_5D_ARRAY_DECL(var, type, dim1, dim2, dim3, dim4, dim5,       \
                                ddim1, ddim2, ddim3, ddim4, ddim5)             \
  type POLYBENCH_5D(POLYBENCH_DECL_VAR(var), dim1, dim2, dim3, dim4, dim5,     \
                    ddim1, ddim2, ddim3, ddim4, ddim5);                        \
  var = POLYBENCH_ALLOC_5D_ARRAY(                                              \
      POLYBENCH_C99_SELECT(dim1, ddim1), POLYBENCH_C99_SELECT(dim2, ddim2),    \
      POLYBENCH_C99_SELECT(dim3, ddim3), POLYBENCH_C99_SELECT(dim4, ddim4),    \
      POLYBENCH_C99_SELECT(dim5, ddim5), type);
#else
#define POLYBENCH_1D_ARRAY_DECL(var, type, dim1, ddim1)                        \
  type POLYBENCH_1D(POLYBENCH_DECL_VAR(var), dim1, ddim1);
#define POLYBENCH_2D_ARRAY_DECL(var, type, dim1, dim2, ddim1, ddim2)           \
  type POLYBENCH_2D(POLYBENCH_DECL_VAR(var), dim1, dim2, ddim1, ddim2);
#define POLYBENCH_3D_ARRAY_DECL(var, type, dim1, dim2, dim3, ddim1, ddim2,     \
                                ddim3)                                         \
  type POLYBENCH_3D(POLYBENCH_DECL_VAR(var), dim1, dim2, dim3, ddim1, ddim2,   \
                    ddim3);
#define POLYBENCH_4D_ARRAY_DECL(var, type, dim1, dim2, dim3, dim4, ddim1,      \
                                ddim2, ddim3, ddim4)                           \
  type POLYBENCH_4D(POLYBENCH_DECL_VAR(var), dim1, dim2, dim3, dim4, ddim1,    \
                    ddim2, ddim3, ddim4);
#define POLYBENCH_5D_ARRAY_DECL(var, type, dim1, dim2, dim3, dim4, dim5,       \
                                ddim1, ddim2, ddim3, ddim4, ddim5)             \
  type POLYBENCH_5D(POLYBENCH_DECL_VAR(var), dim1, dim2, dim3, dim4, dim5,     \
                    ddim1, ddim2, ddim3, ddim4, ddim5);
#endif
#ifndef POLYBENCH_DUMP_ARRAYS
#define POLYBENCH_DCE_ONLY_CODE if (argc > 42 && !strcmp(argv[0], ""))
#else
#define POLYBENCH_DCE_ONLY_CODE
#endif
#define polybench_prevent_dce(func)                                            \
  POLYBENCH_DCE_ONLY_CODE                                                      \
  func
#define polybench_start_instruments
#define polybench_stop_instruments
#define polybench_print_instruments
#ifdef POLYBENCH_PAPI
extern const unsigned int polybench_papi_eventlist[];
#undef polybench_start_instruments
#undef polybench_stop_instruments
#undef polybench_print_instruments
#define polybench_set_papi_thread_report(x)                                    \
  polybench_papi_counters_threadid = x;
#define polybench_start_instruments                                            \
  polybench_prepare_instruments();                                             \
  polybench_papi_init();                                                       \
  int evid;                                                                    \
  for (evid = 0; polybench_papi_eventlist[evid] != 0; evid++) {                \
    if (polybench_papi_start_counter(evid))                                    \
      continue;
#define polybench_stop_instruments                                             \
  polybench_papi_stop_counter(evid);                                           \
  }                                                                            \
  polybench_papi_close();
#define polybench_print_instruments polybench_papi_print();
#endif
#if defined(POLYBENCH_TIME) || defined(POLYBENCH_GFLOPS)
#undef polybench_start_instruments
#undef polybench_stop_instruments
#undef polybench_print_instruments
#define polybench_start_instruments polybench_timer_start();
#define polybench_stop_instruments polybench_timer_stop();
#define polybench_print_instruments polybench_timer_print();
extern double polybench_program_total_flops;
extern void polybench_timer_start();
extern void polybench_timer_stop();
extern void polybench_timer_print();
#endif
#ifdef POLYBENCH_TIME
extern void polybench_timer_start();
extern void polybench_timer_stop();
extern void polybench_timer_print();
#endif
#ifdef POLYBENCH_PAPI
extern void polybench_prepare_instruments();
extern int polybench_papi_start_counter(int evid);
extern void polybench_papi_stop_counter(int evid);
extern void polybench_papi_init();
extern void polybench_papi_close();
extern void polybench_papi_print();
#endif
extern void *polybench_alloc_data(unsigned long long int n, int elt_size);
#endif
#ifndef DOITGEN_H
#define DOITGEN_H
#if !defined(MINI_DATASET) && !defined(SMALL_DATASET) &&                       \
    !defined(LARGE_DATASET) && !defined(EXTRALARGE_DATASET)
#define STANDARD_DATASET
#endif
#if !defined(NQ) && !defined(NR) && !defined(NP)
#ifdef MINI_DATASET
#define NQ 10
#define NR 10
#define NP 10
#endif
#ifdef SMALL_DATASET
#define NQ 32
#define NR 32
#define NP 32
#endif
#ifdef STANDARD_DATASET
#define NQ 128
#define NR 128
#define NP 128
#endif
#ifdef LARGE_DATASET
#define NQ 256
#define NR 256
#define NP 256
#endif
#ifdef EXTRALARGE_DATASET
#define NQ 1000
#define NR 1000
#define NP 1000
#endif
#endif
#define _PB_NQ POLYBENCH_LOOP_BOUND(NQ, nq)
#define _PB_NR POLYBENCH_LOOP_BOUND(NR, nr)
#define _PB_NP POLYBENCH_LOOP_BOUND(NP, np)
#ifndef DATA_TYPE
#define DATA_TYPE double
#define DATA_PRINTF_MODIFIER "%0.2lf "
#endif
#endif
static void init_array(int nr, int nq, int np,
                       DATA_TYPE POLYBENCH_3D(A, NR, NQ, NP, nr, nq, np),
                       DATA_TYPE POLYBENCH_2D(C4, NP, NP, np, np)) {
  int i, j, k;
  for (i = 0; i < nr; i++) {
    for (j = 0; j < nq; j++) {
      for (k = 0; k < np; k++) {
        A[i][j][k] = ((DATA_TYPE)i * j + k) / np;
      }
    }
  }
  for (i = 0; i < np; i++) {
    for (j = 0; j < np; j++) {
      C4[i][j] = ((DATA_TYPE)i * j) / np;
    }
  }
}
static void print_array(int nr, int nq, int np,
                        DATA_TYPE POLYBENCH_3D(A, NR, NQ, NP, nr, nq, np)) {
  int i, j, k;
  for (i = 0; i < nr; i++) {
    for (j = 0; j < nq; j++) {
      for (k = 0; k < np; k++) {
        fprintf(stderr, DATA_PRINTF_MODIFIER, A[i][j][k]);
        if (i % 20 == 0) {
          fprintf(stderr, "\n");
        }
      }
    }
  }
  fprintf(stderr, "\n");
}
static void kernel_doitgen(int nr, int nq, int np,
                           DATA_TYPE POLYBENCH_3D(A, NR, NQ, NP, nr, nq, np),
                           DATA_TYPE POLYBENCH_2D(C4, NP, NP, np, np),
                           DATA_TYPE POLYBENCH_3D(sum, NR, NQ, NP, nr, nq,
                                                  np)) {
  int r, q, p, s;
#pragma scop
#pragma omp parallel
  {
    drace_write(&r, omp_get_thread_num(), 1, 273);
    drace_read(&r, omp_get_thread_num(), 1, 273);
    drace_read(&nr, omp_get_thread_num(), 1, 273);
    for (r = 0; r < _PB_NR; r++) {
      drace_write(&q, omp_get_thread_num(), 1, 274);
      drace_read(&q, omp_get_thread_num(), 1, 274);
      drace_read(&nq, omp_get_thread_num(), 1, 274);
      for (q = 0; q < _PB_NQ; q++) {
        drace_write(&p, omp_get_thread_num(), 1, 275);
        drace_read(&p, omp_get_thread_num(), 1, 275);
        drace_read(&np, omp_get_thread_num(), 1, 275);
        for (p = 0; p < _PB_NP; p++) {
          drace_read(&r, omp_get_thread_num(), 1, 276);
          drace_write(&r, omp_get_thread_num(), 1, 276);
          drace_read(&q, omp_get_thread_num(), 1, 276);
          drace_read(&p, omp_get_thread_num(), 1, 276);
          drace_write(&sum[r][q][p], omp_get_thread_num(), 1, 276);
          sum[r][q][p] = 0;
          drace_write(&s, omp_get_thread_num(), 1, 277);
          drace_read(&s, omp_get_thread_num(), 1, 277);
          drace_read(&np, omp_get_thread_num(), 1, 277);
          for (s = 0; s < _PB_NP; s++) {
            drace_read(&r, omp_get_thread_num(), 1, 278);
            drace_write(&r, omp_get_thread_num(), 1, 278);
            drace_read(&q, omp_get_thread_num(), 1, 278);
            drace_read(&p, omp_get_thread_num(), 1, 278);
            drace_read(&s, omp_get_thread_num(), 1, 278);
            drace_read(&sum[r][q][p], omp_get_thread_num(), 1, 278);
            drace_read(&A[r][q][s], omp_get_thread_num(), 1, 278);
            drace_read(&C4[s][p], omp_get_thread_num(), 1, 278);
            drace_write(&sum[r][q][p], omp_get_thread_num(), 1, 278);
            sum[r][q][p] = sum[r][q][p] + A[r][q][s] * C4[s][p];
            drace_read(&s, omp_get_thread_num(), 1, 277);
            drace_write(&s, omp_get_thread_num(), 1, 277);
          }
          drace_read(&p, omp_get_thread_num(), 1, 275);
          drace_write(&p, omp_get_thread_num(), 1, 275);
        }
        drace_write(&p, omp_get_thread_num(), 1, 281);
        drace_read(&p, omp_get_thread_num(), 1, 281);
        drace_read(&nr, omp_get_thread_num(), 1, 281);
        for (p = 0; p < _PB_NR; p++) {
          drace_read(&r, omp_get_thread_num(), 1, 282);
          drace_write(&r, omp_get_thread_num(), 1, 282);
          drace_read(&q, omp_get_thread_num(), 1, 282);
          drace_read(&p, omp_get_thread_num(), 1, 282);
          drace_read(&sum[r][q][p], omp_get_thread_num(), 1, 282);
          drace_write(&A[r][q][p], omp_get_thread_num(), 1, 282);
          A[r][q][p] = sum[r][q][p];
          drace_read(&p, omp_get_thread_num(), 1, 281);
          drace_write(&p, omp_get_thread_num(), 1, 281);
        }
        drace_read(&q, omp_get_thread_num(), 1, 274);
        drace_write(&q, omp_get_thread_num(), 1, 274);
      }
      drace_read(&r, omp_get_thread_num(), 1, 273);
      drace_write(&r, omp_get_thread_num(), 1, 273);
    }
  }
#pragma endscop
}
int main(int argc, char **argv) {
  int nr = NR;
  int nq = NQ;
  int np = NP;
  POLYBENCH_3D_ARRAY_DECL(A, DATA_TYPE, NR, NQ, NP, nr, nq, np);
  POLYBENCH_3D_ARRAY_DECL(sum, DATA_TYPE, NR, NQ, NP, nr, nq, np);
  POLYBENCH_2D_ARRAY_DECL(C4, DATA_TYPE, NP, NP, np, np);
  init_array(nr, nq, np, POLYBENCH_ARRAY(A), POLYBENCH_ARRAY(C4));
  polybench_start_instruments;
  kernel_doitgen(nr, nq, np, POLYBENCH_ARRAY(A), POLYBENCH_ARRAY(C4),
                 POLYBENCH_ARRAY(sum));
  polybench_stop_instruments;
  polybench_print_instruments;
  polybench_prevent_dce(print_array(nr, nq, np, POLYBENCH_ARRAY(A)));
  POLYBENCH_FREE_ARRAY(A);
  POLYBENCH_FREE_ARRAY(sum);
  POLYBENCH_FREE_ARRAY(C4);
  return 0;
}
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <assert.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sched.h>
#include <math.h>
#ifdef _OPENMP
#include <omp.h>
#endif
#ifndef POLYBENCH_THREAD_MONITOR
#define POLYBENCH_THREAD_MONITOR 0
#endif
#ifndef POLYBENCH_CACHE_SIZE_KB
#define POLYBENCH_CACHE_SIZE_KB 32770
#endif
int polybench_papi_counters_threadid = POLYBENCH_THREAD_MONITOR;
double polybench_program_total_flops = 0;
#ifdef POLYBENCH_PAPI
#include <papi.h>
#define POLYBENCH_MAX_NB_PAPI_COUNTERS 96
char *_polybench_papi_eventlist[] = {
#include "papi_counters.list"
    NULL};
int polybench_papi_eventset;
int polybench_papi_eventlist[POLYBENCH_MAX_NB_PAPI_COUNTERS];
long_long polybench_papi_values[POLYBENCH_MAX_NB_PAPI_COUNTERS];
#endif
double polybench_t_start, polybench_t_end;
unsigned long long int polybench_c_start, polybench_c_end;
static double rtclock() {
#ifdef POLYBENCH_TIME
  struct timeval Tp;
  int stat;
  stat = gettimeofday(&Tp, NULL);
  if (stat != 0) {
    printf("Error return from gettimeofday: %d", stat);
  }
  return (Tp.tv_sec + Tp.tv_usec * 1.0e-6);
#else
  return 0;
#endif
}
#ifdef POLYBENCH_CYCLE_ACCURATE_TIMER
static unsigned long long int rdtsc() {
  unsigned long long int ret = 0;
  unsigned int cycles_lo;
  unsigned int cycles_hi;
  __asm__ volatile("RDTSC" : "=a"(cycles_lo), "=d"(cycles_hi));
  ret = (unsigned long long int)cycles_hi << 32 | cycles_lo;
  return ret;
}
#endif
void polybench_flush_cache() {
  int cs = POLYBENCH_CACHE_SIZE_KB * 1024 / sizeof(double);
  double *flush = (double *)calloc(cs, sizeof(double));
  int i;
  double tmp = 0.0;
#ifdef _OPENMP
#pragma omp parallel for
#endif
  for (i = 0; i < cs; i++) {
    drace_read(&flush[i], omp_get_thread_num(), 1, 373);
    drace_read(&tmp, omp_get_thread_num(), 1, 373);
    drace_write(&tmp, omp_get_thread_num(), 1, 373);
    tmp += flush[i];
  }
  assert(tmp <= 10.0);
  free(flush);
}
#ifdef POLYBENCH_LINUX_FIFO_SCHEDULER
void polybench_linux_fifo_scheduler() {
  struct sched_param schedParam;
  schedParam.sched_priority = sched_get_priority_max(SCHED_FIFO);
  sched_setscheduler(0, SCHED_FIFO, &schedParam);
}
void polybench_linux_standard_scheduler() {
  struct sched_param schedParam;
  schedParam.sched_priority = sched_get_priority_max(SCHED_OTHER);
  sched_setscheduler(0, SCHED_OTHER, &schedParam);
}
#endif
#ifdef POLYBENCH_PAPI
static void test_fail(char *file, int line, char *call, int retval) {
  char buf[128];
  memset(buf, '\0', sizeof(buf));
  if (retval != 0) {
    fprintf(stdout, "%-40s FAILED\nLine # %d\n", file, line);
  } else {
    fprintf(stdout, "%-40s SKIPPED\n", file);
    fprintf(stdout, "Line # %d\n", line);
  }
  if (retval == PAPI_ESYS) {
    sprintf(buf, "System error in %s", call);
    perror(buf);
  } else if (retval > 0) {
    fprintf(stdout, "Error: %s\n", call);
  } else if (retval == 0) {
    fprintf(stdout, "Error: %s\n", call);
  } else {
    char errstring[PAPI_MAX_STR_LEN];
    PAPI_perror(retval, errstring, PAPI_MAX_STR_LEN);
    fprintf(stdout, "Error in %s: %s\n", call, errstring);
  }
  fprintf(stdout, "\n");
  if (PAPI_is_initialized()) {
    PAPI_shutdown();
  }
  exit(1);
}
void polybench_papi_init() {
#ifdef _OPENMP
#pragma omp parallel
  {
#pragma omp master
    {
      drace_read(&polybench_papi_counters_threadid, omp_get_thread_num(), 1, 424);
      if (omp_get_max_threads() < polybench_papi_counters_threadid) {
        drace_write(&polybench_papi_counters_threadid, omp_get_thread_num(), 1, 425);
        polybench_papi_counters_threadid = omp_get_max_threads() - 1;
      }
    }
#pragma omp barrier
    drace_read(&polybench_papi_counters_threadid, omp_get_thread_num(), 1, 429);
    if (omp_get_thread_num() == polybench_papi_counters_threadid) {
#endif
      int retval;
      drace_write(&polybench_papi_eventset, omp_get_thread_num(), 1, 432);
      polybench_papi_eventset = PAPI_NULL;
      if ((retval = PAPI_library_init(PAPI_VER_CURRENT)) != PAPI_VER_CURRENT) {
        test_fail(__FILE__, __LINE__, "PAPI_library_init", retval);
      }
      drace_write(&polybench_papi_eventset, omp_get_thread_num(), 1, 436);
      if ((retval = PAPI_create_eventset(&polybench_papi_eventset)) !=
          PAPI_OK) {
        test_fail(__FILE__, __LINE__, "PAPI_create_eventset", retval);
      }
      int k;
      for (k = 0; _polybench_papi_eventlist[k]; ++k) {
        drace_read(&_polybench_papi_eventlist[k], omp_get_thread_num(), 1, 441);
        drace_read(&_polybench_papi_eventlist[k], omp_get_thread_num(), 1, 443);
        drace_write(&(polybench_papi_eventlist[k]), omp_get_thread_num(), 1, 444);
        if ((retval = PAPI_event_name_to_code(
                 _polybench_papi_eventlist[k],
                 &(polybench_papi_eventlist[k]))) != PAPI_OK) {
          test_fail(__FILE__, __LINE__, "PAPI_event_name_to_code", retval);
        }
      }
      drace_write(&polybench_papi_eventlist[k], omp_get_thread_num(), 1, 448);
      polybench_papi_eventlist[k] = 0;
#ifdef _OPENMP
    }
  }
#pragma omp barrier
#endif
}
void polybench_papi_close() {
#ifdef _OPENMP
#pragma omp parallel
  {
    drace_read(&polybench_papi_counters_threadid, omp_get_thread_num(), 1, 459);
    if (omp_get_thread_num() == polybench_papi_counters_threadid) {
#endif
      int retval;
      drace_write(&polybench_papi_eventset, omp_get_thread_num(), 1, 462);
      if ((retval = PAPI_destroy_eventset(&polybench_papi_eventset)) !=
          PAPI_OK) {
        test_fail(__FILE__, __LINE__, "PAPI_destroy_eventset", retval);
      }
      if (PAPI_is_initialized()) {
        PAPI_shutdown();
      }
#ifdef _OPENMP
    }
  }
#pragma omp barrier
#endif
}
int polybench_papi_start_counter(int evid) {
#ifndef POLYBENCH_NO_FLUSH_CACHE
  polybench_flush_cache();
#endif
#ifdef _OPENMP
#pragma omp parallel
  {
    drace_read(&polybench_papi_counters_threadid, omp_get_thread_num(), 1, 482);
    if (omp_get_thread_num() == polybench_papi_counters_threadid) {
#endif
      int retval = 1;
      char descr[PAPI_MAX_STR_LEN];
      PAPI_event_info_t evinfo;
      drace_read(&polybench_papi_eventlist[evid], omp_get_thread_num(), 1, 487);
      PAPI_event_code_to_name(polybench_papi_eventlist[evid], descr);
      drace_read(&polybench_papi_eventset, omp_get_thread_num(), 1, 488);
      drace_read(&polybench_papi_eventlist[evid], omp_get_thread_num(), 1, 489);
      if (PAPI_add_event(polybench_papi_eventset,
                         polybench_papi_eventlist[evid]) != PAPI_OK) {
        test_fail(__FILE__, __LINE__, "PAPI_add_event", 1);
      }
      drace_read(&polybench_papi_eventlist[evid], omp_get_thread_num(), 1, 492);
      if (PAPI_get_event_info(polybench_papi_eventlist[evid], &evinfo) !=
          PAPI_OK) {
        test_fail(__FILE__, __LINE__, "PAPI_get_event_info", retval);
      }
      drace_read(&polybench_papi_eventset, omp_get_thread_num(), 1, 496);
      if ((retval = PAPI_start(polybench_papi_eventset)) != PAPI_OK) {
        test_fail(__FILE__, __LINE__, "PAPI_start", retval);
      }
#ifdef _OPENMP
    }
  }
#pragma omp barrier
#endif
  return 0;
}
void polybench_papi_stop_counter(int evid) {
#ifdef _OPENMP
#pragma omp parallel
  {
    drace_read(&polybench_papi_counters_threadid, omp_get_thread_num(), 1, 510);
    if (omp_get_thread_num() == polybench_papi_counters_threadid) {
#endif
      int retval;
      long_long values[1];
      values[0] = 0;
      drace_read(&polybench_papi_eventset, omp_get_thread_num(), 1, 515);
      if ((retval = PAPI_read(polybench_papi_eventset, &values[0])) !=
          PAPI_OK) {
        test_fail(__FILE__, __LINE__, "PAPI_read", retval);
      }
      drace_read(&polybench_papi_eventset, omp_get_thread_num(), 1, 519);
      if ((retval = PAPI_stop(polybench_papi_eventset, NULL)) != PAPI_OK) {
        test_fail(__FILE__, __LINE__, "PAPI_stop", retval);
      }
      drace_read(&evid, omp_get_thread_num(), 1, 522);
      drace_write(&polybench_papi_values[evid], omp_get_thread_num(), 1, 522);
      polybench_papi_values[evid] = values[0];
      drace_read(&polybench_papi_eventset, omp_get_thread_num(), 1, 523);
      drace_read(&evid, omp_get_thread_num(), 1, 524);
      drace_read(&polybench_papi_eventlist[evid], omp_get_thread_num(), 1, 524);
      if ((retval = PAPI_remove_event(polybench_papi_eventset,
                                      polybench_papi_eventlist[evid])) !=
          PAPI_OK) {
        test_fail(__FILE__, __LINE__, "PAPI_remove_event", retval);
      }
#ifdef _OPENMP
    }
  }
#pragma omp barrier
#endif
}
void polybench_papi_print() {
  int verbose = 0;
#ifdef _OPENMP
#pragma omp parallel
  {
    drace_read(&polybench_papi_counters_threadid, omp_get_thread_num(), 1, 539);
    if (omp_get_thread_num() == polybench_papi_counters_threadid) {
#ifdef POLYBENCH_PAPI_VERBOSE
      drace_write(&verbose, omp_get_thread_num(), 1, 541);
      verbose = 1;
#endif
      drace_read(&verbose, omp_get_thread_num(), 1, 543);
      if (verbose) {
        drace_read(&polybench_papi_counters_threadid, omp_get_thread_num(), 1, 544);
        printf("On thread %d:\n", polybench_papi_counters_threadid);
      }
#endif
      int evid;
      for (evid = 0; polybench_papi_eventlist[evid] != 0; ++evid) {
        drace_read(&polybench_papi_eventlist[evid], omp_get_thread_num(), 1, 548);
        drace_read(&verbose, omp_get_thread_num(), 1, 549);
        if (verbose) {
          drace_read(&_polybench_papi_eventlist[evid], omp_get_thread_num(), 1, 550);
          printf("%s=", _polybench_papi_eventlist[evid]);
        }
        drace_read(&polybench_papi_values[evid], omp_get_thread_num(), 1, 552);
        printf("%llu ", polybench_papi_values[evid]);
        drace_read(&verbose, omp_get_thread_num(), 1, 553);
        if (verbose) {
          printf("\n");
        }
      }
      printf("\n");
#ifdef _OPENMP
    }
  }
#pragma omp barrier
#endif
}
#endif
void polybench_prepare_instruments() {
#ifndef POLYBENCH_NO_FLUSH_CACHE
  polybench_flush_cache();
#endif
#ifdef POLYBENCH_LINUX_FIFO_SCHEDULER
  polybench_linux_fifo_scheduler();
#endif
}
void polybench_timer_start() {
  polybench_prepare_instruments();
#ifndef POLYBENCH_CYCLE_ACCURATE_TIMER
  polybench_t_start = rtclock();
#else
  polybench_c_start = rdtsc();
#endif
}
void polybench_timer_stop() {
#ifndef POLYBENCH_CYCLE_ACCURATE_TIMER
  polybench_t_end = rtclock();
#else
  polybench_c_end = rdtsc();
#endif
#ifdef POLYBENCH_LINUX_FIFO_SCHEDULER
  polybench_linux_standard_scheduler();
#endif
}
void polybench_timer_print() {
#ifdef POLYBENCH_GFLOPS
  if (__polybench_program_total_flops == 0) {
    printf("[PolyBench][WARNING] Program flops not defined, use "
           "polybench_set_program_flops(value)\n");
    printf("%0.6lf\n", polybench_t_end - polybench_t_start);
  } else {
    printf("%0.2lf\n", (__polybench_program_total_flops /
                        (double)(polybench_t_end - polybench_t_start)) /
                           1000000000);
  }
#else
#ifndef POLYBENCH_CYCLE_ACCURATE_TIMER
  printf("%0.6f\n", polybench_t_end - polybench_t_start);
#else
  printf("%Ld\n", polybench_c_end - polybench_c_start);
#endif
#endif
}
static void *xmalloc(size_t num) {
  void *new = NULL;
  int ret = posix_memalign(&new, 32, num);
  if (!new || ret) {
    fprintf(stderr, "[PolyBench] posix_memalign: cannot allocate memory");
    exit(1);
  }
  return new;
}
void *polybench_alloc_data(unsigned long long int n, int elt_size) {
  size_t val = n;
  val *= elt_size;
  void *ret = xmalloc(val);
  return ret;
}
