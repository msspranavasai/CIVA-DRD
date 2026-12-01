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
int test_omp_parallel_num_threads() {
  int num_failed;
  int threads;
  int nthreads;
  int max_threads = 0;
  num_failed = 0;
#pragma omp parallel
  { //phase id:0
#pragma omp master
    {
      drace_write(&max_threads, omp_get_thread_num(), 0, 115);
      max_threads = omp_get_num_threads(); //phase id:0
    }
  } //phase id:0
  for (threads = 1; threads <= max_threads; threads++) {
    nthreads = 0;
#pragma omp parallel reduction(+ : num_failed) num_threads(threads)
    { //phase id:1
      drace_read(&threads, omp_get_thread_num(), 1, 121);
      num_failed = num_failed + !(threads == omp_get_num_threads()); //phase id:1
      drace_read(&nthreads, omp_get_thread_num(), 1, 122);
      drace_write(&nthreads, omp_get_thread_num(), 1, 122);
      nthreads += 1; //phase id:1
    } //phase id:1
    num_failed = num_failed + !(nthreads == threads);
  }
  return (!num_failed);
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_parallel_num_threads()) {
      num_failed++;
    }
  }
  return num_failed;
}
