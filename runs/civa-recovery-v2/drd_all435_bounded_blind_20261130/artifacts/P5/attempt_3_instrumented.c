#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <chrono>
extern std::chrono::steady_clock::time_point rodinia_pathfinder_starttime;
extern std::chrono::steady_clock::time_point rodinia_pathfinder_endtime;
#define startTime()                                                            \
  do {                                                                         \
    rodinia_pathfinder_starttime = std::chrono::steady_clock::now();           \
  } while (0)
#define stopTime(valusecs)                                                     \
  do {                                                                         \
    rodinia_pathfinder_endtime = std::chrono::steady_clock::now();             \
    valusecs = std::chrono::duration_cast<std::chrono::microseconds>(          \
                   rodinia_pathfinder_endtime - rodinia_pathfinder_starttime)  \
                   .count();                                                   \
  } while (0)
#define startCycle() startTime()
#define stopCycle(cycles) stopTime(cycles)
std::chrono::steady_clock::time_point rodinia_pathfinder_starttime;
std::chrono::steady_clock::time_point rodinia_pathfinder_endtime;
void run(int argc, char **argv);
#define pin_stats_reset() startCycle()
#define pin_stats_pause(cycles) stopCycle(cycles)
#define pin_stats_dump(cycles) printf("timer: %llu\n", cycles)
#define BENCH_PRINT
int rows, cols;
int *data;
int **wall;
int *result;
#define M_SEED 9
void init(int argc, char **argv) {
  if (argc == 3) {
    cols = atoi(argv[1]);
    rows = atoi(argv[2]);
  } else {
    printf("Usage: pathfiner width num_of_steps\n");
    exit(0);
  }
  data = new int[rows * cols];
  wall = new int *[rows];
  for (int n = 0; n < rows; n++) {
    wall[n] = data + cols * n;
  }
  result = new int[cols];
  int seed = M_SEED;
  srand(seed);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      wall[i][j] = rand() % 10;
    }
  }
  for (int j = 0; j < cols; j++) {
    result[j] = wall[0][j];
  }
#ifdef BENCH_PRINT
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%d ", wall[i][j]);
    }
    printf("\n");
  }
#endif
}
void fatal(char *s) { fprintf(stderr, "error: %s\n", s); }
#define IN_RANGE(x, min, max) ((x) >= (min) && (x) <= (max))
#define CLAMP_RANGE(x, min, max) x = (x < (min)) ? min : ((x > (max)) ? max : x)
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
int main(int argc, char **argv) {
  run(argc, argv);
  return EXIT_SUCCESS;
}
void run(int argc, char **argv) {
  init(argc, argv);
  unsigned long long cycles;
  int *src, *dst, *temp;
  int min;
  dst = result;
  src = new int[cols];
  pin_stats_reset();
  for (int t = 0; t < rows - 1; t++) {
    temp = src;
    src = dst;
    dst = temp;
#pragma omp parallel for private(min)
    for (int n = 0; n < cols; n++) { //phase id:0
      drace_read(&cols, omp_get_thread_num(), 0, 86);
      drace_read(&src[n], omp_get_thread_num(), 0, 87);
      min = src[n]; //phase id:0
      if (n > 0) { //phase id:0
        drace_read(&src[n - 1], omp_get_thread_num(), 0, 89);
        min = MIN(min, src[n - 1]); //phase id:0
      } //phase id:0
      drace_read(&cols, omp_get_thread_num(), 0, 91);
      if (n < cols - 1) { //phase id:0
        drace_read(&src[n + 1], omp_get_thread_num(), 0, 92);
        min = MIN(min, src[n + 1]); //phase id:0
      } //phase id:0
      drace_read(&wall[t + 1][n], omp_get_thread_num(), 0, 94);
      drace_write(&dst[n], omp_get_thread_num(), 0, 94);
      dst[n] = wall[t + 1][n] + min; //phase id:0
    } //phase id:0
  }
  pin_stats_pause(cycles);
  pin_stats_dump(cycles);
#ifdef BENCH_PRINT
  for (int i = 0; i < cols; i++) {
    printf("%d ", data[i]);
  }
  printf("\n");
  for (int i = 0; i < cols; i++) {
    printf("%d ", dst[i]);
  }
  printf("\n");
#endif
  delete[] data;
  delete[] wall;
  delete[] dst;
  delete[] src;
}
