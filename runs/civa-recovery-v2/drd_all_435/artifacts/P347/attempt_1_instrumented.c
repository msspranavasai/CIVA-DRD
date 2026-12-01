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
#include <math.h>
#include <unistd.h>
#define N 1024
int test_task_nowait() {
  int errors = 0;
  int test_scalar = 1;
  int test_arr[N];
  int sum = 0;
  for (int i = 0; i < N; i++) {
    test_arr[i] = 1;
    sum += i;
  }
#pragma omp parallel
  { //phase id:0
#pragma omp task depend(inout : test_scalar) shared(test_scalar)
    { //phase id:0
      usleep(10); //phase id:0
      drace_read(&test_scalar, omp_get_thread_num(), 0, 184);
      drace_write(&test_scalar, omp_get_thread_num(), 0, 184);
      test_scalar += 1; //phase id:0
    } //phase id:0
#pragma omp taskwait nowait depend(inout : test_scalar) depend(out : test_arr)
#pragma omp task depend(inout : test_arr) shared(test_arr)
    { //phase id:0
      for (int i = 0; i < N; i++) { //phase id:0
        drace_read(&test_arr[i], omp_get_thread_num(), 0, 190);
        drace_write(&test_arr[i], omp_get_thread_num(), 0, 190);
        test_arr[i] += 1; //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  int new_sum = 0;
  for (int i = 0; i < N; i++) {
    new_sum += test_arr[i];
  }
  TEST_TEST_AND_SET_VERBOSE(errors, test_scalar != 2);
  TEST_INFOMSG_IF(test_scalar == 1, "Scalar task region failed");
  TEST_TEST_AND_SET_VERBOSE(errors, new_sum != 2048);
  TEST_INFOMSG_IF(sum == new_sum, "Array taskwait region failed");
  return errors;
}
int main() {
  int errors = 0;
  TEST_TEST_OFFLOADING;
  TEST_TEST_AND_SET_VERBOSE(errors, test_task_nowait() != 0);
  TEST_REPORT_AND_RETURN(errors);
}
