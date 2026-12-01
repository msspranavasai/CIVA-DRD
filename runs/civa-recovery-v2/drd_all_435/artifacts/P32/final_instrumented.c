#include "drace_c.h"
#include <math.h>
#include <stdio.h>
#ifndef OMP_TESTSUITE_H
#define OMP_TESTSUITE_H
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define LOOPCOUNT 1000
#define REPETITIONS 10
#define SLEEPTIME 1
#define NUM_TASKS 25
#define MAX_TASKS_PER_THREAD 5
volatile int g_counter__;
static void go_parallel() {
  g_counter__ = 0;
#pragma omp parallel
  {
#pragma omp atomic
    g_counter__++;
  }
}
static void go_parallel_nthreads(int nthreads) {
  g_counter__ = 0;
#pragma omp parallel num_threads(nthreads)
  {
#pragma omp atomic
    g_counter__++;
  }
}
static void go_parallel_spread() {
  g_counter__ = 0;
#pragma omp parallel proc_bind(spread)
  {
#pragma omp atomic
    g_counter__++;
  }
}
static void go_parallel_close() {
  g_counter__ = 0;
#pragma omp parallel proc_bind(close)
  {
#pragma omp atomic
    g_counter__++;
  }
}
static void go_parallel_master() {
  g_counter__ = 0;
#pragma omp parallel proc_bind(master)
  {
#pragma omp atomic
    g_counter__++;
  }
}
static inline int get_exit_value() {
  return ((g_counter__ == -1) ? EXIT_FAILURE : EXIT_SUCCESS);
}
#ifdef _WIN32
#include <windows.h>
typedef HANDLE pthread_t;
struct thread_func_info_t {
  void *(*start_routine)(void *);
  void *arg;
};
static DWORD WINAPI __thread_func_wrapper(LPVOID lpParameter) {
  struct thread_func_info_t *function_information;
  function_information = (struct thread_func_info_t *)lpParameter;
  function_information->start_routine(function_information->arg);
  free(function_information);
  return 0;
}
static int pthread_create(pthread_t *thread, void *attr,
                          void *(*start_routine)(void *), void *arg) {
  pthread_t pthread;
  struct thread_func_info_t *info;
  info = (struct thread_func_info_t *)malloc(sizeof(struct thread_func_info_t));
  info->start_routine = start_routine;
  info->arg = arg;
  pthread = CreateThread(NULL, 0, __thread_func_wrapper, info, 0, NULL);
  if (pthread == NULL) {
    fprintf(stderr, "CreateThread() failed: Error #%u.\n",
            (unsigned)GetLastError());
    exit(1);
  }
  *thread = pthread;
  return 0;
}
static int pthread_join(pthread_t thread, void **retval) {
  int rc;
  rc = WaitForSingleObject(thread, INFINITE);
  if (rc == WAIT_FAILED) {
    fprintf(stderr, "WaitForSingleObject() failed: Error #%u.\n",
            (unsigned)GetLastError());
    exit(1);
  }
  rc = CloseHandle(thread);
  if (rc == 0) {
    fprintf(stderr, "CloseHandle() failed: Error #%u.\n",
            (unsigned)GetLastError());
    exit(1);
  }
  return 0;
}
#else
#include <pthread.h>
#endif
#endif
#define DOUBLE_DIGITS 20
#define MAX_FACTOR 10
#define KNOWN_PRODUCT 3628800
int test_omp_parallel_for_reduction() {
  int sum;
  int known_sum;
  double dsum;
  double dknown_sum;
  double dt = 0.5;
  double rounding_error = 1.E-9;
  int diff;
  double ddiff;
  int product;
  int known_product;
  int logic_and;
  int logic_or;
  int bit_and;
  int bit_or;
  int exclusiv_bit_or;
  int logics[LOOPCOUNT];
  int i;
  double dpt;
  int result;
  sum = 0;
  dsum = 0;
  dt = 1. / 3.;
  result = 0;
  product = 1;
  logic_and = 1;
  logic_or = 0;
  bit_and = 1;
  bit_or = 0;
  exclusiv_bit_or = 0;
  known_sum = (LOOPCOUNT * (LOOPCOUNT + 1)) / 2;
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(+ : sum)
  for (i = 1; i <= LOOPCOUNT; i++) { //phase id:0
    sum = sum + i; //phase id:0
  } //phase id:0
  if (known_sum != sum) {
    result++;
    fprintf(stderr,
            "Error in sum with integers: Result was %d"
            " instead of %d\n",
            sum, known_sum);
  }
  diff = (LOOPCOUNT * (LOOPCOUNT + 1)) / 2;
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(- : diff)
  for (i = 1; i <= LOOPCOUNT; ++i) { //phase id:1
    diff = diff - i; //phase id:1
  } //phase id:1
  if (diff != 0) {
    result++;
    fprintf(stderr,
            "Error in difference with integers: Result was %d"
            " instead of 0.\n",
            diff);
  }
  dsum = 0;
  dpt = 1;
  for (i = 0; i < DOUBLE_DIGITS; ++i) {
    dpt *= dt;
  }
  dknown_sum = (1 - dpt) / (1 - dt);
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(+ : dsum)
  for (i = 0; i < DOUBLE_DIGITS; ++i) { //phase id:2
    drace_read(&dt, omp_get_thread_num(), 2, 172);
    dsum += pow(dt, i); //phase id:2
  } //phase id:2
  if (fabs(dsum - dknown_sum) > rounding_error) {
    result++;
    fprintf(stderr,
            "Error in sum with doubles: Result was %f"
            " instead of %f (Difference: %E)\n",
            dsum, dknown_sum, dsum - dknown_sum);
  }
  dpt = 1;
  for (i = 0; i < DOUBLE_DIGITS; ++i) {
    dpt *= dt;
  }
  fprintf(stderr, "\n");
  ddiff = (1 - dpt) / (1 - dt);
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(- : ddiff)
  for (i = 0; i < DOUBLE_DIGITS; ++i) { //phase id:3
    drace_read(&dt, omp_get_thread_num(), 3, 189);
    ddiff -= pow(dt, i); //phase id:3
  } //phase id:3
  if (fabs(ddiff) > rounding_error) {
    result++;
    fprintf(stderr,
            "Error in Difference with doubles: Result was %E"
            " instead of 0.0\n",
            ddiff);
  }
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(* : product)
  for (i = 1; i <= MAX_FACTOR; i++) { //phase id:4
    product *= i; //phase id:4
  } //phase id:4
  known_product = KNOWN_PRODUCT;
  if (known_product != product) {
    result++;
    fprintf(stderr,
            "Error in Product with integers: Result was %d"
            " instead of %d\n\n",
            product, known_product);
  }
  for (i = 0; i < LOOPCOUNT; i++) {
    logics[i] = 1;
  }
#pragma omp parallel for schedule(dynamic, 1) private(i)                       \
    reduction(&& : logic_and)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:5
    drace_read(&logics[i], omp_get_thread_num(), 5, 216);
    logic_and = (logic_and && logics[i]); //phase id:5
  } //phase id:5
  if (!logic_and) {
    result++;
    fprintf(stderr, "Error in logic AND part 1.\n");
  }
  logic_and = 1;
  logics[LOOPCOUNT / 2] = 0;
