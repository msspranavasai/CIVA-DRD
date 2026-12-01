#include "drace_c.h"
#include <omp.h>
#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700
#define MSIZE
#define BSIZE
#define TITER
#ifndef KASTORS_POISSON_H
#define KASTORS_POISSON_H
#include <assert.h>
void sweep(int nx, int ny, double dx, double dy, double *f, int itold,
           int itnew, double *u, double *unew, int block_size);
void sweep_seq(int nx, int ny, double dx, double dy, double *f, int itold,
               int itnew, double *u, double *unew);
static inline void copy_block(int nx, int ny, int block_x, int block_y,
                              double *u_, double *unew_, int block_size) {
  int i, j, start_i, start_j;
  double (*u)[nx][ny] = (double (*)[nx][ny])u_;
  double (*unew)[nx][ny] = (double (*)[nx][ny])unew_;
  start_i = block_x * block_size;
  start_j = block_y * block_size;
  for (i = start_i; i < start_i + block_size; i++) {
    for (j = start_j; j < start_j + block_size; j++) {
      assert((i < nx) && (j < ny));
      drace_read(&(*unew)[i][j], omp_get_thread_num(), 3, 23);
      drace_write(&(*u)[i][j], omp_get_thread_num(), 3, 23);
      (*u)[i][j] = (*unew)[i][j];
    }
  }
}
static inline void compute_estimate(int block_x, int block_y, double *u_,
                                    double *unew_, double *f_, double dx,
                                    double dy, int nx, int ny, int block_size) {
  int i, j, start_i, start_j;
  double (*f)[nx][ny] = (double (*)[nx][ny])f_;
  double (*u)[nx][ny] = (double (*)[nx][ny])u_;
  double (*unew)[nx][ny] = (double (*)[nx][ny])unew_;
  start_i = block_x * block_size;
  start_j = block_y * block_size;
  for (i = start_i; i < start_i + block_size; i++) {
    for (j = start_j; j < start_j + block_size; j++) {
      if (i == 0 || j == 0 || i == nx - 1 || j == ny - 1) {
        drace_read(&(*f)[i][j], omp_get_thread_num(), 3, 39);
        drace_write(&(*unew)[i][j], omp_get_thread_num(), 3, 39);
        (*unew)[i][j] = (*f)[i][j];
      } else {
        drace_read(&(*u)[i - 1][j], omp_get_thread_num(), 3, 42);
        drace_read(&(*u)[i][j + 1], omp_get_thread_num(), 3, 42);
        drace_read(&(*u)[i][j - 1], omp_get_thread_num(), 3, 42);
        drace_read(&(*u)[i + 1][j], omp_get_thread_num(), 3, 43);
        drace_read(&(*f)[i][j], omp_get_thread_num(), 3, 43);
        drace_write(&(*unew)[i][j], omp_get_thread_num(), 3, 41);
        (*unew)[i][j] =
            0.25 * ((*u)[i - 1][j] + (*u)[i][j + 1] + (*u)[i][j - 1] +
                    (*u)[i + 1][j] + (*f)[i][j] * dx * dy);
      }
    }
  }
}
#endif
void sweep(int nx, int ny, double dx, double dy, double *f_, int itold,
           int itnew, double *u_, double *unew_, int block_size) {
#ifdef _OPENMP
  double (*f)[nx][ny] = (double (*)[nx][ny])f_;
  double (*u)[nx][ny] = (double (*)[nx][ny])u_;
  double (*unew)[nx][ny] = (double (*)[nx][ny])unew_;
#endif
  if (block_size == 0) {
    block_size = nx;
  }
#pragma omp parallel shared(u_, unew_, f, nx, ny, dx, dy, itold, itnew,        \
                                block_size)
