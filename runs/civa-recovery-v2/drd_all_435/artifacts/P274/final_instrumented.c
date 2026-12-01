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
#include <assert.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define N 1024
int test_atomic_hint_uncontended() {
  TEST_INFOMSG("test_atomic_hint_uncontended");
  int errors = 0, x = 0, num_threads = -1;
#pragma omp parallel num_threads(2) default(shared)
  { //phase id:0
    if (omp_get_thread_num() == 0) { //phase id:0
      drace_write(&num_threads, omp_get_thread_num(), 0, 175);
      num_threads = omp_get_num_threads(); //phase id:0
    } //phase id:0
    drace_read(&x, omp_get_thread_num(), 0, 177);
    drace_write(&x, omp_get_thread_num(), 0, 177);
    x++; //phase id:0
  } //phase id:0
  TEST_ERROR_IF(num_threads < 0,
                "Test ran with invalid number of teams (less than zero)");
  TEST_WARNING_IF(
      num_threads == 1,
      "Test ran with one thread, so the results are not conclusive");
  TEST_TEST_AND_SET_VERBOSE(errors, x != num_threads);
  return errors;
}
int test_atomic_hint_contended_nonspec() {
  TEST_INFOMSG("test_atomic_hint_contended_nonspec");
  int errors = 0, x = 0, num_threads = -1;
#pragma omp parallel num_threads(TEST_NUM_THREADS_HOST) default(shared)
  { //phase id:1
    if (omp_get_thread_num() == 0) { //phase id:1
      drace_write(&num_threads, omp_get_thread_num(), 1, 193);
      num_threads = omp_get_num_threads(); //phase id:1
    } //phase id:1
    drace_atomic_read(&x, omp_get_thread_num(), 1, 196);
    drace_atomic_write(&x, omp_get_thread_num(), 1, 196);
#pragma omp atomic hint(omp_sync_hint_contended + omp_sync_hint_nonspeculative)
    x++; //phase id:1
  } //phase id:1
  TEST_ERROR_IF(num_threads < 0,
                "Test ran with invalid number of teams (less than zero)");
  TEST_WARNING_IF(
      num_threads == 1,
      "Test ran with one thread, so the results are not conclusive");
  TEST_TEST_AND_SET_VERBOSE(errors, x != num_threads);
  return errors;
}
int test_atomic_hint_speculative() {
  TEST_INFOMSG("test_atomic_hint_speculative");
  int errors = 0, num_threads = -1;
  int a[N];
  for (int i = 0; i < N; i++) {
    a[i] = 1;
  }
#pragma omp parallel for num_threads(TEST_NUM_THREADS_HOST) default(shared)
  for (int i = 0; i < N; i++) { //phase id:2
    if (i == 0) { //phase id:2
      drace_write(&num_threads, omp_get_thread_num(), 2, 216);
      num_threads = omp_get_num_threads(); //phase id:2
      drace_atomic_read(&a[1], omp_get_thread_num(), 2, 218);
      drace_atomic_write(&a[1], omp_get_thread_num(), 2, 218);
#pragma omp atomic hint(omp_sync_hint_speculative)
      a[1] += 1; //phase id:2
    } //phase id:2
    drace_atomic_read(&a[i], omp_get_thread_num(), 2, 221);
    drace_atomic_write(&a[i], omp_get_thread_num(), 2, 221);
#pragma omp atomic hint(omp_sync_hint_speculative)
    a[i] += i; //phase id:2
  } //phase id:2
  TEST_ERROR_IF(num_threads < 0,
                "Test ran with invalid number of teams (less than zero)");
  TEST_WARNING_IF(
      num_threads == 1,
      "Test ran with one thread, so the results are not conclusive");
  for (int i = 0; i < N; i++) {
    if (i == 1) {
      TEST_TEST_AND_SET_VERBOSE(errors, a[i] != 3);
    } else {
      TEST_TEST_AND_SET_VERBOSE(errors, a[i] != i + 1);
    }
  }
  return errors;
}
int main() {
  int errors = 0;
  TEST_TEST_AND_SET_VERBOSE(errors, test_atomic_hint_uncontended());
  TEST_TEST_AND_SET_VERBOSE(errors, test_atomic_hint_contended_nonspec());
  TEST_TEST_AND_SET_VERBOSE(errors, test_atomic_hint_speculative());
  TEST_REPORT_AND_RETURN(errors);
}
