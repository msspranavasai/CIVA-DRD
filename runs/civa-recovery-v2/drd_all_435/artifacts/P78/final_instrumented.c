#include "drace_c.h"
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
#define DEBUG_TEST 0
int j;
#pragma omp threadprivate(j)
int test_omp_single_copyprivate() {
  int result;
  int nr_iterations;
  result = 0;
  nr_iterations = 0;
#pragma omp parallel num_threads(4)
  { //phase id:0
    int i; //phase id:0
    for (i = 0; i < LOOPCOUNT; i++) { //phase id:0
#if DEBUG_TEST
      int thread; //phase id:0
      thread = omp_get_thread_num(); //phase id:0
#endif
      { //phase id:0
        drace_read(&nr_iterations, omp_get_thread_num(), 0, 122);
        drace_write(&nr_iterations, omp_get_thread_num(), 0, 122);
        nr_iterations++; //phase id:0
        j = i; //phase id:0
#if DEBUG_TEST
        printf("thread %d assigns, j = %d, i = %d\n", thread, j, i); //phase id:0
#endif
      } //phase id:0
#if DEBUG_TEST
#pragma omp barrier
#endif
#pragma omp critical
      { //phase id:0
#if DEBUG_TEST
        printf("thread = %d, j = %d, i = %d\n", thread, j, i); //phase id:0
#endif
        drace_read(&result, omp_get_thread_num(), 0, 136);
        drace_write(&result, omp_get_thread_num(), 0, 136);
        result = result + j - i; //phase id:0
      } //phase id:0
#pragma omp barrier
    } //phase id:1
  } //phase id:1
  return ((result == 0) && (nr_iterations == LOOPCOUNT));
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_single_copyprivate()) {
      num_failed++;
    }
  }
  return num_failed;
}
