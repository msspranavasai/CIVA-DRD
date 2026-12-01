#include "drace_c.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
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
int test_omp_for_reduction() {
  double dt;
  int sum;
  int diff;
  int product = 1;
  double dsum;
  double dknown_sum;
  double ddiff;
  int logic_and;
  int logic_or;
  int bit_and;
  int bit_or;
  int exclusiv_bit_or;
  int *logics;
  int i;
  int known_sum;
  int known_product;
  double rounding_error = 1.E-9;
  double dpt;
  int result = 0;
  int logicsArray[LOOPCOUNT];
  sum = 0;
  product = 1;
  known_sum = (LOOPCOUNT * (LOOPCOUNT + 1)) / 2;
  dt = 1. / 3.;
  dsum = 0.;
  logics = logicsArray;
  logic_and = 1;
  logic_or = 0;
  bit_and = 1;
  bit_or = 0;
  exclusiv_bit_or = 0;
#pragma omp parallel
  { //phase id:0
    int j; //phase id:0
#pragma omp for schedule(dynamic, 1) reduction(+ : sum)
    for (j = 1; j <= LOOPCOUNT; j++) { //phase id:1
      sum = sum + j; //phase id:1
    } //phase id:1
  } //phase id:1
  if (known_sum != sum) {
    result++;
    fprintf(stderr,
            "Error in sum with integers: Result was %d"
            " instead of %d.\n",
            sum, known_sum);
  }
  diff = (LOOPCOUNT * (LOOPCOUNT + 1)) / 2;
#pragma omp parallel
  { //phase id:2
    int j; //phase id:2
#pragma omp for schedule(dynamic, 1) reduction(- : diff)
    for (j = 1; j <= LOOPCOUNT; j++) { //phase id:3
      diff = diff - j; //phase id:3
    } //phase id:3
  } //phase id:3
  if (diff != 0) {
    result++;
    fprintf(stderr,
            "Error in difference with integers: Result was %d"
            " instead of 0.\n",
            diff);
  }
#pragma omp parallel
  { //phase id:4
    int j; //phase id:4
#pragma omp for schedule(dynamic, 1) reduction(* : product)
    for (j = 1; j <= MAX_FACTOR; j++) { //phase id:5
      product *= j; //phase id:5
    } //phase id:5
  } //phase id:5
  known_product = KNOWN_PRODUCT;
  if (known_product != product) {
    result++;
    fprintf(stderr,
            "Error in Product with integers: Result was %d"
            " instead of %d\n",
            product, known_product);
  }
  dsum = 0.;
  dpt = 1.;
  for (i = 0; i < DOUBLE_DIGITS; ++i) {
    dpt *= dt;
  }
  dknown_sum = (1 - dpt) / (1 - dt);
#pragma omp parallel
  { //phase id:6
    int j; //phase id:6
#pragma omp for schedule(dynamic, 1) reduction(+ : dsum)
    for (j = 0; j < DOUBLE_DIGITS; j++) { //phase id:7
      drace_read(&dt, omp_get_thread_num(), 7, 201);
      dsum += pow(dt, j); //phase id:7
    } //phase id:7
  } //phase id:7
  if (fabs(dsum - dknown_sum) > rounding_error) {
    result++;
    fprintf(stderr,
            "\nError in sum with doubles: Result was %f"
            " instead of: %f (Difference: %E)\n",
            dsum, dknown_sum, dsum - dknown_sum);
  }
  ddiff = (1 - dpt) / (1 - dt);
#pragma omp parallel
  { //phase id:8
    int j; //phase id:8
#pragma omp for schedule(dynamic, 1) reduction(- : ddiff)
    for (j = 0; j < DOUBLE_DIGITS; ++j) { //phase id:9
      drace_read(&dt, omp_get_thread_num(), 9, 217);
      ddiff -= pow(dt, j); //phase id:9
    } //phase id:9
  } //phase id:9
  if (fabs(ddiff) > rounding_error) {
    result++;
    fprintf(stderr,
            "Error in Difference with doubles: Result was %E"
            " instead of 0.0\n",
            ddiff);
  }
  for (i = 0; i < LOOPCOUNT; i++) {
    logics[i] = 1;
  }
#pragma omp parallel
  { //phase id:10
    int j; //phase id:10
#pragma omp for schedule(dynamic, 1) reduction(&& : logic_and)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:11
      drace_read(&logics, omp_get_thread_num(), 11, 235);
      drace_read(&logics[j], omp_get_thread_num(), 11, 235);
      logic_and = (logic_and && logics[j]); //phase id:11
    } //phase id:11
  } //phase id:11
  if (!logic_and) {
    result++;
    fprintf(stderr, "Error in logic AND part 1\n");
  }
  logic_and = 1;
  logics[LOOPCOUNT / 2] = 0;
#pragma omp parallel
  { //phase id:12
    int j; //phase id:12
#pragma omp for schedule(dynamic, 1) reduction(&& : logic_and)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:13
      drace_read(&logics, omp_get_thread_num(), 13, 249);
      drace_read(&logics[j], omp_get_thread_num(), 13, 249);
      logic_and = logic_and && logics[j]; //phase id:13
    } //phase id:13
  } //phase id:13
  if (logic_and) {
    result++;
    fprintf(stderr, "Error in logic AND part 2\n");
  }
  for (i = 0; i < LOOPCOUNT; i++) {
    logics[i] = 0;
  }
