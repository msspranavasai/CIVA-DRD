#include "drace_c.h"
#define OPEN
#define OPENMP
#define LIMIT -999
#include <limits.h>
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#define OPENMP
#define BLOCK_SIZE 16
void runTest(int argc, char **argv);
long long get_time() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (tv.tv_sec * 1000000) + tv.tv_usec;
}
#ifdef OMP_OFFLOAD
#pragma omp declare target
#endif
int maximum(int a, int b, int c) {
  int k;
  if (a <= b) {
    k = b;
  } else {
    k = a;
  }
  if (k <= c) {
    return (c);
  } else {
    return (k);
  }
}
#ifdef OMP_OFFLOAD
#pragma omp end declare target
#endif
int blosum62[24][24] = {{4,  -1, -2, -2, 0, -1, -1, 0, -2, -1, -1, -1,
                         -1, -2, -1, 1,  0, -3, -2, 0, -2, -1, 0,  -4},
                        {-1, 5,  0,  -2, -3, 1,  0,  -2, 0,  -3, -2, 2,
                         -1, -3, -2, -1, -1, -3, -2, -3, -1, 0,  -1, -4},
                        {-2, 0,  6,  1, -3, 0,  0,  0,  1, -3, -3, 0,
                         -2, -3, -2, 1, 0,  -4, -2, -3, 3, 0,  -1, -4},
                        {-2, -2, 1,  6, -3, 0,  2,  -1, -1, -3, -4, -1,
                         -3, -3, -1, 0, -1, -4, -3, -3, 4,  1,  -1, -4},
                        {0,  -3, -3, -3, 9,  -3, -4, -3, -3, -1, -1, -3,
                         -1, -2, -3, -1, -1, -2, -2, -1, -3, -3, -2, -4},
                        {-1, 1,  0,  0, -3, 5,  2,  -2, 0, -3, -2, 1,
                         0,  -3, -1, 0, -1, -2, -1, -2, 0, 3,  -1, -4},
                        {-1, 0,  0,  2, -4, 2,  5,  -2, 0, -3, -3, 1,
                         -2, -3, -1, 0, -1, -3, -2, -2, 1, 4,  -1, -4},
                        {0,  -2, 0,  -1, -3, -2, -2, 6,  -2, -4, -4, -2,
                         -3, -3, -2, 0,  -2, -2, -3, -3, -1, -2, -1, -4},
                        {-2, 0,  1,  -1, -3, 0,  0, -2, 8, -3, -3, -1,
                         -2, -1, -2, -1, -2, -2, 2, -3, 0, 0,  -1, -4},
                        {-1, -3, -3, -3, -1, -3, -3, -4, -3, 4,  2,  -3,
                         1,  0,  -3, -2, -1, -3, -1, 3,  -3, -3, -1, -4},
                        {-1, -2, -3, -4, -1, -2, -3, -4, -3, 2,  4,  -2,
                         2,  0,  -3, -2, -1, -2, -1, 1,  -4, -3, -1, -4},
                        {-1, 2,  0,  -1, -3, 1,  1,  -2, -1, -3, -2, 5,
                         -1, -3, -1, 0,  -1, -3, -2, -2, 0,  1,  -1, -4},
                        {-1, -1, -2, -3, -1, 0,  -2, -3, -2, 1,  2,  -1,
                         5,  0,  -2, -1, -1, -1, -1, 1,  -3, -1, -1, -4},
                        {-2, -3, -3, -3, -2, -3, -3, -3, -1, 0,  0,  -3,
                         0,  6,  -4, -2, -2, 1,  3,  -1, -3, -3, -1, -4},
                        {-1, -2, -2, -1, -3, -1, -1, -2, -2, -3, -3, -1,
                         -2, -4, 7,  -1, -1, -4, -3, -2, -2, -1, -2, -4},
                        {1,  -1, 1,  0, -1, 0,  0,  0,  -1, -2, -2, 0,
                         -1, -2, -1, 4, 1,  -3, -2, -2, 0,  0,  0,  -4},
                        {0,  -1, 0,  -1, -1, -1, -1, -2, -2, -1, -1, -1,
                         -1, -2, -1, 1,  5,  -2, -2, 0,  -1, -1, 0,  -4},
                        {-3, -3, -4, -4, -2, -2, -3, -2, -2, -3, -2, -3,
                         -1, 1,  -4, -3, -2, 11, 2,  -3, -4, -3, -2, -4},
                        {-2, -2, -2, -3, -2, -1, -2, -3, 2,  -1, -1, -2,
                         -1, 3,  -3, -2, -2, 2,  7,  -1, -3, -2, -1, -4},
                        {0, -3, -3, -3, -1, -2, -2, -3, -3, 3,  1,  -2,
                         1, -1, -2, -2, 0,  -3, -1, 4,  -3, -2, -1, -4},
                        {-2, -1, 3,  4, -3, 0,  1,  -1, 0, -3, -4, 0,
                         -3, -3, -2, 0, -1, -4, -3, -3, 4, 1,  -1, -4},
                        {-1, 0,  0,  1, -3, 3,  4,  -2, 0, -3, -3, 1,
                         -1, -3, -1, 0, -1, -3, -2, -2, 1, 4,  -1, -4},
                        {0,  -1, -1, -1, -2, -1, -1, -1, -1, -1, -1, -1,
                         -1, -1, -2, 0,  0,  -2, -1, -1, -1, -1, -1, -4},
                        {-4, -4, -4, -4, -4, -4, -4, -4, -4, -4, -4, -4,
                         -4, -4, -4, -4, -4, -4, -4, -4, -4, -4, -4, 1}};
