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
int testTaskWithLockBasic(int numThreads) {
  int errors = 0;
  int count = 0;
  omp_lock_t lock;
  omp_init_lock(&lock);
  omp_set_num_threads(numThreads);
#pragma omp parallel
  { //phase id:0
#pragma omp task
    { //phase id:0
      { //phase id:0
        drace_read(&count, omp_get_thread_num(), 0, 179);
        drace_write(&count, omp_get_thread_num(), 0, 179);
        count = count + 1; //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  omp_destroy_lock(&lock);
  int ret = 0;
  if (count == numThreads) {
    ret = 0;
  } else {
    ret = -1;
  }
  TEST_TEST_AND_SET_VERBOSE(errors, ret != 0);
  return errors;
}
int isPrime(unsigned int number) { //phase id:1
  int ret = 0; //phase id:1
  if (number < 2) { //phase id:1
    return 1; //phase id:1
  } //phase id:1
  for (int num = 2; (num * num) <= number; num++) { //phase id:1
    if ((number % num) == 0) { //phase id:1
      ret = 1; //phase id:1
      break; //phase id:1
    } //phase id:1
  } //phase id:1
  return ret; //phase id:1
} //phase id:1
int testTaskWithLockAdvanced(int numThreads, int expectedVal) {
  int errors = 0;
  omp_lock_t lock;
  omp_init_lock(&lock);
  int countPrime = 0, count = 0;
  unsigned int *A = (unsigned int *)(malloc(numThreads * sizeof(unsigned int)));
  omp_set_num_threads(numThreads);
  for (int i = 0; i < numThreads; i++) {
    A[i] = i;
  }
#pragma omp parallel
  { //phase id:1
#pragma omp task
    { //phase id:1
      int idx = 0; //phase id:1
      omp_set_lock(&lock); //phase id:1
      { //phase id:1
        drace_read(&count, omp_get_thread_num(), 1, 223);
        drace_write(&count, omp_get_thread_num(), 1, 223);
        count++; //phase id:1
        drace_read(&count, omp_get_thread_num(), 1, 224);
        idx = count - 1; //phase id:1
      } //phase id:1
      omp_unset_lock(&lock); //phase id:1
      drace_read(&A[idx], omp_get_thread_num(), 1, 227);
      int ret = isPrime(A[idx]); //phase id:1
      omp_set_lock(&lock); //phase id:1
      { //phase id:1
        if (ret == 0) { //phase id:1
          drace_read(&countPrime, omp_get_thread_num(), 1, 231);
          drace_write(&countPrime, omp_get_thread_num(), 1, 231);
          countPrime++; //phase id:1
        } //phase id:1
      } //phase id:1
      omp_unset_lock(&lock); //phase id:1
    } //phase id:1
  } //phase id:1
  free(A);
  omp_destroy_lock(&lock);
  TEST_TEST_AND_SET_VERBOSE(errors, countPrime != expectedVal);
  return errors;
}
int main() {
  int errors = 0;
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockBasic(4));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockBasic(8));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockBasic(16));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockBasic(32));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockBasic(64));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockAdvanced(1, 0));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockAdvanced(4, 2));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockAdvanced(8, 4));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockAdvanced(16, 6));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockAdvanced(32, 11));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithLockAdvanced(64, 18));
  TEST_REPORT_AND_RETURN(errors);
}
