#include "drace_c.h"
#include <assert.h>
#include <ctype.h>
#include <fcntl.h>
#include <inttypes.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#ifndef MAP_REDUCE_H_
#define MAP_REDUCE_H_
#include <stdbool.h>
#include <sys/types.h>
typedef struct {
  intptr_t length;
  void *data;
} map_args_t;
typedef struct {
  void *key;
  void *val;
} keyval_t;
typedef struct {
  int length;
  keyval_t *data;
} final_data_t;
typedef void (*map_t)(map_args_t *);
struct iterator_t;
typedef struct iterator_t iterator_t;
int iter_next(iterator_t *itr, void **);
int iter_size(iterator_t *itr);
typedef void (*reduce_t)(void *, iterator_t *itr);
typedef void *(*combiner_t)(iterator_t *itr);
typedef int (*splitter_t)(void *, int, map_args_t *);
typedef void *(*locator_t)(map_args_t *);
typedef int (*partition_t)(int, void *, int);
typedef int (*key_cmp_t)(const void *, const void *);
typedef struct {
  void *task_data;
  off_t data_size;
  int unit_size;
  map_t map;
  reduce_t reduce;
  combiner_t combiner;
  splitter_t splitter;
  locator_t locator;
  key_cmp_t key_cmp;
  final_data_t *result;
  partition_t partition;
  bool use_one_queue_per_task;
  int L1_cache_size;
  int num_map_threads;
  int num_reduce_threads;
  int num_merge_threads;
  int num_procs;
  int proc_offset;
  float key_match_factor;
} map_reduce_args_t;
int map_reduce_init();
int map_reduce_finalize();
int map_reduce(map_reduce_args_t *args);
void emit_intermediate(void *key, void *val, int key_size);
void emit(void *key, void *val);
int default_partition(int reduce_tasks, void *key, int key_size);
#endif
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
typedef struct {
  int row_num;
  int *matrix_A;
  int *matrix_B;
  int matrix_len;
  int *output;
} mm_data_t;
typedef struct {
  int x_loc;
  int y_loc;
  int value;
} mm_key_t;
void *matrixmult_map(void *args_in);
void matrixmult_splitter(void *data_in) {
  pthread_attr_t attr;
  pthread_t *tid;
  int i, num_procs;
  mm_data_t *data = (mm_data_t *)data_in;
  assert(data_in);
  assert(data->matrix_len >= 0);
  assert(data->matrix_A);
  assert(data->matrix_B);
  assert(data->output);
  CHECK_ERROR((num_procs = sysconf(_SC_NPROCESSORS_ONLN)) <= 0);
  dprintf("THe number of processors is %d\n", num_procs);
  tid = (pthread_t *)MALLOC(num_procs * sizeof(pthread_t));
  pthread_attr_init(&attr);
  pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
  int req_rows = data->matrix_len / num_procs;
  for (i = 0; i < num_procs; i++) {
    map_args_t *out = (map_args_t *)malloc(sizeof(map_args_t));
    mm_data_t *data_out = (mm_data_t *)malloc(sizeof(mm_data_t));
    memcpy(data_out, data, sizeof(mm_data_t));
    int available_rows = data->matrix_len - data->row_num;
    out->length = (req_rows < available_rows) ? req_rows : available_rows;
    out->data = data_out;
    if (i == (num_procs - 1)) {
      out->length = data->matrix_len - i * req_rows;
    }
    data->row_num += out->length;
    dprintf("Allocated rows is %" PRIdPTR " data->row_num is %d\n", out->length,
            data->row_num);
    fflush(stdout);
    CHECK_ERROR(pthread_create(&tid[i], &attr, matrixmult_map, (void *)out) != //phase id:0
                0); //phase id:0
  } //phase id:0
  for (i = 0; i < num_procs; i++) { //phase id:0
    int ret_val; //phase id:0
    CHECK_ERROR(pthread_join(tid[i], (void **)(void *)&ret_val) != 0); //phase id:0
    CHECK_ERROR(ret_val != 0); //phase id:1
  } //phase id:1
  free(tid); //phase id:1
} //phase id:1
int value; //phase id:1
void *matrixmult_map(void *args_in) { //phase id:1
  map_args_t *args = (map_args_t *)args_in; //phase id:1
  int row_count = 0; //phase id:1
  int i, j, x_loc, y_loc; //phase id:1
  int *a_ptr, *b_ptr; //phase id:1
  assert(args); //phase id:1
  mm_data_t *data = (mm_data_t *)(args->data); //phase id:1
  assert(data); //phase id:1
  while (row_count < args->length) { //phase id:1
    a_ptr = data->matrix_A + (data->row_num + row_count) * data->matrix_len; //phase id:1
    for (i = 0; i < data->matrix_len; i++) { //phase id:1
      b_ptr = data->matrix_B + i; //phase id:1
      drace_write(&value, drace_tid(), 1, 203);
      value = 0; //phase id:1
      for (j = 0; j < data->matrix_len; j++) { //phase id:1
        drace_read(&value, drace_tid(), 1, 205);
        drace_write(&value, drace_tid(), 1, 205);
        value += (a_ptr[j] * (*b_ptr)); //phase id:1
        b_ptr += data->matrix_len; //phase id:1
      } //phase id:1
      x_loc = (data->row_num + row_count); //phase id:1
      y_loc = i; //phase id:1
      drace_read(&value, drace_tid(), 1, 210);
      data->output[x_loc * data->matrix_len + i] = value; //phase id:1
    } //phase id:1
    row_count++; //phase id:1
  } //phase id:1
  free(args->data); //phase id:1
  free(args); //phase id:1
  return (void *)0; //phase id:1
} //phase id:1
int main(int argc, char *argv[]) { //phase id:1
  int i, j, create_files; //phase id:1
  int fd_A, fd_B, fd_out, file_size; //phase id:1
  char *fdata_A, *fdata_B; //phase id:1
  int matrix_len; //phase id:1
  struct stat finfo_A, finfo_B; //phase id:1
  char *fname_A, *fname_B, *fname_out; //phase id:1
  int *matrix_A_ptr, *matrix_B_ptr; //phase id:1
  struct timeval starttime, endtime; //phase id:1
  srand((unsigned)time(NULL)); //phase id:1
  if (argv[1] == NULL) { //phase id:1
    printf("USAGE: %s [side of matrix] [size of Row block]\n", argv[0]); //phase id:1
    exit(1); //phase id:1
  } //phase id:1
  fname_A = "matrix_file_A.txt"; //phase id:1
  fname_B = "matrix_file_B.txt"; //phase id:1
  fname_out = "matrix_file_out_pthreads.txt"; //phase id:1
  CHECK_ERROR((matrix_len = atoi(argv[1])) < 0); //phase id:1
  file_size = ((matrix_len * matrix_len)) * sizeof(int); //phase id:1
  fprintf(stderr, "***** file size is %d\n", file_size); //phase id:1
  if (argv[2] != NULL) { //phase id:1
    create_files = 1; //phase id:1
  } else { //phase id:1
    create_files = 0; //phase id:1
  } //phase id:1
  printf("MatrixMult_pthreads: Side of the matrix is %d\n", matrix_len); //phase id:1
  printf("MatrixMult_pthreads: Running...\n"); //phase id:1
  CHECK_ERROR((fd_out = open(fname_out, O_CREAT | O_RDWR, S_IRWXU)) < 0); //phase id:1
  if (create_files) { //phase id:1
    dprintf("Creating files\n"); //phase id:1
    int value = 0; //phase id:1
    CHECK_ERROR((fd_A = open(fname_A, O_CREAT | O_RDWR, S_IRWXU)) < 0); //phase id:1
    CHECK_ERROR((fd_B = open(fname_B, O_CREAT | O_RDWR, S_IRWXU)) < 0); //phase id:1
    for (i = 0; i < matrix_len; i++) { //phase id:1
      for (j = 0; j < matrix_len; j++) { //phase id:1
        drace_write(&value, drace_tid(), 1, 253);
        value = (rand()) % 11; //phase id:1
        drace_read(&value, drace_tid(), 1, 254);
        write(fd_A, &value, sizeof(int)); //phase id:1
        drace_read(&value, drace_tid(), 1, 255);
        dprintf("%d  ", value); //phase id:1
      } //phase id:1
      dprintf("\n"); //phase id:1
    } //phase id:1
    dprintf("\n"); //phase id:1
    for (i = 0; i < matrix_len; i++) { //phase id:1
      for (j = 0; j < matrix_len; j++) { //phase id:1
        drace_write(&value, drace_tid(), 1, 262);
        value = (rand()) % 11; //phase id:1
        drace_read(&value, drace_tid(), 1, 263);
        write(fd_B, &value, sizeof(int)); //phase id:1
        drace_read(&value, drace_tid(), 1, 264);
        dprintf("%d  ", value); //phase id:1
      } //phase id:1
      dprintf("\n"); //phase id:1
    } //phase id:1
    CHECK_ERROR(close(fd_A) < 0); //phase id:1
    CHECK_ERROR(close(fd_B) < 0); //phase id:1
  } //phase id:1
  CHECK_ERROR((fd_A = open(fname_A, O_RDONLY)) < 0); //phase id:1
  CHECK_ERROR(fstat(fd_A, &finfo_A) < 0); //phase id:1
  CHECK_ERROR((fdata_A = mmap(0, file_size + 1, PROT_READ | PROT_WRITE, //phase id:1
                              MAP_PRIVATE, fd_A, 0)) == NULL); //phase id:1
  CHECK_ERROR((fd_B = open(fname_B, O_RDONLY)) < 0); //phase id:1
  CHECK_ERROR(fstat(fd_B, &finfo_B) < 0); //phase id:1
  CHECK_ERROR((fdata_B = mmap(0, file_size + 1, PROT_READ | PROT_WRITE, //phase id:1
                              MAP_PRIVATE, fd_B, 0)) == NULL); //phase id:1
  mm_data_t mm_data; //phase id:1
  mm_data.matrix_len = matrix_len; //phase id:1
  mm_data.matrix_A = NULL; //phase id:1
  mm_data.matrix_B = NULL; //phase id:1
  mm_data.row_num = 0; //phase id:1
  mm_data.output = (int *)malloc(matrix_len * matrix_len * sizeof(int)); //phase id:1
  mm_data.matrix_A = matrix_A_ptr = ((int *)fdata_A); //phase id:1
  mm_data.matrix_B = matrix_B_ptr = ((int *)fdata_B); //phase id:1
  printf("MatrixMult_pthreads: Calling MapReduce Scheduler Matrix " //phase id:1
         "Multiplication\n"); //phase id:1
  gettimeofday(&starttime, 0); //phase id:1
  matrixmult_splitter(&mm_data); //phase id:1
  gettimeofday(&endtime, 0); //phase id:1
  printf("MatrixMult_pthreads: Multiply Completed time = %ld\n", //phase id:1
         (endtime.tv_sec - starttime.tv_sec)); //phase id:1
  for (i = 0; i < matrix_len * matrix_len; i++) { //phase id:1
    if (i % matrix_len == 0) { //phase id:1
      dprintf("\n"); //phase id:1
    } //phase id:1
    dprintf("%d ", mm_data.output[i]); //phase id:1
  } //phase id:1
  dprintf("\n"); //phase id:1
  dprintf("MatrixMult_pthreads: MapReduce Completed\n"); //phase id:1
  free(mm_data.output); //phase id:1
  CHECK_ERROR(munmap(fdata_A, file_size + 1) < 0); //phase id:1
  CHECK_ERROR(close(fd_A) < 0); //phase id:1
  CHECK_ERROR(munmap(fdata_B, file_size + 1) < 0); //phase id:1
  CHECK_ERROR(close(fd_B) < 0); //phase id:1
  CHECK_ERROR(close(fd_out) < 0); //phase id:1
  return 0; //phase id:1
} //phase id:1
