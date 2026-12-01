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
#define SIZE 1024
#define SIZE2 512
int test_one_loop_level() {
  int a[SIZE];
  int b[SIZE];
  int errors = 0;
  int lp_errors = 0;
  int x = 0;
  for (x = 0; x < SIZE; ++x) {
    a[x] = 1;
    b[x] = x;
  }
#pragma omp parallel num_threads(TEST_NUM_THREADS_HOST)
  { //phase id:0
#pragma omp loop lastprivate(x)
    for (x = 0; x < SIZE; ++x) { //phase id:1
      drace_read(&b[x], drace_tid(), 1, 183);
      drace_read(&a[x], drace_tid(), 1, 183);
      drace_write(&a[x], drace_tid(), 1, 183);
      a[x] += b[x]; //phase id:1
    } //phase id:1
  } //phase id:1
  TEST_TEST_AND_SET_VERBOSE(lp_errors, x != SIZE);
  TEST_ERROR_IF(
      lp_errors,
      "Loop iteration variable in loop construct ended with invalid value.");
  for (x = 0; x < SIZE; ++x) {
    TEST_TEST_AND_SET_VERBOSE(errors, a[x] - b[x] != 1);
  }
  return errors + lp_errors;
}
int test_two_loop_levels() {
  int a[SIZE][SIZE2];
  int b[SIZE][SIZE2];
  int errors = 0;
  int lp_errors_x = 0;
  int lp_errors_y = 0;
  int x = 0;
  int y = 0;
  for (x = 0; x < SIZE; ++x) {
    for (y = 0; y < SIZE2; ++y) {
      a[x][y] = 1;
      b[x][y] = x + y;
    }
  }
#pragma omp parallel num_threads(TEST_NUM_THREADS_HOST)
  { //phase id:2
#pragma omp loop lastprivate(x, y) collapse(2)
    for (x = 0; x < SIZE; ++x) { //phase id:3
      for (y = 0; y < SIZE2; ++y) { //phase id:3
        drace_read(&b[x][y], drace_tid(), 3, 214);
        drace_read(&a[x][y], drace_tid(), 3, 214);
        drace_write(&a[x][y], drace_tid(), 3, 214);
        a[x][y] += b[x][y]; //phase id:3
      } //phase id:3
    } //phase id:3
  } //phase id:3
  TEST_TEST_AND_SET_VERBOSE(lp_errors_x, x != SIZE);
  TEST_TEST_AND_SET_VERBOSE(lp_errors_y, y != SIZE2);
  TEST_ERROR_IF(lp_errors_x, "Outer loop iteration variable in loop directive "
                             "with collapse ended with invalid value.");
  TEST_ERROR_IF(lp_errors_y, "Inner loop iteration variable in loop directive "
                             "with collapse ended with invalid value.");
  for (x = 0; x < SIZE; ++x) {
    for (y = 0; y < SIZE2; ++y) {
      TEST_TEST_AND_SET_VERBOSE(errors, a[x][y] - b[x][y] != 1);
    }
  }
  return errors + lp_errors_x + lp_errors_y;
}
int main() {
  int errors = 0;
  TEST_TEST_AND_SET_VERBOSE(errors, test_one_loop_level());
  TEST_TEST_AND_SET_VERBOSE(errors, test_two_loop_levels());
  TEST_REPORT_AND_RETURN(errors);
}
