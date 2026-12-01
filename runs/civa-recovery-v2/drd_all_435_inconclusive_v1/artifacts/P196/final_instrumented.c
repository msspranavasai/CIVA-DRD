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
#define NUM_THREADS 10
int a = 0;
int level;
typedef struct thread_arg_t {
  int iterations;
} thread_arg_t;
void *thread_function(void *arg) {
  int i;
  thread_arg_t *targ = (thread_arg_t *)arg;
  int iterations = targ->iterations;
#pragma omp parallel private(i)
  { //phase id:0
#pragma omp single
    {
      drace_write(&level, omp_get_thread_num(), 1, 119);
      level = omp_get_level(); //phase id:1
    }
    drace_read(&iterations, omp_get_thread_num(), 2, 121);
#pragma omp for
    for (i = 0; i < iterations; i++) { //phase id:2
      drace_read(&a, omp_get_thread_num(), 2, 122);
      drace_write(&a, omp_get_thread_num(), 2, 122);
      a++; //phase id:2
    } //phase id:2
  } //phase id:2
  return NULL;
}
int test_omp_team_reuse() {
  int i;
  int success = 1;
  pthread_t thread[NUM_THREADS];
  thread_arg_t thread_arg[NUM_THREADS];
  for (i = 0; i < NUM_THREADS; i++) {
    thread_arg[i].iterations = i + 1;
    pthread_create(thread + i, NULL, thread_function, thread_arg + i);
    pthread_join(*(thread + i), NULL);
    if (level != 1) {
      fprintf(stderr,
              "error: for pthread %d level should be 1 but "
              "instead equals %d\n",
              i, level);
      success = 0;
    }
  }
  int known_sum = (NUM_THREADS * (NUM_THREADS + 1)) / 2;
  if (a != known_sum) {
    fprintf(stderr, "a should be %d but instead equals %d\n", known_sum, a);
    success = 0;
  }
  return success;
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    a = 0;
    if (!test_omp_team_reuse()) {
      num_failed++;
    }
  }
  return num_failed;
}
