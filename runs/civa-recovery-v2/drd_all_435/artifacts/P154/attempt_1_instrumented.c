#include "drace_c.h"
#define COMPILETIME "2026"
#define NPBVERSION "3.3"
#define CC "clang"
#define CFLAGS "-fopenmp"
#define CLINK "clang"
#define CLINKFLAGS "-fopenmp"
#define C_LIB ""
#define C_INC ""
#define CS1 "x"
#define CS2 "x"
#define CS3 "x"
#define CS4 "x"
#define CS5 "x"
#define CS6 "x"
#define CS7 "x"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _OPENMP
#include <omp.h>
#endif
#define NA 1400
#define NONZER 7
#define NITER 15
#define SHIFT 10.0
#define RCOND 1.0e-1
#define CONVERTDOUBLE false
#ifndef __TYPE_H__
#define __TYPE_H__
typedef enum { false, true } logical;
typedef struct {
  double real;
  double imag;
} dcomplex;
#define min(x, y) ((x) < (y) ? (x) : (y))
#define max(x, y) ((x) > (y) ? (x) : (y))
#endif
#define NZ (NA * (NONZER + 1) * (NONZER + 1))
#define NAZ (NA * (NONZER + 1))
#define T_init 0
#define T_bench 1
#define T_conj_grad 2
#define T_last 3
#ifndef __RANDDP_H__
#define __RANDDP_H__
double randlc(double *x, double a);
void vranlc(int n, double *x, double a, double y[]);
#endif
#ifndef __TIMERS_H__
#define __TIMERS_H__
void timer_clear(int n);
void timer_start(int n);
void timer_stop(int n);
double timer_read(int n);
unsigned timer_count(int n);
#endif
#ifndef __PRINT_RESULTS_H__
#define __PRINT_RESULTS_H__
void print_results(char *name, char class, int n1, int n2, int n3, int niter,
                   double t, double mops, char *optype, logical verified,
                   char *npbversion, char *compiletime, char *cs1, char *cs2,
                   char *cs3, char *cs4, char *cs5, char *cs6, char *cs7);
#endif
static int colidx[NZ];
static int rowstr[NA + 1];
static int iv[NZ + 1 + NA];
static int arow[NA + 1];
static int acol[NAZ];
static double v[NZ];
static double aelt[NAZ];
static double a[NZ];
static double x[NA + 2];
static double z[NA + 2];
static double p[NA + 2];
static double q[NA + 2];
static double r[NA + 2];
static int myid, num_threads, ilow, ihigh;
#pragma omp threadprivate(myid, num_threads, ilow, ihigh)
#define max_threads 1024
static int last_n[max_threads + 1];
static int naa;
static int nzz;
static int firstrow;
static int lastrow;
static int firstcol;
static int lastcol;
static double amult;
static double tran;
#pragma omp threadprivate(amult, tran)
static logical timeron;
static void conj_grad(int colidx[], int rowstr[], double x[], double z[],
                      double a[], double p[], double q[], double r[],
                      double *rnorm);
static void makea(int n, int nz, double a[], int colidx[], int rowstr[],
                  int firstrow, int lastrow, int firstcol, int lastcol,
                  int arow[], int acol[][NONZER + 1], double aelt[][NONZER + 1],
                  double v[], int iv[]);
static void sparse(double a[], int colidx[], int rowstr[], int n, int nz,
                   int nozer, int arow[], int acol[][NONZER + 1],
                   double aelt[][NONZER + 1], int firstrow, int lastrow,
                   int last_n[], double v[], int iv[], int nzloc[],
                   double rcond, double shift);
