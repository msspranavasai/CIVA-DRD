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
#define N 100
int x1, x2, x3, x4, x5;
#pragma omp threadprivate(x1, x2, x3, x4, x5)
int test_omp_parallel_copyin() {
  int a[N];
  x1 = 1;
#pragma omp parallel copyin(x1)
  for (int i = 0; i < N; i++) { //phase id:0
    drace_write(&a[i], omp_get_thread_num(), 1, 113);
    a[i] = i + x1; //phase id:1
  } //phase id:1
  int sum = 0;
  for (int i = 0; i < N; i++) {
    sum += a[i];
  }
  return (sum == ((99 + 2 * x1) * 100) / 2);
}
int test_omp_parallel_for_copyin() {
  int a[N];
  x2 = 2;
#pragma omp parallel for copyin(x2)
  for (int i = 0; i < N; i++) { //phase id:2
    drace_write(&a[i], omp_get_thread_num(), 3, 126);
    a[i] = i + x2; //phase id:3
  } //phase id:3
  int sum = 0;
  for (int i = 0; i < N; i++) {
    sum += a[i];
  }
  return (sum == ((99 + 2 * x2) * 100) / 2);
}
int test_omp_parallel_for_simd_copyin() {
  int a[N];
  x3 = 3;
#pragma omp parallel for simd copyin(x3)
  for (int i = 0; i < N; i++) { //phase id:4
    drace_write(&a[i], drace_tid(), 5, 139);
    a[i] = i + x3; //phase id:5
  } //phase id:5
  int sum = 0;
  for (int i = 0; i < N; i++) {
    sum += a[i];
  }
  return (sum == ((99 + 2 * x3) * 100) / 2);
}
int test_omp_parallel_sections_copyin() {
  int a = 0;
  int b = 0;
  x4 = 4;
#pragma omp parallel sections copyin(x4)
  { //phase id:6
#pragma omp section
    { //phase id:7
      drace_write(&a, omp_get_thread_num(), 7, 155);
      a = x4; //phase id:7
    } //phase id:7
#pragma omp section
    { //phase id:7
      drace_write(&b, omp_get_thread_num(), 7, 159);
      b = x4; //phase id:7
    } //phase id:7
  } //phase id:7
  return (a + b == x4 * 2);
}
int test_omp_parallel_master_copyin() {
  int a[N];
  x5 = 5;
#pragma omp parallel master copyin(x5)
  for (int i = 0; i < N; i++) { //phase id:8
    drace_write(&a[i], omp_get_thread_num(), 9, 169);
    a[i] = i + x5; //phase id:9
  } //phase id:9
  int sum = 0;
  for (int i = 0; i < N; i++) {
    sum += a[i];
  }
  return (sum == ((99 + 2 * x5) * 100) / 2);
}
int main() {
  int num_failed = 0;
  if (!test_omp_parallel_copyin()) {
    num_failed++;
  }
  if (!test_omp_parallel_for_copyin()) {
    num_failed++;
  }
  if (!test_omp_parallel_for_simd_copyin()) {
    num_failed++;
  }
  if (!test_omp_parallel_sections_copyin()) {
    num_failed++;
  }
  if (!test_omp_parallel_master_copyin()) {
    num_failed++;
  }
  return num_failed;
}
