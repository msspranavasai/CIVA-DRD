#define MY_SCHEDULE static
#include <limits.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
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

#define INCR 50000000
#define MY_MAX 2000000000
#define MY_MIN -2000000000
#ifndef MY_SCHEDULE
#define MY_SCHEDULE static
#endif

int a, b, a_known_value, b_known_value;

int test_omp_for_bigbounds() {
  a = 0;
  b = 0;
#pragma omp parallel
  { //phase id:0
    int i; //phase id:0
#pragma omp for schedule(MY_SCHEDULE) reduction(+ : a)
    for (i = INT_MIN; i < MY_MAX; i += INCR) { //phase id:1
      a++; //phase id:1
    } //phase id:1
#pragma omp for schedule(MY_SCHEDULE) reduction(+ : b)
    for (i = INT_MAX; i >= MY_MIN; i -= INCR) { //phase id:2
      b++; //phase id:2
    } //phase id:2
  } //phase id:2
  printf("a = %d (should be %d), b = %d (should be %d)\n", a, a_known_value, b,
         b_known_value);
  return (a == a_known_value && b == b_known_value);
}

int main() {
  int i;
  int num_failed = 0;

  a_known_value = 0;
  for (i = INT_MIN; i < MY_MAX; i += INCR) {
    a_known_value++;
  }

  b_known_value = 0;
  for (i = INT_MAX; i >= MY_MIN; i -= INCR) {
    b_known_value++;
  }

  for (i = 0; i < REPETITIONS; i++) {
    if (!test_omp_for_bigbounds()) {
      num_failed++;
    }
  }
  return num_failed;
}
