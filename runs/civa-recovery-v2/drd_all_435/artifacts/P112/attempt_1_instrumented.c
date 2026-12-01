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
int test_omp_atomic() {
  int sum;
  int diff;
  double dsum = 0;
  double dt = 0.5;
  double ddiff;
  int product;
  int x;
  int *logics;
  int bit_and = 1;
  int bit_or = 0;
  int exclusiv_bit_or = 0;
  int j;
  int known_sum;
  int known_diff;
  int known_product;
  int result = 0;
  int logic_and = 1;
  int logic_or = 0;
  double dknown_sum;
  double rounding_error = 1.E-9;
  double dpt, div;
  int logicsArray[LOOPCOUNT];
  logics = logicsArray;
  sum = 0;
  diff = 0;
  product = 1;
#pragma omp parallel
  { //phase id:0
    int i; //phase id:0
#pragma omp for
    for (i = 1; i <= LOOPCOUNT; i++) { //phase id:1
      drace_read(&sum, omp_get_thread_num(), 1, 142);
      drace_write(&sum, omp_get_thread_num(), 1, 142);
      sum += i; //phase id:1
    } //phase id:1
  } //phase id:1
  known_sum = (LOOPCOUNT * (LOOPCOUNT + 1)) / 2;
  if (known_sum != sum) {
    fprintf(stderr,
            "Error in sum with integers: Result was %d instead of %d.\n", sum,
            known_sum);
    result++;
  }
#pragma omp parallel
  { //phase id:2
    int i; //phase id:2
#pragma omp for
    for (i = 0; i < LOOPCOUNT; i++) { //phase id:3
      drace_atomic_read(&diff, omp_get_thread_num(), 3, 158);
      drace_atomic_write(&diff, omp_get_thread_num(), 3, 158);
#pragma omp atomic
      diff -= i; //phase id:3
    } //phase id:3
  } //phase id:3
  known_diff = ((LOOPCOUNT - 1) * LOOPCOUNT) / 2 * -1;
  if (diff != known_diff) {
    fprintf(stderr,
            "Error in difference with integers: Result was %d instead of 0.\n",
            diff);
    result++;
  }
  dsum = 0;
  dpt = 1;
  for (j = 0; j < DOUBLE_DIGITS; ++j) {
    dpt *= dt;
  }
  dknown_sum = (1 - dpt) / (1 - dt);
#pragma omp parallel
  { //phase id:4
    int i; //phase id:4
#pragma omp for
    for (i = 0; i < DOUBLE_DIGITS; ++i) { //phase id:5
      drace_read(&dt, omp_get_thread_num(), 5, 180);
      drace_atomic_read(&dsum, omp_get_thread_num(), 5, 180);
      drace_atomic_write(&dsum, omp_get_thread_num(), 5, 180);
#pragma omp atomic
      dsum += pow(dt, i); //phase id:5
    } //phase id:5
  } //phase id:5
  if (dsum != dknown_sum && (fabs(dsum - dknown_sum) > rounding_error)) {
    fprintf(stderr,
            "Error in sum with doubles: Result was %f"
            " instead of: %f (Difference: %E)\n",
            dsum, dknown_sum, dsum - dknown_sum);
    result++;
  }
  dpt = 1;
  for (j = 0; j < DOUBLE_DIGITS; ++j) {
    dpt *= dt;
  }
  ddiff = (1 - dpt) / (1 - dt);
#pragma omp parallel
  { //phase id:6
    int i; //phase id:6
#pragma omp for
    for (i = 0; i < DOUBLE_DIGITS; ++i) { //phase id:7
      drace_read(&dt, omp_get_thread_num(), 7, 201);
      drace_atomic_read(&ddiff, omp_get_thread_num(), 7, 201);
      drace_atomic_write(&ddiff, omp_get_thread_num(), 7, 201);
#pragma omp atomic
      ddiff -= pow(dt, i); //phase id:7
    } //phase id:7
  } //phase id:7
  if (fabs(ddiff) > rounding_error) {
    fprintf(stderr,
            "Error in difference with doubles: Result was %E instead of 0.0\n",
            ddiff);
    result++;
  }
#pragma omp parallel
  { //phase id:8
    int i; //phase id:8
#pragma omp for
    for (i = 1; i <= MAX_FACTOR; i++) { //phase id:9
      drace_atomic_read(&product, omp_get_thread_num(), 9, 216);
      drace_atomic_write(&product, omp_get_thread_num(), 9, 216);
#pragma omp atomic
      product *= i; //phase id:9
    } //phase id:9
  } //phase id:9
  known_product = KNOWN_PRODUCT;
  if (known_product != product) {
    fprintf(stderr,
            "Error in product with integers: Result was %d instead of %d\n",
            product, known_product);
    result++;
  }
  product = KNOWN_PRODUCT;
#pragma omp parallel
  { //phase id:10
    int i; //phase id:10
#pragma omp for
    for (i = 1; i <= MAX_FACTOR; ++i) { //phase id:11
      drace_atomic_read(&product, omp_get_thread_num(), 11, 233);
      drace_atomic_write(&product, omp_get_thread_num(), 11, 233);
#pragma omp atomic
      product /= i; //phase id:11
    } //phase id:11
  } //phase id:11
  if (product != 1) {
    fprintf(stderr,
            "Error in product division with integers: Result was %d"
            " instead of 1\n",
            product);
    result++;
  }
  div = 5.0E+5;
#pragma omp parallel
  { //phase id:12
    int i; //phase id:12
#pragma omp for
    for (i = 1; i <= MAX_FACTOR; i++) { //phase id:13
      drace_atomic_read(&div, omp_get_thread_num(), 13, 250);
      drace_atomic_write(&div, omp_get_thread_num(), 13, 250);
#pragma omp atomic
      div /= i; //phase id:13
    } //phase id:13
  } //phase id:13
  if (fabs(div - 0.137787) >= 1.0E-4) {
    result++;
    fprintf(stderr,
            "Error in division with double: Result was %f"
            " instead of 0.137787\n",
            div);
  }
  x = 0;
#pragma omp parallel
  { //phase id:14
    int i; //phase id:14
#pragma omp for
    for (i = 0; i < LOOPCOUNT; ++i) { //phase id:15
      drace_atomic_read(&x, omp_get_thread_num(), 15, 267);
      drace_atomic_write(&x, omp_get_thread_num(), 15, 267);
#pragma omp atomic
      x++; //phase id:15
    } //phase id:15
  } //phase id:15
  if (x != LOOPCOUNT) {
    result++;
    fprintf(stderr, "Error in ++\n");
  }
#pragma omp parallel
  { //phase id:16
    int i; //phase id:16
#pragma omp for
    for (i = 0; i < LOOPCOUNT; ++i) { //phase id:17
      drace_atomic_read(&x, omp_get_thread_num(), 17, 280);
      drace_atomic_write(&x, omp_get_thread_num(), 17, 280);
#pragma omp atomic
      x--; //phase id:17
    } //phase id:17
  } //phase id:17
  if (x != 0) {
    result++;
    fprintf(stderr, "Error in --\n");
  }
  for (j = 0; j < LOOPCOUNT; ++j) {
    logics[j] = 1;
  }
  bit_and = 1;
#pragma omp parallel
  { //phase id:18
    int i; //phase id:18
#pragma omp for
    for (i = 0; i < LOOPCOUNT; ++i) { //phase id:19
      drace_read(&logics, omp_get_thread_num(), 19, 297);
      drace_read(&logics[i], omp_get_thread_num(), 19, 297);
      drace_atomic_read(&bit_and, omp_get_thread_num(), 19, 297);
      drace_atomic_write(&bit_and, omp_get_thread_num(), 19, 297);
#pragma omp atomic
      bit_and &= logics[i]; //phase id:19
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
    int i; //phase id:20
#pragma omp for
    for (i = 0; i < LOOPCOUNT; ++i) { //phase id:21
      drace_read(&logics, omp_get_thread_num(), 21, 312);
      drace_read(&logics[i], omp_get_thread_num(), 21, 312);
      drace_atomic_read(&bit_and, omp_get_thread_num(), 21, 312);
      drace_atomic_write(&bit_and, omp_get_thread_num(), 21, 312);
#pragma omp atomic
      bit_and &= logics[i]; //phase id:21
    } //phase id:21
  } //phase id:21
  if (bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 2\n");
  }
  for (j = 0; j < LOOPCOUNT; j++) {
    logics[j] = 0;
  }
  bit_or = 0;
#pragma omp parallel
  { //phase id:22
    int i; //phase id:22
#pragma omp for
    for (i = 0; i < LOOPCOUNT; ++i) { //phase id:23
      drace_read(&logics, omp_get_thread_num(), 23, 329);
      drace_read(&logics[i], omp_get_thread_num(), 23, 329);
      drace_atomic_read(&bit_or, omp_get_thread_num(), 23, 329);
      drace_atomic_write(&bit_or, omp_get_thread_num(), 23, 329);
#pragma omp atomic
      bit_or |= logics[i]; //phase id:23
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
    int i; //phase id:24
#pragma omp for
    for (i = 0; i < LOOPCOUNT; ++i) { //phase id:25
      drace_read(&logics, omp_get_thread_num(), 25, 344);
      drace_read(&logics[i], omp_get_thread_num(), 25, 344);
      drace_atomic_read(&bit_or, omp_get_thread_num(), 25, 344);
      drace_atomic_write(&bit_or, omp_get_thread_num(), 25, 344);
#pragma omp atomic
      bit_or |= logics[i]; //phase id:25
    } //phase id:25
  } //phase id:25
  if (!bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 2\n");
  }
  for (j = 0; j < LOOPCOUNT; j++) {
    logics[j] = 0;
  }
  exclusiv_bit_or = 0;
#pragma omp parallel
  { //phase id:26
    int i; //phase id:26
#pragma omp for
    for (i = 0; i < LOOPCOUNT; ++i) { //phase id:27
      drace_read(&logics, omp_get_thread_num(), 27, 361);
      drace_read(&logics[i], omp_get_thread_num(), 27, 361);
      drace_atomic_read(&exclusiv_bit_or, omp_get_thread_num(), 27, 361);
      drace_atomic_write(&exclusiv_bit_or, omp_get_thread_num(), 27, 361);
#pragma omp atomic
      exclusiv_bit_or ^= logics[i]; //phase id:27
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
    int i; //phase id:28
#pragma omp for
    for (i = 0; i < LOOPCOUNT; ++i) { //phase id:29
      drace_read(&logics, omp_get_thread_num(), 29, 376);
      drace_read(&logics[i], omp_get_thread_num(), 29, 376);
      drace_atomic_read(&exclusiv_bit_or, omp_get_thread_num(), 29, 376);
      drace_atomic_write(&exclusiv_bit_or, omp_get_thread_num(), 29, 376);
#pragma omp atomic
      exclusiv_bit_or ^= logics[i]; //phase id:29
    } //phase id:29
  } //phase id:29
  if (!exclusiv_bit_or) {
    result++;
    fprintf(stderr, "Error in EXCLUSIV BIT OR part 2\n");
  }
  x = 1;
#pragma omp parallel
  { //phase id:30
    int i; //phase id:30
#pragma omp for
    for (i = 0; i < 10; ++i) { //phase id:31
      drace_atomic_read(&x, omp_get_thread_num(), 31, 390);
      drace_atomic_write(&x, omp_get_thread_num(), 31, 390);
#pragma omp atomic
      x <<= 1; //phase id:31
    } //phase id:31
  } //phase id:31
  if (x != 1024) {
    result++;
    fprintf(stderr, "Error in <<\n");
    x = 1024;
  }
#pragma omp parallel
  { //phase id:32
    int i; //phase id:32
#pragma omp for
    for (i = 0; i < 10; ++i) { //phase id:33
      drace_atomic_read(&x, omp_get_thread_num(), 33, 404);
      drace_atomic_write(&x, omp_get_thread_num(), 33, 404);
#pragma omp atomic
      x >>= 1; //phase id:33
    } //phase id:33
  } //phase id:33
  if (x != 1) {
    result++;
    fprintf(stderr, "Error in >>\n");
  }
  return (result == 0);
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_atomic()) {
      num_failed++;
    }
  }
  return num_failed;
}