double gettime() {
  struct timeval t;
  gettimeofday(&t, NULL);
  return t.tv_sec + t.tv_usec * 1e-6;
}
int main(int argc, char **argv) {
  runTest(argc, argv);
  return EXIT_SUCCESS;
}
void usage(int argc, char **argv) {
  fprintf(stderr, "Usage: %s <max_rows/max_cols> <penalty> <num_threads>\n",
          argv[0]);
  fprintf(stderr, "\t<dimension>      - x and y dimensions\n");
  fprintf(stderr, "\t<penalty>        - penalty(positive integer)\n");
  fprintf(stderr, "\t<num_threads>    - no. of threads\n");
  exit(1);
}
void nw_optimized(int *input_itemsets, int *output_itemsets, int *referrence,
                  int max_rows, int max_cols, int penalty) {
#ifdef OMP_OFFLOAD
  int transfer_size = max_rows * max_cols;
#pragma omp target data map(to : max_cols, penalty,                            \
                                referrence[0 : transfer_size])                 \
    map(input_itemsets[0 : transfer_size])
  {
#pragma omp target
#endif
    for (int blk = 1; blk <= (max_cols - 1) / BLOCK_SIZE; blk++) {
#ifdef OPENMP
#pragma omp parallel for schedule(static) shared(input_itemsets, referrence)   \
    firstprivate(blk, max_rows, max_cols, penalty)
#endif
      for (int b_index_x = 0; b_index_x < blk; ++b_index_x) { //phase id:0
        int b_index_y = blk - 1 - b_index_x; //phase id:0
        int input_itemsets_l[(BLOCK_SIZE + 1) * (BLOCK_SIZE + 1)] //phase id:0
            __attribute__((aligned(64))); //phase id:0
        int reference_l[BLOCK_SIZE * BLOCK_SIZE] __attribute__((aligned(64))); //phase id:0
        for (int i = 0; i < BLOCK_SIZE; ++i) { //phase id:0
#pragma omp simd
          for (int j = 0; j < BLOCK_SIZE; ++j) { //phase id:0
            drace_read(&referrence[max_cols * (b_index_y * BLOCK_SIZE + i + 1) + b_index_x * BLOCK_SIZE + j + 1], drace_tid(), 0, 127);
            reference_l[i * BLOCK_SIZE + j] = //phase id:0
                referrence[max_cols * (b_index_y * BLOCK_SIZE + i + 1) + //phase id:0
                           b_index_x * BLOCK_SIZE + j + 1]; //phase id:0
          } //phase id:0
        } //phase id:0
        for (int i = 0; i < BLOCK_SIZE + 1; ++i) { //phase id:0
#pragma omp simd
          for (int j = 0; j < BLOCK_SIZE + 1; ++j) { //phase id:0
            drace_read(&input_itemsets[max_cols * (b_index_y * BLOCK_SIZE + i) + b_index_x * BLOCK_SIZE + j], drace_tid(), 0, 135);
            input_itemsets_l[i * (BLOCK_SIZE + 1) + j] = //phase id:0
                input_itemsets[max_cols * (b_index_y * BLOCK_SIZE + i) + //phase id:0
                               b_index_x * BLOCK_SIZE + j]; //phase id:0
          } //phase id:0
        } //phase id:0
        for (int i = 1; i < BLOCK_SIZE + 1; ++i) { //phase id:0
          for (int j = 1; j < BLOCK_SIZE + 1; ++j) { //phase id:0
            input_itemsets_l[i * (BLOCK_SIZE + 1) + j] = maximum( //phase id:0
                input_itemsets_l[(i - 1) * (BLOCK_SIZE + 1) + j - 1] + //phase id:0
                    reference_l[(i - 1) * BLOCK_SIZE + j - 1], //phase id:0
                input_itemsets_l[i * (BLOCK_SIZE + 1) + j - 1] - penalty, //phase id:0
                input_itemsets_l[(i - 1) * (BLOCK_SIZE + 1) + j] - penalty); //phase id:0
          } //phase id:0
        } //phase id:0
        for (int i = 0; i < BLOCK_SIZE; ++i) { //phase id:0
#pragma omp simd
          for (int j = 0; j < BLOCK_SIZE; ++j) { //phase id:0
            drace_write(&input_itemsets[max_cols * (b_index_y * BLOCK_SIZE + i + 1) + b_index_x * BLOCK_SIZE + j + 1], drace_tid(), 0, 151);
            input_itemsets[max_cols * (b_index_y * BLOCK_SIZE + i + 1) + //phase id:0
                           b_index_x * BLOCK_SIZE + j + 1] = //phase id:0
                input_itemsets_l[(i + 1) * (BLOCK_SIZE + 1) + j + 1]; //phase id:0
          } //phase id:0
        } //phase id:0
      } //phase id:0
    }
    printf("Processing bottom-right matrix\n");
#ifdef OMP_OFFLOAD
#pragma omp target
#endif
    for (int blk = 2; blk <= (max_cols - 1) / BLOCK_SIZE; blk++) {
#ifdef OPENMP
#pragma omp parallel for schedule(static) shared(input_itemsets, referrence)   \
    firstprivate(blk, max_rows, max_cols, penalty)
#endif
      for (int b_index_x = blk - 1; b_index_x < (max_cols - 1) / BLOCK_SIZE; //phase id:1
           ++b_index_x) { //phase id:1
        int b_index_y = (max_cols - 1) / BLOCK_SIZE + blk - 2 - b_index_x; //phase id:1
        int input_itemsets_l[(BLOCK_SIZE + 1) * (BLOCK_SIZE + 1)] //phase id:1
            __attribute__((aligned(64))); //phase id:1
        int reference_l[BLOCK_SIZE * BLOCK_SIZE] __attribute__((aligned(64))); //phase id:1
        for (int i = 0; i < BLOCK_SIZE; ++i) { //phase id:1
#pragma omp simd
          for (int j = 0; j < BLOCK_SIZE; ++j) { //phase id:1
            drace_read(&referrence[max_cols * (b_index_y * BLOCK_SIZE + i + 1) + b_index_x * BLOCK_SIZE + j + 1], drace_tid(), 1, 177);
            reference_l[i * BLOCK_SIZE + j] = //phase id:1
                referrence[max_cols * (b_index_y * BLOCK_SIZE + i + 1) + //phase id:1
                           b_index_x * BLOCK_SIZE + j + 1]; //phase id:1
          } //phase id:1
        } //phase id:1
        for (int i = 0; i < BLOCK_SIZE + 1; ++i) { //phase id:1
#pragma omp simd
          for (int j = 0; j < BLOCK_SIZE + 1; ++j) { //phase id:1
            drace_read(&input_itemsets[max_cols * (b_index_y * BLOCK_SIZE + i) + b_index_x * BLOCK_SIZE + j], drace_tid(), 1, 185);
            input_itemsets_l[i * (BLOCK_SIZE + 1) + j] = //phase id:1
                input_itemsets[max_cols * (b_index_y * BLOCK_SIZE + i) + //phase id:1
                               b_index_x * BLOCK_SIZE + j]; //phase id:1
          } //phase id:1
        } //phase id:1
        for (int i = 1; i < BLOCK_SIZE + 1; ++i) { //phase id:1
          for (int j = 1; j < BLOCK_SIZE + 1; ++j) { //phase id:1
            input_itemsets_l[i * (BLOCK_SIZE + 1) + j] = maximum( //phase id:1
                input_itemsets_l[(i - 1) * (BLOCK_SIZE + 1) + j - 1] + //phase id:1
                    reference_l[(i - 1) * BLOCK_SIZE + j - 1], //phase id:1
                input_itemsets_l[i * (BLOCK_SIZE + 1) + j - 1] - penalty, //phase id:1
                input_itemsets_l[(i - 1) * (BLOCK_SIZE + 1) + j] - penalty); //phase id:1
          } //phase id:1
        } //phase id:1
        for (int i = 0; i < BLOCK_SIZE; ++i) { //phase id:1
#pragma omp simd
          for (int j = 0; j < BLOCK_SIZE; ++j) { //phase id:1
            drace_write(&input_itemsets[max_cols * (b_index_y * BLOCK_SIZE + i + 1) + b_index_x * BLOCK_SIZE + j + 1], drace_tid(), 1, 201);
            input_itemsets[max_cols * (b_index_y * BLOCK_SIZE + i + 1) + //phase id:1
                           b_index_x * BLOCK_SIZE + j + 1] = //phase id:1
                input_itemsets_l[(i + 1) * (BLOCK_SIZE + 1) + j + 1]; //phase id:1
          } //phase id:1
        } //phase id:1
      } //phase id:1
    }
#ifdef OMP_OFFLOAD
  }