#pragma omp master
  { //phase id:3
    drace_read(&itold, omp_get_thread_num(), 3, 63);
    drace_read(&itnew, omp_get_thread_num(), 3, 63);
    for (int it = itold + 1; it <= itnew; it++) { //phase id:3
      for (int j = 0; j < ny; j += block_size) { //phase id:3
        for (int i = 0; i < nx; i += block_size) { //phase id:3
#pragma omp task shared(u_, unew_) firstprivate(i, j, block_size, nx, ny)      \
    depend(in : unew[i : block_size][j : block_size])                          \
    depend(out : u[i : block_size][j : block_size])
          {
            drace_read(&u_, omp_get_thread_num(), 3, 69);
            drace_read(&unew_, omp_get_thread_num(), 3, 69);
            copy_block(nx, ny, i / block_size, j / block_size, u_, unew_, //phase id:3
                       block_size); //phase id:3
          }
        } //phase id:3
      } //phase id:3
      for (int j = 0; j < ny; j += block_size) { //phase id:3
        for (int i = 0; i < nx; i += block_size) { //phase id:3
          int xdm1 = i == 0 ? 0 : block_size; //phase id:3
          int xdp1 = i == nx - block_size ? 0 : block_size; //phase id:3
          int ydp1 = j == ny - block_size ? 0 : block_size; //phase id:3
          int ydm1 = j == 0 ? 0 : block_size; //phase id:3
#pragma omp task shared(u_, unew_)                                             \
    firstprivate(dx, dy, nx, ny, block_size, i, j, xdm1, xdp1, ydp1, ydm1)     \
    depend(out : unew[i : block_size][j : block_size])                         \
    depend(in : f[i : block_size][j : block_size],                             \
               u[i : block_size][j : block_size],                              \
               u[(i - xdm1) : block_size][j : block_size],                     \
               u[i : block_size][(j + ydp1) : block_size],                     \
               u[i : block_size][(j - ydm1) : block_size],                     \
               u[(i + xdp1) : block_size][j : block_size])
          {
            drace_read(&u_, omp_get_thread_num(), 3, 88);
            drace_read(&unew_, omp_get_thread_num(), 3, 88);
            compute_estimate(i / block_size, j / block_size, u_, unew_, f_, dx, //phase id:3
                             dy, nx, ny, block_size); //phase id:3
          }
        } //phase id:3
      } //phase id:3
    } //phase id:3
  } //phase id:3
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#if defined(_OPENMP)
#include <omp.h>
#endif
#ifndef KASTORS_MAIN_H
#define KASTORS_MAIN_H
struct user_parameters {
  int check;
  int succeed;
  char *string2display;
  int niter;
#ifdef TITER
  int titer;
#endif
#ifdef MSIZE
  int matrix_size;
#endif
#ifdef SMSIZE
  int submatrix_size;
#endif
#ifdef BSIZE
  int blocksize;
#endif
#ifdef IBSIZE
  int iblocksize;
#endif
#ifdef CUTOFF_DEPTH
  int cutoff_depth;
#endif
#ifdef CUTOFF_SIZE
  int cutoff_size;
#endif
};
#include <stdint.h>
extern double run(struct user_parameters *params, uint64_t *startTime,
                  uint64_t *endTime);
#endif
#if defined(__linux__) || defined(__MIC__)
#include <time.h>
#define START_TIMER                                                            \
  struct timespec rss;                                                         \
  clock_gettime(CLOCK_MONOTONIC, &rss);
#define END_TIMER                                                              \
  struct timespec rse;                                                         \
  clock_gettime(CLOCK_MONOTONIC, &rse);                                        \
  double wtime =                                                               \
      rse.tv_sec - rss.tv_sec + (rse.tv_nsec - rss.tv_nsec) / 1000000000.;
#elif defined(__APPLE__)
#include <sys/time.h>
#define START_TIMER                                                            \
  struct timeval rss;                                                          \
  gettimeofday(&rss, 0);
#define END_TIMER                                                              \
  struct timeval rse;                                                          \
  gettimeofday(&rse, 0);                                                       \
  double wtime =                                                               \
      rse.tv_sec - rss.tv_sec + (rse.tv_usec - rss.tv_usec) / 1000000.;