static void sprnvc(int n, int nz, int nn1, double v[], int iv[]);
static int icnvrt(double x, int ipwr2);
static void vecset(int n, double v[], int iv[], int *nzv, int i, double val);
int main(int argc, char *argv[]) {
  int i, j, k, it;
  double zeta;
  double rnorm;
  double norm_temp1, norm_temp2;
  double t, mflops, tmax;
  char Class;
  logical verified;
  double zeta_verify_value, epsilon, err;
  char *t_names[T_last];
  for (i = 0; i < T_last; i++) {
    timer_clear(i);
  }
  FILE *fp;
  if ((fp = fopen("timer.flag", "r")) != NULL) {
    timeron = true;
    t_names[T_init] = "init";
    t_names[T_bench] = "benchmk";
    t_names[T_conj_grad] = "conjgd";
    fclose(fp);
  } else {
    timeron = false;
  }
  timer_start(T_init);
  firstrow = 0;
  lastrow = NA - 1;
  firstcol = 0;
  lastcol = NA - 1;
  if (NA == 1400 && NONZER == 7 && NITER == 15 && SHIFT == 10) {
    Class = 'S';
    zeta_verify_value = 8.5971775078648;
  } else if (NA == 7000 && NONZER == 8 && NITER == 15 && SHIFT == 12) {
    Class = 'W';
    zeta_verify_value = 10.362595087124;
  } else if (NA == 14000 && NONZER == 11 && NITER == 15 && SHIFT == 20) {
    Class = 'A';
    zeta_verify_value = 17.130235054029;
  } else if (NA == 75000 && NONZER == 13 && NITER == 75 && SHIFT == 60) {
    Class = 'B';
    zeta_verify_value = 22.712745482631;
  } else if (NA == 150000 && NONZER == 15 && NITER == 75 && SHIFT == 110) {
    Class = 'C';
    zeta_verify_value = 28.973605592845;
  } else if (NA == 1500000 && NONZER == 21 && NITER == 100 && SHIFT == 500) {
    Class = 'D';
    zeta_verify_value = 52.514532105794;
  } else if (NA == 9000000 && NONZER == 26 && NITER == 100 && SHIFT == 1500) {
    Class = 'E';
    zeta_verify_value = 77.522164599383;
  } else {
    Class = 'U';
  }
  printf("\n\n NAS Parallel Benchmarks (NPB3.3-OMP-C) - CG Benchmark\n\n");
  printf(" Size: %11d\n", NA);
  printf(" Iterations:                  %5d\n", NITER);
  printf(" Number of available threads: %5d\n", omp_get_max_threads());
  printf("\n");
  naa = NA;
  nzz = NZ;
#pragma omp parallel default(shared) private(i, j, k, zeta)
  { //phase id:0
    tran = 314159265.0; //phase id:0
    amult = 1220703125.0; //phase id:0
    zeta = randlc(&tran, amult); //phase id:0
    makea(naa, nzz, a, colidx, rowstr, firstrow, lastrow, firstcol, lastcol, //phase id:0
          arow, (int (*)[NONZER + 1])(void *)acol, //phase id:0
          (double (*)[NONZER + 1])(void *)aelt, v, iv); //phase id:0
#pragma omp barrier
#pragma omp for
    for (j = 0; j < lastrow - firstrow + 1; j++) { //phase id:0
      for (k = rowstr[j]; k < rowstr[j + 1]; k++) { //phase id:0
        drace_read(&colidx[k], omp_get_thread_num(), 0, 177);
        drace_read(&firstcol, omp_get_thread_num(), 0, 177);
        drace_write(&colidx[k], omp_get_thread_num(), 0, 177);
        colidx[k] = colidx[k] - firstcol; //phase id:0
      } //phase id:0
    } //phase id:0
#pragma omp for
    for (i = 0; i < NA + 1; i++) { //phase id:0
      drace_write(&x[i], omp_get_thread_num(), 0, 182);
      x[i] = 1.0; //phase id:0
    } //phase id:0
#pragma omp for
    for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:0
      drace_write(&q[j], omp_get_thread_num(), 0, 186);
      q[j] = 0.0; //phase id:0
      drace_write(&z[j], omp_get_thread_num(), 0, 187);
      z[j] = 0.0; //phase id:0
      drace_write(&r[j], omp_get_thread_num(), 0, 188);
      r[j] = 0.0; //phase id:0
      drace_write(&p[j], omp_get_thread_num(), 0, 189);
      p[j] = 0.0; //phase id:0
    } //phase id:0
  } //phase id:0
  zeta = 0.0; //phase id:0
  for (it = 1; it <= 1; it++) { //phase id:0
    conj_grad(colidx, rowstr, x, z, a, p, q, r, &rnorm); //phase id:0
    norm_temp1 = 0.0; //phase id:0
    norm_temp2 = 0.0; //phase id:0
#pragma omp parallel for default(shared) private(j)                            \
    reduction(+ : norm_temp1, norm_temp2)
    for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:15
      drace_read(&x[j], omp_get_thread_num(), 15, 200);
      drace_read(&z[j], omp_get_thread_num(), 15, 200);
      norm_temp1 = norm_temp1 + x[j] * z[j]; //phase id:15
      drace_read(&z[j], omp_get_thread_num(), 15, 201);
      norm_temp2 = norm_temp2 + z[j] * z[j]; //phase id:15
    } //phase id:15
    norm_temp2 = 1.0 / sqrt(norm_temp2); //phase id:0
#pragma omp parallel for default(shared) private(j)
    for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:16
      drace_read(&norm_temp2, omp_get_thread_num(), 16, 206);
      drace_read(&z[j], omp_get_thread_num(), 16, 206);
      drace_write(&x[j], omp_get_thread_num(), 16, 206);
      x[j] = norm_temp2 * z[j]; //phase id:16
    } //phase id:16
  } //phase id:0
#pragma omp parallel for default(shared) private(i)
  for (i = 0; i < NA + 1; i++) { //phase id:17
    drace_write(&x[i], omp_get_thread_num(), 17, 211);
    x[i] = 1.0; //phase id:17
  } //phase id:17
  zeta = 0.0; //phase id:0
  timer_stop(T_init); //phase id:0
  printf(" Initialization time = %15.3f seconds\n", timer_read(T_init)); //phase id:0
  timer_start(T_bench); //phase id:0
  for (it = 1; it <= NITER; it++) { //phase id:0
    if (timeron) { //phase id:0
      timer_start(T_conj_grad); //phase id:0
    } //phase id:0
    conj_grad(colidx, rowstr, x, z, a, p, q, r, &rnorm); //phase id:0
    if (timeron) { //phase id:0
      timer_stop(T_conj_grad); //phase id:0
    } //phase id:0
    norm_temp1 = 0.0; //phase id:0
    norm_temp2 = 0.0; //phase id:0
#pragma omp parallel for default(shared) private(j)                            \
    reduction(+ : norm_temp1, norm_temp2)
    for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:18
      drace_read(&x[j], omp_get_thread_num(), 18, 230);
      drace_read(&z[j], omp_get_thread_num(), 18, 230);
      norm_temp1 = norm_temp1 + x[j] * z[j]; //phase id:18
      drace_read(&z[j], omp_get_thread_num(), 18, 231);
      norm_temp2 = norm_temp2 + z[j] * z[j]; //phase id:18
    } //phase id:18
    norm_temp2 = 1.0 / sqrt(norm_temp2); //phase id:0
    zeta = SHIFT + 1.0 / norm_temp1; //phase id:0
    if (it == 1) { //phase id:0
      printf("\n   iteration           ||r||                 zeta\n"); //phase id:0
    } //phase id:0
    printf("    %5d       %20.14E%20.13f\n", it, rnorm, zeta); //phase id:0
