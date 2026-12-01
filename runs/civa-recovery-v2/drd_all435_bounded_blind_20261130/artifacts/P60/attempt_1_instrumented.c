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
int test_omp_parallel_sections_private() {
  int sum;
  int sum0;
  int i;
  int known_sum;
  sum = 7;
  sum0 = 0;
#pragma omp parallel sections private(i)
  { //phase id:0
#pragma omp section
    { //phase id:0
      drace_write(&sum0, omp_get_thread_num(), 0, 117);
      sum0 = 0; //phase id:0
      for (i = 1; i < 400; i++) { //phase id:0
        drace_read(&sum0, omp_get_thread_num(), 0, 119);
        drace_write(&sum0, omp_get_thread_num(), 0, 119);
        sum0 = sum0 + i; //phase id:0
      } //phase id:0
#pragma omp critical
      { //phase id:0
        drace_read(&sum, omp_get_thread_num(), 0, 123);
        drace_read(&sum0, omp_get_thread_num(), 0, 123);
        drace_write(&sum, omp_get_thread_num(), 0, 123);
        sum = sum + sum0; //phase id:0
      } //phase id:0
    } //phase id:0
#pragma omp section
    { //phase id:0
      drace_write(&sum0, omp_get_thread_num(), 0, 128);
      sum0 = 0; //phase id:0
      for (i = 400; i < 700; i++) { //phase id:0
        drace_read(&sum0, omp_get_thread_num(), 0, 130);
        drace_write(&sum0, omp_get_thread_num(), 0, 130);
        sum0 = sum0 + i; //phase id:0
      } //phase id:0
#pragma omp critical
      { //phase id:0
        drace_read(&sum, omp_get_thread_num(), 0, 134);
        drace_read(&sum0, omp_get_thread_num(), 0, 134);
        drace_write(&sum, omp_get_thread_num(), 0, 134);
        sum = sum + sum0; //phase id:0
      } //phase id:0
    } //phase id:0
#pragma omp section
    { //phase id:0
      drace_write(&sum0, omp_get_thread_num(), 0, 139);
      sum0 = 0; //phase id:0
      for (i = 700; i < 1000; i++) { //phase id:0
        drace_read(&sum0, omp_get_thread_num(), 0, 141);
        drace_write(&sum0, omp_get_thread_num(), 0, 141);
        sum0 = sum0 + i; //phase id:0
      } //phase id:0
#pragma omp critical
      { //phase id:0
        drace_read(&sum, omp_get_thread_num(), 0, 145);
        drace_read(&sum0, omp_get_thread_num(), 0, 145);
        drace_write(&sum, omp_get_thread_num(), 0, 145);
        sum = sum + sum0; //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  known_sum = (999 * 1000) / 2 + 7;
  return (known_sum == sum);
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_parallel_sections_private()) {
      num_failed++;
    }
  }
  return num_failed;
}
