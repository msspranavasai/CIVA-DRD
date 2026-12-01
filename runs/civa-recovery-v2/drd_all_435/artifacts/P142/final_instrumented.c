#include "drace_c.h"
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
static int last_i = 0;
int i;
#pragma omp threadprivate(i)
static int ii;
#pragma omp threadprivate(ii)
static int check_i_islarger2(int i) { //phase id:0
  int islarger; //phase id:0
  drace_read(&last_i, omp_get_thread_num(), 0, 113);
  islarger = (i > last_i); //phase id:0
  drace_write(&last_i, omp_get_thread_num(), 0, 114);
  last_i = i; //phase id:0
  return (islarger); //phase id:0
} //phase id:0
int test_omp_parallel_for_ordered() {
  int sum;
  int is_larger;
  int known_sum;
  int i;
  sum = 0;
  is_larger = 1;
  last_i = 0;
#pragma omp parallel for schedule(static, 1) private(i) ordered
  for (i = 1; i < 100; i++) { //phase id:0
    ii = i; //phase id:0
    { //phase id:0
      drace_read(&is_larger, omp_get_thread_num(), 0, 129);
      drace_write(&is_larger, omp_get_thread_num(), 0, 129);
      is_larger = check_i_islarger2(ii) && is_larger; //phase id:0
      drace_read(&sum, omp_get_thread_num(), 0, 130);
      drace_write(&sum, omp_get_thread_num(), 0, 130);
      sum = sum + ii; //phase id:0
    } //phase id:0
  } //phase id:0
  known_sum = (99 * 100) / 2;
  fprintf(stderr, " known_sum = %d , sum = %d \n", known_sum, sum);
  fprintf(stderr, " is_larger = %d\n", is_larger);
  return (known_sum == sum) && is_larger;
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_parallel_for_ordered()) {
      num_failed++;
    }
  }
  return num_failed;
}
