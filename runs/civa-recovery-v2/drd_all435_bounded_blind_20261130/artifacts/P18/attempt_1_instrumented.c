#include "drace_c.h"
#include <stdio.h>
#ifndef OMP_TESTSUITE_H
#define OMP_TESTSUITE_H
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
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
int test_omp_parallel_sections_lastprivate() {
  int sum;
  int sum0;
  int i;
  int i0;
  int known_sum;
  sum = 0;
  sum0 = 0;
  i0 = -1;
#pragma omp parallel sections private(i, sum0)
  { //phase id:0
#pragma omp section
    { //phase id:0
      sum0 = 0; //phase id:0
      for (i = 1; i < 400; i++) { //phase id:0
        sum0 = sum0 + i; //phase id:0
        drace_write(&i0, omp_get_thread_num(), 0, 122);
        i0 = i; //phase id:0
      } //phase id:0
#pragma omp critical
      { //phase id:0
        drace_read(&sum, omp_get_thread_num(), 0, 126);
        drace_write(&sum, omp_get_thread_num(), 0, 126);
        sum = sum + sum0; //phase id:0
      } //phase id:0
    } //phase id:0
#pragma omp section
    { //phase id:0
      sum0 = 0; //phase id:0
      for (i = 400; i < 700; i++) { //phase id:0
        sum0 = sum0 + i; //phase id:0
        drace_write(&i0, omp_get_thread_num(), 0, 134);
        i0 = i; //phase id:0
      } //phase id:0
#pragma omp critical
      { //phase id:0
        drace_read(&sum, omp_get_thread_num(), 0, 138);
        drace_write(&sum, omp_get_thread_num(), 0, 138);
        sum = sum + sum0; //phase id:0
      } //phase id:0
    } //phase id:0
#pragma omp section
    { //phase id:0
      sum0 = 0; //phase id:0
      for (i = 700; i < 1000; i++) { //phase id:0
        sum0 = sum0 + i; //phase id:0
        drace_write(&i0, omp_get_thread_num(), 0, 146);
        i0 = i; //phase id:0
      } //phase id:0
#pragma omp critical
      { //phase id:0
        drace_read(&sum, omp_get_thread_num(), 0, 150);
        drace_write(&sum, omp_get_thread_num(), 0, 150);
        sum = sum + sum0; //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  known_sum = (999 * 1000) / 2;
  return ((known_sum == sum) && (i0 == 999));
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_parallel_sections_lastprivate()) {
      num_failed++;
    }
  }
  return num_failed;
}
