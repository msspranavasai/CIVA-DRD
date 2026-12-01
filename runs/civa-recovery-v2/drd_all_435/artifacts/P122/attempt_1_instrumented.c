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
int test_omp_task_imp_firstprivate() {
  int i = 5;
  int k = 0;
  int result = 0;
  int task_result = 1;
#pragma omp parallel firstprivate(i)
  { //phase id:0
#pragma omp single
    { //phase id:1
      drace_write(&k, omp_get_thread_num(), 1, 116);
      drace_read(&k, omp_get_thread_num(), 1, 116);
      for (k = 0; k < NUM_TASKS; k++) { //phase id:1
#pragma omp task shared(result, task_result)
        { //phase id:1
          int j; //phase id:1
          if (i != 5) { //phase id:1
            drace_write(&task_result, omp_get_thread_num(), 1, 121);
            task_result = 0; //phase id:1
          } //phase id:1
          for (j = 0; j < NUM_TASKS; j++) { //phase id:1
            i++; //phase id:1
          } //phase id:1
        } //phase id:1
        drace_read(&k, omp_get_thread_num(), 1, 116);
        drace_write(&k, omp_get_thread_num(), 1, 116);
      } //phase id:1
#pragma omp taskwait
      drace_read(&task_result, omp_get_thread_num(), 1, 129);
      drace_write(&result, omp_get_thread_num(), 1, 129);
      result = (task_result && i == 5); //phase id:1
    } //phase id:1
  } //phase id:1
  return result;
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_task_imp_firstprivate()) {
      num_failed++;
    }
  }
  return num_failed;
}
