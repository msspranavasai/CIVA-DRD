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
int test_omp_parallel_sections_reduction() {
  int sum;
  int known_sum;
  double dpt;
  double dsum;
  double dknown_sum;
  double dt = 0.5;
  double rounding_error = 1.E-5;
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
  dsum = 0;
  product = 1;
  dpt = 1;
  logic_and = 1;
  bit_and = 1;
  logic_or = 0;
  bit_or = 0;
  exclusiv_bit_or = 0;
  result = 0;
  known_sum = (999 * 1000) / 2 + 7;
#pragma omp parallel sections private(i) reduction(+ : sum)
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
    { //phase id:0
      for (i = 700; i < 1000; i++) { //phase id:0
        sum = sum + i; //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  if (known_sum != sum) {
    result++;
    fprintf(stderr,
            "Error in sum with integers: Result was %d"
            " instead of %d.\n",
            sum, known_sum);
  }
  diff = (999 * 1000) / 2;
#pragma omp parallel sections private(i) reduction(- : diff)
  { //phase id:1
#pragma omp section
    { //phase id:1
      for (i = 1; i < 300; i++) { //phase id:1
        diff = diff - i; //phase id:1
      } //phase id:1
    } //phase id:1
#pragma omp section
    { //phase id:1
      for (i = 300; i < 700; i++) { //phase id:1
        diff = diff - i; //phase id:1
      } //phase id:1
    } //phase id:1
#pragma omp section
    { //phase id:1
      for (i = 700; i < 1000; i++) { //phase id:1
        diff = diff - i; //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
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
#pragma omp parallel sections private(i) reduction(+ : dsum)
  { //phase id:2
#pragma omp section
    { //phase id:2
      for (i = 0; i < 6; ++i) { //phase id:2
        drace_read(&dt, omp_get_thread_num(), 2, 204);
        dsum += pow(dt, i); //phase id:2
      } //phase id:2
    } //phase id:2
#pragma omp section
    { //phase id:2
      for (i = 6; i < 12; ++i) { //phase id:2
        drace_read(&dt, omp_get_thread_num(), 2, 210);
        dsum += pow(dt, i); //phase id:2
      } //phase id:2
    } //phase id:2
#pragma omp section
    { //phase id:2
      for (i = 12; i < 20; ++i) { //phase id:2
        drace_read(&dt, omp_get_thread_num(), 2, 216);
        dsum += pow(dt, i); //phase id:2
      } //phase id:2
    } //phase id:2
  } //phase id:2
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
#pragma omp parallel sections private(i) reduction(- : ddiff)
  { //phase id:3
#pragma omp section
    { //phase id:3
      for (i = 0; i < 6; ++i) { //phase id:3
        drace_read(&dt, omp_get_thread_num(), 3, 238);
        ddiff -= pow(dt, i); //phase id:3
      } //phase id:3
    } //phase id:3
#pragma omp section
    { //phase id:3
      for (i = 6; i < 12; ++i) { //phase id:3
        drace_read(&dt, omp_get_thread_num(), 3, 244);
        ddiff -= pow(dt, i); //phase id:3
      } //phase id:3
    } //phase id:3
#pragma omp section
    { //phase id:3
      for (i = 12; i < 20; ++i) { //phase id:3
        drace_read(&dt, omp_get_thread_num(), 3, 250);
        ddiff -= pow(dt, i); //phase id:3
      } //phase id:3
    } //phase id:3
  } //phase id:3
  if (fabs(ddiff) > rounding_error) {
    result++;
    fprintf(stderr,
            "Error in Difference with doubles: Result was %E"
            " instead of 0.0\n",
            ddiff);
  }
  known_product = 3628800;
#pragma omp parallel sections private(i) reduction(* : product)
  { //phase id:4
#pragma omp section
    { //phase id:4
      for (i = 1; i < 3; i++) { //phase id:4
        product *= i; //phase id:4
      } //phase id:4
    } //phase id:4
#pragma omp section
    { //phase id:4
      for (i = 3; i < 7; i++) { //phase id:4
        product *= i; //phase id:4
      } //phase id:4
    } //phase id:4
#pragma omp section
    { //phase id:4
      for (i = 7; i < 11; i++) { //phase id:4
        product *= i; //phase id:4
      } //phase id:4
    } //phase id:4
  } //phase id:4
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
#pragma omp parallel sections private(i) reduction(&& : logic_and)
  { //phase id:5
#pragma omp section
    { //phase id:5
      for (i = 1; i < 300; i++) { //phase id:5
        drace_read(&logics[i], omp_get_thread_num(), 5, 298);
        logic_and = (logic_and && logics[i]); //phase id:5
      } //phase id:5
    } //phase id:5
#pragma omp section
    { //phase id:5
      for (i = 300; i < 700; i++) { //phase id:5
        drace_read(&logics[i], omp_get_thread_num(), 5, 304);
        logic_and = (logic_and && logics[i]); //phase id:5
      } //phase id:5
    } //phase id:5
#pragma omp section
    { //phase id:5
      for (i = 700; i < 1000; i++) { //phase id:5
        drace_read(&logics[i], omp_get_thread_num(), 5, 310);
        logic_and = (logic_and && logics[i]); //phase id:5
      } //phase id:5
    } //phase id:5
  } //phase id:5
  if (!logic_and) {
    result++;
    fprintf(stderr, "Error in logic AND part 1\n");
  }
  logic_and = 1;
  logics[501] = 0;
#pragma omp parallel sections private(i) reduction(&& : logic_and)
  { //phase id:6
#pragma omp section
    { //phase id:6
      for (i = 1; i < 300; i++) { //phase id:6
        drace_read(&logics[i], omp_get_thread_num(), 6, 325);
        logic_and = (logic_and && logics[i]); //phase id:6
      } //phase id:6
    } //phase id:6
#pragma omp section
    { //phase id:6
      for (i = 300; i < 700; i++) { //phase id:6
        drace_read(&logics[i], omp_get_thread_num(), 6, 331);
        logic_and = (logic_and && logics[i]); //phase id:6
      } //phase id:6
    } //phase id:6
#pragma omp section
    { //phase id:6
      for (i = 700; i < 1000; i++) { //phase id:6
        drace_read(&logics[i], omp_get_thread_num(), 6, 337);
        logic_and = (logic_and && logics[i]); //phase id:6
      } //phase id:6
    } //phase id:6
  } //phase id:6
  if (logic_and) {
    result++;
    fprintf(stderr, "Error in logic AND part 2");
  }
  for (i = 0; i < 1000; i++) {
    logics[i] = 0;
  }
#pragma omp parallel sections private(i) reduction(|| : logic_or)
  { //phase id:7
#pragma omp section
    { //phase id:7
      for (i = 1; i < 300; i++) { //phase id:7
        drace_read(&logics[i], omp_get_thread_num(), 7, 353);
        logic_or = (logic_or || logics[i]); //phase id:7
      } //phase id:7
    } //phase id:7
#pragma omp section
    { //phase id:7
      for (i = 300; i < 700; i++) { //phase id:7
        drace_read(&logics[i], omp_get_thread_num(), 7, 359);
        logic_or = (logic_or || logics[i]); //phase id:7
      } //phase id:7
    } //phase id:7
#pragma omp section
    { //phase id:7
      for (i = 700; i < 1000; i++) { //phase id:7
        drace_read(&logics[i], omp_get_thread_num(), 7, 365);
        logic_or = (logic_or || logics[i]); //phase id:7
      } //phase id:7
    } //phase id:7
  } //phase id:7
  if (logic_or) {
    result++;
    fprintf(stderr, "Error in logic OR part 1\n");
  }
  logic_or = 0;
  logics[501] = 1;
#pragma omp parallel sections private(i) reduction(|| : logic_or)
  { //phase id:8
#pragma omp section
    { //phase id:8
      for (i = 1; i < 300; i++) { //phase id:8
        drace_read(&logics[i], omp_get_thread_num(), 8, 380);
        logic_or = (logic_or || logics[i]); //phase id:8
      } //phase id:8
    } //phase id:8
#pragma omp section
    { //phase id:8
      for (i = 300; i < 700; i++) { //phase id:8
        drace_read(&logics[i], omp_get_thread_num(), 8, 386);
        logic_or = (logic_or || logics[i]); //phase id:8
      } //phase id:8
    } //phase id:8
#pragma omp section
    { //phase id:8
      for (i = 700; i < 1000; i++) { //phase id:8
        drace_read(&logics[i], omp_get_thread_num(), 8, 392);
        logic_or = (logic_or || logics[i]); //phase id:8
      } //phase id:8
    } //phase id:8
  } //phase id:8
  if (!logic_or) {
    result++;
    fprintf(stderr, "Error in logic OR part 2\n");
  }
  for (i = 0; i < 1000; ++i) {
    logics[i] = 1;
  }
#pragma omp parallel sections private(i) reduction(& : bit_and)
  { //phase id:9
#pragma omp section
    { //phase id:9
      for (i = 0; i < 300; ++i) { //phase id:9
        drace_read(&logics[i], omp_get_thread_num(), 9, 408);
        bit_and = (bit_and & logics[i]); //phase id:9
      } //phase id:9
    } //phase id:9
#pragma omp section
    { //phase id:9
      for (i = 300; i < 700; ++i) { //phase id:9
        drace_read(&logics[i], omp_get_thread_num(), 9, 414);
        bit_and = (bit_and & logics[i]); //phase id:9
      } //phase id:9
    } //phase id:9
#pragma omp section
    { //phase id:9
      for (i = 700; i < 1000; ++i) { //phase id:9
        drace_read(&logics[i], omp_get_thread_num(), 9, 420);
        bit_and = (bit_and & logics[i]); //phase id:9
      } //phase id:9
    } //phase id:9
  } //phase id:9
  if (!bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 1\n");
  }
  bit_and = 1;
  logics[501] = 0;
#pragma omp parallel sections private(i) reduction(& : bit_and)
  { //phase id:10
#pragma omp section
    { //phase id:10
      for (i = 0; i < 300; ++i) { //phase id:10
        drace_read(&logics[i], omp_get_thread_num(), 10, 435);
        bit_and = bit_and & logics[i]; //phase id:10
      } //phase id:10
    } //phase id:10
#pragma omp section
    { //phase id:10
      for (i = 300; i < 700; ++i) { //phase id:10
        drace_read(&logics[i], omp_get_thread_num(), 10, 441);
        bit_and = bit_and & logics[i]; //phase id:10
      } //phase id:10
    } //phase id:10
#pragma omp section
    { //phase id:10
      for (i = 700; i < 1000; ++i) { //phase id:10
        drace_read(&logics[i], omp_get_thread_num(), 10, 447);
        bit_and = bit_and & logics[i]; //phase id:10
      } //phase id:10
    } //phase id:10
  } //phase id:10
  if (bit_and) {
    result++;
    fprintf(stderr, "Error in BIT AND part 2");
  }
  for (i = 0; i < 1000; i++) {
    logics[i] = 0;
  }
#pragma omp parallel sections private(i) reduction(| : bit_or)
  { //phase id:11
#pragma omp section
    { //phase id:11
      for (i = 0; i < 300; ++i) { //phase id:11
        drace_read(&logics[i], omp_get_thread_num(), 11, 463);
        bit_or = bit_or | logics[i]; //phase id:11
      } //phase id:11
    } //phase id:11
#pragma omp section
    { //phase id:11
      for (i = 300; i < 700; ++i) { //phase id:11
        drace_read(&logics[i], omp_get_thread_num(), 11, 469);
        bit_or = bit_or | logics[i]; //phase id:11
      } //phase id:11
    } //phase id:11
#pragma omp section
    { //phase id:11
      for (i = 700; i < 1000; ++i) { //phase id:11
        drace_read(&logics[i], omp_get_thread_num(), 11, 475);
        bit_or = bit_or | logics[i]; //phase id:11
      } //phase id:11
    } //phase id:11
  } //phase id:11
  if (bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 1\n");
  }
  bit_or = 0;
  logics[501] = 1;
#pragma omp parallel sections private(i) reduction(| : bit_or)
  { //phase id:12
#pragma omp section
    { //phase id:12
      for (i = 0; i < 300; ++i) { //phase id:12
        drace_read(&logics[i], omp_get_thread_num(), 12, 490);
        bit_or = bit_or | logics[i]; //phase id:12
      } //phase id:12
    } //phase id:12
#pragma omp section
    { //phase id:12
      for (i = 300; i < 700; ++i) { //phase id:12
        drace_read(&logics[i], omp_get_thread_num(), 12, 496);
        bit_or = bit_or | logics[i]; //phase id:12
      } //phase id:12
    } //phase id:12
#pragma omp section
    { //phase id:12
      for (i = 700; i < 1000; ++i) { //phase id:12
        drace_read(&logics[i], omp_get_thread_num(), 12, 502);
        bit_or = bit_or | logics[i]; //phase id:12
      } //phase id:12
    } //phase id:12
  } //phase id:12
  if (!bit_or) {
    result++;
    fprintf(stderr, "Error in BIT OR part 2\n");
  }
  for (i = 0; i < 1000; i++) {
    logics[i] = 0;
  }
#pragma omp parallel sections private(i) reduction(^ : exclusiv_bit_or)
  { //phase id:13
#pragma omp section
    { //phase id:13
      for (i = 0; i < 300; ++i) { //phase id:13
        drace_read(&logics[i], omp_get_thread_num(), 13, 518);
        exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:13
      } //phase id:13
    } //phase id:13
#pragma omp section
    { //phase id:13
      for (i = 300; i < 700; ++i) { //phase id:13
        drace_read(&logics[i], omp_get_thread_num(), 13, 524);
        exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:13
      } //phase id:13
    } //phase id:13
#pragma omp section
    { //phase id:13
      for (i = 700; i < 1000; ++i) { //phase id:13
        drace_read(&logics[i], omp_get_thread_num(), 13, 530);
        exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:13
      } //phase id:13
    } //phase id:13
  } //phase id:13
  if (exclusiv_bit_or) {
    result++;
    fprintf(stderr, "Error in EXCLUSIV BIT OR part 1\n");
  }
  exclusiv_bit_or = 0;
  logics[501] = 1;
#pragma omp parallel sections private(i) reduction(^ : exclusiv_bit_or)
  { //phase id:14
#pragma omp section
    { //phase id:14
      for (i = 0; i < 300; ++i) { //phase id:14
        drace_read(&logics[i], omp_get_thread_num(), 14, 545);
        exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:14
      } //phase id:14
    } //phase id:14
#pragma omp section
    { //phase id:14
      for (i = 300; i < 700; ++i) { //phase id:14
        drace_read(&logics[i], omp_get_thread_num(), 14, 551);
        exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:14
      } //phase id:14
    } //phase id:14
#pragma omp section
    { //phase id:14
      for (i = 700; i < 1000; ++i) { //phase id:14
        drace_read(&logics[i], omp_get_thread_num(), 14, 557);
        exclusiv_bit_or = exclusiv_bit_or ^ logics[i]; //phase id:14
      } //phase id:14
    } //phase id:14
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
    if (!test_omp_parallel_sections_reduction()) {
      num_failed++;
    }
  }
  return num_failed;
}
