#include <stdio.h>
#include <strings.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <pthread.h>
#ifndef STDDEFINES_H_
#define STDDEFINES_H_

#include <assert.h>
#include <stdlib.h>
#include <sys/time.h>
#include <stdint.h>
#include <stdio.h>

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
  if (!env)
    return "0";
  else
    return env;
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

void parse_args(int argc, char **argv) {
  int c;
  extern char *optarg;
  extern int optind;

  num_rows = DEF_NUM_ROWS;
  num_cols = DEF_NUM_COLS;
  grid_size = DEF_GRID_SIZE;

  while ((c = getopt(argc, argv, "r:c:s:")) != EOF) {
    switch (c) {
    case 'r':
      num_rows = atoi(optarg);
      break;
    case 'c':
      num_cols = atoi(optarg);
      break;
    case 's':
      grid_size = atoi(optarg);
      break;
    case '?':
      printf("Usage: %s -r <num_rows> -c <num_cols> -s <max value>\n", argv[0]);
      exit(1);
    }
  }

  if (num_rows <= 0 || num_cols <= 0 || grid_size <= 0) {
    printf("Illegal argument value. All values must be numeric and greater "
           "than 0\n");
    exit(1);
  }

  printf("Number of rows = %d\n", num_rows);
  printf("Number of cols = %d\n", num_cols);
  printf("Max value for each element = %d\n", grid_size);
}

void dump_points(int **vals, int rows, int cols) {
  int i, j;

  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      dprintf("%5d ", vals[i][j]);
    }
    dprintf("\n");
  }
}

void generate_points(int **pts, int rows, int cols) {
  int i, j;

  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      pts[i][j] = rand() % grid_size;
    }
  }
}

void *calc_mean(void *arg) {
  int i, j;
  int sum = 0;
  mean_arg_t *mean_arg = (mean_arg_t *)arg;

  for (i = mean_arg->first_row; i < mean_arg->last_row; i++) {
    sum = 0;
    for (j = 0; j < num_cols; j++) {
      sum += matrix[i][j];
    }
    mean[i] = sum / num_cols;
  }

  return (void *)0;
}

void *calc_cov(void *arg) {
  int i, j, k;
  int sum;

  i = next_row;
  next_row++;

  while (i < num_rows) {
    for (j = i; j < num_rows; j++) {
      sum = 0;
      for (k = 0; k < num_cols; k++) {
        sum = sum + ((matrix[i][k] - mean[i]) * (matrix[j][k] - mean[j]));
      }
      cov[i][j] = cov[j][i] = sum / (num_cols - 1);
    }
    pthread_mutex_lock(&row_lock);
    i = next_row;
    next_row++;
    pthread_mutex_unlock(&row_lock);
  }

  return (void *)0;
}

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
    CHECK_ERROR(pthread_create(&tid[i], &attr, calc_mean,
                               (void *)(&(mean_args[i]))) != 0);
  }

  for (i = 0; i < num_procs; i++) {
    CHECK_ERROR(pthread_join(tid[i], NULL) != 0);
  }
  free(tid);
}

void pthread_cov() {
  int i;
  pthread_attr_t attr;
  pthread_t *tid;

  pthread_mutex_init(&row_lock, NULL);

  pthread_attr_init(&attr);
  pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
  next_row = 0;

  tid = (pthread_t *)MALLOC(num_procs * sizeof(pthread_t));

  for (i = 0; i < num_procs; i++) {
    CHECK_ERROR(pthread_create(&tid[i], &attr, calc_cov, NULL) != 0);
  }

  for (i = 0; i < num_procs; i++) {
    CHECK_ERROR(pthread_join(tid[i], NULL) != 0);
  }
}

int main(int argc, char **argv) {

  int i;

  parse_args(argc, argv);

  matrix = (int **)malloc(sizeof(int *) * num_rows);
  for (i = 0; i < num_rows; i++) {
    matrix[i] = (int *)malloc(sizeof(int) * num_cols);
  }

  generate_points(matrix, num_rows, num_cols);

  dump_points(matrix, num_rows, num_cols);

  mean = (int *)malloc(sizeof(int) * num_rows);
  cov = (int **)malloc(sizeof(int *) * num_rows);
  for (i = 0; i < num_rows; i++) {
    cov[i] = (int *)malloc(sizeof(int) * num_rows);
  }

  pthread_mean();
  pthread_cov();

  dump_points(cov, num_rows, num_rows);

  for (i = 0; i < num_rows; i++) {
    free(cov[i]);
    free(matrix[i]);
  }
  free(mean);
  free(cov);
  free(matrix);
  return 0;
}
