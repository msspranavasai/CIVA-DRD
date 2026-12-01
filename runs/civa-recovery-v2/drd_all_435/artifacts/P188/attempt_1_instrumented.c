#include "drace_c.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <omp.h>
#include <thread>
#include <vector>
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
#define N 1024
#define FROM 64
#define LENGTH 128
int test_omp_task_depend_iterator() {
  int ptr[] = {0, 4, 5, 6, 7, 8, 9, 10, 11};
  int cols[] = {1, 2, 3, 4, 5, 5, 6, 6, 7, 7, 8};
  std::vector<int> threadOrder;
  bool threadOrderError = false;
#pragma omp parallel num_threads(8)
  { //phase id:0
#pragma omp single
    { //phase id:1
      for (int i = 0; i < 8; ++i) { //phase id:1
        drace_read(&ptr[i], omp_get_thread_num(), 1, 124);
        drace_read(&ptr[i + 1], omp_get_thread_num(), 1, 124);
        int pos = ptr[i], size = ptr[i + 1] - ptr[i]; //phase id:1
#pragma omp task depend(iterator(it = 0 : size), in : ptr[cols[pos + it]])     \
    depend(out : ptr[i])
        { //phase id:1
#pragma omp critical
          { //phase id:1
            drace_write(&threadOrder, omp_get_thread_num(), 1, 130);
            threadOrder.push_back(i); //phase id:1
          } //phase id:1
        } //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
  std::vector<int>::iterator idx[8];
  for (int i = 0; i < 8; ++i) {
    idx[i] = std::find(threadOrder.begin(), threadOrder.end(), i);
  }
  if (idx[0] != threadOrder.begin()) {
    threadOrderError |= true;
  }
  if (idx[1] > idx[5] || idx[2] > idx[5]) {
    threadOrderError |= true;
  }
  if (idx[3] > idx[6] || idx[4] > idx[6]) {
    threadOrderError |= true;
  }
  if (idx[5] > idx[7] || idx[6] > idx[7]) {
    threadOrderError |= true;
  }
  std::sort(threadOrder.begin(), threadOrder.end());
  for (int i = 0; i < 8; ++i) {
    threadOrderError = (threadOrder[i] != i) || threadOrderError;
  }
  return !threadOrderError;
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_task_depend_iterator()) {
      num_failed++;
    }
  }
  return num_failed;
}
