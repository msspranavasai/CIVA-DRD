#include <stdio.h>
#include <math.h>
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

#ifndef MY_SLEEP_H
#define MY_SLEEP_H

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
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

int test_omp_taskwait() {
  int result1 = 0;
  int result2 = 0;
  int array[NUM_TASKS];
  int i;

  for (i = 0; i < NUM_TASKS; i++) {
    array[i] = 0;
  }

#pragma omp parallel
  { //phase id:0
#pragma omp single
    { //phase id:1
      for (i = 0; i < NUM_TASKS; i++) { //phase id:1

        int myi; //phase id:1
        myi = i; //phase id:1
#pragma omp task
        { //phase id:1
          my_sleep(SLEEPTIME); //phase id:1
          array[myi] = 1; //phase id:1
        } //phase id:1
      } //phase id:1
#pragma omp taskwait

      for (i = 0; i < NUM_TASKS; i++) { //phase id:1
        if (array[i] != 1) { //phase id:1
          result1++; //phase id:1
        } //phase id:1
      } //phase id:1

      for (i = 0; i < NUM_TASKS; i++) { //phase id:1
        int myi; //phase id:1
        myi = i; //phase id:1
#pragma omp task
        { //phase id:1
          array[myi] = 2; //phase id:1
        } //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1

  for (i = 0; i < NUM_TASKS; i++) {
    if (array[i] != 2) {
      result2++;
    }
  }
  return ((result1 == 0) && (result2 == 0));
}

int main() {
  int i;
  int num_failed = 0;

  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_taskwait()) {
      num_failed++;
    }
  }
  return num_failed;
}