#endif
}
void runTest(int argc, char **argv) {
  int max_rows, max_cols, penalty;
  int *input_itemsets, *output_itemsets, *referrence;
  int omp_num_threads;
  if (argc == 4) {
    max_rows = atoi(argv[1]);
    max_cols = atoi(argv[1]);
    penalty = atoi(argv[2]);
    omp_num_threads = atoi(argv[3]);
  } else {
    usage(argc, argv);
  }
  max_rows = max_rows + 1;
  max_cols = max_cols + 1;
  referrence = (int *)malloc(max_rows * max_cols * sizeof(int));
  input_itemsets = (int *)malloc(max_rows * max_cols * sizeof(int));
  output_itemsets = (int *)malloc(max_rows * max_cols * sizeof(int));
  if (!input_itemsets) {
    fprintf(stderr, "error: can not allocate memory");
  }
  srand(7);
  for (int i = 0; i < max_cols; i++) {
    for (int j = 0; j < max_rows; j++) {
      input_itemsets[i * max_cols + j] = 0;
    }
  }
  printf("Start Needleman-Wunsch\n");
  for (int i = 1; i < max_rows; i++) {
    input_itemsets[i * max_cols] = rand() % 10 + 1;
  }
  for (int j = 1; j < max_cols; j++) {
    input_itemsets[j] = rand() % 10 + 1;
  }
  for (int i = 1; i < max_cols; i++) {
    for (int j = 1; j < max_rows; j++) {
      referrence[i * max_cols + j] =
          blosum62[input_itemsets[i * max_cols]][input_itemsets[j]];
    }
  }
  for (int i = 1; i < max_rows; i++) {
    input_itemsets[i * max_cols] = -i * penalty;
  }
  for (int j = 1; j < max_cols; j++) {
    input_itemsets[j] = -j * penalty;
  }
  printf("Num of threads: %d\n", omp_num_threads);
  printf("Processing top-left matrix\n");
  long long start_time = get_time();
  nw_optimized(input_itemsets, output_itemsets, referrence, max_rows, max_cols,
               penalty);
  long long end_time = get_time();
  printf("Total time: %.3f seconds\n",
         ((float)(end_time - start_time)) / (1000 * 1000));
#define TRACEBACK
#ifdef TRACEBACK
  const char *output_path = "result.txt";
  char output_full[PATH_MAX];
  const char *output_dir = getenv("RODINIA_OUTPUT_DIR");
  if (output_dir && output_dir[0] != '\0') {
    int written = snprintf(output_full, sizeof(output_full), "%s/%s",
                           output_dir, output_path);
    if (written > 0 && (size_t)written < sizeof(output_full)) {
      output_path = output_full;
    } else {
      fprintf(stderr, "Output path is too long for '%s'\n", output_path);
      exit(EXIT_FAILURE);
    }
  }
  FILE *fpo = fopen(output_path, "w");
  fprintf(fpo, "print traceback value GPU:\n");
  for (int i = max_rows - 2, j = max_rows - 2; i >= 0 && j >= 0;) {
    int nw, n, w, traceback;
    if (i == max_rows - 2 && j == max_rows - 2) {
      fprintf(fpo, "%d ", input_itemsets[i * max_cols + j]);
    }
    if (i == 0 && j == 0) {
      break;
    }
    if (i > 0 && j > 0) {
      nw = input_itemsets[(i - 1) * max_cols + j - 1];
      w = input_itemsets[i * max_cols + j - 1];
      n = input_itemsets[(i - 1) * max_cols + j];
    } else if (i == 0) {
      nw = n = LIMIT;
      w = input_itemsets[i * max_cols + j - 1];
    } else if (j == 0) {
      nw = w = LIMIT;
      n = input_itemsets[(i - 1) * max_cols + j];
    } else {
    }
    int new_nw, new_w, new_n;
    new_nw = nw + referrence[i * max_cols + j];
    new_w = w - penalty;
    new_n = n - penalty;
    traceback = maximum(new_nw, new_w, new_n);
    if (traceback == new_nw) {
      traceback = nw;
    }
    if (traceback == new_w) {
      traceback = w;
    }
    if (traceback == new_n) {
      traceback = n;
    }
    fprintf(fpo, "%d ", traceback);
    if (traceback == nw) {
      i--;
      j--;
      continue;
    }
    else if (traceback == w) {
      j--;
      continue;
    }
    else if (traceback == n) {
      i--;
      continue;
    }
    else
      ;
  }
  fclose(fpo);
#endif
  free(referrence);
  free(input_itemsets);
  free(output_itemsets);
}
