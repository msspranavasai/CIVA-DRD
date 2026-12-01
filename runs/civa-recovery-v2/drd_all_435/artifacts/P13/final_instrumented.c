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
#include <stdio.h>
#include <stdlib.h>
static int sum0 = 0;
static int myvalue = 0;
#pragma omp threadprivate(sum0)
#pragma omp threadprivate(myvalue)
int test_omp_threadprivate() {
  int sum = 0;
  int known_sum;
  int i;
  int iter;
  int *data;
  int size;
  int num_failed = 0;
  int my_random;
  omp_set_dynamic(0);
#pragma omp parallel private(i)
  { //phase id:0
    sum0 = 0; //phase id:0
#pragma omp for
    for (i = 1; i <= LOOPCOUNT; i++) { //phase id:1
      sum0 = sum0 + i; //phase id:1
    } //phase id:1
    { //phase id:1
      drace_read(&sum, omp_get_thread_num(), 1, 129);
      drace_write(&sum, omp_get_thread_num(), 1, 129);
      sum = sum + sum0; //phase id:1
    } //phase id:1
  } //phase id:1
  known_sum = (LOOPCOUNT * (LOOPCOUNT + 1)) / 2;
  if (known_sum != sum) {
    fprintf(stderr, " known_sum = %d, sum = %d\n", known_sum, sum);
  }
  omp_set_dynamic(0);
#pragma omp parallel
  { //phase id:2
#pragma omp master
    { //phase id:2
      drace_write(&size, omp_get_thread_num(), 2, 141);
      size = omp_get_num_threads(); //phase id:2
      drace_read(&size, omp_get_thread_num(), 2, 142);
      drace_write(&data, omp_get_thread_num(), 2, 142);
      data = (int *)malloc(size * sizeof(int)); //phase id:2
    } //phase id:2
  } //phase id:2
  srand(45);
  for (iter = 0; iter < 100; iter++) {
    my_random = rand();
#pragma omp parallel
    { //phase id:3
      int rank; //phase id:3
      rank = omp_get_thread_num(); //phase id:3
      drace_read(&my_random, omp_get_thread_num(), 3, 152);
      drace_read(&data, omp_get_thread_num(), 3, 152);
      drace_write(&data[rank], omp_get_thread_num(), 3, 152);
      myvalue = data[rank] = my_random + rank; //phase id:3
    } //phase id:3
#pragma omp parallel reduction(+ : num_failed)
    { //phase id:4
      int rank; //phase id:4
      rank = omp_get_thread_num(); //phase id:4
      drace_read(&data, omp_get_thread_num(), 4, 158);
      drace_read(&data[rank], omp_get_thread_num(), 4, 158);
      num_failed = num_failed + (myvalue != data[rank]); //phase id:4
      drace_read(&data, omp_get_thread_num(), 4, 159);
      drace_read(&data[rank], omp_get_thread_num(), 4, 159);
      if (myvalue != data[rank]) { //phase id:4
        drace_read(&data, omp_get_thread_num(), 4, 160);
        drace_read(&data[rank], omp_get_thread_num(), 4, 160);
        fprintf(stderr, " myvalue = %d, data[rank]= %d\n", myvalue, data[rank]); //phase id:4
      } //phase id:4
    } //phase id:4
  }
  free(data);
  return (known_sum == sum) && !num_failed;
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_threadprivate()) {
      num_failed++;
    }
  }
  return num_failed;
}
