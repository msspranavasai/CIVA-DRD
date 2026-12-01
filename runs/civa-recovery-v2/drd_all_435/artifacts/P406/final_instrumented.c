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
#define INC 5
#define MUL 7
#define DIV 3
#define DEC 11
#define INITVAL 10
int testTaskWithFinalSimple(int numThreads, int isFinal) {
  int errors = 0;
  int ret = 0;
  int *A = (int *)(malloc(numThreads * sizeof(int)));
  assert(A != NULL);
  omp_set_num_threads(numThreads);
  for (int i = 0; i < numThreads; i++) {
    A[i] = -1;
  }
#pragma omp parallel
  { //phase id:1
    int id = omp_get_thread_num(); //phase id:1
#pragma omp task final(isFinal)
    { //phase id:1
      drace_write(&A[id], omp_get_thread_num(), 1, 187);
      A[id] = omp_in_final(); //phase id:1
    } //phase id:1
  } //phase id:1
  for (int i = 0; i < numThreads; i++) {
    if ((isFinal == 1) && (A[i] == 0)) {
      ret = -1;
      break;
    } else if ((isFinal == 0) && (A[i] != 0)) {
      ret = -1;
      break;
    }
  }
  free(A);
  TEST_TEST_AND_SET_VERBOSE(errors, ret != 0);
  return errors;
}
int testNestedTaskWithFinalSimple(int numThreads) {
  int errors = 0;
  int ret = 0;
  int *A = (int *)(malloc(numThreads * sizeof(int)));
  assert(A != NULL);
  omp_set_num_threads(numThreads);
  for (int i = 0; i < numThreads; i++) {
    A[i] = 0;
  }
#pragma omp parallel
  { //phase id:0
    int id = omp_get_thread_num(); //phase id:0
#pragma omp task final(1)
    { //phase id:0
#pragma omp task shared(id)
      { //phase id:0
        drace_read(&id, omp_get_thread_num(), 0, 219);
        drace_write(&A[id], omp_get_thread_num(), 0, 219);
        A[id] = omp_in_final(); //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  for (int i = 0; i < numThreads; i++) {
    if (A[i] == 0) {
      ret = -1;
      break;
    }
  }
  free(A);
  TEST_TEST_AND_SET_VERBOSE(errors, ret != 0);
  return errors;
}
int testTaskWithFinalAdvanced(int numThreads) {
  int errors = 0;
  int ret = 0;
  int *A = (int *)(malloc(numThreads * sizeof(int)));
  assert(A != NULL);
  int *B = (int *)(malloc(numThreads * sizeof(int)));
  assert(B != NULL);
  omp_set_num_threads(numThreads);
  for (int i = 0; i < numThreads; i++) {
    A[i] = 0;
    B[i] = INITVAL;
  }
#pragma omp parallel
  { //phase id:2
    int id = omp_get_thread_num(); //phase id:2
#pragma omp task final(1)
    { //phase id:2
      int first_final_task_thrdid = omp_get_thread_num(); //phase id:2
      int first_1stchld_task_thrdid = 0, first_2ndchld_task_thrdid = 0, //phase id:2
          first_3rdchld_task_thrdid = 0, root_id = id; //phase id:2
#pragma omp task shared(first_1stchld_task_thrdid, root_id)
      { //phase id:2
        drace_write(&first_1stchld_task_thrdid, omp_get_thread_num(), 2, 255);
        first_1stchld_task_thrdid = omp_get_thread_num(); //phase id:2
        drace_read(&root_id, omp_get_thread_num(), 2, 256);
        drace_read(&B[root_id], omp_get_thread_num(), 2, 256);
        drace_write(&B[root_id], omp_get_thread_num(), 2, 256);
        B[root_id] += INC; //phase id:2
#pragma omp task shared(root_id)
        { //phase id:2
          drace_read(&root_id, omp_get_thread_num(), 2, 259);
          drace_read(&B[root_id], omp_get_thread_num(), 2, 259);
          drace_write(&B[root_id], omp_get_thread_num(), 2, 259);
          B[root_id] /= DIV; //phase id:2
        } //phase id:2
      } //phase id:2
#pragma omp task shared(first_2ndchld_task_thrdid, root_id)
      { //phase id:2
        drace_write(&first_2ndchld_task_thrdid, omp_get_thread_num(), 2, 264);
        first_2ndchld_task_thrdid = omp_get_thread_num(); //phase id:2
        drace_read(&root_id, omp_get_thread_num(), 2, 265);
        drace_read(&B[root_id], omp_get_thread_num(), 2, 265);
        drace_write(&B[root_id], omp_get_thread_num(), 2, 265);
        B[root_id] *= MUL; //phase id:2
      } //phase id:2
#pragma omp task shared(first_3rdchld_task_thrdid, root_id)
      { //phase id:2
        drace_write(&first_3rdchld_task_thrdid, omp_get_thread_num(), 2, 269);
        first_3rdchld_task_thrdid = omp_get_thread_num(); //phase id:2
        drace_read(&root_id, omp_get_thread_num(), 2, 270);
        drace_read(&B[root_id], omp_get_thread_num(), 2, 270);
        drace_write(&B[root_id], omp_get_thread_num(), 2, 270);
        B[root_id] -= DEC; //phase id:2
      } //phase id:2
      drace_read(&first_1stchld_task_thrdid, omp_get_thread_num(), 2, 272);
      drace_read(&first_2ndchld_task_thrdid, omp_get_thread_num(), 2, 273);
      drace_read(&first_3rdchld_task_thrdid, omp_get_thread_num(), 2, 274);
      if ((first_final_task_thrdid == first_1stchld_task_thrdid) && //phase id:2
          (first_final_task_thrdid == first_2ndchld_task_thrdid) && //phase id:2
          (first_final_task_thrdid == first_3rdchld_task_thrdid)) { //phase id:2
        drace_read(&root_id, omp_get_thread_num(), 2, 275);
        drace_write(&A[root_id], omp_get_thread_num(), 2, 275);
        A[root_id] = 1; //phase id:2
      } //phase id:2
    } //phase id:2
  } //phase id:2
  for (int i = 0; i < numThreads; i++) {
    if ((A[i] != 1) || (B[i] != (((INITVAL + INC) / DIV) * MUL - DEC))) {
      ret = 1;
      break;
    }
  }
  free(B);
  free(A);
  TEST_TEST_AND_SET_VERBOSE(errors, ret != 0);
  return errors;
}
int main() {
  int errors = 0;
  TEST_TEST_AND_SET_VERBOSE(errors, testNestedTaskWithFinalSimple(4));
  TEST_TEST_AND_SET_VERBOSE(errors, testNestedTaskWithFinalSimple(8));
  TEST_TEST_AND_SET_VERBOSE(errors, testNestedTaskWithFinalSimple(16));
  TEST_TEST_AND_SET_VERBOSE(errors, testNestedTaskWithFinalSimple(32));
  TEST_TEST_AND_SET_VERBOSE(errors, testNestedTaskWithFinalSimple(64));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(4, 1));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(8, 1));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(16, 1));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(32, 1));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(64, 1));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(4, 0));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(8, 0));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(16, 0));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(32, 0));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalSimple(64, 0));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalAdvanced(4));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalAdvanced(8));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalAdvanced(16));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalAdvanced(32));
  TEST_TEST_AND_SET_VERBOSE(errors, testTaskWithFinalAdvanced(64));
  TEST_REPORT_AND_RETURN(errors);
}