#pragma omp parallel for default(shared) private(j)
    for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:19
      drace_read(&norm_temp2, omp_get_thread_num(), 19, 241);
      drace_read(&z[j], omp_get_thread_num(), 19, 241);
      drace_write(&x[j], omp_get_thread_num(), 19, 241);
      x[j] = norm_temp2 * z[j]; //phase id:19
    } //phase id:19
  } //phase id:0
  timer_stop(T_bench); //phase id:0
  t = timer_read(T_bench); //phase id:0
  printf(" Benchmark completed\n"); //phase id:0
  epsilon = 1.0e-10; //phase id:0
  if (Class != 'U') { //phase id:0
    err = fabs(zeta - zeta_verify_value) / zeta_verify_value; //phase id:0
    if (err <= epsilon) { //phase id:0
      verified = true; //phase id:0
      printf(" VERIFICATION SUCCESSFUL\n"); //phase id:0
      printf(" Zeta is    %20.13E\n", zeta); //phase id:0
      printf(" Error is   %20.13E\n", err); //phase id:0
    } else { //phase id:0
      verified = false; //phase id:0
      printf(" VERIFICATION FAILED\n"); //phase id:0
      printf(" Zeta                %20.13E\n", zeta); //phase id:0
      printf(" The correct zeta is %20.13E\n", zeta_verify_value); //phase id:0
    } //phase id:0
  } else { //phase id:0
    verified = false; //phase id:0
    printf(" Problem size unknown\n"); //phase id:0
    printf(" NO VERIFICATION PERFORMED\n"); //phase id:0
  } //phase id:0
  if (t != 0.0) { //phase id:0
    mflops = (double)(2 * NITER * NA) * //phase id:0
             (3.0 + (double)(NONZER * (NONZER + 1)) + //phase id:0
              25.0 * (5.0 + (double)(NONZER * (NONZER + 1))) + 3.0) / //phase id:0
             t / 1000000.0; //phase id:0
  } else { //phase id:0
    mflops = 0.0; //phase id:0
  } //phase id:0
  print_results("CG", Class, NA, 0, 0, NITER, t, mflops, //phase id:0
                "          floating point", verified, NPBVERSION, COMPILETIME, //phase id:0
                CS1, CS2, CS3, CS4, CS5, CS6, CS7); //phase id:0
  if (timeron) { //phase id:0
    tmax = timer_read(T_bench); //phase id:0
    if (tmax == 0.0) { //phase id:0
      tmax = 1.0; //phase id:0
    } //phase id:0
    printf("  SECTION   Time (secs)\n"); //phase id:0
    for (i = 0; i < T_last; i++) { //phase id:0
      t = timer_read(i); //phase id:0
      if (i == T_init) { //phase id:0
        printf("  %8s:%9.3f\n", t_names[i], t); //phase id:0
      } else { //phase id:0
        printf("  %8s:%9.3f  (%6.2f%%)\n", t_names[i], t, t * 100.0 / tmax); //phase id:0
        if (i == T_conj_grad) { //phase id:0
          t = tmax - t; //phase id:0
          printf("    --> %8s:%9.3f  (%6.2f%%)\n", "rest", t, t * 100.0 / tmax); //phase id:0
        } //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  return 0; //phase id:0
} //phase id:0
static void conj_grad(int colidx[], int rowstr[], double x[], double z[], //phase id:0
                      double a[], double p[], double q[], double r[], //phase id:0
                      double *rnorm) { //phase id:0
  int j, k; //phase id:0
  int cgit, cgitmax = 25; //phase id:0
  double d, sum, rho, rho0, alpha, beta, suml; //phase id:0
  rho = 0.0; //phase id:0
  sum = 0.0; //phase id:0
#pragma omp parallel default(shared) private(j, k, cgit, suml, alpha, beta)    \
    shared(d, rho0, rho, sum)
  { //phase id:6
#pragma omp for
    for (j = 0; j < naa + 1; j++) { //phase id:7
      drace_write(&q[j], omp_get_thread_num(), 7, 311);
      q[j] = 0.0; //phase id:7
      drace_write(&z[j], omp_get_thread_num(), 7, 312);
      z[j] = 0.0; //phase id:7
      drace_read(&x[j], omp_get_thread_num(), 7, 313);
      drace_write(&r[j], omp_get_thread_num(), 7, 313);
      r[j] = x[j]; //phase id:7
      drace_read(&r[j], omp_get_thread_num(), 7, 314);
      drace_write(&p[j], omp_get_thread_num(), 7, 314);
      p[j] = r[j]; //phase id:7
    } //phase id:7
#pragma omp for
    for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:8
      drace_read(&rho, omp_get_thread_num(), 8, 318);
      drace_read(&r[j], omp_get_thread_num(), 8, 318);
      drace_write(&rho, omp_get_thread_num(), 8, 318);
      rho = rho + r[j] * r[j]; //phase id:8
    } //phase id:8
    for (cgit = 1; cgit <= cgitmax; cgit++) { //phase id:8
#pragma omp master
      { //phase id:8
        drace_read(&rho, omp_get_thread_num(), 8, 323);
        drace_write(&rho0, omp_get_thread_num(), 8, 323);
        rho0 = rho; //phase id:8
        drace_write(&d, omp_get_thread_num(), 8, 324);
        d = 0.0; //phase id:8
        drace_write(&rho, omp_get_thread_num(), 8, 325);
        rho = 0.0; //phase id:8
      } //phase id:8
#pragma omp barrier
#pragma omp for
      for (j = 0; j < lastrow - firstrow + 1; j++) { //phase id:10
        suml = 0.0; //phase id:10
        for (k = rowstr[j]; k < rowstr[j + 1]; k++) { //phase id:10
          drace_read(&a[k], omp_get_thread_num(), 10, 332);
          drace_read(&colidx[k], omp_get_thread_num(), 10, 332);
          drace_read(&p[colidx[k]], omp_get_thread_num(), 10, 332);
          suml = suml + a[k] * p[colidx[k]]; //phase id:10
        } //phase id:10
        drace_write(&q[j], omp_get_thread_num(), 10, 334);
        q[j] = suml; //phase id:10
      } //phase id:10
#pragma omp for reduction(+ : d)
      for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:11
        drace_read(&p[j], omp_get_thread_num(), 11, 338);
        drace_read(&q[j], omp_get_thread_num(), 11, 338);
        d = d + p[j] * q[j]; //phase id:11
      } //phase id:11
      drace_read(&rho0, omp_get_thread_num(), 11, 340);
      drace_read(&d, omp_get_thread_num(), 11, 340);
      alpha = rho0 / d; //phase id:11
#pragma omp for reduction(+ : rho)
      for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:12
        drace_read(&z[j], omp_get_thread_num(), 12, 343);
        drace_read(&p[j], omp_get_thread_num(), 12, 343);
        drace_write(&z[j], omp_get_thread_num(), 12, 343);
        z[j] = z[j] + alpha * p[j]; //phase id:12
        drace_read(&r[j], omp_get_thread_num(), 12, 344);
        drace_read(&q[j], omp_get_thread_num(), 12, 344);
        drace_write(&r[j], omp_get_thread_num(), 12, 344);
        r[j] = r[j] - alpha * q[j]; //phase id:12
        drace_read(&r[j], omp_get_thread_num(), 12, 345);
        rho = rho + r[j] * r[j]; //phase id:12
      } //phase id:12
      drace_read(&rho, omp_get_thread_num(), 12, 347);
      drace_read(&rho0, omp_get_thread_num(), 12, 347);
      beta = rho / rho0; //phase id:12
#pragma omp for
      for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:13
        drace_read(&r[j], omp_get_thread_num(), 13, 350);
        drace_read(&p[j], omp_get_thread_num(), 13, 350);
        drace_write(&p[j], omp_get_thread_num(), 13, 350);
        p[j] = r[j] + beta * p[j]; //phase id:13
      } //phase id:13
    } //phase id:13
