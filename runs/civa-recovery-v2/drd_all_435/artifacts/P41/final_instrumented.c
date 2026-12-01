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
int test_omp_sections_reduction() {
  int sum;
  int known_sum;
  double dpt, dsum;
  double dknown_sum;
  double dt = 0.5;
  double rounding_error = 1.E-9;
  int diff;
  double ddiff;
  int product;
  int known_product;
  int logic_and;
  int bit_and;
  int logic_or;
  int bit_or;
  int exclusiv_bit_or;
  int logics[1000];
  int i;
  int result;
  sum = 7;
  dpt = 1;
  dsum = 0;
  product = 1;
  logic_and = 1;
  bit_and = 1;
  logic_or = 0;
  bit_or = 0;
  exclusiv_bit_or = 0;
  result = 0;
  dt = 1. / 3.;
  known_sum = (999 * 1000) / 2 + 7;
#pragma omp parallel
  { //phase id:0
#pragma omp sections private(i) reduction(+ : sum)
    { //phase id:0
#pragma omp section
      { //phase id:0
        for (i = 1; i < 300; i++) { //phase id:0
          sum = sum + i; //phase id:0
        } //phase id:0
      } //phase id:0
#pragma omp section
      { //phase id:0
        for (i = 300; i < 700; i++) { //phase id:0
          sum = sum + i; //phase id:0
        } //phase id:0
      } //phase id:0
#pragma omp section
      { //phase id:1
        for (i = 700; i < 1000; i++) { //phase id:1
          sum = sum + i; //phase id:1
        } //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
  if (known_sum != sum) {
    ++result;
    fprintf(stderr,
            "Error in sum with integers: Result was %d"
            " instead of %d\n",
            sum, known_sum);
  }
  diff = (999 * 1000) / 2;
#pragma omp parallel
  { //phase id:2
#pragma omp sections private(i) reduction(- : diff)
    { //phase id:2
#pragma omp section
      { //phase id:2
        for (i = 1; i < 300; i++) { //phase id:2
          diff = diff - i; //phase id:2
        } //phase id:2
      } //phase id:2
#pragma omp section
      { //phase id:2
        for (i = 300; i < 700; i++) { //phase id:2
          diff = diff - i; //phase id:2
        } //phase id:2
      } //phase id:2
#pragma omp section
      { //phase id:3
        for (i = 700; i < 1000; i++) { //phase id:3
          diff = diff - i; //phase id:3
        } //phase id:3
      } //phase id:3
    } //phase id:3
  } //phase id:3
  if (diff != 0) {
    result++;
    fprintf(stderr,
            "Error in Difference with integers: Result was %d"
            " instead of 0.\n",
            diff);
  }
  for (i = 0; i < 20; ++i) {
    dpt *= dt;
  }
  dknown_sum = (1 - dpt) / (1 - dt);
#pragma omp parallel
  { //phase id:4
#pragma omp sections private(i) reduction(+ : dsum)
    { //phase id:4
#pragma omp section
      { //phase id:4
        for (i = 0; i < 6; ++i) { //phase id:4
          drace_read(&dt, omp_get_thread_num(), 4, 212);
          dsum += pow(dt, i); //phase id:4
        } //phase id:4
      } //phase id:4
#pragma omp section
      { //phase id:4
        for (i = 6; i < 12; ++i) { //phase id:4
          drace_read(&dt, omp_get_thread_num(), 4, 218);
          dsum += pow(dt, i); //phase id:4
        } //phase id:4
      } //phase id:4
#pragma omp section
      { //phase id:5
        for (i = 12; i < 20; ++i) { //phase id:5
          drace_read(&dt, omp_get_thread_num(), 5, 224);
          dsum += pow(dt, i); //phase id:5
        } //phase id:5
      } //phase id:5
    } //phase id:5
  } //phase id:5
  if (fabs(dsum - dknown_sum) > rounding_error) {
    result++;
    fprintf(stderr,
            "Error in sum with doubles: Result was %f"
            " instead of %f (Difference: %E)\n",
            dsum, dknown_sum, dsum - dknown_sum);
  }
  dpt = 1;
  for (i = 0; i < 20; ++i) {
    dpt *= dt;
  }
  fprintf(stderr, "\n");
  ddiff = (1 - dpt) / (1 - dt);
#pragma omp parallel
  { //phase id:6
#pragma omp sections private(i) reduction(- : ddiff)
    { //phase id:6
#pragma omp section
      { //phase id:6
        for (i = 0; i < 6; ++i) { //phase id:6
          drace_read(&dt, omp_get_thread_num(), 6, 249);
          ddiff -= pow(dt, i); //phase id:6
        } //phase id:6
      } //phase id:6
#pragma omp section
      { //phase id:6
        for (i = 6; i < 12; ++i) { //phase id:6
          drace_read(&dt, omp_get_thread_num(), 6, 255);
          ddiff -= pow(dt, i); //phase id:6
        } //phase id:6
      } //phase id:6
#pragma omp section
      { //phase id:7
        for (i = 12; i < 20; ++i) { //phase id:7
          drace_read(&dt, omp_get_thread_num(), 7, 261);
          ddiff -= pow(dt, i); //phase id:7
        } //phase id:7
      } //phase id:7
    } //phase id:7
  } //phase id:7
  if (fabs(ddiff) > rounding_error) {
    result++;
    fprintf(stderr,
            "Error in Difference with doubles: Result was %E"
            " instead of 0.0\n",
            ddiff);
  }
  known_product = 3628800;
#pragma omp parallel
  { //phase id:8
#pragma omp sections private(i) reduction(* : product)
    { //phase id:8
#pragma omp section
      { //phase id:8
        for (i = 1; i < 3; i++) { //phase id:8
          product *= i; //phase id:8
        } //phase id:8
      } //phase id:8
#pragma omp section
      { //phase id:8
        for (i = 3; i < 7; i++) { //phase id:8
          product *= i; //phase id:8
        } //phase id:8
      } //phase id:8
#pragma omp section
      { //phase id:9
        for (i = 7; i < 11; i++) { //phase id:9
          product *= i; //phase id:9
        } //phase id:9
      } //phase id:9
    } //phase id:9
  } //phase id:9
  if (known_product != product) {
    result++;
    fprintf(stderr,
            "Error in Product with integers: Result was %d"
            " instead of %d\n",
            product, known_product);
  }
  for (i = 0; i < 1000; i++) {
    logics[i] = 1;
  }
#pragma omp parallel
  { //phase id:10
#pragma omp sections private(i) reduction(&& : logic_and)
    { //phase id:10
#pragma omp section
      { //phase id:10
        for (i = 1; i < 300; i++) { //phase id:10
          drace_read(&logics[i], omp_get_thread_num(), 10, 315);
          logic_and = (logic_and && logics[i]); //phase id:10
        } //phase id:10
      } //phase id:10
#pragma omp section
      { //phase id:10
        for (i = 300; i < 700; i++) { //phase id:10
          drace_read(&logics[i], omp_get_thread_num(), 10, 321);
          logic_and = (logic_and && logics[i]); //phase id:10
        } //phase id:10
      } //phase id:10
#pragma omp section
      { //phase id:11
        for (i = 700; i < 1000; i++) { //phase id:11
          drace_read(&logics[i], omp_get_thread_num(), 11, 327);
          logic_and = (logic_and && logics[i]); //phase id:11
        } //phase id:11
      } //phase id:11
    } //phase id:11
  } //phase id:11
  if (!logic_and) {
    result++;
    fprintf(stderr, "Error in logic AND part 1\n");
  }
  logic_and = 1;
  logics[501] = 0;
#pragma omp parallel
  { //phase id:12
#pragma omp sections private(i) reduction(&& : logic_and)
    { //phase id:12
#pragma omp section
      { //phase id:12
        for (i = 1; i < 300; i++) { //phase id:12
          drace_read(&logics[i], omp_get_thread_num(), 12, 345);
          logic_and = (logic_and && logics[i]); //phase id:12
        } //phase id:12
      } //phase id:12
#pragma omp section
      { //phase id:12
        for (i = 300; i < 700; i++) { //phase id:12
          drace_read(&logics[i], omp_get_thread_num(), 12, 351);
          logic_and = (logic_and && logics[i]); //phase id:12
        } //phase id:12
      } //phase id:12
#pragma omp section
      { //phase id:13
        for (i = 700; i < 1000; i++) { //phase id:13
          drace_read(&logics[i], omp_get_thread_num(), 13, 357);
          logic_and = (logic_and && logics[i]); //phase id:13
        } //phase id:13
      } //phase id:13
    } //phase id:13
  } //phase id:13
  if (logic_and) {
    result++;
    fprintf(stderr, "Error in logic AND part 2\n");
  }
  for (i = 0; i < 1000; i++) {
    logics[i] = 0;
  }
#pragma omp parallel
  { //phase id:14
#pragma omp sections private(i) reduction(|| : logic_or)
    { //phase id:14
#pragma omp section
      { //phase id:14
        for (i = 1; i < 300; i++) { //phase id:14
          drace_read(&logics[i], omp_get_thread_num(), 14, 376);
          logic_or = (logic_or || logics[i]); //phase id:14
        } //phase id:14
      } //phase id:14
#pragma omp section
      { //phase id:14
        for (i = 300; i < 700; i++) { //phase id:14
          drace_read(&logics[i], omp_get_thread_num(), 14, 382);
          logic_or = (logic_or || logics[i]); //phase id:14
        } //phase id:14
      } //phase id:14
#pragma omp section
      { //phase id:15
        for (i = 700; i < 1000; i++) { //phase id:15
          drace_read(&logics[i], omp_get_thread_num(), 15, 388);
          logic_or = (logic_or || logics[i]); //phase id:15
        } //phase id:15
      } //phase id:15
    } //phase id:15
  } //phase id:15
  if (logic_or) {
    result++;
    fprintf(stderr, "\nError in logic OR part 1\n");
  }
  logic_or = 0;
  logics[501] = 1;
#pragma omp parallel
  { //phase id:16
#pragma omp sections private(i) reduction(|| : logic_or)
    { //phase id:16
#pragma omp section
      { //phase id:16
        for (i = 1; i < 300; i++) { //phase id:16
          drace_read(&logics[i], omp_get_thread_num(), 16, 406);
          logic_or = (logic_or || logics[i]); //phase id:16
        } //phase id:16
      } //phase id:16
#pragma omp section
      { //phase id:16
        for (i = 300; i < 700; i++) { //phase id:16
          drace_read(&logics[i], omp_get_thread_num(), 16, 412);
          logic_or = (logic_or || logics[i]); //phase id:16
        } //phase id:16
      } //phase id:16
#pragma omp section
      { //phase id:17
        for (i = 700; i < 1000; i++) { //phase id:17
          drace_read(&logics[i], omp_get_thread_num(), 17, 418);
          logic_or = (logic_or || logics[i]); //phase id:17
        } //phase id:17
      } //phase id:17
    } //phase id:17
  } //phase id:17
  if (!logic_or) {
    result++;
    fprintf(stderr, "Error in logic OR part 2\n");
  }
  for (i = 0; i < 1000; ++i) {
    logics[i] = 1;
  }
#pragma omp parallel
  { //phase id:18
#pragma omp sections private(i) reduction(& : bit_and)
    { //phase id:18
#pragma omp section
      { //phase id:18
        for (i = 0; i < 300; ++i) { //phase id:18
          drace_read(&logics[i], omp_get_thread_num(), 18, 437);
          bit_and = (bit_and & logics[i]); //phase id:18
        } //phase id:18
      } //phase id:18
#pragma omp section
      { //phase id:18
        for (i = 300; i < 700; ++i) { //phase id:18
          drace_read(&logics[i], omp_get_thread_num(), 18, 443);
          bit_and = (bit_and & logics[i]); //phase id:18
        } //phase id:18
      } //phase id:18
#pragma omp section
      { //phase id:19
        for (i = 700; i < 1000; ++i) { //phase id:19
          drace_read(&logics[i], omp_get_thread_num(), 19, 449);
          bit_and = (bit_and & logics[i]); //phase id:19
        } //phase id:19
      } //phase id:19
    } //phase id:19
  } //phase id:19
  if (!bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 1\n");
  }
  bit_and = 1;
  logics[501] = 0;
#pragma omp parallel
  { //phase id:20
#pragma omp sections private(i) reduction(& : bit_and)
    { //phase id:20
#pragma omp section
      { //phase id:20
        for (i = 0; i < 300; ++i) { //phase id:20
          drace_read(&logics[i], omp_get_thread_num(), 20, 467);
          bit_and = bit_and & logics[i]; //phase id:20
        } //phase id:20
      } //phase id:20
#pragma omp section
      { //phase id:20
        for (i = 300; i < 700; ++i) { //phase id:20
          drace_read(&logics[i], omp_get_thread_num(), 20, 473);
          bit_and = bit_and & logics[i]; //phase id:20
        } //phase id:20
      } //phase id:20
#pragma omp section
      { //phase id:21
        for (i = 700; i < 1000; ++i) { //phase id:21
          drace_read(&logics[i], omp_get_thread_num(), 21, 479);
          bit_and = bit_and & logics[i]; //phase id:21
        } //phase id:21
      } //phase id:21
    } //phase id:21
  } //phase id:21
  if (bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 2\n");
  }
  for (i = 0; i < 1000; i++) {
    logics[i] = 0;
  }
#pragma omp parallel
  { //phase id:22
#pragma omp sections private(i) reduction(| : bit_or)
    { //phase id:22
#pragma omp section
      { //phase id:22
        for (i = 0; i < 300; ++i) { //phase id:22
          drace_read(&logics[i], omp_get_thread_num(), 22, 498);
          bit_or = bit_or | logics[i]; //phase id:22
        } //phase id:22
      } //phase id:22
#pragma omp section
      { //phase id:22
        for (i = 300; i < 700; ++i) { //phase id:22
          drace_read(&logics[i], omp_get_thread_num(), 22, 504);
          bit_or = bit_or | logics[i]; //phase id:22
        } //phase id:22
      } //phase id:22
#pragma omp section
      { //phase id:23
        for (i = 700; i < 1000; ++i) { //phase id:23
          drace_read(&logics[i], omp_get_thread_num(), 23, 510);
          bit_or = bit_or | logics[i]; //phase id:23
        } //phase id:23
      } //phase id:23
    } //phase id:23
  } //phase id:23
  if (bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 1\n");
  }
  bit_or = 0;
  logics[501] = 1;
#pragma omp parallel
  { //phase id:24
#pragma omp sections private(i) reduction(| : bit_or)
    { //phase id:24
#pragma omp section
      { //phase id:24
        for (i = 0; i < 300; ++i) { //phase id:24
          drace_read(&logics[i], omp_get_thread_num(), 24, 528);
          bit_or = bit_or | logics[i]; //phase id:24
        } //phase id:24
      } //phase id:24
#pragma omp section
      { //phase id:24
        for (i = 300; i < 700; ++i) { //phase id:24
          drace_read(&logics[i], omp_get_thread_num(), 24, 534);
          bit_or = bit_or | logics[i]; //phase id:24
        } //phase id:24
      } //phase id:24
#pragma omp section
      { //phase id:25
        for (i = 700; i < 1000; ++i) { //phase id:25
          drace_read(&logics[i], omp_get_thread_num(), 25, 540);
          bit_or = bit_or | logics[i]; //phase id:25
        } //phase id:25
      } //phase id:25
    } //phase id:25
  } //phase id:25
  if (!bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 2\n");
  }
  for (i = 0; i < 1000; i++) {
    logics[i] = 0;
  }
#pragma omp parallel
  { //phase id:26
#pragma omp sections private(i) reduction(^ : exclusiv_bit_or)
    { //phase id:26
#pragma omp section
      { //phase id:26
        for (i = 0; i < 300; ++i) { //phase id:26
          drace_read(&logics[i], omp_get_thread_num(), 26, 559);
          exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:26
        } //phase id:26
      } //phase id:26
#pragma omp section
      { //phase id:26
        for (i = 300; i < 700; ++i) { //phase id:26
          drace_read(&logics[i], omp_get_thread_num(), 26, 565);
          exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:26
        } //phase id:26
      } //phase id:26
#pragma omp section
      { //phase id:27
        for (i = 700; i < 1000; ++i) { //phase id:27
          drace_read(&logics[i], omp_get_thread_num(), 27, 571);
          exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:27
        } //phase id:27
      } //phase id:27
    } //phase id:27
  } //phase id:27
  if (exclusiv_bit_or) {
    result++;
    fprintf(stderr, "Error in EXCLUSIV BIT OR part 1\n");
  }
  exclusiv_bit_or = 0;
  logics[501] = 1;
#pragma omp parallel
  { //phase id:28
#pragma omp sections private(i) reduction(^ : exclusiv_bit_or)
    { //phase id:28
#pragma omp section
      { //phase id:28
        for (i = 0; i < 300; ++i) { //phase id:28
          drace_read(&logics[i], omp_get_thread_num(), 28, 589);
          exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:28
        } //phase id:28
      } //phase id:28
#pragma omp section
      { //phase id:28
        for (i = 300; i < 700; ++i) { //phase id:28
          drace_read(&logics[i], omp_get_thread_num(), 28, 595);
          exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:28
        } //phase id:28
      } //phase id:28
#pragma omp section
      { //phase id:29
        for (i = 700; i < 1000; ++i) { //phase id:29
          drace_read(&logics[i], omp_get_thread_num(), 29, 601);
          exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:29
        } //phase id:29
      } //phase id:29
    } //phase id:29
  } //phase id:29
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
    if (!test_omp_sections_reduction()) {
      num_failed++;
    }
  }
  return num_failed;
}