#pragma omp parallel for schedule(dynamic, 1) private(i)                       \
    reduction(&& : logic_and)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:6
    drace_read(&logics[i], omp_get_thread_num(), 6, 227);
    logic_and = logic_and && logics[i]; //phase id:6
  } //phase id:6
  if (logic_and) {
    result++;
    fprintf(stderr, "Error in logic AND part 2.\n");
  }
  for (i = 0; i < LOOPCOUNT; i++) {
    logics[i] = 0;
  }
#pragma omp parallel for schedule(dynamic, 1) private(i)                       \
    reduction(|| : logic_or)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:7
    drace_read(&logics[i], omp_get_thread_num(), 7, 239);
    logic_or = logic_or || logics[i]; //phase id:7
  } //phase id:7
  if (logic_or) {
    result++;
    fprintf(stderr, "Error in logic OR part 1.\n");
  }
  logic_or = 0;
  logics[LOOPCOUNT / 2] = 1;
#pragma omp parallel for schedule(dynamic, 1) private(i)                       \
    reduction(|| : logic_or)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:8
    drace_read(&logics[i], omp_get_thread_num(), 8, 250);
    logic_or = logic_or || logics[i]; //phase id:8
  } //phase id:8
  if (!logic_or) {
    result++;
    fprintf(stderr, "Error in logic OR part 2.\n");
  }
  for (i = 0; i < LOOPCOUNT; ++i) {
    logics[i] = 1;
  }
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(& : bit_and)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:9
    drace_read(&logics[i], omp_get_thread_num(), 9, 261);
    bit_and = (bit_and & logics[i]); //phase id:9
  } //phase id:9
  if (!bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 1.\n");
  }
  bit_and = 1;
  logics[LOOPCOUNT / 2] = 0;
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(& : bit_and)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:10
    drace_read(&logics[i], omp_get_thread_num(), 10, 271);
    bit_and = bit_and & logics[i]; //phase id:10
  } //phase id:10
  if (bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 2.\n");
  }
  for (i = 0; i < LOOPCOUNT; i++) {
    logics[i] = 0;
  }
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(| : bit_or)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:11
    drace_read(&logics[i], omp_get_thread_num(), 11, 282);
    bit_or = bit_or | logics[i]; //phase id:11
  } //phase id:11
  if (bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 1\n");
  }
  bit_or = 0;
  logics[LOOPCOUNT / 2] = 1;
#pragma omp parallel for schedule(dynamic, 1) private(i) reduction(| : bit_or)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:12
    drace_read(&logics[i], omp_get_thread_num(), 12, 292);
    bit_or = bit_or | logics[i]; //phase id:12
  } //phase id:12
  if (!bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 2\n");
  }
  for (i = 0; i < LOOPCOUNT; i++) {
    logics[i] = 0;
  }
#pragma omp parallel for schedule(dynamic, 1) private(i)                       \
    reduction(^ : exclusiv_bit_or)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:13
    drace_read(&logics[i], omp_get_thread_num(), 13, 304);
    exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:13
  } //phase id:13
  if (exclusiv_bit_or) {
    result++;
    fprintf(stderr, "Error in EXCLUSIV BIT OR part 1\n");
  }
  exclusiv_bit_or = 0;
  logics[LOOPCOUNT / 2] = 1;
#pragma omp parallel for schedule(dynamic, 1) private(i)                       \
    reduction(^ : exclusiv_bit_or)
  for (i = 0; i < LOOPCOUNT; ++i) { //phase id:14
    drace_read(&logics[i], omp_get_thread_num(), 14, 315);
    exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:14
  } //phase id:14
  if (!exclusiv_bit_or) {
    result++;
    fprintf(stderr, "Error in EXCLUSIV BIT OR part 2\n");
  }
  return (result == 0);
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_parallel_for_reduction()) {
      num_failed++;
    }
  }
  return num_failed;
}
