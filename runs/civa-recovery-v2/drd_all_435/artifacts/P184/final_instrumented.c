#include "drace_c.h"
#include <assert.h>
#include <math.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#ifndef STDDEFINES_H_
#define STDDEFINES_H_
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#define dprintf(...) fprintf(stdout, __VA_ARGS__)
#define CHECK_ERROR(a)                                                         \
  if (a) {                                                                     \
    perror("Error at line\n\t" #a "\nSystem Msg");                             \
    assert((a) == 0);                                                          \
  }
static inline void *MALLOC(size_t size) {
  void *temp = malloc(size);
  assert(temp);
  return temp;
}
static inline void *CALLOC(size_t num, size_t size) {
  void *temp = calloc(num, size);
  assert(temp);
  return temp;
}
static inline void *REALLOC(void *ptr, size_t size) {
  void *temp = realloc(ptr, size);
  assert(temp);
  return temp;
}
static inline char *GETENV(char *envstr) {
  char *env = getenv(envstr);
  if (!env) {
    return "0";
  } else {
    return env;
  }
}
#define GET_TIME(start, end, duration)                                         \
  duration.tv_sec = (end.tv_sec - start.tv_sec);                               \
  if (end.tv_nsec >= start.tv_nsec) {                                          \
    duration.tv_nsec = (end.tv_nsec - start.tv_nsec);                          \
  } else {                                                                     \
    duration.tv_nsec = (1000000000L - (start.tv_nsec - end.tv_nsec));          \
    duration.tv_sec--;                                                         \
  }                                                                            \
  if (duration.tv_nsec >= 1000000000L) {                                       \
    duration.tv_sec++;                                                         \
    duration.tv_nsec -= 1000000000L;                                           \
  }
static inline unsigned int time_diff(struct timeval *end,
                                     struct timeval *begin) {
#ifdef TIMING
  uint64_t result;
  result = end->tv_sec - begin->tv_sec;
  result *= 1000000;
  result += end->tv_usec - begin->tv_usec;
  return result;
#else
  return 0;
#endif
}
static inline void get_time(struct timeval *t) {
#ifdef TIMING
  gettimeofday(t, NULL);
#endif
}
#endif
#define DEF_GRID_SIZE 100
#define DEF_NUM_ROWS 10
#define DEF_NUM_COLS 10
int num_rows;
int num_cols;
int grid_size;
int num_procs;
int next_row;
int **matrix, **cov;
int *mean;
pthread_mutex_t row_lock;
typedef struct {
  int first_row;
  int last_row;
} mean_arg_t;
void parse_args(int argc, char **argv) { //phase id:3
  int c; //phase id:3
  extern char *optarg; //phase id:3
  extern int optind; //phase id:3
  num_rows = DEF_NUM_ROWS; //phase id:3
  num_cols = DEF_NUM_COLS; //phase id:3
  grid_size = DEF_GRID_SIZE; //phase id:3
  while ((c = getopt(argc, argv, "r:c:s:")) != EOF) { //phase id:3
    switch (c) { //phase id:3
    case 'r': //phase id:3
      num_rows = atoi(optarg); //phase id:3
      break; //phase id:3
    case 'c': //phase id:3
      num_cols = atoi(optarg); //phase id:3
      break; //phase id:3
    case 's': //phase id:3
      grid_size = atoi(optarg); //phase id:3
      break; //phase id:3
    case '?': //phase id:3
      printf("Usage: %s -r <num_rows> -c <num_cols> -s <max value>\n", argv[0]); //phase id:3
      exit(1); //phase id:3
    } //phase id:3
  } //phase id:3
  if (num_rows <= 0 || num_cols <= 0 || grid_size <= 0) { //phase id:3
    printf("Illegal argument value. All values must be numeric and greater " //phase id:3
           "than 0\n"); //phase id:3
    exit(1); //phase id:3
  } //phase id:3
  printf("Number of rows = %d\n", num_rows); //phase id:3
  printf("Number of cols = %d\n", num_cols); //phase id:3
  printf("Max value for each element = %d\n", grid_size); //phase id:3
} //phase id:3
void dump_points(int **vals, int rows, int cols) { //phase id:3
  int i, j; //phase id:3
  for (i = 0; i < rows; i++) { //phase id:3
    for (j = 0; j < cols; j++) { //phase id:3
      dprintf("%5d ", vals[i][j]); //phase id:3
    } //phase id:3
    dprintf("\n"); //phase id:3
  } //phase id:3
} //phase id:3
void generate_points(int **pts, int rows, int cols) { //phase id:3
  int i, j; //phase id:3
  for (i = 0; i < rows; i++) { //phase id:3
    for (j = 0; j < cols; j++) { //phase id:3
      pts[i][j] = rand() % grid_size; //phase id:3
    } //phase id:3
  } //phase id:3
} //phase id:3
void *calc_mean(void *arg) { //phase id:0
  int i, j; //phase id:0
  int sum = 0; //phase id:0
  mean_arg_t *mean_arg = (mean_arg_t *)arg; //phase id:0
  for (i = mean_arg->first_row; i < mean_arg->last_row; i++) { //phase id:0
    sum = 0; //phase id:0
    drace_read(&num_cols, drace_tid(), 0, 146);
    for (j = 0; j < num_cols; j++) { //phase id:0
      drace_read(&matrix[i][j], drace_tid(), 0, 147);
      sum += matrix[i][j]; //phase id:0
    } //phase id:0
    drace_read(&num_cols, drace_tid(), 0, 149);
    drace_write(&mean[i], drace_tid(), 0, 149);
    mean[i] = sum / num_cols; //phase id:0
  } //phase id:0
  return (void *)0; //phase id:0
} //phase id:0
void *calc_cov(void *arg) { //phase id:2
  int i, j, k; //phase id:2
  int sum; //phase id:2
  drace_read(&next_row, drace_tid(), 2, 156);
  i = next_row; //phase id:2
  drace_read(&next_row, drace_tid(), 2, 157);
  drace_write(&next_row, drace_tid(), 2, 157);
  next_row++; //phase id:2
  drace_read(&num_rows, drace_tid(), 2, 158);
  while (i < num_rows) { //phase id:2
    drace_read(&num_rows, drace_tid(), 2, 159);
    for (j = i; j < num_rows; j++) { //phase id:2
      sum = 0; //phase id:2
      drace_read(&num_cols, drace_tid(), 2, 161);
      for (k = 0; k < num_cols; k++) { //phase id:2
        drace_read(&matrix[i][k], drace_tid(), 2, 162);
        drace_read(&mean[i], drace_tid(), 2, 162);
        drace_read(&matrix[j][k], drace_tid(), 2, 162);
        drace_read(&mean[j], drace_tid(), 2, 162);
        sum = sum + ((matrix[i][k] - mean[i]) * (matrix[j][k] - mean[j])); //phase id:2
      } //phase id:2
      drace_read(&num_cols, drace_tid(), 2, 164);
      drace_write(&cov[j][i], drace_tid(), 2, 164);
      drace_write(&cov[i][j], drace_tid(), 2, 164);
      cov[i][j] = cov[j][i] = sum / (num_cols - 1); //phase id:2
    } //phase id:2
    pthread_mutex_lock(&row_lock); //phase id:2
    drace_read(&next_row, drace_tid(), 2, 167);
    i = next_row; //phase id:2
    drace_read(&next_row, drace_tid(), 2, 168);
    drace_write(&next_row, drace_tid(), 2, 168);
    next_row++; //phase id:2
    pthread_mutex_unlock(&row_lock); //phase id:2
  } //phase id:2
  return (void *)0; //phase id:2
} //phase id:2
void pthread_mean() {
  pthread_attr_t attr;
  pthread_t *tid;
  int i;
  mean_arg_t *mean_args;
  CHECK_ERROR((num_procs = sysconf(_SC_NPROCESSORS_ONLN)) <= 0);
  printf("The number of processors is %d\n", num_procs);
  tid = (pthread_t *)MALLOC(num_procs * sizeof(pthread_t));
  mean_args = (mean_arg_t *)malloc(num_procs * sizeof(mean_arg_t));
  pthread_attr_init(&attr);
  pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
  int rows_per_thread = num_rows / num_procs;
  int excess = num_rows - (rows_per_thread * num_procs);
  int curr_row = 0;
  for (i = 0; i < num_procs; i++) {
    mean_args[i].first_row = curr_row;
    mean_args[i].last_row = curr_row + rows_per_thread;
    if (excess > 0) {
      mean_args[i].last_row++;
      excess--;
    }
    curr_row = mean_args[i].last_row;
    CHECK_ERROR(pthread_create(&tid[i], &attr, calc_mean, //phase id:0
                               (void *)(&(mean_args[i]))) != 0); //phase id:0
  } //phase id:0
  for (i = 0; i < num_procs; i++) { //phase id:0
    CHECK_ERROR(pthread_join(tid[i], NULL) != 0); //phase id:0
  } //phase id:1
  free(tid); //phase id:1
} //phase id:1
void pthread_cov() { //phase id:1
  int i; //phase id:1
  pthread_attr_t attr; //phase id:1
  pthread_t *tid; //phase id:1
  pthread_mutex_init(&row_lock, NULL); //phase id:1
  pthread_attr_init(&attr); //phase id:1
  pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM); //phase id:1
  next_row = 0; //phase id:1
  tid = (pthread_t *)MALLOC(num_procs * sizeof(pthread_t)); //phase id:1
  for (i = 0; i < num_procs; i++) { //phase id:1
    CHECK_ERROR(pthread_create(&tid[i], &attr, calc_cov, NULL) != 0); //phase id:2
  } //phase id:2
  for (i = 0; i < num_procs; i++) { //phase id:2
    CHECK_ERROR(pthread_join(tid[i], NULL) != 0); //phase id:2
  } //phase id:3
} //phase id:3
int main(int argc, char **argv) { //phase id:3
  int i; //phase id:3
  parse_args(argc, argv); //phase id:3
  matrix = (int **)malloc(sizeof(int *) * num_rows); //phase id:3
  for (i = 0; i < num_rows; i++) { //phase id:3
    matrix[i] = (int *)malloc(sizeof(int) * num_cols); //phase id:3
  } //phase id:3
  generate_points(matrix, num_rows, num_cols); //phase id:3
  dump_points(matrix, num_rows, num_cols); //phase id:3
  mean = (int *)malloc(sizeof(int) * num_rows); //phase id:3
  cov = (int **)malloc(sizeof(int *) * num_rows); //phase id:3
  for (i = 0; i < num_rows; i++) { //phase id:3
    cov[i] = (int *)malloc(sizeof(int) * num_rows); //phase id:3
  } //phase id:3
  pthread_mean(); //phase id:3
  pthread_cov(); //phase id:3
  dump_points(cov, num_rows, num_rows); //phase id:3
  for (i = 0; i < num_rows; i++) { //phase id:3
    free(cov[i]); //phase id:3
    free(matrix[i]); //phase id:3
  } //phase id:3
  free(mean); //phase id:3
  free(cov); //phase id:3
  free(matrix); //phase id:3
  return 0; //phase id:3
} //phase id:3