#endif
#define TIMER wtime
double r8mat_rms(int nx, int ny, double *a_);
void rhs(int nx, int ny, double *f_, int block_size);
void timestamp(void);
double u_exact(double x, double y);
double uxxyy_exact(double x, double y);
double run(struct user_parameters *params, uint64_t *startTime,
           uint64_t *endTime) {
  *startTime = 0;
  *endTime = 0;
  int matrix_size = params->matrix_size;
  if (matrix_size <= 0) {
    matrix_size = 512;
    params->matrix_size = matrix_size;
  }
  int block_size = params->blocksize;
  if (block_size <= 0) {
    block_size = 128;
    params->blocksize = block_size;
  }
  int niter = params->titer;
  if (niter <= 0) {
    niter = 4;
    params->titer = niter;
  }
  double dx;
  double dy;
  double error;
  int ii, i;
  int jj, j;
  int nx = matrix_size;
  int ny = matrix_size;
  double *f_ = malloc(nx * nx * sizeof(double));
  if (f_ == 0) {
    perror("malloc");
  }
  double (*f)[nx][ny] = (double (*)[nx][ny])f_;
  double *u_ = malloc(nx * nx * sizeof(double));
  double *unew_ = malloc(nx * ny * sizeof(double));
  double (*unew)[nx][ny] = (double (*)[nx][ny])unew_;
  if ((nx % block_size) || (ny % block_size)) {
    params->succeed = 0;
    params->string2display = "*****ERROR: blocsize must divide NX and NY";
    return 0;
  }
  dx = 1.0 / (double)(nx - 1);
  dy = 1.0 / (double)(ny - 1);
  rhs(nx, ny, f_, block_size);
#pragma omp parallel
#pragma omp master
  for (j = 0; j < ny; j += block_size) { //phase id:2
    for (i = 0; i < nx; i += block_size) { //phase id:2
#pragma omp task firstprivate(i, j) private(ii, jj)
      { //phase id:2
        for (jj = j; jj < j + block_size; ++jj) { //phase id:2
          for (ii = i; ii < i + block_size; ++ii) { //phase id:2
            if (ii == 0 || ii == nx - 1 || jj == 0 || jj == ny - 1) { //phase id:2
              drace_read(&(*f)[ii][jj], omp_get_thread_num(), 2, 214);
              drace_write(&(*unew)[ii][jj], omp_get_thread_num(), 2, 214);
              (*unew)[ii][jj] = (*f)[ii][jj]; //phase id:2
            } else { //phase id:2
              drace_write(&(*unew)[ii][jj], omp_get_thread_num(), 2, 216);
              (*unew)[ii][jj] = 0.0; //phase id:2
            } //phase id:2
          } //phase id:2
        } //phase id:2
      } //phase id:2
    } //phase id:2
  } //phase id:2
  START_TIMER;
#ifndef _OPENMP
  sweep_seq(nx, ny, dx, dy, f_, 0, niter, u_, unew_);
#else
  sweep(nx, ny, dx, dy, f_, 0, niter, u_, unew_, block_size);
#endif
  END_TIMER;
#ifdef _OPENMP
  if (params->check) {
    double x;
    double y;
    double *udiff_ = malloc(nx * ny * sizeof(double));
    double (*udiff)[nx][ny] = (double (*)[nx][ny])udiff_;
    for (j = 0; j < ny; j++) {
      y = (double)(j) / (double)(ny - 1);
      for (i = 0; i < nx; i++) {
        x = (double)(i) / (double)(nx - 1);
        (*udiff)[i][j] = (*unew)[i][j] - u_exact(x, y);
      }
    }
    error = r8mat_rms(nx, ny, udiff_);
    double error1;
    rhs(nx, ny, f_, block_size);
    for (j = 0; j < ny; j++) {
      for (i = 0; i < nx; i++) {
        if (i == 0 || i == nx - 1 || j == 0 || j == ny - 1) {
          (*unew)[i][j] = (*f)[i][j];
        } else {
          (*unew)[i][j] = 0.0;
        }
      }
    }
    sweep_seq(nx, ny, dx, dy, f_, 0, niter, u_, unew_);
    for (j = 0; j < ny; j++) {
      y = (double)(j) / (double)(ny - 1);
      for (i = 0; i < nx; i++) {
        x = (double)(i) / (double)(nx - 1);
        (*udiff)[i][j] = (*unew)[i][j] - u_exact(x, y);
      }
    }
    error1 = r8mat_rms(nx, ny, udiff_);
    params->succeed = fabs(error - error1) < 1.0E-6;
    free(udiff_);
  }
#else
  params->succeed = 1;
  (void)error;
#endif
  free(f_);
  free(u_);
  free(unew_);
  return TIMER;
}
double r8mat_rms(int nx, int ny, double *a_) {
  double (*a)[nx][ny] = (double (*)[nx][ny])a_;
  int i;
  int j;
  double v;
  v = 0.0;
  for (j = 0; j < ny; j++) {
    for (i = 0; i < nx; i++) {
      v = v + (*a)[i][j] * (*a)[i][j];
    }
  }
  v = sqrt(v / (double)(nx * ny));
  return v;
}
void rhs(int nx, int ny, double *f_, int block_size) {
  double (*f)[nx][ny] = (double (*)[nx][ny])f_;
  int i, ii;
  int j, jj;
  double x;
  double y;
#if defined(LOG)
  printf(">>>>\n");
#endif
#pragma omp parallel
#pragma omp master
  for (j = 0; j < ny; j += block_size) { //phase id:1
    for (i = 0; i < nx; i += block_size) { //phase id:1
#pragma omp task firstprivate(block_size, i, j, nx, ny) private(ii, jj, x, y)  \
    shared(f)
      for (jj = j; jj < j + block_size; ++jj) { //phase id:1
        y = (double)(jj) / (double)(ny - 1); //phase id:1
        for (ii = i; ii < i + block_size; ++ii) { //phase id:1
          x = (double)(ii) / (double)(nx - 1); //phase id:1
          if (ii == 0 || ii == nx - 1 || jj == 0 || jj == ny - 1) { //phase id:1
            drace_write(&(*f)[ii][jj], omp_get_thread_num(), 1, 310);
            (*f)[ii][jj] = u_exact(x, y); //phase id:1
          } else { //phase id:1
            drace_write(&(*f)[ii][jj], omp_get_thread_num(), 1, 312);
            (*f)[ii][jj] = -uxxyy_exact(x, y); //phase id:1
          } //phase id:1
        } //phase id:1
      } //phase id:1
    } //phase id:1
#if defined(LOG)
    printf("\n"); //phase id:1
#endif
  } //phase id:1
#if defined(LOG)
  printf("<<<<\n");
#endif
}
double u_exact(double x, double y) {
  double pi = 3.141592653589793;
  double value;
  value = sin(pi * x * y);
  return value;
}
double uxxyy_exact(double x, double y) {
  double pi = 3.141592653589793;
  double value;
  value = -pi * pi * (x * x + y * y) * sin(pi * x * y);
  return value;
}
void sweep_seq(int nx, int ny, double dx, double dy, double *f_, int itold,
               int itnew, double *u_, double *unew_) {
  int i;
  int it;
  int j;
  double (*f)[nx][ny] = (double (*)[nx][ny])f_;
  double (*u)[nx][ny] = (double (*)[nx][ny])u_;
  double (*unew)[nx][ny] = (double (*)[nx][ny])unew_;
  for (it = itold + 1; it <= itnew; it++) {
    for (i = 0; i < nx; i++) {
      for (j = 0; j < ny; j++) {
        (*u)[i][j] = (*unew)[i][j];
      }
    }
    for (i = 0; i < nx; i++) {
      for (j = 0; j < ny; j++) {
        if (i == 0 || j == 0 || i == nx - 1 || j == ny - 1) {
          (*unew)[i][j] = (*f)[i][j];
        } else {
          (*unew)[i][j] =
              0.25 * ((*u)[i - 1][j] + (*u)[i][j + 1] + (*u)[i][j - 1] +
                      (*u)[i + 1][j] + (*f)[i][j] * dx * dy);
        }
      }
    }
  }
}
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifdef _OPENMP
#include <omp.h>
#endif
#define min(a, b) ((a < b) ? a : b)
#define max(a, b) ((a > b) ? a : b)
void parse(int argc, char *argv[], struct user_parameters *params) {
  int i;
  for (i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "-c")) {
      params->check = 1;
    } else if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h")) {
      printf("----------------------------------------------\n");
      printf("-                KaStORS                     -\n");
      printf("-   Kaapi Starpu OpenMP Runtime task Suite   -\n");
      printf("----------------------------------------------\n");
      printf("-h, --help : Show help information\n");
      printf("-c : Ask to check result\n");
      printf("-i : Number of iterations\n");