#pragma omp parallel
  { //phase id:14
    int j; //phase id:14
#pragma omp for schedule(dynamic, 1) reduction(|| : logic_or)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:15
      drace_read(&logics, omp_get_thread_num(), 15, 264);
      drace_read(&logics[j], omp_get_thread_num(), 15, 264);
      logic_or = logic_or || logics[j]; //phase id:15
    } //phase id:15
  } //phase id:15
  if (logic_or) {
    result++;
    fprintf(stderr, "Error in logic OR part 1\n");
  }
  logic_or = 0;
  logics[LOOPCOUNT / 2] = 1;
#pragma omp parallel
  { //phase id:16
    int j; //phase id:16
#pragma omp for schedule(dynamic, 1) reduction(|| : logic_or)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:17
      drace_read(&logics, omp_get_thread_num(), 17, 278);
      drace_read(&logics[j], omp_get_thread_num(), 17, 278);
      logic_or = logic_or || logics[j]; //phase id:17
    } //phase id:17
  } //phase id:17
  if (!logic_or) {
    result++;
    fprintf(stderr, "Error in logic OR part 2\n");
  }
  for (i = 0; i < LOOPCOUNT; ++i) {
    logics[i] = 1;
  }
#pragma omp parallel
  { //phase id:18
    int j; //phase id:18
#pragma omp for schedule(dynamic, 1) reduction(& : bit_and)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:19
      drace_read(&logics, omp_get_thread_num(), 19, 293);
      drace_read(&logics[j], omp_get_thread_num(), 19, 293);
      bit_and = (bit_and & logics[j]); //phase id:19
    } //phase id:19
  } //phase id:19
  if (!bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 1\n");
  }
  bit_and = 1;
  logics[LOOPCOUNT / 2] = 0;
#pragma omp parallel
  { //phase id:20
    int j; //phase id:20
#pragma omp for schedule(dynamic, 1) reduction(& : bit_and)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:21
      drace_read(&logics, omp_get_thread_num(), 21, 307);
      drace_read(&logics[j], omp_get_thread_num(), 21, 307);
      bit_and = bit_and & logics[j]; //phase id:21
    } //phase id:21
  } //phase id:21
  if (bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 2\n");
  }
  for (i = 0; i < LOOPCOUNT; i++) {
    logics[i] = 0;
  }
#pragma omp parallel
  { //phase id:22
    int j; //phase id:22
#pragma omp for schedule(dynamic, 1) reduction(| : bit_or)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:23
      drace_read(&logics, omp_get_thread_num(), 23, 322);
      drace_read(&logics[j], omp_get_thread_num(), 23, 322);
      bit_or = bit_or | logics[j]; //phase id:23
    } //phase id:23
  } //phase id:23
  if (bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 1\n");
  }
  bit_or = 0;
  logics[LOOPCOUNT / 2] = 1;
#pragma omp parallel
  { //phase id:24
    int j; //phase id:24
#pragma omp for schedule(dynamic, 1) reduction(| : bit_or)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:25
      drace_read(&logics, omp_get_thread_num(), 25, 336);
      drace_read(&logics[j], omp_get_thread_num(), 25, 336);
      bit_or = bit_or | logics[j]; //phase id:25
    } //phase id:25
  } //phase id:25
  if (!bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 2\n");
  }
  for (i = 0; i < LOOPCOUNT; i++) {
    logics[i] = 0;
  }
#pragma omp parallel
  { //phase id:26
    int j; //phase id:26
#pragma omp for schedule(dynamic, 1) reduction(^ : exclusiv_bit_or)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:27
      drace_read(&logics, omp_get_thread_num(), 27, 351);
      drace_read(&logics[j], omp_get_thread_num(), 27, 351);
      exclusiv_bit_or = exclusiv_bit_or ^ logics[j]; //phase id:27
    } //phase id:27
  } //phase id:27
  if (exclusiv_bit_or) {
    result++;
    fprintf(stderr, "Error in EXCLUSIV BIT OR part 1\n");
  }
  exclusiv_bit_or = 0;
  logics[LOOPCOUNT / 2] = 1;
#pragma omp parallel
  { //phase id:28
    int j; //phase id:28
#pragma omp for schedule(dynamic, 1) reduction(^ : exclusiv_bit_or)
    for (j = 0; j < LOOPCOUNT; ++j) { //phase id:29
      drace_read(&logics, omp_get_thread_num(), 29, 365);
      drace_read(&logics[j], omp_get_thread_num(), 29, 365);
      exclusiv_bit_or = exclusiv_bit_or ^ logics[j]; //phase id:29
    } //phase id:29
  } //phase id:29
  if (!exclusiv_bit_or) {
    result++;
    fprintf(stderr, "Error in EXCLUSIV BIT OR part 2\n");
  }
  return (result == 0);
  free(logics);
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_for_reduction()) {
      num_failed++;
    }
  }
  return num_failed;
}