#pragma omp for
    for (j = 0; j < lastrow - firstrow + 1; j++) { //phase id:14
      suml = 0.0; //phase id:14
      for (k = rowstr[j]; k < rowstr[j + 1]; k++) { //phase id:14
        drace_read(&a[k], omp_get_thread_num(), 14, 357);
        drace_read(&colidx[k], omp_get_thread_num(), 14, 357);
        drace_read(&z[colidx[k]], omp_get_thread_num(), 14, 357);
        suml = suml + a[k] * z[colidx[k]]; //phase id:14
      } //phase id:14
      drace_write(&r[j], omp_get_thread_num(), 14, 359);
      r[j] = suml; //phase id:14
    } //phase id:14
#pragma omp for reduction(+ : sum) nowait
    for (j = 0; j < lastcol - firstcol + 1; j++) { //phase id:14
      drace_read(&x[j], omp_get_thread_num(), 14, 363);
      drace_read(&r[j], omp_get_thread_num(), 14, 363);
      suml = x[j] - r[j]; //phase id:14
      sum = sum + suml * suml; //phase id:14
    } //phase id:14
  } //phase id:14
  *rnorm = sqrt(sum); //phase id:0
} //phase id:0
static void makea(int n, int nz, double a[], int colidx[], int rowstr[], //phase id:0
                  int firstrow, int lastrow, int firstcol, int lastcol, //phase id:0
                  int arow[], int acol[][NONZER + 1], double aelt[][NONZER + 1], //phase id:0
                  double v[], int iv[]) { //phase id:0
  int iouter, ivelt, nzv, nn1; //phase id:0
  int ivc[NONZER + 1]; //phase id:0
  double vc[NONZER + 1]; //phase id:0
  int work; //phase id:0
  nn1 = 1; //phase id:0
  do { //phase id:0
    nn1 = 2 * nn1; //phase id:0
  } while (nn1 < n); //phase id:0
  num_threads = omp_get_num_threads(); //phase id:0
  myid = omp_get_thread_num(); //phase id:0
  if (num_threads > max_threads) { //phase id:0
    if (myid == 0) { //phase id:0
      printf(" Warning: num_threads%6d exceeded an internal limit%6d\n", //phase id:0
             num_threads, max_threads); //phase id:0
    } //phase id:0
    num_threads = max_threads; //phase id:0
  } //phase id:0
  work = (n + num_threads - 1) / num_threads; //phase id:0
  ilow = work * myid; //phase id:0
  ihigh = ilow + work; //phase id:0
  if (ihigh > n) { //phase id:0
    ihigh = n; //phase id:0
  } //phase id:0
  for (iouter = 0; iouter < ihigh; iouter++) { //phase id:0
    nzv = NONZER; //phase id:0
    sprnvc(n, nzv, nn1, vc, ivc); //phase id:0
    if (iouter >= ilow) { //phase id:0
      vecset(n, vc, ivc, &nzv, iouter + 1, 0.5); //phase id:0
      drace_write(&arow[iouter], omp_get_thread_num(), 0, 401);
      arow[iouter] = nzv; //phase id:0
      for (ivelt = 0; ivelt < nzv; ivelt++) { //phase id:0
        drace_write(&acol[iouter][ivelt], omp_get_thread_num(), 0, 403);
        acol[iouter][ivelt] = ivc[ivelt] - 1; //phase id:0
        drace_write(&aelt[iouter][ivelt], omp_get_thread_num(), 0, 404);
        aelt[iouter][ivelt] = vc[ivelt]; //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
#pragma omp barrier
  sparse(a, colidx, rowstr, n, nz, NONZER, arow, acol, aelt, firstrow, lastrow, //phase id:1
         last_n, v, &iv[0], &iv[nz], RCOND, SHIFT); //phase id:1
} //phase id:1
static void sparse(double a[], int colidx[], int rowstr[], int n, int nz, //phase id:1
                   int nozer, int arow[], int acol[][NONZER + 1], //phase id:1
                   double aelt[][NONZER + 1], int firstrow, int lastrow, //phase id:1
                   int last_n[], double v[], int iv[], int nzloc[], //phase id:1
                   double rcond, double shift) { //phase id:1
  int nrows; //phase id:1
  int i, j, j1, j2, nza, k, kk, nzrow, jcol; //phase id:1
  double size, scale, ratio, va; //phase id:1
  logical cont40; //phase id:1
  nrows = lastrow - firstrow + 1; //phase id:1
  j1 = ilow + 1; //phase id:1
  j2 = ihigh + 1; //phase id:1
  for (j = j1; j < j2; j++) { //phase id:1
    drace_write(&rowstr[j], omp_get_thread_num(), 1, 425);
    rowstr[j] = 0; //phase id:1
  } //phase id:1
  for (i = 0; i < n; i++) { //phase id:1
    for (nza = 0; nza < arow[i]; nza++) { //phase id:1
      drace_read(&acol[i][nza], omp_get_thread_num(), 1, 429);
      j = acol[i][nza]; //phase id:1
      if (j >= ilow && j < ihigh) { //phase id:1
        j = j + 1; //phase id:1
        drace_read(&rowstr[j], omp_get_thread_num(), 1, 432);
        drace_read(&arow[i], omp_get_thread_num(), 1, 432);
        drace_write(&rowstr[j], omp_get_thread_num(), 1, 432);
        rowstr[j] = rowstr[j] + arow[i]; //phase id:1
      } //phase id:1
    } //phase id:1
  } //phase id:1
  if (myid == 0) { //phase id:1
    drace_write(&rowstr[0], omp_get_thread_num(), 1, 437);
    rowstr[0] = 0; //phase id:1
    j1 = 0; //phase id:1
  } //phase id:1
  for (j = j1 + 1; j < j2; j++) { //phase id:1
    drace_read(&rowstr[j], omp_get_thread_num(), 1, 441);
    drace_read(&rowstr[j - 1], omp_get_thread_num(), 1, 441);
    drace_write(&rowstr[j], omp_get_thread_num(), 1, 441);
    rowstr[j] = rowstr[j] + rowstr[j - 1]; //phase id:1
  } //phase id:1
  if (myid < num_threads) { //phase id:1
    drace_read(&rowstr[j2 - 1], omp_get_thread_num(), 1, 444);
    drace_write(&last_n[myid], omp_get_thread_num(), 1, 444);
    last_n[myid] = rowstr[j2 - 1]; //phase id:1
  } //phase id:1
#pragma omp barrier
  nzrow = 0; //phase id:2
  if (myid < num_threads) { //phase id:2
    for (i = 0; i < myid; i++) { //phase id:2
      drace_read(&last_n[i], omp_get_thread_num(), 2, 450);
      nzrow = nzrow + last_n[i]; //phase id:2
    } //phase id:2
  } //phase id:2
  if (nzrow > 0) { //phase id:2
    for (j = j1; j < j2; j++) { //phase id:2
      drace_read(&rowstr[j], omp_get_thread_num(), 2, 455);
      drace_write(&rowstr[j], omp_get_thread_num(), 2, 455);
      rowstr[j] = rowstr[j] + nzrow; //phase id:2
    } //phase id:2
  } //phase id:2
#pragma omp barrier
  drace_read(&rowstr[nrows], omp_get_thread_num(), 3, 459);
  nza = rowstr[nrows] - 1; //phase id:3
  if (nza > nz) { //phase id:3
#pragma omp master
    { //phase id:3
      printf("Space for matrix elements exceeded in sparse\n"); //phase id:3
      printf("nza, nzmax = %d, %d\n", nza, nz); //phase id:3
    } //phase id:3
    exit(EXIT_FAILURE); //phase id:3
  } //phase id:3
  for (j = ilow; j < ihigh; j++) { //phase id:3
    for (k = rowstr[j]; k < rowstr[j + 1]; k++) { //phase id:3
      v[k] = 0.0; //phase id:3
      iv[k] = -1; //phase id:3
    } //phase id:3
    nzloc[j] = 0; //phase id:3
  } //phase id:3
  size = 1.0; //phase id:3
  ratio = pow(rcond, (1.0 / (double)(n))); //phase id:3
  for (i = 0; i < n; i++) { //phase id:3
    for (nza = 0; nza < arow[i]; nza++) { //phase id:3
      drace_read(&acol[i][nza], omp_get_thread_num(), 3, 479);
      j = acol[i][nza]; //phase id:3
      if (j < ilow || j >= ihigh) { //phase id:3
        continue; //phase id:3
      } //phase id:3
      drace_read(&aelt[i][nza], omp_get_thread_num(), 3, 483);
      scale = size * aelt[i][nza]; //phase id:3
      for (nzrow = 0; nzrow < arow[i]; nzrow++) { //phase id:3
        drace_read(&acol[i][nzrow], omp_get_thread_num(), 3, 485);
        jcol = acol[i][nzrow]; //phase id:3
        drace_read(&aelt[i][nzrow], omp_get_thread_num(), 3, 486);
        va = aelt[i][nzrow] * scale; //phase id:3
        if (jcol == j && j == i) { //phase id:3
          va = va + rcond - shift; //phase id:3
        } //phase id:3
        cont40 = false; //phase id:3
        for (k = rowstr[j]; k < rowstr[j + 1]; k++) { //phase id:3
          if (iv[k] > jcol) { //phase id:3
            for (kk = rowstr[j + 1] - 2; kk >= k; kk--) { //phase id:3
              if (iv[kk] > -1) { //phase id:3
                v[kk + 1] = v[kk]; //phase id:3
                iv[kk + 1] = iv[kk]; //phase id:3
              } //phase id:3
            } //phase id:3
            iv[k] = jcol; //phase id:3
            v[k] = 0.0; //phase id:3
            cont40 = true; //phase id:3
            break; //phase id:3
          } else if (iv[k] == -1) { //phase id:3
            iv[k] = jcol; //phase id:3
            cont40 = true; //phase id:3
            break; //phase id:3
          } else if (iv[k] == jcol) { //phase id:3
            nzloc[j] = nzloc[j] + 1; //phase id:3
            cont40 = true; //phase id:3
            break; //phase id:3
          } //phase id:3
        } //phase id:3
        if (cont40 == false) { //phase id:3
          printf("internal error in sparse: i=%d\n", i); //phase id:3
          exit(EXIT_FAILURE); //phase id:3
        } //phase id:3
        v[k] = v[k] + va; //phase id:3
      } //phase id:3
    } //phase id:3
    size = size * ratio; //phase id:3
  } //phase id:3
#pragma omp barrier
  for (j = ilow + 1; j < ihigh; j++) { //phase id:4
    nzloc[j] = nzloc[j] + nzloc[j - 1]; //phase id:4
  } //phase id:4
  if (myid < num_threads) { //phase id:4
    drace_write(&last_n[myid], omp_get_thread_num(), 4, 527);
    last_n[myid] = nzloc[ihigh - 1]; //phase id:4
  } //phase id:4
#pragma omp barrier
  nzrow = 0; //phase id:5
  if (myid < num_threads) { //phase id:5
    for (i = 0; i < myid; i++) { //phase id:5
      drace_read(&last_n[i], omp_get_thread_num(), 5, 533);
      nzrow = nzrow + last_n[i]; //phase id:5
    } //phase id:5
  } //phase id:5
  if (nzrow > 0) { //phase id:5
    for (j = ilow; j < ihigh; j++) { //phase id:5
      nzloc[j] = nzloc[j] + nzrow; //phase id:5
    } //phase id:5
  } //phase id:5
#pragma omp barrier
#pragma omp for
  for (j = 0; j < nrows; j++) {
    if (j > 0) {
      drace_read(&rowstr[j], omp_get_thread_num(), 1, 545);
      j1 = rowstr[j] - nzloc[j - 1];
    } else {
      j1 = 0;
    }
    drace_read(&rowstr[j + 1], omp_get_thread_num(), 1, 549);
    j2 = rowstr[j + 1] - nzloc[j];
    drace_read(&rowstr[j], omp_get_thread_num(), 1, 550);
    nza = rowstr[j];
    for (k = j1; k < j2; k++) {
      drace_write(&a[k], omp_get_thread_num(), 1, 552);
      a[k] = v[nza];
      drace_write(&colidx[k], omp_get_thread_num(), 1, 553);
      colidx[k] = iv[nza];
      nza = nza + 1;
    }
  }
#pragma omp for
  for (j = 1; j < nrows + 1; j++) {
    drace_read(&rowstr[j], omp_get_thread_num(), 1, 559);
    drace_write(&rowstr[j], omp_get_thread_num(), 1, 559);
    rowstr[j] = rowstr[j] - nzloc[j - 1];
  }
  drace_read(&rowstr[nrows], omp_get_thread_num(), 1, 561);
  nza = rowstr[nrows] - 1;
}
static void sprnvc(int n, int nz, int nn1, double v[], int iv[]) {
  int nzv, ii, i;
  double vecelt, vecloc;
  nzv = 0;
  while (nzv < nz) {
    vecelt = randlc(&tran, amult);
    vecloc = randlc(&tran, amult);
    i = icnvrt(vecloc, nn1) + 1;
    if (i > n) {
      continue;
    }
    logical was_gen = false;
    for (ii = 0; ii < nzv; ii++) {
      if (iv[ii] == i) {
        was_gen = true;
        break;
      }
    }
    if (was_gen) {
      continue;
    }
    v[nzv] = vecelt;
    iv[nzv] = i;
    nzv = nzv + 1;
  }
}
static int icnvrt(double x, int ipwr2) { return (int)(ipwr2 * x); }
static void vecset(int n, double v[], int iv[], int *nzv, int i, double val) {
  int k;
  logical set;
  set = false;
  for (k = 0; k < *nzv; k++) {
    if (iv[k] == i) {
      v[k] = val;
      set = true;
    }
  }
  if (set == false) {
    v[*nzv] = val;
    iv[*nzv] = i;
    *nzv = *nzv + 1;
  }
}
#include <stdio.h>
#include <stdlib.h>
#ifdef _OPENMP
#include <omp.h>
#endif
void c_print_results(char *name, char class, int n1, int n2, int n3, int niter,
                     double t, double mops, char *optype,
                     int passed_verification, char *npbversion,
                     char *compiletime, char *cc, char *clink, char *c_lib,
                     char *c_inc, char *cflags, char *clinkflags) {
  int num_threads, avail_threads;
  avail_threads = 1;
  num_threads = 1;
#ifdef _OPENMP
  avail_threads = omp_get_max_threads();
#pragma omp parallel shared(num_threads)
  {
#pragma omp master
    num_threads = omp_get_num_threads();
  }
#endif
  printf("\n\n %s Benchmark Completed\n", name);
  printf(" Class           =                        %c\n", class);
  if (n3 == 0) {
    long nn = n1;
    if (n2 != 0) {
      nn *= n2;
    }
    printf(" Size            =             %12ld\n", nn);
  } else {
    printf(" Size            =             %4dx%4dx%4d\n", n1, n2, n3);
  }
  printf(" Iterations      =             %12d\n", niter);
  printf(" Time in seconds =             %12.2f\n", t);
  printf(" Total threads   =             %12d\n", num_threads);
  printf(" Avail threads   =             %12d\n", avail_threads);
  if (num_threads != avail_threads) {
    printf(" Warning: Threads used differ from threads available\n");
  }
  printf(" Mop/s total     =             %12.2f\n", mops);
  printf(" Mop/s/thread    =             %12.2f\n", mops / (double)num_threads);
  printf(" Operation type  = %24s\n", optype);
  if (passed_verification < 0) {
    printf(" Verification    =            NOT PERFORMED\n");
  } else if (passed_verification) {
    printf(" Verification    =               SUCCESSFUL\n");
  } else {
    printf(" Verification    =             UNSUCCESSFUL\n");
  }
  printf(" Version         =             %12s\n", npbversion);
  printf(" Compile date    =             %12s\n", compiletime);
  printf("\n Compile options:\n");
  printf("    CC           = %s\n", cc);
  printf("    CLINK        = %s\n", clink);
  printf("    C_LIB        = %s\n", c_lib);
  printf("    C_INC        = %s\n", c_inc);
  printf("    CFLAGS       = %s\n", cflags);
  printf("    CLINKFLAGS   = %s\n", clinkflags);
  printf("\n--------------------------------------\n");
  printf(" Please send all errors/feedbacks to:\n");
  printf(" Center for Manycore Programming\n");
  printf(" cmp@aces.snu.ac.kr\n");
  printf(" http://aces.snu.ac.kr\n");
  printf("--------------------------------------\n");
}
#if defined(IBM)
#define wtime wtime
#elif defined(CRAY)
#define wtime WTIME
#else
#define wtime wtime_
#endif
#include <stdlib.h>
#ifdef _OPENMP
#include <omp.h>
#endif
void wtime(double *);
static double elapsed_time(void) {
  double t;
#if defined(_OPENMP) && (_OPENMP > 200010)
  t = omp_get_wtime();
#else
  wtime(&t);
#endif
  return (t);
}
static double start[64], elapsed[64];
static unsigned count[64];
#ifdef _OPENMP
#pragma omp threadprivate(start, elapsed, count)
#endif
void timer_clear(int n) {
  elapsed[n] = 0.0;
  count[n] = 0;
}
void timer_start(int n) { start[n] = elapsed_time(); }
void timer_stop(int n) {
  double t, now;
  now = elapsed_time();
  t = now - start[n];
  elapsed[n] += t;
  count[n]++;
}
double timer_read(int n) { return (elapsed[n]); }
unsigned timer_count(int n) { return count[n]; }
#include <time.h>
#ifndef DOS
#include <sys/time.h>
#endif
void wtime(double *t) {
  static int sec = -1;
  struct timeval tv;
  gettimeofday(&tv, (void *)0);
  if (sec < 0) {
    sec = tv.tv_sec;
  }
  *t = (tv.tv_sec - sec) + 1.0e-6 * tv.tv_usec;
}
#include <math.h>
#include <stdio.h>
double randlc(double *x, double a) {
  const double r23 = 1.1920928955078125e-07;
  const double r46 = r23 * r23;
  const double t23 = 8.388608e+06;
  const double t46 = t23 * t23;
  double t1, t2, t3, t4, a1, a2, x1, x2, z;
  double r;
  t1 = r23 * a;
  a1 = (int)t1;
  a2 = a - t23 * a1;
  t1 = r23 * (*x);
  x1 = (int)t1;
  x2 = *x - t23 * x1;
  t1 = a1 * x2 + a2 * x1;
  t2 = (int)(r23 * t1);
  z = t1 - t23 * t2;
  t3 = t23 * z + a2 * x2;
  t4 = (int)(r46 * t3);
  *x = t3 - t46 * t4;
  r = r46 * (*x);
  return r;
}
void vranlc(int n, double *x, double a, double y[]) {
  const double r23 = 1.1920928955078125e-07;
  const double r46 = r23 * r23;
  const double t23 = 8.388608e+06;
  const double t46 = t23 * t23;
  double t1, t2, t3, t4, a1, a2, x1, x2, z;
  int i;
  t1 = r23 * a;
  a1 = (int)t1;
  a2 = a - t23 * a1;
  for (i = 0; i < n; i++) {
    t1 = r23 * (*x);
    x1 = (int)t1;
    x2 = *x - t23 * x1;
    t1 = a1 * x2 + a2 * x1;
    t2 = (int)(r23 * t1);
    z = t1 - t23 * t2;
    t3 = t23 * z + a2 * x2;
    t4 = (int)(r46 * t3);
    *x = t3 - t46 * t4;
    y[i] = r46 * (*x);
  }
  return;
}
#include <math.h>
#include <stdio.h>
#ifdef _OPENMP
#include <omp.h>
#endif
void print_results(char *name, char class, int n1, int n2, int n3, int niter,
                   double t, double mops, char *optype, logical verified,
                   char *npbversion, char *compiletime, char *cs1, char *cs2,
                   char *cs3, char *cs4, char *cs5, char *cs6, char *cs7) {
  char size[16];
  int j;
  int num_threads, avail_threads;
  avail_threads = 1;
  num_threads = 1;
#ifdef _OPENMP
  avail_threads = omp_get_max_threads();
#pragma omp parallel shared(num_threads)
  { //phase id:20
#pragma omp master
    num_threads = omp_get_num_threads(); //phase id:20
  } //phase id:20
#endif
  printf("\n\n %s Benchmark Completed.\n", name);
  printf(" Class           =             %12c\n", class);
  if ((n2 == 0) && (n3 == 0)) {
    if ((name[0] == 'E') && (name[1] == 'P')) {
      sprintf(size, "%15.0lf", pow(2.0, n1));
      j = 14;
      if (size[j] == '.') {
        size[j] = ' ';
        j--;
      }
      size[j + 1] = '\0';
      printf(" Size            =          %15s\n", size);
    } else {
      printf(" Size            =             %12d\n", n1);
    }
  } else {
    printf(" Size            =           %4dx%4dx%4d\n", n1, n2, n3);
  }
  printf(" Iterations      =             %12d\n", niter);
  printf(" Time in seconds =             %12.2lf\n", t);
  printf(" Total threads   =             %12d\n", num_threads);
  printf(" Avail threads   =             %12d\n", avail_threads);
  if (num_threads != avail_threads) {
    printf(" Warning: Threads used differ from threads available\n");
  }
  printf(" Mop/s total     =          %15.2lf\n", mops);
  printf(" Mop/s/thread    =          %15.2lf\n", mops / (double)num_threads);
  printf(" Operation type  = %24s\n", optype);
  if (verified) {
    printf(" Verification    =             %12s\n", "SUCCESSFUL");
  } else {
    printf(" Verification    =             %12s\n", "UNSUCCESSFUL");
  }
  printf(" Version         =             %12s\n", npbversion);
  printf(" Compile date    =             %12s\n", compiletime);
  printf("\n Compile options:\n"
         "    CC           = %s\n",
         cs1);
  printf("    CLINK        = %s\n", cs2);
  printf("    C_LIB        = %s\n", cs3);
  printf("    C_INC        = %s\n", cs4);
  printf("    CFLAGS       = %s\n", cs5);
  printf("    CLINKFLAGS   = %s\n", cs6);
  printf("    RAND         = %s\n", cs7);
  printf("\n--------------------------------------\n"
         " Please send all errors/feedbacks to:\n"
         " Center for Manycore Programming\n"
         " cmp@aces.snu.ac.kr\n"
         " http://aces.snu.ac.kr\n"
         "--------------------------------------\n\n");
}