#ifdef TITER
      printf("-r : Number ot timestep iteration\n");
#endif
#ifdef MSIZE
      printf("-n : Matrix size\n");
#endif
#ifdef SMSIZE
      printf("-m : SubMatrix size\n");
#endif
#ifdef BSIZE
      printf("-b : Block size\n");
#endif
#ifdef IBSIZE
      printf("-ib : Internal Block size\n");
#endif
#ifdef CUTOFF_SIZE
      printf("-s : Cutoff (Size of the matrix)\n");
#endif
#ifdef CUTOFF_DEPTH
      printf("-d : Cutoff (depth)\n");
#endif
      exit(EXIT_SUCCESS);
    } else if (!strcmp(argv[i], "-i")) {
      if (++i < argc) {
        params->niter = atoi(argv[i]);
      } else {
        fprintf(stderr, "-i requires a number\n");
        exit(EXIT_FAILURE);
      }
#ifdef TITER
    } else if (!strcmp(argv[i], "-r")) {
      if (++i < argc) {
        params->titer = atoi(argv[i]);
      } else {
        fprintf(stderr, "-r requires a number\n");
        exit(EXIT_FAILURE);
      }
#endif
#ifdef MSIZE
    } else if (!strcmp(argv[i], "-n")) {
      if (++i < argc) {
        params->matrix_size = atoi(argv[i]);
      } else {
        fprintf(stderr, "-n requires a number\n");
        exit(EXIT_FAILURE);
      }
#endif
#ifdef SMSIZE
    } else if (!strcmp(argv[i], "-m")) {
      if (++i < argc) {
        params->submatrix_size = atoi(argv[i]);
      } else {
        fprintf(stderr, "-m requires a number\n");
        exit(EXIT_FAILURE);
      }
#endif
#ifdef BSIZE
    } else if (!strcmp(argv[i], "-b")) {
      if (++i < argc) {
        params->blocksize = atoi(argv[i]);
      } else {
        fprintf(stderr, "-b requires a number\n");
        exit(EXIT_FAILURE);
      }
#endif
#ifdef IBSIZE
    } else if (!strcmp(argv[i], "-ib")) {
      if (++i < argc) {
        params->iblocksize = atoi(argv[i]);
      } else {
        fprintf(stderr, "-ib requires a number\n");
        exit(EXIT_FAILURE);
      }
#endif
#ifdef CUTOFF_SIZE
    } else if (!strcmp(argv[i], "-s")) {
      if (++i < argc) {
        params->cutoff_size = atoi(argv[i]);
      } else {
        fprintf(stderr, "-s requires a number\n");
        exit(EXIT_FAILURE);
      }
#endif
#ifdef CUTOFF_DEPTH
    } else if (!strcmp(argv[i], "-d")) {
      if (++i < argc) {
        params->cutoff_depth = atoi(argv[i]);
      } else {
        fprintf(stderr, "-d requires a number\n");
        exit(EXIT_FAILURE);
      }
#endif
    } else {
      fprintf(stderr, "Unknown parameter : %s\n", argv[i]);
    }
  }
}
int comp(const void *elem1, const void *elem2) {
  double f = *((double *)elem1);
  double s = *((double *)elem2);
  if (f > s) {
    return 1;
  }
  if (f < s) {
    return -1;
  }
  return 0;
}
int main(int argc, char *argv[]) {
  int num_threads = 1;
  struct user_parameters params;
  memset(&params, 0, sizeof(params));
  params.niter = 1;
  parse(argc, argv, &params);
#ifdef _OPENMP
#pragma omp parallel
#pragma omp master
  {
    drace_write(&num_threads, omp_get_thread_num(), 0, 506);
    num_threads = omp_get_num_threads(); //phase id:0
  }
#endif
  uint64_t startTime;
  uint64_t endTime;
  run(&params, &startTime, &endTime);
  double mean = 0.0;
  double meansqr = 0.0;
  double min_ = DBL_MAX;
  double max_ = -1;
  double *all_times = (double *)malloc(sizeof(double) * params.niter);
  for (int i = 0; i < params.niter; ++i) {
    double cur_time = run(&params, &startTime, &endTime);
    all_times[i] = cur_time;
    mean += cur_time;
    min_ = min(min_, cur_time);
    max_ = max(max_, cur_time);
    meansqr += cur_time * cur_time;
    sleep(5);
  }
  mean /= params.niter;
  meansqr /= params.niter;
  double stddev = sqrt(meansqr - mean * mean);
  qsort(all_times, params.niter, sizeof(double), comp);
  double median = all_times[params.niter / 2];
  free(all_times);
  char *progname = argv[0], *slash;
  while ((slash = strchr(progname, '/'))) {
    progname = slash + 1;
  }
  printf("#Output follows this header :\n");
  printf("##Progname ");
#ifdef MSIZE
  printf("Size ");
#endif
#ifdef SMSIZE
  printf("Submatrix_size ");
#endif
#ifdef BSIZE
  printf("Blocksize ");
#endif
#ifdef IBSIZE
  printf("Internal_Blocksize ");
#endif
#ifdef TITER
  printf("Iteration_time ");
#endif
  printf("Iterations ");
#ifdef CUTOFF_SIZE
  printf("Cutoff_Size ");
#endif
#ifdef CUTOFF_DEPTH
  printf("Cutoff_Depth ");
#endif
  printf("Threads ");
#ifdef GFLOPS
  printf("Gflops(Mean) ");
#else
  printf("Time(Mean,sec) ");
#endif
  printf("startTime endTime Stddev");
  printf("\n");
  printf("%s ", progname);
#ifdef MSIZE
  printf("%d ", params.matrix_size);
#endif
#ifdef SMSIZE
  printf("%d ", params.submatrix_size);
#endif
#ifdef BSIZE
  printf("%d ", params.blocksize);
#endif
#ifdef IBSIZE
  printf("%d ", params.iblocksize);
#endif
#ifdef TITER
  printf("%d ", params.titer);
#endif
  printf("%d ", params.niter);
#ifdef CUTOFF_SIZE
  printf("%d ", params.cutoff_size);
#endif
#ifdef CUTOFF_DEPTH
  printf("%d ", params.cutoff_depth);
#endif
  printf("%d ", num_threads);
  printf("%lf ", mean);
  printf("%lu ", startTime);
  printf("%lu ", endTime);
  printf("%lf\n", stddev);
  printf("#Experience summarry : avg : %lf :: std : %lf :: min : %lf :: max : "
         "%lf :: median : %lf\n",
         mean, stddev, min_, max_, median);
  if (params.check) {
    printf("Check : %s\n",
           (params.succeed)
               ? ((params.succeed > 1) ? "not implemented" : "success")
               : "fail");
  }
  if (params.string2display != 0) {
    printf("%s", params.string2display);
  }
  printf("\n");
  return 0;
}
