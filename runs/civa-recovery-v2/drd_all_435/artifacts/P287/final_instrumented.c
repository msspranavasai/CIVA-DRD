#include "drace_c.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define __FILENAME__                                                           \
  (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)
int _test_isOffloadingOn = -1;
#ifdef VERBOSE_MODE
#define TEST_WARNING(message, ...)                                             \
  {                                                                            \
    printf("[TEST_WARNING: %s:%i] " message "\n", __FILENAME__, __LINE__,      \
           ##__VA_ARGS__);                                                     \
  }
#define TEST_WARNING_IF(condition, message, ...)                               \
  {                                                                            \
    if (condition) {                                                           \
      printf("[TEST_WARNING: %s:%i] " message "\n", __FILENAME__, __LINE__,    \
             ##__VA_ARGS__);                                                   \
    }                                                                          \
  }
#define TEST_ERROR(message, ...)                                               \
  {                                                                            \
    fprintf(stderr, "[TEST_ERROR: %s:%i] " message "\n", __FILENAME__,         \
            __LINE__, ##__VA_ARGS__);                                          \
  }
#define TEST_ERROR_IF(condition, message, ...)                                 \
  {                                                                            \
    if (condition) {                                                           \
      fprintf(stderr, "[TEST_ERROR: %s:%i] " message "\n", __FILENAME__,       \
              __LINE__, ##__VA_ARGS__);                                        \
    }                                                                          \
  }
#define TEST_INFOMSG(message, ...)                                             \
  {                                                                            \
    printf("[TEST_INFO: %s:%i] " message "\n", __FILENAME__, __LINE__,         \
           ##__VA_ARGS__);                                                     \
  }
#define TEST_INFOMSG_IF(condition, message, ...)                               \
  {                                                                            \
    if (condition) {                                                           \
      printf("[TEST_INFO: %s:%i] " message "\n", __FILENAME__, __LINE__,       \
             ##__VA_ARGS__);                                                   \
    }                                                                          \
  }
#else
#define TEST_WARNING(message, ...)                                             \
  {                                                                            \
  }
#define TEST_WARNING_IF(message, ...)                                          \
  {                                                                            \
  }
#define TEST_ERROR(message, ...)                                               \
  {                                                                            \
  }
#define TEST_ERROR_IF(message, ...)                                            \
  {                                                                            \
  }
#define TEST_INFOMSG(message, ...)                                             \
  {                                                                            \
  }
#define TEST_INFOMSG_IF(message, ...)                                          \
  {                                                                            \
  }
#endif
#define TEST_TEST_OFFLOADING_PROBE                                             \
  _test_isOffloadingOn = 0;                                                    \
  _Pragma("omp target map (from: _test_isOffloadingOn)") {                     \
    _test_isOffloadingOn = !omp_is_initial_device();                           \
  }
#define TEST_TEST_OFFLOADING                                                   \
  {                                                                            \
    TEST_TEST_OFFLOADING_PROBE                                                 \
    TEST_INFOMSG("Test is running on %s.",                                     \
                 (_test_isOffloadingOn) ? "device" : "host");                  \
  }
#define TEST_TEST_AND_SET_OFFLOADING(var2set)                                  \
  {                                                                            \
    TEST_TEST_OFFLOADING_PROBE                                                 \
    TEST_INFOMSG("Test is running on %s.",                                     \
                 (_test_isOffloadingOn) ? "device" : "host");                  \
    var2set = _test_isOffloadingOn;                                            \
  }
#define TEST_TEST_AND_SET(err, condition)                                      \
  {                                                                            \
    int _test_conditionEval = condition;                                       \
    err += (_test_conditionEval);                                              \
  }
#define TEST_TEST_AND_SET_VERBOSE(err, condition)                              \
  {                                                                            \
    int _test_conditionEval = condition;                                       \
    err += (_test_conditionEval);                                              \
    TEST_ERROR_IF(_test_conditionEval, " Condition " #condition " failed ");   \
  }
#define TEST_REPORT(err)                                                       \
  {                                                                            \
    TEST_INFOMSG("The value of " #err " is %d.", err);                         \
    if (_test_isOffloadingOn == -1)                                            \
      if (err == TEST_SKIPPED_EXIT_CODE)                                       \
        printf("[TEST_RESULT: %s] Test %s.\n", __FILENAME__, "skipped");       \
      else                                                                     \
        printf("[TEST_RESULT: %s] Test %s.\n", __FILENAME__,                   \
               ((err) == 0) ? "passed" : "failed");                            \
    else if (err == TEST_SKIPPED_EXIT_CODE)                                    \
      printf("[TEST_RESULT: %s] Test %s on the %s.\n", __FILENAME__,           \
             "skipped", (_test_isOffloadingOn) ? "device" : "host");           \
    else                                                                       \
      printf("[TEST_RESULT: %s] Test %s on the %s.\n", __FILENAME__,           \
             ((err) == 0) ? "passed" : "failed",                               \
             (_test_isOffloadingOn) ? "device" : "host");                      \
  }
#define TEST_RETURN(err)                                                       \
  {                                                                            \
    return ((err) == TEST_SKIPPED_EXIT_CODE)                                   \
               ? TEST_SKIPPED_EXIT_CODE                                        \
               : (((err) == 0) ? EXIT_SUCCESS : EXIT_FAILURE);                 \
  }
#define TEST_REPORT_AND_RETURN(err)                                            \
  {                                                                            \
    TEST_REPORT(err);                                                          \
    TEST_RETURN(err);                                                          \
  }
#define TEST_TEST_SHARED_ENVIRONMENT_PROBE                                     \
  int _test_isSharedEnv = 0;                                                   \
  _test_isOffloadingOn = 0;                                                    \
  _Pragma("omp target map (from: _test_isOffloadingOn) map(to: "               \
          "_test_isSharedEnv)") {                                              \
    _test_isOffloadingOn = !omp_is_initial_device();                           \
    _test_isSharedEnv = 1;                                                     \
  }
#define TEST_TEST_SHARED_ENVIRONMENT                                           \
  {TEST_TEST_SHARED_ENVIRONMENT_PROBE TEST_WARNING_IF(                         \
      (_test_isOffloadingOn && _test_isSharedEnv == 1),                        \
      "This tests is running on a shared data environment between host and "   \
      "device. This may cause errors")}
#define TEST_TEST_AND_SET_SHARED_ENVIRONMENT(var2set)                          \
  {                                                                            \
    TEST_TEST_SHARED_ENVIRONMENT_PROBE                                         \
    TEST_WARNING_IF((_test_isOffloadingOn && _test_isSharedEnv == 1),          \
                    "This tests is running on a shared data environment "      \
                    "between host and device. This may cause errors")          \
    var2set = (_test_isOffloadingOn && _test_isSharedEnv == 1);                \
  }
#define TEST_CHECK_TO_SKIP(condition)                                          \
  {                                                                            \
    int SKIPPED_EXIT_CODE = TEST_SKIPPED_EXIT_CODE;                            \
    if (condition) {                                                           \
      TEST_REPORT_AND_RETURN(SKIPPED_EXIT_CODE)                                \
    };                                                                         \
  }
#ifndef TEST_NUM_THREADS_DEVICE
#define TEST_NUM_THREADS_DEVICE 8
#endif
#ifndef TEST_NUM_TEAMS_DEVICE
#define TEST_NUM_TEAMS_DEVICE 8
#endif
#ifndef TEST_NUM_TEAMS_HOST
#define TEST_NUM_TEAMS_HOST 4
#endif
#ifndef TEST_NUM_THREADS_HOST
#define TEST_NUM_THREADS_HOST 8
#endif
#ifndef TEST_SKIPPED_EXIT_CODE
#define TEST_SKIPPED_EXIT_CODE -667
#endif
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define N 128
int test_collapse1() {
  int *a_mem = (int *)malloc(N * N * sizeof(int));
  int *b_mem = (int *)malloc(N * (N + 1) * sizeof(int));
  int (*a)[N] = (int (*)[N])a_mem;
  int (*b)[N + 1] = (int (*)[N + 1]) b_mem;
  int errors = 0;
  for (int x = 0; x < N; ++x) {
    b[x][0] = 0;
    for (int y = 0; y < N; ++y) {
      a[x][y] = x + y;
      b[x][y + 1] = 0;
    }
  }
#pragma omp parallel num_threads(TEST_NUM_THREADS_HOST)
  { //phase id:0
#pragma omp loop collapse(1)
    for (int x = 0; x < N; ++x) { //phase id:1
      for (int y = 0; y < N; ++y) { //phase id:1
        drace_read(&b[x][y], drace_tid(), 1, 186);
        drace_read(&a[x][y], drace_tid(), 1, 186);
        drace_write(&b[x][y + 1], drace_tid(), 1, 186);
        b[x][y + 1] = b[x][y] + a[x][y]; //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
  int temp_total;
  for (int x = 0; x < N; ++x) {
    temp_total = 0;
    for (int y = 0; y < N + 1; ++y) {
      TEST_TEST_AND_SET(errors, ((temp_total - b[x][y]) != 0));
      if (y != N) {
        temp_total = temp_total + a[x][y];
      }
    }
  }
  free(a_mem);
  free(b_mem);
  return errors;
}
int test_collapse2() {
  int *a_mem = (int *)malloc(N * N * N * sizeof(int));
  int *b_mem = (int *)malloc(N * N * (N + 1) * sizeof(int));
  int (*a)[N][N] = (int (*)[N][N])a_mem;
  int (*b)[N][N + 1] = (int (*)[N][N + 1]) b_mem;
  int errors = 0;
  int num_threads = 0;
  for (int x = 0; x < N; ++x) {
    for (int y = 0; y < N; ++y) {
      b[x][y][0] = 0;
      for (int z = 0; z < N; ++z) {
        a[x][y][z] = x + y + z;
        b[x][y][z + 1] = 0;
      }
    }
  }
#pragma omp parallel num_threads(TEST_NUM_THREADS_HOST)
  { //phase id:2
    if (omp_get_thread_num() == 0) { //phase id:2
      drace_write(&num_threads, omp_get_thread_num(), 2, 223);
      num_threads = omp_get_num_threads(); //phase id:2
    } //phase id:2
#pragma omp loop collapse(2)
    for (int x = 0; x < N; ++x) { //phase id:3
      for (int y = 0; y < N; ++y) { //phase id:3
        for (int z = 0; z < N; ++z) { //phase id:3
          drace_read(&b[x][y][z], drace_tid(), 3, 229);
          drace_read(&a[x][y][z], drace_tid(), 3, 229);
          drace_write(&b[x][y][z + 1], drace_tid(), 3, 229);
          b[x][y][z + 1] = b[x][y][z] + a[x][y][z]; //phase id:3
        } //phase id:3
      } //phase id:3
    } //phase id:3
  } //phase id:3
  int temp_total;
  for (int x = 0; x < N; ++x) {
    for (int y = 0; y < N; ++y) {
      temp_total = 0;
      for (int z = 0; z < N + 1; ++z) {
        TEST_TEST_AND_SET(errors, ((temp_total - b[x][y][z]) != 0));
        if (z != N) {
          temp_total = temp_total + a[x][y][z];
        }
      }
    }
  }
  if (num_threads == 1) {
    TEST_WARNING("Test operated with one thread.  Parallelism of loop "
                 "directive in parallel region can't be guaranteed.");
  }
  free(a_mem);
  free(b_mem);
  return errors;
}
int main() {
  int errors = 0;
  TEST_TEST_AND_SET_VERBOSE(errors, test_collapse1() != 0);
  TEST_TEST_AND_SET_VERBOSE(errors, test_collapse2() != 0);
  TEST_REPORT_AND_RETURN(errors);
}
