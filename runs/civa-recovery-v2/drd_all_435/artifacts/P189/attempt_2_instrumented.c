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
#ifndef MY_SLEEP_H
#define MY_SLEEP_H
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#if defined(_WIN32)
#include <windows.h>
static void my_sleep(double sleeptime) {
  DWORD ms = (DWORD)(sleeptime * 1000.0);
  Sleep(ms);
}
#else
static void my_sleep(double sleeptime) {
  struct timespec ts;
  ts.tv_sec = (time_t)sleeptime;
  ts.tv_nsec = (long)((sleeptime - (double)ts.tv_sec) * 1E9);
  nanosleep(&ts, NULL);
}
#endif
#endif
int test_omp_task_final() {
  int tids[NUM_TASKS];
  int includedtids[NUM_TASKS];
  int i;
  int error = 0;
#pragma omp parallel
  {
#pragma omp single
    {
      drace_write(&i, omp_get_thread_num(), 1, 137);
      drace_read(&i, omp_get_thread_num(), 1, 137);
      for (i = 0; i < NUM_TASKS; i++) {
        int myi;
        drace_read(&i, omp_get_thread_num(), 1, 139);
        myi = i;
        drace_read(&i, omp_get_thread_num(), 1, 140);
#pragma omp task final(i >= 10)
        {
          drace_write(&tids[myi], omp_get_thread_num(), 1, 142);
          tids[myi] = omp_get_thread_num();
          if (myi >= 10) {
            int included = myi;
#pragma omp task
            {
              my_sleep(SLEEPTIME);
              drace_write(&includedtids[included], omp_get_thread_num(), 1, 148);
              includedtids[included] = omp_get_thread_num();
            }
            my_sleep(SLEEPTIME);
          }
        }
        drace_read(&i, omp_get_thread_num(), 1, 137);
        drace_write(&i, omp_get_thread_num(), 1, 137);
        drace_read(&i, omp_get_thread_num(), 1, 137);
      }
    }
  }
  for (i = 10; i < NUM_TASKS; i++) {
    if (tids[i] != includedtids[i]) {
      error++;
    }
  }
  return (error == 0);
}
int main() {
  int i;
  int num_failed = 0;
  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_task_final()) {
      num_failed++;
    }
  }
  return num_failed;
}
