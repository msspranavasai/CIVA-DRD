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
#include <stdio.h>
#include <stdlib.h>
#ifdef _OPENMP
#include <omp.h>
#endif
#define PROBLEM_SIZE 12
#define NITER_DEFAULT 100
#define DT_DEFAULT 0.015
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
#ifndef __TIMERS_H__
#define __TIMERS_H__
void timer_clear(int n);
void timer_start(int n);
void timer_stop(int n);
double timer_read(int n);
unsigned timer_count(int n);
#endif
extern int grid_points[3], nx2, ny2, nz2;
extern logical timeron;
extern double tx1, tx2, tx3, ty1, ty2, ty3, tz1, tz2, tz3, dx1, dx2, dx3, dx4,
    dx5, dy1, dy2, dy3, dy4, dy5, dz1, dz2, dz3, dz4, dz5, dssp, dt, ce[5][13],
    dxmax, dymax, dzmax, xxcon1, xxcon2, xxcon3, xxcon4, xxcon5, dx1tx1, dx2tx1,
    dx3tx1, dx4tx1, dx5tx1, yycon1, yycon2, yycon3, yycon4, yycon5, dy1ty1,
    dy2ty1, dy3ty1, dy4ty1, dy5ty1, zzcon1, zzcon2, zzcon3, zzcon4, zzcon5,
    dz1tz1, dz2tz1, dz3tz1, dz4tz1, dz5tz1, dnxm1, dnym1, dnzm1, c1c2, c1c5,
    c3c4, c1345, conz1, c1, c2, c3, c4, c5, c4dssp, c5dssp, dtdssp, dttx1, bt,
    dttx2, dtty1, dtty2, dttz1, dttz2, c2dttx1, c2dtty1, c2dttz1, comz1, comz4,
    comz5, comz6, c3c4tx3, c3c4ty3, c3c4tz3, c2iv, con43, con16;
#define IMAX PROBLEM_SIZE
#define JMAX PROBLEM_SIZE
#define KMAX PROBLEM_SIZE
#define IMAXP (IMAX / 2 * 2)
#define JMAXP (JMAX / 2 * 2)
extern double u[KMAX][JMAXP + 1][IMAXP + 1][5];
extern double us[KMAX][JMAXP + 1][IMAXP + 1];
extern double vs[KMAX][JMAXP + 1][IMAXP + 1];
extern double ws[KMAX][JMAXP + 1][IMAXP + 1];
extern double qs[KMAX][JMAXP + 1][IMAXP + 1];
extern double rho_i[KMAX][JMAXP + 1][IMAXP + 1];
extern double speed[KMAX][JMAXP + 1][IMAXP + 1];
extern double square[KMAX][JMAXP + 1][IMAXP + 1];
extern double rhs[KMAX][JMAXP + 1][IMAXP + 1][5];
extern double forcing[KMAX][JMAXP + 1][IMAXP + 1][5];
extern double cv[PROBLEM_SIZE];
extern double rhon[PROBLEM_SIZE];
extern double rhos[PROBLEM_SIZE];
extern double rhoq[PROBLEM_SIZE];
extern double cuf[PROBLEM_SIZE];
extern double q[PROBLEM_SIZE];
extern double ue[PROBLEM_SIZE][5];
extern double buf[PROBLEM_SIZE][5];
#pragma omp threadprivate(cv, rhon, rhos, rhoq, cuf, q, ue, buf)
extern double lhs[IMAXP + 1][IMAXP + 1][5];
extern double lhsp[IMAXP + 1][IMAXP + 1][5];
extern double lhsm[IMAXP + 1][IMAXP + 1][5];
#pragma omp threadprivate(lhs, lhsp, lhsm)
#define t_total 1
#define t_rhsx 2
#define t_rhsy 3
#define t_rhsz 4
#define t_rhs 5
#define t_xsolve 6
#define t_ysolve 7
#define t_zsolve 8
#define t_rdis1 9
#define t_rdis2 10
#define t_txinvr 11
#define t_pinvr 12
#define t_ninvr 13
#define t_tzetar 14
#define t_add 15
#define t_last 15
void initialize();
void lhsinit(int ni, int nj);
void lhsinitj(int nj, int ni);
void exact_solution(double xi, double eta, double zeta, double dtemp[5]);
void exact_rhs();
void set_constants();
void adi();
void compute_rhs();
void x_solve();
void ninvr();
void y_solve();
void pinvr();
void z_solve();
void tzetar();
void add();
void txinvr();
void error_norm(double rms[5]);
void rhs_norm(double rms[5]);
void verify(int no_time_steps, char *Class, logical *verified);
#ifndef __PRINT_RESULTS_H__
#define __PRINT_RESULTS_H__
void print_results(char *name, char class, int n1, int n2, int n3, int niter,
                   double t, double mops, char *optype, logical verified,
                   char *npbversion, char *compiletime, char *cs1, char *cs2,
                   char *cs3, char *cs4, char *cs5, char *cs6, char *cs7);
#endif
int grid_points[3], nx2, ny2, nz2;
logical timeron;
double tx1, tx2, tx3, ty1, ty2, ty3, tz1, tz2, tz3, dx1, dx2, dx3, dx4, dx5,
    dy1, dy2, dy3, dy4, dy5, dz1, dz2, dz3, dz4, dz5, dssp, dt, ce[5][13],
    dxmax, dymax, dzmax, xxcon1, xxcon2, xxcon3, xxcon4, xxcon5, dx1tx1, dx2tx1,
    dx3tx1, dx4tx1, dx5tx1, yycon1, yycon2, yycon3, yycon4, yycon5, dy1ty1,
    dy2ty1, dy3ty1, dy4ty1, dy5ty1, zzcon1, zzcon2, zzcon3, zzcon4, zzcon5,
    dz1tz1, dz2tz1, dz3tz1, dz4tz1, dz5tz1, dnxm1, dnym1, dnzm1, c1c2, c1c5,
    c3c4, c1345, conz1, c1, c2, c3, c4, c5, c4dssp, c5dssp, dtdssp, dttx1, bt,
    dttx2, dtty1, dtty2, dttz1, dttz2, c2dttx1, c2dtty1, c2dttz1, comz1, comz4,
    comz5, comz6, c3c4tx3, c3c4ty3, c3c4tz3, c2iv, con43, con16;
double u[KMAX][JMAXP + 1][IMAXP + 1][5];
double us[KMAX][JMAXP + 1][IMAXP + 1];
double vs[KMAX][JMAXP + 1][IMAXP + 1];
double ws[KMAX][JMAXP + 1][IMAXP + 1];
double qs[KMAX][JMAXP + 1][IMAXP + 1];
double rho_i[KMAX][JMAXP + 1][IMAXP + 1];
double speed[KMAX][JMAXP + 1][IMAXP + 1];
double square[KMAX][JMAXP + 1][IMAXP + 1];
double rhs[KMAX][JMAXP + 1][IMAXP + 1][5];
double forcing[KMAX][JMAXP + 1][IMAXP + 1][5];
double cv[PROBLEM_SIZE];
double rhon[PROBLEM_SIZE];
double rhos[PROBLEM_SIZE];
double rhoq[PROBLEM_SIZE];
double cuf[PROBLEM_SIZE];
double q[PROBLEM_SIZE];
double ue[PROBLEM_SIZE][5];
double buf[PROBLEM_SIZE][5];
#pragma omp threadprivate(cv, rhon, rhos, rhoq, cuf, q, ue, buf)
double lhs[IMAXP + 1][IMAXP + 1][5];
double lhsp[IMAXP + 1][IMAXP + 1][5];
double lhsm[IMAXP + 1][IMAXP + 1][5];
#pragma omp threadprivate(lhs, lhsp, lhsm)
int main(int argc, char *argv[]) {
  int i, niter, step, n3;
  double mflops, t, tmax, trecs[t_last + 1];
  logical verified;
  char Class;
  char *t_names[t_last + 1];
  FILE *fp;
  if ((fp = fopen("timer.flag", "r")) != NULL) {
    timeron = true;
    t_names[t_total] = "total";
    t_names[t_rhsx] = "rhsx";
    t_names[t_rhsy] = "rhsy";
    t_names[t_rhsz] = "rhsz";
    t_names[t_rhs] = "rhs";
    t_names[t_xsolve] = "xsolve";
    t_names[t_ysolve] = "ysolve";
    t_names[t_zsolve] = "zsolve";
    t_names[t_rdis1] = "redist1";
    t_names[t_rdis2] = "redist2";
    t_names[t_tzetar] = "tzetar";
    t_names[t_ninvr] = "ninvr";
    t_names[t_pinvr] = "pinvr";
    t_names[t_txinvr] = "txinvr";
    t_names[t_add] = "add";
    fclose(fp);
  } else {
    timeron = false;
  }
  printf("\n\n NAS Parallel Benchmarks (NPB3.3-OMP-C) - SP Benchmark\n\n");
  if ((fp = fopen("inputsp.data", "r")) != NULL) {
    int result;
    printf(" Reading from input file inputsp.data\n");
    result = fscanf(fp, "%d", &niter);
    while (fgetc(fp) != '\n')
      ;
    result = fscanf(fp, "%lf", &dt);
    while (fgetc(fp) != '\n')
      ;
    result =
        fscanf(fp, "%d%d%d", &grid_points[0], &grid_points[1], &grid_points[2]);
    fclose(fp);
  } else {
    printf(" No input file inputsp.data. Using compiled defaults\n");
    niter = NITER_DEFAULT;
    dt = DT_DEFAULT;
    grid_points[0] = PROBLEM_SIZE;
    grid_points[1] = PROBLEM_SIZE;
    grid_points[2] = PROBLEM_SIZE;
  }
  printf(" Size: %4dx%4dx%4d\n", grid_points[0], grid_points[1],
         grid_points[2]);
  printf(" Iterations: %4d    dt:  %11.7f\n", niter, dt);
  printf(" Number of available threads: %5d\n", omp_get_max_threads());
  printf("\n");
  if ((grid_points[0] > IMAX) || (grid_points[1] > JMAX) ||
      (grid_points[2] > KMAX)) {
    printf(" %d, %d, %d\n", grid_points[0], grid_points[1], grid_points[2]);
    printf(" Problem size too big for compiled array sizes\n");
    return 0;
  }
  nx2 = grid_points[0] - 2;
  ny2 = grid_points[1] - 2;
  nz2 = grid_points[2] - 2;
  set_constants();
  for (i = 1; i <= t_last; i++) {
    timer_clear(i);
  }
  exact_rhs();
  initialize();
  adi();
  initialize();
  for (i = 1; i <= t_last; i++) {
    timer_clear(i);
  }
  timer_start(1);
  for (step = 1; step <= niter; step++) {
    if ((step % 20) == 0 || step == 1) {
      printf(" Time step %4d\n", step);
    }
    adi();
  }
  timer_stop(1);
  tmax = timer_read(1);
  verify(niter, &Class, &verified);
  if (tmax != 0.0) {
    n3 = grid_points[0] * grid_points[1] * grid_points[2];
    t = (grid_points[0] + grid_points[1] + grid_points[2]) / 3.0;
    mflops =
        (881.174 * (double)n3 - 4683.91 * (t * t) + 11484.5 * t - 19272.4) *
        (double)niter / (tmax * 1000000.0);
  } else {
    mflops = 0.0;
  }
  print_results("SP", Class, grid_points[0], grid_points[1], grid_points[2],
                niter, tmax, mflops, "          floating point", verified,
                NPBVERSION, COMPILETIME, CS1, CS2, CS3, CS4, CS5, CS6,
                "(none)");
  if (timeron) {
    for (i = 1; i <= t_last; i++) {
      trecs[i] = timer_read(i);
    }
    if (tmax == 0.0) {
      tmax = 1.0;
    }
    printf("  SECTION   Time (secs)\n");
    for (i = 1; i <= t_last; i++) {
      printf("  %-8s:%9.3f  (%6.2f%%)\n", t_names[i], trecs[i],
             trecs[i] * 100. / tmax);
      if (i == t_rhs) {
        t = trecs[t_rhsx] + trecs[t_rhsy] + trecs[t_rhsz];
        printf("    --> %8s:%9.3f  (%6.2f%%)\n", "sub-rhs", t, t * 100. / tmax);
        t = trecs[t_rhs] - t;
        printf("    --> %8s:%9.3f  (%6.2f%%)\n", "rest-rhs", t,
               t * 100. / tmax);
      } else if (i == t_zsolve) {
        t = trecs[t_zsolve] - trecs[t_rdis1] - trecs[t_rdis2];
        printf("    --> %8s:%9.3f  (%6.2f%%)\n", "sub-zsol", t,
               t * 100. / tmax);
      } else if (i == t_rdis2) {
        t = trecs[t_rdis1] + trecs[t_rdis2];
        printf("    --> %8s:%9.3f  (%6.2f%%)\n", "redist", t, t * 100. / tmax);
      }
    }
  }
  return 0;
}
void add() {
  int i, j, k, m;
  if (timeron) {
    timer_start(t_add);
  }
#pragma omp parallel for default(shared) private(i, j, k, m)
  for (k = 1; k <= nz2; k++) { //phase id:19
    for (j = 1; j <= ny2; j++) { //phase id:19
      for (i = 1; i <= nx2; i++) { //phase id:19
        for (m = 0; m < 5; m++) { //phase id:19
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 19, 294);
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 19, 294);
          drace_write(&u[k][j][i][m], omp_get_thread_num(), 19, 294);
          u[k][j][i][m] = u[k][j][i][m] + rhs[k][j][i][m]; //phase id:19
        } //phase id:19
      } //phase id:19
    } //phase id:19
  } //phase id:19
  if (timeron) {
    timer_stop(t_add);
  }
}
void adi() {
  compute_rhs();
  txinvr();
  x_solve();
  y_solve();
  z_solve();
  add();
}
#include <math.h>
void error_norm(double rms[5]) {
  int i, j, k, m, d;
  double xi, eta, zeta, u_exact[5], add;
  double rms_local[5];
  for (m = 0; m < 5; m++) {
    rms[m] = 0.0;
  }
#pragma omp parallel default(shared) private(                                  \
        i, j, k, m, zeta, eta, xi, add, u_exact, rms_local) shared(rms)
  { //phase id:20
    for (m = 0; m < 5; m++) { //phase id:20
      rms_local[m] = 0.0; //phase id:20
    } //phase id:20
#pragma omp for nowait
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:20
      drace_read(&dnzm1, omp_get_thread_num(), 20, 327);
      zeta = (double)k * dnzm1; //phase id:20
      drace_read(&grid_points[1], omp_get_thread_num(), 20, 328);
      for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:20
        drace_read(&dnym1, omp_get_thread_num(), 20, 329);
        eta = (double)j * dnym1; //phase id:20
        drace_read(&grid_points[0], omp_get_thread_num(), 20, 330);
        for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:20
          drace_read(&dnxm1, omp_get_thread_num(), 20, 331);
          xi = (double)i * dnxm1; //phase id:20
          exact_solution(xi, eta, zeta, u_exact); //phase id:20
          for (m = 0; m < 5; m++) { //phase id:20
            drace_read(&u[k][j][i][m], omp_get_thread_num(), 20, 334);
            add = u[k][j][i][m] - u_exact[m]; //phase id:20
            rms_local[m] = rms_local[m] + add * add; //phase id:20
          } //phase id:20
        } //phase id:20
      } //phase id:20
    } //phase id:20
    for (m = 0; m < 5; m++) { //phase id:21
      drace_read(&rms[m], omp_get_thread_num(), 21, 341);
      drace_write(&rms[m], omp_get_thread_num(), 21, 341);
      rms[m] += rms_local[m]; //phase id:21
    } //phase id:21
  } //phase id:21
  for (m = 0; m < 5; m++) {
    for (d = 0; d < 3; d++) {
      rms[m] = rms[m] / (double)(grid_points[d] - 2);
    }
    rms[m] = sqrt(rms[m]);
  }
}
void rhs_norm(double rms[5]) {
  int i, j, k, d, m;
  double add;
  double rms_local[5];
  for (m = 0; m < 5; m++) {
    rms[m] = 0.0;
  }
#pragma omp parallel default(shared) private(i, j, k, m, add, rms_local)       \
    shared(rms)
  { //phase id:22
    for (m = 0; m < 5; m++) { //phase id:22
      rms_local[m] = 0.0; //phase id:22
    } //phase id:22
#pragma omp for nowait
    for (k = 1; k <= nz2; k++) { //phase id:22
      drace_read(&ny2, omp_get_thread_num(), 22, 366);
      for (j = 1; j <= ny2; j++) { //phase id:22
        drace_read(&nx2, omp_get_thread_num(), 22, 367);
        for (i = 1; i <= nx2; i++) { //phase id:22
          for (m = 0; m < 5; m++) { //phase id:22
            drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 22, 369);
            add = rhs[k][j][i][m]; //phase id:22
            rms_local[m] = rms_local[m] + add * add; //phase id:22
          } //phase id:22
        } //phase id:22
      } //phase id:22
    } //phase id:22
    for (m = 0; m < 5; m++) { //phase id:23
      drace_atomic_read(&rms[m], omp_get_thread_num(), 23, 377);
      drace_atomic_write(&rms[m], omp_get_thread_num(), 23, 377);
#pragma omp atomic
      rms[m] += rms_local[m]; //phase id:23
    } //phase id:23
  } //phase id:23
  for (m = 0; m < 5; m++) {
    for (d = 0; d < 3; d++) {
      rms[m] = rms[m] / (double)(grid_points[d] - 2);
    }
    rms[m] = sqrt(rms[m]);
  }
}
void exact_rhs() {
  double dtemp[5], xi, eta, zeta, dtpp;
  int m, i, j, k, ip1, im1, jp1, jm1, km1, kp1;
#pragma omp parallel default(shared) private(                                  \
        i, j, k, m, zeta, eta, xi, dtpp, im1, ip1, jm1, jp1, km1, kp1, dtemp)
  { //phase id:0
#pragma omp for schedule(static)
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:1
      drace_read(&grid_points[1], omp_get_thread_num(), 1, 395);
      for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:1
        drace_read(&grid_points[0], omp_get_thread_num(), 1, 396);
        for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:1
          for (m = 0; m < 5; m++) { //phase id:1
            drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 1, 398);
            forcing[k][j][i][m] = 0.0; //phase id:1
          } //phase id:1
        } //phase id:1
      } //phase id:1
    } //phase id:1
#pragma omp for schedule(static) nowait
    for (k = 1; k <= grid_points[2] - 2; k++) { //phase id:1
      drace_read(&dnzm1, omp_get_thread_num(), 1, 405);
      zeta = (double)k * dnzm1; //phase id:1
      drace_read(&grid_points[1], omp_get_thread_num(), 1, 406);
      for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:1
        drace_read(&dnym1, omp_get_thread_num(), 1, 407);
        eta = (double)j * dnym1; //phase id:1
        drace_read(&grid_points[0], omp_get_thread_num(), 1, 408);
        for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:1
          drace_read(&dnxm1, omp_get_thread_num(), 1, 409);
          xi = (double)i * dnxm1; //phase id:1
          exact_solution(xi, eta, zeta, dtemp); //phase id:1
          for (m = 0; m < 5; m++) { //phase id:1
            ue[i][m] = dtemp[m]; //phase id:1
          } //phase id:1
          dtpp = 1.0 / dtemp[0]; //phase id:1
          for (m = 1; m < 5; m++) { //phase id:1
            buf[i][m] = dtpp * dtemp[m]; //phase id:1
          } //phase id:1
          cuf[i] = buf[i][1] * buf[i][1]; //phase id:1
          buf[i][0] = cuf[i] + buf[i][2] * buf[i][2] + buf[i][3] * buf[i][3]; //phase id:1
          q[i] = 0.5 * (buf[i][1] * ue[i][1] + buf[i][2] * ue[i][2] + //phase id:1
                        buf[i][3] * ue[i][3]); //phase id:1
        } //phase id:1
        drace_read(&grid_points[0], omp_get_thread_num(), 1, 423);
        for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:1
          im1 = i - 1; //phase id:1
          ip1 = i + 1; //phase id:1
          drace_read(&forcing[k][j][i][0], omp_get_thread_num(), 1, 426);
          drace_read(&tx2, omp_get_thread_num(), 1, 427);
          drace_read(&dx1tx1, omp_get_thread_num(), 1, 428);
          drace_write(&forcing[k][j][i][0], omp_get_thread_num(), 1, 426);
          forcing[k][j][i][0] = //phase id:1
              forcing[k][j][i][0] - tx2 * (ue[ip1][1] - ue[im1][1]) + //phase id:1
              dx1tx1 * (ue[ip1][0] - 2.0 * ue[i][0] + ue[im1][0]); //phase id:1
          drace_read(&forcing[k][j][i][1], omp_get_thread_num(), 1, 429);
          drace_read(&tx2, omp_get_thread_num(), 1, 431);
          drace_read(&c2, omp_get_thread_num(), 1, 431);
          drace_read(&xxcon1, omp_get_thread_num(), 1, 433);
          drace_read(&dx2tx1, omp_get_thread_num(), 1, 434);
          drace_write(&forcing[k][j][i][1], omp_get_thread_num(), 1, 429);
          forcing[k][j][i][1] = //phase id:1
              forcing[k][j][i][1] - //phase id:1
              tx2 * ((ue[ip1][1] * buf[ip1][1] + c2 * (ue[ip1][4] - q[ip1])) - //phase id:1
                     (ue[im1][1] * buf[im1][1] + c2 * (ue[im1][4] - q[im1]))) + //phase id:1
              xxcon1 * (buf[ip1][1] - 2.0 * buf[i][1] + buf[im1][1]) + //phase id:1
              dx2tx1 * (ue[ip1][1] - 2.0 * ue[i][1] + ue[im1][1]); //phase id:1
          drace_read(&forcing[k][j][i][2], omp_get_thread_num(), 1, 435);
          drace_read(&tx2, omp_get_thread_num(), 1, 437);
          drace_read(&xxcon2, omp_get_thread_num(), 1, 438);
          drace_read(&dx3tx1, omp_get_thread_num(), 1, 439);
          drace_write(&forcing[k][j][i][2], omp_get_thread_num(), 1, 435);
          forcing[k][j][i][2] = //phase id:1
              forcing[k][j][i][2] - //phase id:1
              tx2 * (ue[ip1][2] * buf[ip1][1] - ue[im1][2] * buf[im1][1]) + //phase id:1
              xxcon2 * (buf[ip1][2] - 2.0 * buf[i][2] + buf[im1][2]) + //phase id:1
              dx3tx1 * (ue[ip1][2] - 2.0 * ue[i][2] + ue[im1][2]); //phase id:1
          drace_read(&forcing[k][j][i][3], omp_get_thread_num(), 1, 440);
          drace_read(&tx2, omp_get_thread_num(), 1, 442);
          drace_read(&xxcon2, omp_get_thread_num(), 1, 443);
          drace_read(&dx4tx1, omp_get_thread_num(), 1, 444);
          drace_write(&forcing[k][j][i][3], omp_get_thread_num(), 1, 440);
          forcing[k][j][i][3] = //phase id:1
              forcing[k][j][i][3] - //phase id:1
              tx2 * (ue[ip1][3] * buf[ip1][1] - ue[im1][3] * buf[im1][1]) + //phase id:1
              xxcon2 * (buf[ip1][3] - 2.0 * buf[i][3] + buf[im1][3]) + //phase id:1
              dx4tx1 * (ue[ip1][3] - 2.0 * ue[i][3] + ue[im1][3]); //phase id:1
          drace_read(&forcing[k][j][i][4], omp_get_thread_num(), 1, 445);
          drace_read(&tx2, omp_get_thread_num(), 1, 447);
          drace_read(&c1, omp_get_thread_num(), 1, 447);
          drace_read(&c2, omp_get_thread_num(), 1, 447);
          drace_read(&xxcon3, omp_get_thread_num(), 1, 449);
          drace_read(&xxcon4, omp_get_thread_num(), 1, 450);
          drace_read(&xxcon5, omp_get_thread_num(), 1, 451);
          drace_read(&dx5tx1, omp_get_thread_num(), 1, 452);
          drace_write(&forcing[k][j][i][4], omp_get_thread_num(), 1, 445);
          forcing[k][j][i][4] = //phase id:1
              forcing[k][j][i][4] - //phase id:1
              tx2 * (buf[ip1][1] * (c1 * ue[ip1][4] - c2 * q[ip1]) - //phase id:1
                     buf[im1][1] * (c1 * ue[im1][4] - c2 * q[im1])) + //phase id:1
              0.5 * xxcon3 * (buf[ip1][0] - 2.0 * buf[i][0] + buf[im1][0]) + //phase id:1
              xxcon4 * (cuf[ip1] - 2.0 * cuf[i] + cuf[im1]) + //phase id:1
              xxcon5 * (buf[ip1][4] - 2.0 * buf[i][4] + buf[im1][4]) + //phase id:1
              dx5tx1 * (ue[ip1][4] - 2.0 * ue[i][4] + ue[im1][4]); //phase id:1
        } //phase id:1
        for (m = 0; m < 5; m++) { //phase id:1
          i = 1; //phase id:1
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 1, 456);
          drace_read(&dssp, omp_get_thread_num(), 1, 458);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 1, 456);
          forcing[k][j][i][m] = //phase id:1
              forcing[k][j][i][m] - //phase id:1
              dssp * (5.0 * ue[i][m] - 4.0 * ue[i + 1][m] + ue[i + 2][m]); //phase id:1
          i = 2; //phase id:1
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 1, 460);
          drace_read(&dssp, omp_get_thread_num(), 1, 461);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 1, 460);
          forcing[k][j][i][m] = forcing[k][j][i][m] - //phase id:1
                                dssp * (-4.0 * ue[i - 1][m] + 6.0 * ue[i][m] - //phase id:1
                                        4.0 * ue[i + 1][m] + ue[i + 2][m]); //phase id:1
        } //phase id:1
        drace_read(&grid_points[0], omp_get_thread_num(), 1, 464);
        for (i = 3; i <= grid_points[0] - 4; i++) { //phase id:1
          for (m = 0; m < 5; m++) { //phase id:1
            drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 1, 466);
            drace_read(&dssp, omp_get_thread_num(), 1, 468);
            drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 1, 466);
            forcing[k][j][i][m] = //phase id:1
                forcing[k][j][i][m] - //phase id:1
                dssp * (ue[i - 2][m] - 4.0 * ue[i - 1][m] + 6.0 * ue[i][m] - //phase id:1
                        4.0 * ue[i + 1][m] + ue[i + 2][m]); //phase id:1
          } //phase id:1
        } //phase id:1
        for (m = 0; m < 5; m++) { //phase id:1
          drace_read(&grid_points[0], omp_get_thread_num(), 1, 473);
          i = grid_points[0] - 3; //phase id:1
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 1, 474);
          drace_read(&dssp, omp_get_thread_num(), 1, 475);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 1, 474);
          forcing[k][j][i][m] = forcing[k][j][i][m] - //phase id:1
                                dssp * (ue[i - 2][m] - 4.0 * ue[i - 1][m] + //phase id:1
                                        6.0 * ue[i][m] - 4.0 * ue[i + 1][m]); //phase id:1
          drace_read(&grid_points[0], omp_get_thread_num(), 1, 477);
          i = grid_points[0] - 2; //phase id:1
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 1, 478);
          drace_read(&dssp, omp_get_thread_num(), 1, 480);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 1, 478);
          forcing[k][j][i][m] = //phase id:1
              forcing[k][j][i][m] - //phase id:1
              dssp * (ue[i - 2][m] - 4.0 * ue[i - 1][m] + 5.0 * ue[i][m]); //phase id:1
        } //phase id:1
      } //phase id:1
    } //phase id:1
#pragma omp for schedule(static)
    for (k = 1; k <= grid_points[2] - 2; k++) { //phase id:2
      drace_read(&dnzm1, omp_get_thread_num(), 2, 486);
      zeta = (double)k * dnzm1; //phase id:2
      drace_read(&grid_points[0], omp_get_thread_num(), 2, 487);
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:2
        drace_read(&dnxm1, omp_get_thread_num(), 2, 488);
        xi = (double)i * dnxm1; //phase id:2
        drace_read(&grid_points[1], omp_get_thread_num(), 2, 489);
        for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:2
          drace_read(&dnym1, omp_get_thread_num(), 2, 490);
          eta = (double)j * dnym1; //phase id:2
          exact_solution(xi, eta, zeta, dtemp); //phase id:2
          for (m = 0; m < 5; m++) { //phase id:2
            ue[j][m] = dtemp[m]; //phase id:2
          } //phase id:2
          dtpp = 1.0 / dtemp[0]; //phase id:2
          for (m = 1; m < 5; m++) { //phase id:2
            buf[j][m] = dtpp * dtemp[m]; //phase id:2
          } //phase id:2
          cuf[j] = buf[j][2] * buf[j][2]; //phase id:2
          buf[j][0] = cuf[j] + buf[j][1] * buf[j][1] + buf[j][3] * buf[j][3]; //phase id:2
          q[j] = 0.5 * (buf[j][1] * ue[j][1] + buf[j][2] * ue[j][2] + //phase id:2
                        buf[j][3] * ue[j][3]); //phase id:2
        } //phase id:2
        drace_read(&grid_points[1], omp_get_thread_num(), 2, 504);
        for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:2
          jm1 = j - 1; //phase id:2
          jp1 = j + 1; //phase id:2
          drace_read(&forcing[k][j][i][0], omp_get_thread_num(), 2, 507);
          drace_read(&ty2, omp_get_thread_num(), 2, 508);
          drace_read(&dy1ty1, omp_get_thread_num(), 2, 509);
          drace_write(&forcing[k][j][i][0], omp_get_thread_num(), 2, 507);
          forcing[k][j][i][0] = //phase id:2
              forcing[k][j][i][0] - ty2 * (ue[jp1][2] - ue[jm1][2]) + //phase id:2
              dy1ty1 * (ue[jp1][0] - 2.0 * ue[j][0] + ue[jm1][0]); //phase id:2
          drace_read(&forcing[k][j][i][1], omp_get_thread_num(), 2, 510);
          drace_read(&ty2, omp_get_thread_num(), 2, 512);
          drace_read(&yycon2, omp_get_thread_num(), 2, 513);
          drace_read(&dy2ty1, omp_get_thread_num(), 2, 514);
          drace_write(&forcing[k][j][i][1], omp_get_thread_num(), 2, 510);
          forcing[k][j][i][1] = //phase id:2
              forcing[k][j][i][1] - //phase id:2
              ty2 * (ue[jp1][1] * buf[jp1][2] - ue[jm1][1] * buf[jm1][2]) + //phase id:2
              yycon2 * (buf[jp1][1] - 2.0 * buf[j][1] + buf[jm1][1]) + //phase id:2
              dy2ty1 * (ue[jp1][1] - 2.0 * ue[j][1] + ue[jm1][1]); //phase id:2
          drace_read(&forcing[k][j][i][2], omp_get_thread_num(), 2, 516);
          drace_read(&ty2, omp_get_thread_num(), 2, 517);
          drace_read(&c2, omp_get_thread_num(), 2, 517);
          drace_read(&yycon1, omp_get_thread_num(), 2, 519);
          drace_read(&dy3ty1, omp_get_thread_num(), 2, 520);
          drace_write(&forcing[k][j][i][2], omp_get_thread_num(), 2, 515);
          forcing[k][j][i][2] = //phase id:2
              forcing[k][j][i][2] - //phase id:2
              ty2 * ((ue[jp1][2] * buf[jp1][2] + c2 * (ue[jp1][4] - q[jp1])) - //phase id:2
                     (ue[jm1][2] * buf[jm1][2] + c2 * (ue[jm1][4] - q[jm1]))) + //phase id:2
              yycon1 * (buf[jp1][2] - 2.0 * buf[j][2] + buf[jm1][2]) + //phase id:2
              dy3ty1 * (ue[jp1][2] - 2.0 * ue[j][2] + ue[jm1][2]); //phase id:2
          drace_read(&forcing[k][j][i][3], omp_get_thread_num(), 2, 522);
          drace_read(&ty2, omp_get_thread_num(), 2, 523);
          drace_read(&yycon2, omp_get_thread_num(), 2, 524);
          drace_read(&dy4ty1, omp_get_thread_num(), 2, 525);
          drace_write(&forcing[k][j][i][3], omp_get_thread_num(), 2, 521);
          forcing[k][j][i][3] = //phase id:2
              forcing[k][j][i][3] - //phase id:2
              ty2 * (ue[jp1][3] * buf[jp1][2] - ue[jm1][3] * buf[jm1][2]) + //phase id:2
              yycon2 * (buf[jp1][3] - 2.0 * buf[j][3] + buf[jm1][3]) + //phase id:2
              dy4ty1 * (ue[jp1][3] - 2.0 * ue[j][3] + ue[jm1][3]); //phase id:2
          drace_read(&forcing[k][j][i][4], omp_get_thread_num(), 2, 527);
          drace_read(&ty2, omp_get_thread_num(), 2, 528);
          drace_read(&c1, omp_get_thread_num(), 2, 528);
          drace_read(&c2, omp_get_thread_num(), 2, 528);
          drace_read(&yycon3, omp_get_thread_num(), 2, 530);
          drace_read(&yycon4, omp_get_thread_num(), 2, 531);
          drace_read(&yycon5, omp_get_thread_num(), 2, 532);
          drace_read(&dy5ty1, omp_get_thread_num(), 2, 533);
          drace_write(&forcing[k][j][i][4], omp_get_thread_num(), 2, 526);
          forcing[k][j][i][4] = //phase id:2
              forcing[k][j][i][4] - //phase id:2
              ty2 * (buf[jp1][2] * (c1 * ue[jp1][4] - c2 * q[jp1]) - //phase id:2
                     buf[jm1][2] * (c1 * ue[jm1][4] - c2 * q[jm1])) + //phase id:2
              0.5 * yycon3 * (buf[jp1][0] - 2.0 * buf[j][0] + buf[jm1][0]) + //phase id:2
              yycon4 * (cuf[jp1] - 2.0 * cuf[j] + cuf[jm1]) + //phase id:2
              yycon5 * (buf[jp1][4] - 2.0 * buf[j][4] + buf[jm1][4]) + //phase id:2
              dy5ty1 * (ue[jp1][4] - 2.0 * ue[j][4] + ue[jm1][4]); //phase id:2
        } //phase id:2
        for (m = 0; m < 5; m++) { //phase id:2
          j = 1; //phase id:2
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 2, 538);
          drace_read(&dssp, omp_get_thread_num(), 2, 539);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 2, 537);
          forcing[k][j][i][m] = //phase id:2
              forcing[k][j][i][m] - //phase id:2
              dssp * (5.0 * ue[j][m] - 4.0 * ue[j + 1][m] + ue[j + 2][m]); //phase id:2
          j = 2; //phase id:2
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 2, 541);
          drace_read(&dssp, omp_get_thread_num(), 2, 542);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 2, 541);
          forcing[k][j][i][m] = forcing[k][j][i][m] - //phase id:2
                                dssp * (-4.0 * ue[j - 1][m] + 6.0 * ue[j][m] - //phase id:2
                                        4.0 * ue[j + 1][m] + ue[j + 2][m]); //phase id:2
        } //phase id:2
        drace_read(&grid_points[1], omp_get_thread_num(), 2, 545);
        for (j = 3; j <= grid_points[1] - 4; j++) { //phase id:2
          for (m = 0; m < 5; m++) { //phase id:2
            drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 2, 548);
            drace_read(&dssp, omp_get_thread_num(), 2, 549);
            drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 2, 547);
            forcing[k][j][i][m] = //phase id:2
                forcing[k][j][i][m] - //phase id:2
                dssp * (ue[j - 2][m] - 4.0 * ue[j - 1][m] + 6.0 * ue[j][m] - //phase id:2
                        4.0 * ue[j + 1][m] + ue[j + 2][m]); //phase id:2
          } //phase id:2
        } //phase id:2
        for (m = 0; m < 5; m++) { //phase id:2
          drace_read(&grid_points[1], omp_get_thread_num(), 2, 554);
          j = grid_points[1] - 3; //phase id:2
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 2, 555);
          drace_read(&dssp, omp_get_thread_num(), 2, 556);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 2, 555);
          forcing[k][j][i][m] = forcing[k][j][i][m] - //phase id:2
                                dssp * (ue[j - 2][m] - 4.0 * ue[j - 1][m] + //phase id:2
                                        6.0 * ue[j][m] - 4.0 * ue[j + 1][m]); //phase id:2
          drace_read(&grid_points[1], omp_get_thread_num(), 2, 558);
          j = grid_points[1] - 2; //phase id:2
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 2, 560);
          drace_read(&dssp, omp_get_thread_num(), 2, 561);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 2, 559);
          forcing[k][j][i][m] = //phase id:2
              forcing[k][j][i][m] - //phase id:2
              dssp * (ue[j - 2][m] - 4.0 * ue[j - 1][m] + 5.0 * ue[j][m]); //phase id:2
        } //phase id:2
      } //phase id:2
    } //phase id:2
#pragma omp for schedule(static)
    for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:3
      drace_read(&dnym1, omp_get_thread_num(), 3, 567);
      eta = (double)j * dnym1; //phase id:3
      drace_read(&grid_points[0], omp_get_thread_num(), 3, 568);
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:3
        drace_read(&dnxm1, omp_get_thread_num(), 3, 569);
        xi = (double)i * dnxm1; //phase id:3
        drace_read(&grid_points[2], omp_get_thread_num(), 3, 570);
        for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:3
          drace_read(&dnzm1, omp_get_thread_num(), 3, 571);
          zeta = (double)k * dnzm1; //phase id:3
          exact_solution(xi, eta, zeta, dtemp); //phase id:3
          for (m = 0; m < 5; m++) { //phase id:3
            ue[k][m] = dtemp[m]; //phase id:3
          } //phase id:3
          dtpp = 1.0 / dtemp[0]; //phase id:3
          for (m = 1; m < 5; m++) { //phase id:3
            buf[k][m] = dtpp * dtemp[m]; //phase id:3
          } //phase id:3
          cuf[k] = buf[k][3] * buf[k][3]; //phase id:3
          buf[k][0] = cuf[k] + buf[k][1] * buf[k][1] + buf[k][2] * buf[k][2]; //phase id:3
          q[k] = 0.5 * (buf[k][1] * ue[k][1] + buf[k][2] * ue[k][2] + //phase id:3
                        buf[k][3] * ue[k][3]); //phase id:3
        } //phase id:3
        drace_read(&grid_points[2], omp_get_thread_num(), 3, 585);
        for (k = 1; k <= grid_points[2] - 2; k++) { //phase id:3
          km1 = k - 1; //phase id:3
          kp1 = k + 1; //phase id:3
          drace_read(&forcing[k][j][i][0], omp_get_thread_num(), 3, 589);
          drace_read(&tz2, omp_get_thread_num(), 3, 589);
          drace_read(&dz1tz1, omp_get_thread_num(), 3, 590);
          drace_write(&forcing[k][j][i][0], omp_get_thread_num(), 3, 588);
          forcing[k][j][i][0] = //phase id:3
              forcing[k][j][i][0] - tz2 * (ue[kp1][3] - ue[km1][3]) + //phase id:3
              dz1tz1 * (ue[kp1][0] - 2.0 * ue[k][0] + ue[km1][0]); //phase id:3
          drace_read(&forcing[k][j][i][1], omp_get_thread_num(), 3, 592);
          drace_read(&tz2, omp_get_thread_num(), 3, 593);
          drace_read(&zzcon2, omp_get_thread_num(), 3, 594);
          drace_read(&dz2tz1, omp_get_thread_num(), 3, 595);
          drace_write(&forcing[k][j][i][1], omp_get_thread_num(), 3, 591);
          forcing[k][j][i][1] = //phase id:3
              forcing[k][j][i][1] - //phase id:3
              tz2 * (ue[kp1][1] * buf[kp1][3] - ue[km1][1] * buf[km1][3]) + //phase id:3
              zzcon2 * (buf[kp1][1] - 2.0 * buf[k][1] + buf[km1][1]) + //phase id:3
              dz2tz1 * (ue[kp1][1] - 2.0 * ue[k][1] + ue[km1][1]); //phase id:3
          drace_read(&forcing[k][j][i][2], omp_get_thread_num(), 3, 597);
          drace_read(&tz2, omp_get_thread_num(), 3, 598);
          drace_read(&zzcon2, omp_get_thread_num(), 3, 599);
          drace_read(&dz3tz1, omp_get_thread_num(), 3, 600);
          drace_write(&forcing[k][j][i][2], omp_get_thread_num(), 3, 596);
          forcing[k][j][i][2] = //phase id:3
              forcing[k][j][i][2] - //phase id:3
              tz2 * (ue[kp1][2] * buf[kp1][3] - ue[km1][2] * buf[km1][3]) + //phase id:3
              zzcon2 * (buf[kp1][2] - 2.0 * buf[k][2] + buf[km1][2]) + //phase id:3
              dz3tz1 * (ue[kp1][2] - 2.0 * ue[k][2] + ue[km1][2]); //phase id:3
          drace_read(&forcing[k][j][i][3], omp_get_thread_num(), 3, 602);
          drace_read(&tz2, omp_get_thread_num(), 3, 603);
          drace_read(&c2, omp_get_thread_num(), 3, 603);
          drace_read(&zzcon1, omp_get_thread_num(), 3, 605);
          drace_read(&dz4tz1, omp_get_thread_num(), 3, 606);
          drace_write(&forcing[k][j][i][3], omp_get_thread_num(), 3, 601);
          forcing[k][j][i][3] = //phase id:3
              forcing[k][j][i][3] - //phase id:3
              tz2 * ((ue[kp1][3] * buf[kp1][3] + c2 * (ue[kp1][4] - q[kp1])) - //phase id:3
                     (ue[km1][3] * buf[km1][3] + c2 * (ue[km1][4] - q[km1]))) + //phase id:3
              zzcon1 * (buf[kp1][3] - 2.0 * buf[k][3] + buf[km1][3]) + //phase id:3
              dz4tz1 * (ue[kp1][3] - 2.0 * ue[k][3] + ue[km1][3]); //phase id:3
          drace_read(&forcing[k][j][i][4], omp_get_thread_num(), 3, 608);
          drace_read(&tz2, omp_get_thread_num(), 3, 609);
          drace_read(&c1, omp_get_thread_num(), 3, 609);
          drace_read(&c2, omp_get_thread_num(), 3, 609);
          drace_read(&zzcon3, omp_get_thread_num(), 3, 611);
          drace_read(&zzcon4, omp_get_thread_num(), 3, 612);
          drace_read(&zzcon5, omp_get_thread_num(), 3, 613);
          drace_read(&dz5tz1, omp_get_thread_num(), 3, 614);
          drace_write(&forcing[k][j][i][4], omp_get_thread_num(), 3, 607);
          forcing[k][j][i][4] = //phase id:3
              forcing[k][j][i][4] - //phase id:3
              tz2 * (buf[kp1][3] * (c1 * ue[kp1][4] - c2 * q[kp1]) - //phase id:3
                     buf[km1][3] * (c1 * ue[km1][4] - c2 * q[km1])) + //phase id:3
              0.5 * zzcon3 * (buf[kp1][0] - 2.0 * buf[k][0] + buf[km1][0]) + //phase id:3
              zzcon4 * (cuf[kp1] - 2.0 * cuf[k] + cuf[km1]) + //phase id:3
              zzcon5 * (buf[kp1][4] - 2.0 * buf[k][4] + buf[km1][4]) + //phase id:3
              dz5tz1 * (ue[kp1][4] - 2.0 * ue[k][4] + ue[km1][4]); //phase id:3
        } //phase id:3
        for (m = 0; m < 5; m++) { //phase id:3
          k = 1; //phase id:3
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 3, 619);
          drace_read(&dssp, omp_get_thread_num(), 3, 620);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 3, 618);
          forcing[k][j][i][m] = //phase id:3
              forcing[k][j][i][m] - //phase id:3
              dssp * (5.0 * ue[k][m] - 4.0 * ue[k + 1][m] + ue[k + 2][m]); //phase id:3
          k = 2; //phase id:3
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 3, 622);
          drace_read(&dssp, omp_get_thread_num(), 3, 623);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 3, 622);
          forcing[k][j][i][m] = forcing[k][j][i][m] - //phase id:3
                                dssp * (-4.0 * ue[k - 1][m] + 6.0 * ue[k][m] - //phase id:3
                                        4.0 * ue[k + 1][m] + ue[k + 2][m]); //phase id:3
        } //phase id:3
        drace_read(&grid_points[2], omp_get_thread_num(), 3, 626);
        for (k = 3; k <= grid_points[2] - 4; k++) { //phase id:3
          for (m = 0; m < 5; m++) { //phase id:3
            drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 3, 629);
            drace_read(&dssp, omp_get_thread_num(), 3, 630);
            drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 3, 628);
            forcing[k][j][i][m] = //phase id:3
                forcing[k][j][i][m] - //phase id:3
                dssp * (ue[k - 2][m] - 4.0 * ue[k - 1][m] + 6.0 * ue[k][m] - //phase id:3
                        4.0 * ue[k + 1][m] + ue[k + 2][m]); //phase id:3
          } //phase id:3
        } //phase id:3
        for (m = 0; m < 5; m++) { //phase id:3
          drace_read(&grid_points[2], omp_get_thread_num(), 3, 635);
          k = grid_points[2] - 3; //phase id:3
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 3, 636);
          drace_read(&dssp, omp_get_thread_num(), 3, 637);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 3, 636);
          forcing[k][j][i][m] = forcing[k][j][i][m] - //phase id:3
                                dssp * (ue[k - 2][m] - 4.0 * ue[k - 1][m] + //phase id:3
                                        6.0 * ue[k][m] - 4.0 * ue[k + 1][m]); //phase id:3
          drace_read(&grid_points[2], omp_get_thread_num(), 3, 639);
          k = grid_points[2] - 2; //phase id:3
          drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 3, 641);
          drace_read(&dssp, omp_get_thread_num(), 3, 642);
          drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 3, 640);
          forcing[k][j][i][m] = //phase id:3
              forcing[k][j][i][m] - //phase id:3
              dssp * (ue[k - 2][m] - 4.0 * ue[k - 1][m] + 5.0 * ue[k][m]); //phase id:3
        } //phase id:3
      } //phase id:3
    } //phase id:3
#pragma omp for schedule(static) nowait
    for (k = 1; k <= grid_points[2] - 2; k++) { //phase id:3
      drace_read(&grid_points[1], omp_get_thread_num(), 3, 648);
      for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:3
        drace_read(&grid_points[0], omp_get_thread_num(), 3, 649);
        for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:3
          for (m = 0; m < 5; m++) { //phase id:3
            drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 3, 651);
            drace_write(&forcing[k][j][i][m], omp_get_thread_num(), 3, 651);
            forcing[k][j][i][m] = -1.0 * forcing[k][j][i][m]; //phase id:3
          } //phase id:3
        } //phase id:3
      } //phase id:3
    } //phase id:3
  } //phase id:3
}
void exact_solution(double xi, double eta, double zeta, double dtemp[5]) {
  int m;
  for (m = 0; m < 5; m++) {
    drace_read(&ce[m][0], omp_get_thread_num(), 1, 662);
    drace_read(&ce[m][1], omp_get_thread_num(), 1, 663);
    drace_read(&ce[m][4], omp_get_thread_num(), 1, 663);
    drace_read(&ce[m][7], omp_get_thread_num(), 1, 663);
    drace_read(&ce[m][10], omp_get_thread_num(), 1, 663);
    drace_read(&ce[m][2], omp_get_thread_num(), 1, 665);
    drace_read(&ce[m][5], omp_get_thread_num(), 1, 665);
    drace_read(&ce[m][8], omp_get_thread_num(), 1, 665);
    drace_read(&ce[m][11], omp_get_thread_num(), 1, 665);
    drace_read(&ce[m][3], omp_get_thread_num(), 1, 666);
    drace_read(&ce[m][6], omp_get_thread_num(), 1, 667);
    drace_read(&ce[m][9], omp_get_thread_num(), 1, 667);
    drace_read(&ce[m][12], omp_get_thread_num(), 1, 667);
    dtemp[m] =
        ce[m][0] +
        xi * (ce[m][1] + xi * (ce[m][4] + xi * (ce[m][7] + xi * ce[m][10]))) +
        eta *
            (ce[m][2] + eta * (ce[m][5] + eta * (ce[m][8] + eta * ce[m][11]))) +
        zeta * (ce[m][3] +
                zeta * (ce[m][6] + zeta * (ce[m][9] + zeta * ce[m][12])));
  }
}
void initialize() {
  int i, j, k, m, ix, iy, iz;
  double xi, eta, zeta, Pface[2][3][5], Pxi, Peta, Pzeta, temp[5];
#pragma omp parallel default(shared) private(                                  \
        i, j, k, m, zeta, eta, xi, ix, iy, iz, Pxi, Peta, Pzeta, Pface, temp)
  { //phase id:4
#pragma omp for schedule(static)
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:5
      drace_read(&grid_points[1], omp_get_thread_num(), 5, 678);
      for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:5
        drace_read(&grid_points[0], omp_get_thread_num(), 5, 679);
        for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:5
          drace_write(&u[k][j][i][0], omp_get_thread_num(), 5, 680);
          u[k][j][i][0] = 1.0; //phase id:5
          drace_write(&u[k][j][i][1], omp_get_thread_num(), 5, 681);
          u[k][j][i][1] = 0.0; //phase id:5
          drace_write(&u[k][j][i][2], omp_get_thread_num(), 5, 682);
          u[k][j][i][2] = 0.0; //phase id:5
          drace_write(&u[k][j][i][3], omp_get_thread_num(), 5, 683);
          u[k][j][i][3] = 0.0; //phase id:5
          drace_write(&u[k][j][i][4], omp_get_thread_num(), 5, 684);
          u[k][j][i][4] = 1.0; //phase id:5
        } //phase id:5
      } //phase id:5
    } //phase id:5
#pragma omp for schedule(static) nowait
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:5
      drace_read(&dnzm1, omp_get_thread_num(), 5, 690);
      zeta = (double)k * dnzm1; //phase id:5
      drace_read(&grid_points[1], omp_get_thread_num(), 5, 691);
      for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:5
        drace_read(&dnym1, omp_get_thread_num(), 5, 692);
        eta = (double)j * dnym1; //phase id:5
        drace_read(&grid_points[0], omp_get_thread_num(), 5, 693);
        for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:5
          drace_read(&dnxm1, omp_get_thread_num(), 5, 694);
          xi = (double)i * dnxm1; //phase id:5
          for (ix = 0; ix < 2; ix++) { //phase id:5
            Pxi = (double)ix; //phase id:5
            exact_solution(Pxi, eta, zeta, &Pface[ix][0][0]); //phase id:5
          } //phase id:5
          for (iy = 0; iy < 2; iy++) { //phase id:5
            Peta = (double)iy; //phase id:5
            exact_solution(xi, Peta, zeta, &Pface[iy][1][0]); //phase id:5
          } //phase id:5
          for (iz = 0; iz < 2; iz++) { //phase id:5
            Pzeta = (double)iz; //phase id:5
            exact_solution(xi, eta, Pzeta, &Pface[iz][2][0]); //phase id:5
          } //phase id:5
          for (m = 0; m < 5; m++) { //phase id:5
            Pxi = xi * Pface[1][0][m] + (1.0 - xi) * Pface[0][0][m]; //phase id:5
            Peta = eta * Pface[1][1][m] + (1.0 - eta) * Pface[0][1][m]; //phase id:5
            Pzeta = zeta * Pface[1][2][m] + (1.0 - zeta) * Pface[0][2][m]; //phase id:5
            drace_write(&u[k][j][i][m], omp_get_thread_num(), 5, 711);
            u[k][j][i][m] = Pxi + Peta + Pzeta - Pxi * Peta - Pxi * Pzeta - //phase id:5
                            Peta * Pzeta + Pxi * Peta * Pzeta; //phase id:5
          } //phase id:5
        } //phase id:5
      } //phase id:5
    } //phase id:5
    xi = 0.0; //phase id:5
    i = 0; //phase id:5
#pragma omp for schedule(static) nowait
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:5
      drace_read(&dnzm1, omp_get_thread_num(), 5, 721);
      zeta = (double)k * dnzm1; //phase id:5
      for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:5
        drace_read(&dnym1, omp_get_thread_num(), 5, 723);
        eta = (double)j * dnym1; //phase id:5
        exact_solution(xi, eta, zeta, temp); //phase id:5
        for (m = 0; m < 5; m++) { //phase id:5
          drace_write(&u[k][j][i][m], omp_get_thread_num(), 5, 726);
          u[k][j][i][m] = temp[m]; //phase id:5
        } //phase id:5
      } //phase id:5
    } //phase id:5
    xi = 1.0; //phase id:5
    drace_read(&grid_points[0], omp_get_thread_num(), 5, 731);
    i = grid_points[0] - 1; //phase id:5
#pragma omp for schedule(static) nowait
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:5
      drace_read(&dnzm1, omp_get_thread_num(), 5, 734);
      zeta = (double)k * dnzm1; //phase id:5
      for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:5
        drace_read(&dnym1, omp_get_thread_num(), 5, 736);
        eta = (double)j * dnym1; //phase id:5
        exact_solution(xi, eta, zeta, temp); //phase id:5
        for (m = 0; m < 5; m++) { //phase id:5
          drace_write(&u[k][j][i][m], omp_get_thread_num(), 5, 739);
          u[k][j][i][m] = temp[m]; //phase id:5
        } //phase id:5
      } //phase id:5
    } //phase id:5
    eta = 0.0; //phase id:5
    j = 0; //phase id:5
#pragma omp for schedule(static) nowait
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:5
      drace_read(&dnzm1, omp_get_thread_num(), 5, 747);
      zeta = (double)k * dnzm1; //phase id:5
      for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:5
        drace_read(&dnxm1, omp_get_thread_num(), 5, 749);
        xi = (double)i * dnxm1; //phase id:5
        exact_solution(xi, eta, zeta, temp); //phase id:5
        for (m = 0; m < 5; m++) { //phase id:5
          drace_write(&u[k][j][i][m], omp_get_thread_num(), 5, 752);
          u[k][j][i][m] = temp[m]; //phase id:5
        } //phase id:5
      } //phase id:5
    } //phase id:5
    eta = 1.0; //phase id:5
    drace_read(&grid_points[1], omp_get_thread_num(), 5, 757);
    j = grid_points[1] - 1; //phase id:5
#pragma omp for schedule(static)
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:6
      drace_read(&dnzm1, omp_get_thread_num(), 6, 760);
      zeta = (double)k * dnzm1; //phase id:6
      for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:6
        drace_read(&dnxm1, omp_get_thread_num(), 6, 762);
        xi = (double)i * dnxm1; //phase id:6
        exact_solution(xi, eta, zeta, temp); //phase id:6
        for (m = 0; m < 5; m++) { //phase id:6
          drace_write(&u[k][j][i][m], omp_get_thread_num(), 6, 765);
          u[k][j][i][m] = temp[m]; //phase id:6
        } //phase id:6
      } //phase id:6
    } //phase id:6
    zeta = 0.0; //phase id:6
    k = 0; //phase id:6
#pragma omp for schedule(static) nowait
    for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:6
      drace_read(&dnym1, omp_get_thread_num(), 6, 773);
      eta = (double)j * dnym1; //phase id:6
      for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:6
        drace_read(&dnxm1, omp_get_thread_num(), 6, 775);
        xi = (double)i * dnxm1; //phase id:6
        exact_solution(xi, eta, zeta, temp); //phase id:6
        for (m = 0; m < 5; m++) { //phase id:6
          drace_write(&u[k][j][i][m], omp_get_thread_num(), 6, 778);
          u[k][j][i][m] = temp[m]; //phase id:6
        } //phase id:6
      } //phase id:6
    } //phase id:6
    zeta = 1.0; //phase id:6
    drace_read(&grid_points[2], omp_get_thread_num(), 6, 783);
    k = grid_points[2] - 1; //phase id:6
#pragma omp for schedule(static) nowait
    for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:6
      drace_read(&dnym1, omp_get_thread_num(), 6, 786);
      eta = (double)j * dnym1; //phase id:6
      for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:6
        drace_read(&dnxm1, omp_get_thread_num(), 6, 788);
        xi = (double)i * dnxm1; //phase id:6
        exact_solution(xi, eta, zeta, temp); //phase id:6
        for (m = 0; m < 5; m++) { //phase id:6
          drace_write(&u[k][j][i][m], omp_get_thread_num(), 6, 791);
          u[k][j][i][m] = temp[m]; //phase id:6
        } //phase id:6
      } //phase id:6
    } //phase id:6
  } //phase id:6
}
void lhsinit(int ni, int nj) {
  int j, m;
  for (j = 1; j <= nj; j++) {
    for (m = 0; m < 5; m++) {
      lhs[j][0][m] = 0.0;
      lhsp[j][0][m] = 0.0;
      lhsm[j][0][m] = 0.0;
      lhs[j][ni][m] = 0.0;
      lhsp[j][ni][m] = 0.0;
      lhsm[j][ni][m] = 0.0;
    }
    lhs[j][0][2] = 1.0;
    lhsp[j][0][2] = 1.0;
    lhsm[j][0][2] = 1.0;
    lhs[j][ni][2] = 1.0;
    lhsp[j][ni][2] = 1.0;
    lhsm[j][ni][2] = 1.0;
  }
}
void lhsinitj(int nj, int ni) {
  int i, m;
  for (i = 1; i <= ni; i++) {
    for (m = 0; m < 5; m++) {
      lhs[0][i][m] = 0.0;
      lhsp[0][i][m] = 0.0;
      lhsm[0][i][m] = 0.0;
      lhs[nj][i][m] = 0.0;
      lhsp[nj][i][m] = 0.0;
      lhsm[nj][i][m] = 0.0;
    }
    lhs[0][i][2] = 1.0;
    lhsp[0][i][2] = 1.0;
    lhsm[0][i][2] = 1.0;
    lhs[nj][i][2] = 1.0;
    lhsp[nj][i][2] = 1.0;
    lhsm[nj][i][2] = 1.0;
  }
}
void ninvr() {
  int i, j, k;
  double r1, r2, r3, r4, r5, t1, t2;
  if (timeron) {
    timer_start(t_ninvr);
  }
#pragma omp parallel for default(shared) private(i, j, k, r1, r2, r3, r4, r5,  \
                                                     t1, t2)
  for (k = 1; k <= nz2; k++) { //phase id:14
    for (j = 1; j <= ny2; j++) { //phase id:14
      for (i = 1; i <= nx2; i++) { //phase id:14
        drace_read(&rhs[k][j][i][0], omp_get_thread_num(), 14, 846);
        r1 = rhs[k][j][i][0]; //phase id:14
        drace_read(&rhs[k][j][i][1], omp_get_thread_num(), 14, 847);
        r2 = rhs[k][j][i][1]; //phase id:14
        drace_read(&rhs[k][j][i][2], omp_get_thread_num(), 14, 848);
        r3 = rhs[k][j][i][2]; //phase id:14
        drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 14, 849);
        r4 = rhs[k][j][i][3]; //phase id:14
        drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 14, 850);
        r5 = rhs[k][j][i][4]; //phase id:14
        drace_read(&bt, omp_get_thread_num(), 14, 851);
        t1 = bt * r3; //phase id:14
        t2 = 0.5 * (r4 + r5); //phase id:14
        drace_write(&rhs[k][j][i][0], omp_get_thread_num(), 14, 853);
        rhs[k][j][i][0] = -r2; //phase id:14
        drace_write(&rhs[k][j][i][1], omp_get_thread_num(), 14, 854);
        rhs[k][j][i][1] = r1; //phase id:14
        drace_read(&bt, omp_get_thread_num(), 14, 855);
        drace_write(&rhs[k][j][i][2], omp_get_thread_num(), 14, 855);
        rhs[k][j][i][2] = bt * (r4 - r5); //phase id:14
        drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 14, 856);
        rhs[k][j][i][3] = -t1 + t2; //phase id:14
        drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 14, 857);
        rhs[k][j][i][4] = t1 + t2; //phase id:14
      } //phase id:14
    } //phase id:14
  } //phase id:14
  if (timeron) {
    timer_stop(t_ninvr);
  }
}
void pinvr() {
  int i, j, k;
  double r1, r2, r3, r4, r5, t1, t2;
  if (timeron) {
    timer_start(t_pinvr);
  }
#pragma omp parallel for default(shared) private(i, j, k, r1, r2, r3, r4, r5,  \
                                                     t1, t2)
  for (k = 1; k <= nz2; k++) { //phase id:16
    for (j = 1; j <= ny2; j++) { //phase id:16
      for (i = 1; i <= nx2; i++) { //phase id:16
        drace_read(&rhs[k][j][i][0], omp_get_thread_num(), 16, 876);
        r1 = rhs[k][j][i][0]; //phase id:16
        drace_read(&rhs[k][j][i][1], omp_get_thread_num(), 16, 877);
        r2 = rhs[k][j][i][1]; //phase id:16
        drace_read(&rhs[k][j][i][2], omp_get_thread_num(), 16, 878);
        r3 = rhs[k][j][i][2]; //phase id:16
        drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 16, 879);
        r4 = rhs[k][j][i][3]; //phase id:16
        drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 16, 880);
        r5 = rhs[k][j][i][4]; //phase id:16
        drace_read(&bt, omp_get_thread_num(), 16, 881);
        t1 = bt * r1; //phase id:16
        t2 = 0.5 * (r4 + r5); //phase id:16
        drace_read(&bt, omp_get_thread_num(), 16, 883);
        drace_write(&rhs[k][j][i][0], omp_get_thread_num(), 16, 883);
        rhs[k][j][i][0] = bt * (r4 - r5); //phase id:16
        drace_write(&rhs[k][j][i][1], omp_get_thread_num(), 16, 884);
        rhs[k][j][i][1] = -r3; //phase id:16
        drace_write(&rhs[k][j][i][2], omp_get_thread_num(), 16, 885);
        rhs[k][j][i][2] = r2; //phase id:16
        drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 16, 886);
        rhs[k][j][i][3] = -t1 + t2; //phase id:16
        drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 16, 887);
        rhs[k][j][i][4] = t1 + t2; //phase id:16
      } //phase id:16
    } //phase id:16
  } //phase id:16
  if (timeron) {
    timer_stop(t_pinvr);
  }
}
#include <math.h>
void compute_rhs() {
  int i, j, k, m;
  double aux, rho_inv, uijk, up1, um1, vijk, vp1, vm1, wijk, wp1, wm1;
  if (timeron) {
    timer_start(t_rhs);
  }
#pragma omp parallel default(shared) private(i, j, k, m, rho_inv, aux, uijk,   \
                                                 up1, um1, vijk, vp1, vm1,     \
                                                 wijk, wp1, wm1)
  { //phase id:7
#pragma omp for schedule(static) nowait
    for (k = 0; k <= grid_points[2] - 1; k++) { //phase id:7
      for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:7
        for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:7
          drace_read(&u[k][j][i][0], omp_get_thread_num(), 7, 910);
          rho_inv = 1.0 / u[k][j][i][0]; //phase id:7
          drace_write(&rho_i[k][j][i], omp_get_thread_num(), 7, 911);
          rho_i[k][j][i] = rho_inv; //phase id:7
          drace_read(&u[k][j][i][1], omp_get_thread_num(), 7, 912);
          drace_write(&us[k][j][i], omp_get_thread_num(), 7, 912);
          us[k][j][i] = u[k][j][i][1] * rho_inv; //phase id:7
          drace_read(&u[k][j][i][2], omp_get_thread_num(), 7, 913);
          drace_write(&vs[k][j][i], omp_get_thread_num(), 7, 913);
          vs[k][j][i] = u[k][j][i][2] * rho_inv; //phase id:7
          drace_read(&u[k][j][i][3], omp_get_thread_num(), 7, 914);
          drace_write(&ws[k][j][i], omp_get_thread_num(), 7, 914);
          ws[k][j][i] = u[k][j][i][3] * rho_inv; //phase id:7
          drace_read(&u[k][j][i][1], omp_get_thread_num(), 7, 917);
          drace_read(&u[k][j][i][2], omp_get_thread_num(), 7, 917);
          drace_read(&u[k][j][i][3], omp_get_thread_num(), 7, 918);
          drace_write(&square[k][j][i], omp_get_thread_num(), 7, 915);
          square[k][j][i] = //phase id:7
              0.5 * //phase id:7
              (u[k][j][i][1] * u[k][j][i][1] + u[k][j][i][2] * u[k][j][i][2] + //phase id:7
               u[k][j][i][3] * u[k][j][i][3]) * //phase id:7
              rho_inv; //phase id:7
          drace_read(&square[k][j][i], omp_get_thread_num(), 7, 920);
          drace_write(&qs[k][j][i], omp_get_thread_num(), 7, 920);
          qs[k][j][i] = square[k][j][i] * rho_inv; //phase id:7
          drace_read(&c1c2, omp_get_thread_num(), 7, 921);
          drace_read(&u[k][j][i][4], omp_get_thread_num(), 7, 921);
          drace_read(&square[k][j][i], omp_get_thread_num(), 7, 921);
          aux = c1c2 * rho_inv * (u[k][j][i][4] - square[k][j][i]); //phase id:7
          drace_write(&speed[k][j][i], omp_get_thread_num(), 7, 922);
          speed[k][j][i] = sqrt(aux); //phase id:7
        } //phase id:7
      } //phase id:7
    } //phase id:7
#pragma omp for schedule(static)
    for (k = 0; k <= nz2 + 1; k++) { //phase id:8
      for (j = 0; j <= ny2 + 1; j++) { //phase id:8
        for (i = 0; i <= nx2 + 1; i++) { //phase id:8
          for (m = 0; m < 5; m++) { //phase id:8
            drace_read(&forcing[k][j][i][m], omp_get_thread_num(), 8, 931);
            drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 8, 931);
            rhs[k][j][i][m] = forcing[k][j][i][m]; //phase id:8
          } //phase id:8
        } //phase id:8
      } //phase id:8
    } //phase id:8
#pragma omp master
    if (timeron) { //phase id:8
      timer_start(t_rhsx); //phase id:8
    } //phase id:8
#pragma omp for schedule(static) nowait
    for (k = 1; k <= nz2; k++) { //phase id:8
      for (j = 1; j <= ny2; j++) { //phase id:8
        for (i = 1; i <= nx2; i++) { //phase id:8
          drace_read(&us[k][j][i], omp_get_thread_num(), 8, 944);
          uijk = us[k][j][i]; //phase id:8
          drace_read(&us[k][j][i + 1], omp_get_thread_num(), 8, 945);
          up1 = us[k][j][i + 1]; //phase id:8
          drace_read(&us[k][j][i - 1], omp_get_thread_num(), 8, 946);
          um1 = us[k][j][i - 1]; //phase id:8
          drace_read(&rhs[k][j][i][0], omp_get_thread_num(), 8, 947);
          drace_read(&dx1tx1, omp_get_thread_num(), 8, 948);
          drace_read(&u[k][j][i + 1][0], omp_get_thread_num(), 8, 948);
          drace_read(&u[k][j][i][0], omp_get_thread_num(), 8, 948);
          drace_read(&u[k][j][i - 1][0], omp_get_thread_num(), 8, 949);
          drace_read(&tx2, omp_get_thread_num(), 8, 950);
          drace_read(&u[k][j][i + 1][1], omp_get_thread_num(), 8, 950);
          drace_read(&u[k][j][i - 1][1], omp_get_thread_num(), 8, 950);
          drace_write(&rhs[k][j][i][0], omp_get_thread_num(), 8, 947);
          rhs[k][j][i][0] = rhs[k][j][i][0] + //phase id:8
                            dx1tx1 * (u[k][j][i + 1][0] - 2.0 * u[k][j][i][0] + //phase id:8
                                      u[k][j][i - 1][0]) - //phase id:8
                            tx2 * (u[k][j][i + 1][1] - u[k][j][i - 1][1]); //phase id:8
          drace_read(&rhs[k][j][i][1], omp_get_thread_num(), 8, 952);
          drace_read(&dx2tx1, omp_get_thread_num(), 8, 953);
          drace_read(&u[k][j][i + 1][1], omp_get_thread_num(), 8, 953);
          drace_read(&u[k][j][i][1], omp_get_thread_num(), 8, 953);
          drace_read(&u[k][j][i - 1][1], omp_get_thread_num(), 8, 954);
          drace_read(&xxcon2, omp_get_thread_num(), 8, 955);
          drace_read(&con43, omp_get_thread_num(), 8, 955);
          drace_read(&tx2, omp_get_thread_num(), 8, 956);
          drace_read(&u[k][j][i + 1][1], omp_get_thread_num(), 8, 956);
          drace_read(&u[k][j][i - 1][1], omp_get_thread_num(), 8, 956);
          drace_read(&u[k][j][i + 1][4], omp_get_thread_num(), 8, 957);
          drace_read(&square[k][j][i + 1], omp_get_thread_num(), 8, 957);
          drace_read(&u[k][j][i - 1][4], omp_get_thread_num(), 8, 958);
          drace_read(&square[k][j][i - 1], omp_get_thread_num(), 8, 958);
          drace_read(&c2, omp_get_thread_num(), 8, 959);
          drace_write(&rhs[k][j][i][1], omp_get_thread_num(), 8, 951);
          rhs[k][j][i][1] = //phase id:8
              rhs[k][j][i][1] + //phase id:8
              dx2tx1 * (u[k][j][i + 1][1] - 2.0 * u[k][j][i][1] + //phase id:8
                        u[k][j][i - 1][1]) + //phase id:8
              xxcon2 * con43 * (up1 - 2.0 * uijk + um1) - //phase id:8
              tx2 * (u[k][j][i + 1][1] * up1 - u[k][j][i - 1][1] * um1 + //phase id:8
                     (u[k][j][i + 1][4] - square[k][j][i + 1] - //phase id:8
                      u[k][j][i - 1][4] + square[k][j][i - 1]) * //phase id:8
                         c2); //phase id:8
          drace_read(&rhs[k][j][i][2], omp_get_thread_num(), 8, 961);
          drace_read(&u[k][j][i + 1][2], omp_get_thread_num(), 8, 962);
          drace_read(&u[k][j][i][2], omp_get_thread_num(), 8, 962);
          drace_read(&u[k][j][i - 1][2], omp_get_thread_num(), 8, 963);
          drace_read(&vs[k][j][i + 1], omp_get_thread_num(), 8, 964);
          drace_read(&vs[k][j][i], omp_get_thread_num(), 8, 964);
          drace_read(&vs[k][j][i - 1], omp_get_thread_num(), 8, 964);
          drace_read(&u[k][j][i + 1][2], omp_get_thread_num(), 8, 965);
          drace_read(&u[k][j][i - 1][2], omp_get_thread_num(), 8, 965);
          drace_write(&rhs[k][j][i][2], omp_get_thread_num(), 8, 960);
          rhs[k][j][i][2] = //phase id:8
              rhs[k][j][i][2] + //phase id:8
              dx3tx1 * (u[k][j][i + 1][2] - 2.0 * u[k][j][i][2] + //phase id:8
                        u[k][j][i - 1][2]) + //phase id:8
              xxcon2 * (vs[k][j][i + 1] - 2.0 * vs[k][j][i] + vs[k][j][i - 1]) - //phase id:8
              tx2 * (u[k][j][i + 1][2] * up1 - u[k][j][i - 1][2] * um1); //phase id:8
          drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 8, 967);
          drace_read(&u[k][j][i + 1][3], omp_get_thread_num(), 8, 968);
          drace_read(&u[k][j][i][3], omp_get_thread_num(), 8, 968);
          drace_read(&u[k][j][i - 1][3], omp_get_thread_num(), 8, 969);
          drace_read(&ws[k][j][i + 1], omp_get_thread_num(), 8, 970);
          drace_read(&ws[k][j][i], omp_get_thread_num(), 8, 970);
          drace_read(&ws[k][j][i - 1], omp_get_thread_num(), 8, 970);
          drace_read(&u[k][j][i + 1][3], omp_get_thread_num(), 8, 971);
          drace_read(&u[k][j][i - 1][3], omp_get_thread_num(), 8, 971);
          drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 8, 966);
          rhs[k][j][i][3] = //phase id:8
              rhs[k][j][i][3] + //phase id:8
              dx4tx1 * (u[k][j][i + 1][3] - 2.0 * u[k][j][i][3] + //phase id:8
                        u[k][j][i - 1][3]) + //phase id:8
              xxcon2 * (ws[k][j][i + 1] - 2.0 * ws[k][j][i] + ws[k][j][i - 1]) - //phase id:8
              tx2 * (u[k][j][i + 1][3] * up1 - u[k][j][i - 1][3] * um1); //phase id:8
          drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 8, 973);
          drace_read(&u[k][j][i + 1][4], omp_get_thread_num(), 8, 974);
          drace_read(&u[k][j][i][4], omp_get_thread_num(), 8, 974);
          drace_read(&u[k][j][i - 1][4], omp_get_thread_num(), 8, 975);
          drace_read(&qs[k][j][i + 1], omp_get_thread_num(), 8, 976);
          drace_read(&qs[k][j][i], omp_get_thread_num(), 8, 976);
          drace_read(&qs[k][j][i - 1], omp_get_thread_num(), 8, 976);
          drace_read(&u[k][j][i + 1][4], omp_get_thread_num(), 8, 978);
          drace_read(&rho_i[k][j][i + 1], omp_get_thread_num(), 8, 978);
          drace_read(&u[k][j][i][4], omp_get_thread_num(), 8, 979);
          drace_read(&rho_i[k][j][i], omp_get_thread_num(), 8, 979);
          drace_read(&u[k][j][i - 1][4], omp_get_thread_num(), 8, 980);
          drace_read(&rho_i[k][j][i - 1], omp_get_thread_num(), 8, 980);
          drace_read(&u[k][j][i + 1][4], omp_get_thread_num(), 8, 981);
          drace_read(&square[k][j][i + 1], omp_get_thread_num(), 8, 981);
          drace_read(&u[k][j][i - 1][4], omp_get_thread_num(), 8, 982);
          drace_read(&square[k][j][i - 1], omp_get_thread_num(), 8, 982);
          drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 8, 972);
          rhs[k][j][i][4] = //phase id:8
              rhs[k][j][i][4] + //phase id:8
              dx5tx1 * (u[k][j][i + 1][4] - 2.0 * u[k][j][i][4] + //phase id:8
                        u[k][j][i - 1][4]) + //phase id:8
              xxcon3 * (qs[k][j][i + 1] - 2.0 * qs[k][j][i] + qs[k][j][i - 1]) + //phase id:8
              xxcon4 * (up1 * up1 - 2.0 * uijk * uijk + um1 * um1) + //phase id:8
              xxcon5 * (u[k][j][i + 1][4] * rho_i[k][j][i + 1] - //phase id:8
                        2.0 * u[k][j][i][4] * rho_i[k][j][i] + //phase id:8
                        u[k][j][i - 1][4] * rho_i[k][j][i - 1]) - //phase id:8
              tx2 * ((c1 * u[k][j][i + 1][4] - c2 * square[k][j][i + 1]) * up1 - //phase id:8
                     (c1 * u[k][j][i - 1][4] - c2 * square[k][j][i - 1]) * um1); //phase id:8
        } //phase id:8
      } //phase id:8
      for (j = 1; j <= ny2; j++) { //phase id:8
        i = 1; //phase id:8
        for (m = 0; m < 5; m++) { //phase id:8
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 8, 988);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 8, 988);
          drace_read(&u[k][j][i + 1][m], omp_get_thread_num(), 8, 989);
          drace_read(&u[k][j][i + 2][m], omp_get_thread_num(), 8, 990);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 8, 988);
          rhs[k][j][i][m] = rhs[k][j][i][m] - dssp * (5.0 * u[k][j][i][m] - //phase id:8
                                                      4.0 * u[k][j][i + 1][m] + //phase id:8
                                                      u[k][j][i + 2][m]); //phase id:8
        } //phase id:8
        i = 2; //phase id:8
        for (m = 0; m < 5; m++) { //phase id:8
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 8, 995);
          drace_read(&u[k][j][i - 1][m], omp_get_thread_num(), 8, 996);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 8, 996);
          drace_read(&u[k][j][i + 1][m], omp_get_thread_num(), 8, 997);
          drace_read(&u[k][j][i + 2][m], omp_get_thread_num(), 8, 997);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 8, 994);
          rhs[k][j][i][m] = //phase id:8
              rhs[k][j][i][m] - //phase id:8
              dssp * (-4.0 * u[k][j][i - 1][m] + 6.0 * u[k][j][i][m] - //phase id:8
                      4.0 * u[k][j][i + 1][m] + u[k][j][i + 2][m]); //phase id:8
        } //phase id:8
      } //phase id:8
      for (j = 1; j <= ny2; j++) { //phase id:8
        for (i = 3; i <= nx2 - 2; i++) { //phase id:8
          for (m = 0; m < 5; m++) { //phase id:8
            drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 8, 1004);
            drace_read(&u[k][j][i - 2][m], omp_get_thread_num(), 8, 1005);
            drace_read(&u[k][j][i - 1][m], omp_get_thread_num(), 8, 1005);
            drace_read(&u[k][j][i][m], omp_get_thread_num(), 8, 1006);
            drace_read(&u[k][j][i + 1][m], omp_get_thread_num(), 8, 1006);
            drace_read(&u[k][j][i + 2][m], omp_get_thread_num(), 8, 1007);
            drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 8, 1003);
            rhs[k][j][i][m] = //phase id:8
                rhs[k][j][i][m] - //phase id:8
                dssp * (u[k][j][i - 2][m] - 4.0 * u[k][j][i - 1][m] + //phase id:8
                        6.0 * u[k][j][i][m] - 4.0 * u[k][j][i + 1][m] + //phase id:8
                        u[k][j][i + 2][m]); //phase id:8
          } //phase id:8
        } //phase id:8
      } //phase id:8
      for (j = 1; j <= ny2; j++) { //phase id:8
        drace_read(&nx2, omp_get_thread_num(), 8, 1012);
        i = nx2 - 1; //phase id:8
        for (m = 0; m < 5; m++) { //phase id:8
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 8, 1015);
          drace_read(&u[k][j][i - 2][m], omp_get_thread_num(), 8, 1016);
          drace_read(&u[k][j][i - 1][m], omp_get_thread_num(), 8, 1016);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 8, 1017);
          drace_read(&u[k][j][i + 1][m], omp_get_thread_num(), 8, 1017);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 8, 1014);
          rhs[k][j][i][m] = //phase id:8
              rhs[k][j][i][m] - //phase id:8
              dssp * (u[k][j][i - 2][m] - 4.0 * u[k][j][i - 1][m] + //phase id:8
                      6.0 * u[k][j][i][m] - 4.0 * u[k][j][i + 1][m]); //phase id:8
        } //phase id:8
        drace_read(&nx2, omp_get_thread_num(), 8, 1019);
        i = nx2; //phase id:8
        for (m = 0; m < 5; m++) { //phase id:8
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 8, 1021);
          drace_read(&u[k][j][i - 2][m], omp_get_thread_num(), 8, 1021);
          drace_read(&u[k][j][i - 1][m], omp_get_thread_num(), 8, 1022);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 8, 1023);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 8, 1021);
          rhs[k][j][i][m] = rhs[k][j][i][m] - dssp * (u[k][j][i - 2][m] - //phase id:8
                                                      4.0 * u[k][j][i - 1][m] + //phase id:8
                                                      5.0 * u[k][j][i][m]); //phase id:8
        } //phase id:8
      } //phase id:8
    } //phase id:8
#pragma omp master
    { //phase id:8
      if (timeron) { //phase id:8
        timer_stop(t_rhsx); //phase id:8
      } //phase id:8
      if (timeron) { //phase id:8
        timer_start(t_rhsy); //phase id:8
      } //phase id:8
    } //phase id:8
#pragma omp for schedule(static)
    for (k = 1; k <= nz2; k++) { //phase id:9
      for (j = 1; j <= ny2; j++) { //phase id:9
        for (i = 1; i <= nx2; i++) { //phase id:9
          drace_read(&vs[k][j][i], omp_get_thread_num(), 9, 1040);
          vijk = vs[k][j][i]; //phase id:9
          drace_read(&vs[k][j + 1][i], omp_get_thread_num(), 9, 1041);
          vp1 = vs[k][j + 1][i]; //phase id:9
          drace_read(&vs[k][j - 1][i], omp_get_thread_num(), 9, 1042);
          vm1 = vs[k][j - 1][i]; //phase id:9
          drace_read(&rhs[k][j][i][0], omp_get_thread_num(), 9, 1043);
          drace_read(&u[k][j + 1][i][0], omp_get_thread_num(), 9, 1044);
          drace_read(&u[k][j][i][0], omp_get_thread_num(), 9, 1044);
          drace_read(&u[k][j - 1][i][0], omp_get_thread_num(), 9, 1045);
          drace_read(&u[k][j + 1][i][2], omp_get_thread_num(), 9, 1046);
          drace_read(&u[k][j - 1][i][2], omp_get_thread_num(), 9, 1046);
          drace_write(&rhs[k][j][i][0], omp_get_thread_num(), 9, 1043);
          rhs[k][j][i][0] = rhs[k][j][i][0] + //phase id:9
                            dy1ty1 * (u[k][j + 1][i][0] - 2.0 * u[k][j][i][0] + //phase id:9
                                      u[k][j - 1][i][0]) - //phase id:9
                            ty2 * (u[k][j + 1][i][2] - u[k][j - 1][i][2]); //phase id:9
          drace_read(&rhs[k][j][i][1], omp_get_thread_num(), 9, 1048);
          drace_read(&u[k][j + 1][i][1], omp_get_thread_num(), 9, 1049);
          drace_read(&u[k][j][i][1], omp_get_thread_num(), 9, 1049);
          drace_read(&u[k][j - 1][i][1], omp_get_thread_num(), 9, 1050);
          drace_read(&us[k][j + 1][i], omp_get_thread_num(), 9, 1051);
          drace_read(&us[k][j][i], omp_get_thread_num(), 9, 1051);
          drace_read(&us[k][j - 1][i], omp_get_thread_num(), 9, 1051);
          drace_read(&u[k][j + 1][i][1], omp_get_thread_num(), 9, 1052);
          drace_read(&u[k][j - 1][i][1], omp_get_thread_num(), 9, 1052);
          drace_write(&rhs[k][j][i][1], omp_get_thread_num(), 9, 1047);
          rhs[k][j][i][1] = //phase id:9
              rhs[k][j][i][1] + //phase id:9
              dy2ty1 * (u[k][j + 1][i][1] - 2.0 * u[k][j][i][1] + //phase id:9
                        u[k][j - 1][i][1]) + //phase id:9
              yycon2 * (us[k][j + 1][i] - 2.0 * us[k][j][i] + us[k][j - 1][i]) - //phase id:9
              ty2 * (u[k][j + 1][i][1] * vp1 - u[k][j - 1][i][1] * vm1); //phase id:9
          drace_read(&rhs[k][j][i][2], omp_get_thread_num(), 9, 1054);
          drace_read(&u[k][j + 1][i][2], omp_get_thread_num(), 9, 1055);
          drace_read(&u[k][j][i][2], omp_get_thread_num(), 9, 1055);
          drace_read(&u[k][j - 1][i][2], omp_get_thread_num(), 9, 1056);
          drace_read(&u[k][j + 1][i][2], omp_get_thread_num(), 9, 1058);
          drace_read(&u[k][j - 1][i][2], omp_get_thread_num(), 9, 1058);
          drace_read(&u[k][j + 1][i][4], omp_get_thread_num(), 9, 1059);
          drace_read(&square[k][j + 1][i], omp_get_thread_num(), 9, 1059);
          drace_read(&u[k][j - 1][i][4], omp_get_thread_num(), 9, 1060);
          drace_read(&square[k][j - 1][i], omp_get_thread_num(), 9, 1060);
          drace_write(&rhs[k][j][i][2], omp_get_thread_num(), 9, 1053);
          rhs[k][j][i][2] = //phase id:9
              rhs[k][j][i][2] + //phase id:9
              dy3ty1 * (u[k][j + 1][i][2] - 2.0 * u[k][j][i][2] + //phase id:9
                        u[k][j - 1][i][2]) + //phase id:9
              yycon2 * con43 * (vp1 - 2.0 * vijk + vm1) - //phase id:9
              ty2 * (u[k][j + 1][i][2] * vp1 - u[k][j - 1][i][2] * vm1 + //phase id:9
                     (u[k][j + 1][i][4] - square[k][j + 1][i] - //phase id:9
                      u[k][j - 1][i][4] + square[k][j - 1][i]) * //phase id:9
                         c2); //phase id:9
          drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 9, 1063);
          drace_read(&u[k][j + 1][i][3], omp_get_thread_num(), 9, 1064);
          drace_read(&u[k][j][i][3], omp_get_thread_num(), 9, 1064);
          drace_read(&u[k][j - 1][i][3], omp_get_thread_num(), 9, 1065);
          drace_read(&ws[k][j + 1][i], omp_get_thread_num(), 9, 1066);
          drace_read(&ws[k][j][i], omp_get_thread_num(), 9, 1066);
          drace_read(&ws[k][j - 1][i], omp_get_thread_num(), 9, 1066);
          drace_read(&u[k][j + 1][i][3], omp_get_thread_num(), 9, 1067);
          drace_read(&u[k][j - 1][i][3], omp_get_thread_num(), 9, 1067);
          drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 9, 1062);
          rhs[k][j][i][3] = //phase id:9
              rhs[k][j][i][3] + //phase id:9
              dy4ty1 * (u[k][j + 1][i][3] - 2.0 * u[k][j][i][3] + //phase id:9
                        u[k][j - 1][i][3]) + //phase id:9
              yycon2 * (ws[k][j + 1][i] - 2.0 * ws[k][j][i] + ws[k][j - 1][i]) - //phase id:9
              ty2 * (u[k][j + 1][i][3] * vp1 - u[k][j - 1][i][3] * vm1); //phase id:9
          drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 9, 1069);
          drace_read(&u[k][j + 1][i][4], omp_get_thread_num(), 9, 1070);
          drace_read(&u[k][j][i][4], omp_get_thread_num(), 9, 1070);
          drace_read(&u[k][j - 1][i][4], omp_get_thread_num(), 9, 1071);
          drace_read(&qs[k][j + 1][i], omp_get_thread_num(), 9, 1072);
          drace_read(&qs[k][j][i], omp_get_thread_num(), 9, 1072);
          drace_read(&qs[k][j - 1][i], omp_get_thread_num(), 9, 1072);
          drace_read(&u[k][j + 1][i][4], omp_get_thread_num(), 9, 1074);
          drace_read(&rho_i[k][j + 1][i], omp_get_thread_num(), 9, 1074);
          drace_read(&u[k][j][i][4], omp_get_thread_num(), 9, 1075);
          drace_read(&rho_i[k][j][i], omp_get_thread_num(), 9, 1075);
          drace_read(&u[k][j - 1][i][4], omp_get_thread_num(), 9, 1076);
          drace_read(&rho_i[k][j - 1][i], omp_get_thread_num(), 9, 1076);
          drace_read(&u[k][j + 1][i][4], omp_get_thread_num(), 9, 1077);
          drace_read(&square[k][j + 1][i], omp_get_thread_num(), 9, 1077);
          drace_read(&u[k][j - 1][i][4], omp_get_thread_num(), 9, 1078);
          drace_read(&square[k][j - 1][i], omp_get_thread_num(), 9, 1078);
          drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 9, 1068);
          rhs[k][j][i][4] = //phase id:9
              rhs[k][j][i][4] + //phase id:9
              dy5ty1 * (u[k][j + 1][i][4] - 2.0 * u[k][j][i][4] + //phase id:9
                        u[k][j - 1][i][4]) + //phase id:9
              yycon3 * (qs[k][j + 1][i] - 2.0 * qs[k][j][i] + qs[k][j - 1][i]) + //phase id:9
              yycon4 * (vp1 * vp1 - 2.0 * vijk * vijk + vm1 * vm1) + //phase id:9
              yycon5 * (u[k][j + 1][i][4] * rho_i[k][j + 1][i] - //phase id:9
                        2.0 * u[k][j][i][4] * rho_i[k][j][i] + //phase id:9
                        u[k][j - 1][i][4] * rho_i[k][j - 1][i]) - //phase id:9
              ty2 * ((c1 * u[k][j + 1][i][4] - c2 * square[k][j + 1][i]) * vp1 - //phase id:9
                     (c1 * u[k][j - 1][i][4] - c2 * square[k][j - 1][i]) * vm1); //phase id:9
        } //phase id:9
      } //phase id:9
      j = 1; //phase id:9
      for (i = 1; i <= nx2; i++) { //phase id:9
        for (m = 0; m < 5; m++) { //phase id:9
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1084);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 9, 1084);
          drace_read(&u[k][j + 1][i][m], omp_get_thread_num(), 9, 1085);
          drace_read(&u[k][j + 2][i][m], omp_get_thread_num(), 9, 1086);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1084);
          rhs[k][j][i][m] = rhs[k][j][i][m] - dssp * (5.0 * u[k][j][i][m] - //phase id:9
                                                      4.0 * u[k][j + 1][i][m] + //phase id:9
                                                      u[k][j + 2][i][m]); //phase id:9
        } //phase id:9
      } //phase id:9
      j = 2; //phase id:9
      for (i = 1; i <= nx2; i++) { //phase id:9
        for (m = 0; m < 5; m++) { //phase id:9
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1093);
          drace_read(&u[k][j - 1][i][m], omp_get_thread_num(), 9, 1094);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 9, 1094);
          drace_read(&u[k][j + 1][i][m], omp_get_thread_num(), 9, 1095);
          drace_read(&u[k][j + 2][i][m], omp_get_thread_num(), 9, 1095);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1092);
          rhs[k][j][i][m] = //phase id:9
              rhs[k][j][i][m] - //phase id:9
              dssp * (-4.0 * u[k][j - 1][i][m] + 6.0 * u[k][j][i][m] - //phase id:9
                      4.0 * u[k][j + 1][i][m] + u[k][j + 2][i][m]); //phase id:9
        } //phase id:9
      } //phase id:9
      for (j = 3; j <= ny2 - 2; j++) { //phase id:9
        for (i = 1; i <= nx2; i++) { //phase id:9
          for (m = 0; m < 5; m++) { //phase id:9
            drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1102);
            drace_read(&u[k][j - 2][i][m], omp_get_thread_num(), 9, 1103);
            drace_read(&u[k][j - 1][i][m], omp_get_thread_num(), 9, 1103);
            drace_read(&u[k][j][i][m], omp_get_thread_num(), 9, 1104);
            drace_read(&u[k][j + 1][i][m], omp_get_thread_num(), 9, 1104);
            drace_read(&u[k][j + 2][i][m], omp_get_thread_num(), 9, 1105);
            drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1101);
            rhs[k][j][i][m] = //phase id:9
                rhs[k][j][i][m] - //phase id:9
                dssp * (u[k][j - 2][i][m] - 4.0 * u[k][j - 1][i][m] + //phase id:9
                        6.0 * u[k][j][i][m] - 4.0 * u[k][j + 1][i][m] + //phase id:9
                        u[k][j + 2][i][m]); //phase id:9
          } //phase id:9
        } //phase id:9
      } //phase id:9
      drace_read(&ny2, omp_get_thread_num(), 9, 1109);
      j = ny2 - 1; //phase id:9
      for (i = 1; i <= nx2; i++) { //phase id:9
        for (m = 0; m < 5; m++) { //phase id:9
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1113);
          drace_read(&u[k][j - 2][i][m], omp_get_thread_num(), 9, 1114);
          drace_read(&u[k][j - 1][i][m], omp_get_thread_num(), 9, 1114);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 9, 1115);
          drace_read(&u[k][j + 1][i][m], omp_get_thread_num(), 9, 1115);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1112);
          rhs[k][j][i][m] = //phase id:9
              rhs[k][j][i][m] - //phase id:9
              dssp * (u[k][j - 2][i][m] - 4.0 * u[k][j - 1][i][m] + //phase id:9
                      6.0 * u[k][j][i][m] - 4.0 * u[k][j + 1][i][m]); //phase id:9
        } //phase id:9
      } //phase id:9
      drace_read(&ny2, omp_get_thread_num(), 9, 1118);
      j = ny2; //phase id:9
      for (i = 1; i <= nx2; i++) { //phase id:9
        for (m = 0; m < 5; m++) { //phase id:9
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1121);
          drace_read(&u[k][j - 2][i][m], omp_get_thread_num(), 9, 1121);
          drace_read(&u[k][j - 1][i][m], omp_get_thread_num(), 9, 1122);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 9, 1123);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 9, 1121);
          rhs[k][j][i][m] = rhs[k][j][i][m] - dssp * (u[k][j - 2][i][m] - //phase id:9
                                                      4.0 * u[k][j - 1][i][m] + //phase id:9
                                                      5.0 * u[k][j][i][m]); //phase id:9
        } //phase id:9
      } //phase id:9
    } //phase id:9
#pragma omp master
    { //phase id:9
      if (timeron) { //phase id:9
        timer_stop(t_rhsy); //phase id:9
      } //phase id:9
      if (timeron) { //phase id:9
        timer_start(t_rhsz); //phase id:9
      } //phase id:9
    } //phase id:9
#pragma omp for schedule(static)
    for (k = 1; k <= grid_points[2] - 2; k++) { //phase id:10
      for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:10
        for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:10
          drace_read(&ws[k][j][i], omp_get_thread_num(), 10, 1140);
          wijk = ws[k][j][i]; //phase id:10
          drace_read(&ws[k + 1][j][i], omp_get_thread_num(), 10, 1141);
          wp1 = ws[k + 1][j][i]; //phase id:10
          drace_read(&ws[k - 1][j][i], omp_get_thread_num(), 10, 1142);
          wm1 = ws[k - 1][j][i]; //phase id:10
          drace_read(&rhs[k][j][i][0], omp_get_thread_num(), 10, 1143);
          drace_read(&u[k + 1][j][i][0], omp_get_thread_num(), 10, 1144);
          drace_read(&u[k][j][i][0], omp_get_thread_num(), 10, 1144);
          drace_read(&u[k - 1][j][i][0], omp_get_thread_num(), 10, 1145);
          drace_read(&u[k + 1][j][i][3], omp_get_thread_num(), 10, 1146);
          drace_read(&u[k - 1][j][i][3], omp_get_thread_num(), 10, 1146);
          drace_write(&rhs[k][j][i][0], omp_get_thread_num(), 10, 1143);
          rhs[k][j][i][0] = rhs[k][j][i][0] + //phase id:10
                            dz1tz1 * (u[k + 1][j][i][0] - 2.0 * u[k][j][i][0] + //phase id:10
                                      u[k - 1][j][i][0]) - //phase id:10
                            tz2 * (u[k + 1][j][i][3] - u[k - 1][j][i][3]); //phase id:10
          drace_read(&rhs[k][j][i][1], omp_get_thread_num(), 10, 1148);
          drace_read(&u[k + 1][j][i][1], omp_get_thread_num(), 10, 1149);
          drace_read(&u[k][j][i][1], omp_get_thread_num(), 10, 1149);
          drace_read(&u[k - 1][j][i][1], omp_get_thread_num(), 10, 1150);
          drace_read(&us[k + 1][j][i], omp_get_thread_num(), 10, 1151);
          drace_read(&us[k][j][i], omp_get_thread_num(), 10, 1151);
          drace_read(&us[k - 1][j][i], omp_get_thread_num(), 10, 1151);
          drace_read(&u[k + 1][j][i][1], omp_get_thread_num(), 10, 1152);
          drace_read(&u[k - 1][j][i][1], omp_get_thread_num(), 10, 1152);
          drace_write(&rhs[k][j][i][1], omp_get_thread_num(), 10, 1147);
          rhs[k][j][i][1] = //phase id:10
              rhs[k][j][i][1] + //phase id:10
              dz2tz1 * (u[k + 1][j][i][1] - 2.0 * u[k][j][i][1] + //phase id:10
                        u[k - 1][j][i][1]) + //phase id:10
              zzcon2 * (us[k + 1][j][i] - 2.0 * us[k][j][i] + us[k - 1][j][i]) - //phase id:10
              tz2 * (u[k + 1][j][i][1] * wp1 - u[k - 1][j][i][1] * wm1); //phase id:10
          drace_read(&rhs[k][j][i][2], omp_get_thread_num(), 10, 1154);
          drace_read(&u[k + 1][j][i][2], omp_get_thread_num(), 10, 1155);
          drace_read(&u[k][j][i][2], omp_get_thread_num(), 10, 1155);
          drace_read(&u[k - 1][j][i][2], omp_get_thread_num(), 10, 1156);
          drace_read(&vs[k + 1][j][i], omp_get_thread_num(), 10, 1157);
          drace_read(&vs[k][j][i], omp_get_thread_num(), 10, 1157);
          drace_read(&vs[k - 1][j][i], omp_get_thread_num(), 10, 1157);
          drace_read(&u[k + 1][j][i][2], omp_get_thread_num(), 10, 1158);
          drace_read(&u[k - 1][j][i][2], omp_get_thread_num(), 10, 1158);
          drace_write(&rhs[k][j][i][2], omp_get_thread_num(), 10, 1153);
          rhs[k][j][i][2] = //phase id:10
              rhs[k][j][i][2] + //phase id:10
              dz3tz1 * (u[k + 1][j][i][2] - 2.0 * u[k][j][i][2] + //phase id:10
                        u[k - 1][j][i][2]) + //phase id:10
              zzcon2 * (vs[k + 1][j][i] - 2.0 * vs[k][j][i] + vs[k - 1][j][i]) - //phase id:10
              tz2 * (u[k + 1][j][i][2] * wp1 - u[k - 1][j][i][2] * wm1); //phase id:10
          drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 10, 1160);
          drace_read(&u[k + 1][j][i][3], omp_get_thread_num(), 10, 1161);
          drace_read(&u[k][j][i][3], omp_get_thread_num(), 10, 1161);
          drace_read(&u[k - 1][j][i][3], omp_get_thread_num(), 10, 1162);
          drace_read(&u[k + 1][j][i][4], omp_get_thread_num(), 10, 1165);
          drace_read(&square[k + 1][j][i], omp_get_thread_num(), 10, 1165);
          drace_read(&u[k - 1][j][i][4], omp_get_thread_num(), 10, 1166);
          drace_read(&square[k - 1][j][i], omp_get_thread_num(), 10, 1166);
          drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 10, 1159);
          rhs[k][j][i][3] = //phase id:10
              rhs[k][j][i][3] + //phase id:10
              dz4tz1 * (u[k + 1][j][i][3] - 2.0 * u[k][j][i][3] + //phase id:10
                        u[k - 1][j][i][3]) + //phase id:10
              zzcon2 * con43 * (wp1 - 2.0 * wijk + wm1) - //phase id:10
              tz2 * (u[k + 1][j][i][3] * wp1 - u[k - 1][j][i][3] * wm1 + //phase id:10
                     (u[k + 1][j][i][4] - square[k + 1][j][i] - //phase id:10
                      u[k - 1][j][i][4] + square[k - 1][j][i]) * //phase id:10
                         c2); //phase id:10
          drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 10, 1169);
          drace_read(&u[k + 1][j][i][4], omp_get_thread_num(), 10, 1170);
          drace_read(&u[k][j][i][4], omp_get_thread_num(), 10, 1170);
          drace_read(&u[k - 1][j][i][4], omp_get_thread_num(), 10, 1171);
          drace_read(&qs[k + 1][j][i], omp_get_thread_num(), 10, 1172);
          drace_read(&qs[k][j][i], omp_get_thread_num(), 10, 1172);
          drace_read(&qs[k - 1][j][i], omp_get_thread_num(), 10, 1172);
          drace_read(&rho_i[k + 1][j][i], omp_get_thread_num(), 10, 1174);
          drace_read(&rho_i[k][j][i], omp_get_thread_num(), 10, 1175);
          drace_read(&rho_i[k - 1][j][i], omp_get_thread_num(), 10, 1176);
          drace_read(&square[k + 1][j][i], omp_get_thread_num(), 10, 1177);
          drace_read(&u[k - 1][j][i][4], omp_get_thread_num(), 10, 1178);
          drace_read(&square[k - 1][j][i], omp_get_thread_num(), 10, 1178);
          drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 10, 1168);
          rhs[k][j][i][4] = //phase id:10
              rhs[k][j][i][4] + //phase id:10
              dz5tz1 * (u[k + 1][j][i][4] - 2.0 * u[k][j][i][4] + //phase id:10
                        u[k - 1][j][i][4]) + //phase id:10
              zzcon3 * (qs[k + 1][j][i] - 2.0 * qs[k][j][i] + qs[k - 1][j][i]) + //phase id:10
              zzcon4 * (wp1 * wp1 - 2.0 * wijk * wijk + wm1 * wm1) + //phase id:10
              zzcon5 * (u[k + 1][j][i][4] * rho_i[k + 1][j][i] - //phase id:10
                        2.0 * u[k][j][i][4] * rho_i[k][j][i] + //phase id:10
                        u[k - 1][j][i][4] * rho_i[k - 1][j][i]) - //phase id:10
              tz2 * ((c1 * u[k + 1][j][i][4] - c2 * square[k + 1][j][i]) * wp1 - //phase id:10
                     (c1 * u[k - 1][j][i][4] - c2 * square[k - 1][j][i]) * wm1); //phase id:10
        } //phase id:10
      } //phase id:10
    } //phase id:10
    k = 1; //phase id:10
#pragma omp for schedule(static) nowait
    for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:10
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:10
        for (m = 0; m < 5; m++) { //phase id:10
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 10, 1187);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 10, 1187);
          drace_read(&u[k + 1][j][i][m], omp_get_thread_num(), 10, 1188);
          drace_read(&u[k + 2][j][i][m], omp_get_thread_num(), 10, 1189);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 10, 1187);
          rhs[k][j][i][m] = rhs[k][j][i][m] - dssp * (5.0 * u[k][j][i][m] - //phase id:10
                                                      4.0 * u[k + 1][j][i][m] + //phase id:10
                                                      u[k + 2][j][i][m]); //phase id:10
        } //phase id:10
      } //phase id:10
    } //phase id:10
    k = 2; //phase id:10
#pragma omp for schedule(static) nowait
    for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:10
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:10
        for (m = 0; m < 5; m++) { //phase id:10
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 10, 1199);
          drace_read(&u[k - 1][j][i][m], omp_get_thread_num(), 10, 1200);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 10, 1200);
          drace_read(&u[k + 1][j][i][m], omp_get_thread_num(), 10, 1201);
          drace_read(&u[k + 2][j][i][m], omp_get_thread_num(), 10, 1201);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 10, 1198);
          rhs[k][j][i][m] = //phase id:10
              rhs[k][j][i][m] - //phase id:10
              dssp * (-4.0 * u[k - 1][j][i][m] + 6.0 * u[k][j][i][m] - //phase id:10
                      4.0 * u[k + 1][j][i][m] + u[k + 2][j][i][m]); //phase id:10
        } //phase id:10
      } //phase id:10
    } //phase id:10
#pragma omp for schedule(static) nowait
    for (k = 3; k <= grid_points[2] - 4; k++) { //phase id:10
      for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:10
        for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:10
          for (m = 0; m < 5; m++) { //phase id:10
            drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 10, 1211);
            drace_read(&u[k - 2][j][i][m], omp_get_thread_num(), 10, 1212);
            drace_read(&u[k - 1][j][i][m], omp_get_thread_num(), 10, 1212);
            drace_read(&u[k][j][i][m], omp_get_thread_num(), 10, 1213);
            drace_read(&u[k + 1][j][i][m], omp_get_thread_num(), 10, 1213);
            drace_read(&u[k + 2][j][i][m], omp_get_thread_num(), 10, 1214);
            drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 10, 1210);
            drace_read(&dssp, omp_get_thread_num(), 10, 1212);
            rhs[k][j][i][m] = //phase id:10
                rhs[k][j][i][m] - //phase id:10
                dssp * (u[k - 2][j][i][m] - 4.0 * u[k - 1][j][i][m] + //phase id:10
                        6.0 * u[k][j][i][m] - 4.0 * u[k + 1][j][i][m] + //phase id:10
                        u[k + 2][j][i][m]); //phase id:10
          } //phase id:10
        } //phase id:10
      } //phase id:10
    } //phase id:10
    drace_read(&grid_points[2], omp_get_thread_num(), 10, 1219);
    k = grid_points[2] - 3; //phase id:10
#pragma omp for schedule(static) nowait
    for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:10
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:10
        for (m = 0; m < 5; m++) { //phase id:10
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 10, 1225);
          drace_read(&u[k - 2][j][i][m], omp_get_thread_num(), 10, 1226);
          drace_read(&u[k - 1][j][i][m], omp_get_thread_num(), 10, 1226);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 10, 1227);
          drace_read(&u[k + 1][j][i][m], omp_get_thread_num(), 10, 1227);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 10, 1224);
          drace_read(&dssp, omp_get_thread_num(), 10, 1226);
          rhs[k][j][i][m] = //phase id:10
              rhs[k][j][i][m] - //phase id:10
              dssp * (u[k - 2][j][i][m] - 4.0 * u[k - 1][j][i][m] + //phase id:10
                      6.0 * u[k][j][i][m] - 4.0 * u[k + 1][j][i][m]); //phase id:10
        } //phase id:10
      } //phase id:10
    } //phase id:10
    drace_read(&grid_points[2], omp_get_thread_num(), 10, 1231);
    k = grid_points[2] - 2; //phase id:10
#pragma omp for schedule(static)
    for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:11
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:11
        for (m = 0; m < 5; m++) { //phase id:11
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 11, 1236);
          drace_read(&u[k - 2][j][i][m], omp_get_thread_num(), 11, 1236);
          drace_read(&u[k - 1][j][i][m], omp_get_thread_num(), 11, 1237);
          drace_read(&u[k][j][i][m], omp_get_thread_num(), 11, 1238);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 11, 1236);
          drace_read(&dssp, omp_get_thread_num(), 11, 1236);
          rhs[k][j][i][m] = rhs[k][j][i][m] - dssp * (u[k - 2][j][i][m] - //phase id:11
                                                      4.0 * u[k - 1][j][i][m] + //phase id:11
                                                      5.0 * u[k][j][i][m]); //phase id:11
        } //phase id:11
      } //phase id:11
    } //phase id:11
#pragma omp master
    {
      drace_read(&timeron, omp_get_thread_num(), 11, 1243);
      if (timeron) { //phase id:11
        timer_stop(t_rhsz); //phase id:11
      } //phase id:11
    }
#pragma omp for schedule(static) nowait
    for (k = 1; k <= nz2; k++) { //phase id:11
      for (j = 1; j <= ny2; j++) { //phase id:11
        for (i = 1; i <= nx2; i++) { //phase id:11
          for (m = 0; m < 5; m++) { //phase id:11
            drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 11, 1251);
            drace_read(&dt, omp_get_thread_num(), 11, 1251);
            drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 11, 1251);
            rhs[k][j][i][m] = rhs[k][j][i][m] * dt; //phase id:11
          } //phase id:11
        } //phase id:11
      } //phase id:11
    } //phase id:11
  } //phase id:11
  if (timeron) {
    timer_stop(t_rhs);
  }
}
#include <math.h>
void set_constants() {
  ce[0][0] = 2.0;
  ce[0][1] = 0.0;
  ce[0][2] = 0.0;
  ce[0][3] = 4.0;
  ce[0][4] = 5.0;
  ce[0][5] = 3.0;
  ce[0][6] = 0.5;
  ce[0][7] = 0.02;
  ce[0][8] = 0.01;
  ce[0][9] = 0.03;
  ce[0][10] = 0.5;
  ce[0][11] = 0.4;
  ce[0][12] = 0.3;
  ce[1][0] = 1.0;
  ce[1][1] = 0.0;
  ce[1][2] = 0.0;
  ce[1][3] = 0.0;
  ce[1][4] = 1.0;
  ce[1][5] = 2.0;
  ce[1][6] = 3.0;
  ce[1][7] = 0.01;
  ce[1][8] = 0.03;
  ce[1][9] = 0.02;
  ce[1][10] = 0.4;
  ce[1][11] = 0.3;
  ce[1][12] = 0.5;
  ce[2][0] = 2.0;
  ce[2][1] = 2.0;
  ce[2][2] = 0.0;
  ce[2][3] = 0.0;
  ce[2][4] = 0.0;
  ce[2][5] = 2.0;
  ce[2][6] = 3.0;
  ce[2][7] = 0.04;
  ce[2][8] = 0.03;
  ce[2][9] = 0.05;
  ce[2][10] = 0.3;
  ce[2][11] = 0.5;
  ce[2][12] = 0.4;
  ce[3][0] = 2.0;
  ce[3][1] = 2.0;
  ce[3][2] = 0.0;
  ce[3][3] = 0.0;
  ce[3][4] = 0.0;
  ce[3][5] = 2.0;
  ce[3][6] = 3.0;
  ce[3][7] = 0.03;
  ce[3][8] = 0.05;
  ce[3][9] = 0.04;
  ce[3][10] = 0.2;
  ce[3][11] = 0.1;
  ce[3][12] = 0.3;
  ce[4][0] = 5.0;
  ce[4][1] = 4.0;
  ce[4][2] = 3.0;
  ce[4][3] = 2.0;
  ce[4][4] = 0.1;
  ce[4][5] = 0.4;
  ce[4][6] = 0.3;
  ce[4][7] = 0.05;
  ce[4][8] = 0.04;
  ce[4][9] = 0.03;
  ce[4][10] = 0.1;
  ce[4][11] = 0.3;
  ce[4][12] = 0.2;
  c1 = 1.4;
  c2 = 0.4;
  c3 = 0.1;
  c4 = 1.0;
  c5 = 1.4;
  bt = sqrt(0.5);
  dnxm1 = 1.0 / (double)(grid_points[0] - 1);
  dnym1 = 1.0 / (double)(grid_points[1] - 1);
  dnzm1 = 1.0 / (double)(grid_points[2] - 1);
  c1c2 = c1 * c2;
  c1c5 = c1 * c5;
  c3c4 = c3 * c4;
  c1345 = c1c5 * c3c4;
  conz1 = (1.0 - c1c5);
  tx1 = 1.0 / (dnxm1 * dnxm1);
  tx2 = 1.0 / (2.0 * dnxm1);
  tx3 = 1.0 / dnxm1;
  ty1 = 1.0 / (dnym1 * dnym1);
  ty2 = 1.0 / (2.0 * dnym1);
  ty3 = 1.0 / dnym1;
  tz1 = 1.0 / (dnzm1 * dnzm1);
  tz2 = 1.0 / (2.0 * dnzm1);
  tz3 = 1.0 / dnzm1;
  dx1 = 0.75;
  dx2 = 0.75;
  dx3 = 0.75;
  dx4 = 0.75;
  dx5 = 0.75;
  dy1 = 0.75;
  dy2 = 0.75;
  dy3 = 0.75;
  dy4 = 0.75;
  dy5 = 0.75;
  dz1 = 1.0;
  dz2 = 1.0;
  dz3 = 1.0;
  dz4 = 1.0;
  dz5 = 1.0;
  dxmax = max(dx3, dx4);
  dymax = max(dy2, dy4);
  dzmax = max(dz2, dz3);
  dssp = 0.25 * max(dx1, max(dy1, dz1));
  c4dssp = 4.0 * dssp;
  c5dssp = 5.0 * dssp;
  dttx1 = dt * tx1;
  dttx2 = dt * tx2;
  dtty1 = dt * ty1;
  dtty2 = dt * ty2;
  dttz1 = dt * tz1;
  dttz2 = dt * tz2;
  c2dttx1 = 2.0 * dttx1;
  c2dtty1 = 2.0 * dtty1;
  c2dttz1 = 2.0 * dttz1;
  dtdssp = dt * dssp;
  comz1 = dtdssp;
  comz4 = 4.0 * dtdssp;
  comz5 = 5.0 * dtdssp;
  comz6 = 6.0 * dtdssp;
  c3c4tx3 = c3c4 * tx3;
  c3c4ty3 = c3c4 * ty3;
  c3c4tz3 = c3c4 * tz3;
  dx1tx1 = dx1 * tx1;
  dx2tx1 = dx2 * tx1;
  dx3tx1 = dx3 * tx1;
  dx4tx1 = dx4 * tx1;
  dx5tx1 = dx5 * tx1;
  dy1ty1 = dy1 * ty1;
  dy2ty1 = dy2 * ty1;
  dy3ty1 = dy3 * ty1;
  dy4ty1 = dy4 * ty1;
  dy5ty1 = dy5 * ty1;
  dz1tz1 = dz1 * tz1;
  dz2tz1 = dz2 * tz1;
  dz3tz1 = dz3 * tz1;
  dz4tz1 = dz4 * tz1;
  dz5tz1 = dz5 * tz1;
  c2iv = 2.5;
  con43 = 4.0 / 3.0;
  con16 = 1.0 / 6.0;
  xxcon1 = c3c4tx3 * con43 * tx3;
  xxcon2 = c3c4tx3 * tx3;
  xxcon3 = c3c4tx3 * conz1 * tx3;
  xxcon4 = c3c4tx3 * con16 * tx3;
  xxcon5 = c3c4tx3 * c1c5 * tx3;
  yycon1 = c3c4ty3 * con43 * ty3;
  yycon2 = c3c4ty3 * ty3;
  yycon3 = c3c4ty3 * conz1 * ty3;
  yycon4 = c3c4ty3 * con16 * ty3;
  yycon5 = c3c4ty3 * c1c5 * ty3;
  zzcon1 = c3c4tz3 * con43 * tz3;
  zzcon2 = c3c4tz3 * tz3;
  zzcon3 = c3c4tz3 * conz1 * tz3;
  zzcon4 = c3c4tz3 * con16 * tz3;
  zzcon5 = c3c4tz3 * c1c5 * tz3;
}
void txinvr() {
  int i, j, k;
  double t1, t2, t3, ac, ru1, uu, vv, ww, r1, r2, r3, r4, r5, ac2inv;
  if (timeron) {
    timer_start(t_txinvr);
  }
#pragma omp parallel for default(shared) private(                              \
        i, j, k, t1, t2, t3, ac, ru1, uu, vv, ww, r1, r2, r3, r4, r5, ac2inv)
  for (k = 1; k <= nz2; k++) { //phase id:12
    for (j = 1; j <= ny2; j++) { //phase id:12
      for (i = 1; i <= nx2; i++) { //phase id:12
        drace_read(&rho_i[k][j][i], omp_get_thread_num(), 12, 1434);
        ru1 = rho_i[k][j][i]; //phase id:12
        drace_read(&us[k][j][i], omp_get_thread_num(), 12, 1435);
        uu = us[k][j][i]; //phase id:12
        drace_read(&vs[k][j][i], omp_get_thread_num(), 12, 1436);
        vv = vs[k][j][i]; //phase id:12
        drace_read(&ws[k][j][i], omp_get_thread_num(), 12, 1437);
        ww = ws[k][j][i]; //phase id:12
        drace_read(&speed[k][j][i], omp_get_thread_num(), 12, 1438);
        ac = speed[k][j][i]; //phase id:12
        ac2inv = ac * ac; //phase id:12
        drace_read(&rhs[k][j][i][0], omp_get_thread_num(), 12, 1440);
        r1 = rhs[k][j][i][0]; //phase id:12
        drace_read(&rhs[k][j][i][1], omp_get_thread_num(), 12, 1441);
        r2 = rhs[k][j][i][1]; //phase id:12
        drace_read(&rhs[k][j][i][2], omp_get_thread_num(), 12, 1442);
        r3 = rhs[k][j][i][2]; //phase id:12
        drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 12, 1443);
        r4 = rhs[k][j][i][3]; //phase id:12
        drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 12, 1444);
        r5 = rhs[k][j][i][4]; //phase id:12
        drace_read(&qs[k][j][i], omp_get_thread_num(), 12, 1446);
        drace_read(&c2, omp_get_thread_num(), 12, 1446);
        t1 = //phase id:12
            c2 / ac2inv * (qs[k][j][i] * r1 - uu * r2 - vv * r3 - ww * r4 + r5); //phase id:12
        drace_read(&bt, omp_get_thread_num(), 12, 1447);
        t2 = bt * ru1 * (uu * r1 - r2); //phase id:12
        drace_read(&bt, omp_get_thread_num(), 12, 1448);
        t3 = (bt * ru1 * ac) * t1; //phase id:12
        drace_write(&rhs[k][j][i][0], omp_get_thread_num(), 12, 1449);
        rhs[k][j][i][0] = r1 - t1; //phase id:12
        drace_write(&rhs[k][j][i][1], omp_get_thread_num(), 12, 1450);
        rhs[k][j][i][1] = -ru1 * (ww * r1 - r4); //phase id:12
        drace_write(&rhs[k][j][i][2], omp_get_thread_num(), 12, 1451);
        rhs[k][j][i][2] = ru1 * (vv * r1 - r3); //phase id:12
        drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 12, 1452);
        rhs[k][j][i][3] = -t2 + t3; //phase id:12
        drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 12, 1453);
        rhs[k][j][i][4] = t2 + t3; //phase id:12
      } //phase id:12
    } //phase id:12
  } //phase id:12
  if (timeron) {
    timer_stop(t_txinvr);
  }
}
void tzetar() {
  int i, j, k;
  double t1, t2, t3, ac, xvel, yvel, zvel, r1, r2, r3, r4, r5;
  double btuz, ac2u, uzik1;
  if (timeron) {
    timer_start(t_tzetar);
  }
#pragma omp parallel for default(shared) private(                              \
        i, j, k, t1, t2, t3, ac, xvel, yvel, zvel, r1, r2, r3, r4, r5, btuz,   \
            ac2u, uzik1)
  for (k = 1; k <= nz2; k++) { //phase id:18
    for (j = 1; j <= ny2; j++) { //phase id:18
      for (i = 1; i <= nx2; i++) { //phase id:18
        drace_read(&us[k][j][i], omp_get_thread_num(), 18, 1474);
        xvel = us[k][j][i]; //phase id:18
        drace_read(&vs[k][j][i], omp_get_thread_num(), 18, 1475);
        yvel = vs[k][j][i]; //phase id:18
        drace_read(&ws[k][j][i], omp_get_thread_num(), 18, 1476);
        zvel = ws[k][j][i]; //phase id:18
        drace_read(&speed[k][j][i], omp_get_thread_num(), 18, 1477);
        ac = speed[k][j][i]; //phase id:18
        ac2u = ac * ac; //phase id:18
        drace_read(&rhs[k][j][i][0], omp_get_thread_num(), 18, 1479);
        r1 = rhs[k][j][i][0]; //phase id:18
        drace_read(&rhs[k][j][i][1], omp_get_thread_num(), 18, 1480);
        r2 = rhs[k][j][i][1]; //phase id:18
        drace_read(&rhs[k][j][i][2], omp_get_thread_num(), 18, 1481);
        r3 = rhs[k][j][i][2]; //phase id:18
        drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 18, 1482);
        r4 = rhs[k][j][i][3]; //phase id:18
        drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 18, 1483);
        r5 = rhs[k][j][i][4]; //phase id:18
        drace_read(&u[k][j][i][0], omp_get_thread_num(), 18, 1484);
        uzik1 = u[k][j][i][0]; //phase id:18
        drace_read(&bt, omp_get_thread_num(), 18, 1485);
        btuz = bt * uzik1; //phase id:18
        t1 = btuz / ac * (r4 + r5); //phase id:18
        t2 = r3 + t1; //phase id:18
        t3 = btuz * (r4 - r5); //phase id:18
        drace_write(&rhs[k][j][i][0], omp_get_thread_num(), 18, 1489);
        rhs[k][j][i][0] = t2; //phase id:18
        drace_write(&rhs[k][j][i][1], omp_get_thread_num(), 18, 1490);
        rhs[k][j][i][1] = -uzik1 * r2 + xvel * t2; //phase id:18
        drace_write(&rhs[k][j][i][2], omp_get_thread_num(), 18, 1491);
        rhs[k][j][i][2] = uzik1 * r1 + yvel * t2; //phase id:18
        drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 18, 1492);
        rhs[k][j][i][3] = zvel * t2 + t3; //phase id:18
        drace_read(&qs[k][j][i], omp_get_thread_num(), 18, 1493);
        drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 18, 1493);
        drace_read(&c2iv, omp_get_thread_num(), 18, 1494);
        rhs[k][j][i][4] = uzik1 * (-xvel * r2 + yvel * r1) + qs[k][j][i] * t2 + //phase id:18
                          c2iv * ac2u * t1 + zvel * t3; //phase id:18
      } //phase id:18
    } //phase id:18
  } //phase id:18
  if (timeron) {
    timer_stop(t_tzetar);
  }
}
#include <math.h>
#include <stdio.h>
void verify(int no_time_steps, char *Class, logical *verified) {
  double xcrref[5], xceref[5], xcrdif[5], xcedif[5];
  double epsilon, xce[5], xcr[5], dtref = 0.0;
  int m;
  epsilon = 1.0e-08;
  error_norm(xce);
  compute_rhs();
  rhs_norm(xcr);
  for (m = 0; m < 5; m++) {
    xcr[m] = xcr[m] / dt;
  }
  *Class = 'U';
  *verified = true;
  for (m = 0; m < 5; m++) {
    xcrref[m] = 1.0;
    xceref[m] = 1.0;
  }
  if ((grid_points[0] == 12) && (grid_points[1] == 12) &&
      (grid_points[2] == 12) && (no_time_steps == 100)) {
    *Class = 'S';
    dtref = 1.5e-2;
    xcrref[0] = 2.7470315451339479e-02;
    xcrref[1] = 1.0360746705285417e-02;
    xcrref[2] = 1.6235745065095532e-02;
    xcrref[3] = 1.5840557224455615e-02;
    xcrref[4] = 3.4849040609362460e-02;
    xceref[0] = 2.7289258557377227e-05;
    xceref[1] = 1.0364446640837285e-05;
    xceref[2] = 1.6154798287166471e-05;
    xceref[3] = 1.5750704994480102e-05;
    xceref[4] = 3.4177666183390531e-05;
  } else if ((grid_points[0] == 36) && (grid_points[1] == 36) &&
             (grid_points[2] == 36) && (no_time_steps == 400)) {
    *Class = 'W';
    dtref = 1.5e-3;
    xcrref[0] = 0.1893253733584e-02;
    xcrref[1] = 0.1717075447775e-03;
    xcrref[2] = 0.2778153350936e-03;
    xcrref[3] = 0.2887475409984e-03;
    xcrref[4] = 0.3143611161242e-02;
    xceref[0] = 0.7542088599534e-04;
    xceref[1] = 0.6512852253086e-05;
    xceref[2] = 0.1049092285688e-04;
    xceref[3] = 0.1128838671535e-04;
    xceref[4] = 0.1212845639773e-03;
  } else if ((grid_points[0] == 64) && (grid_points[1] == 64) &&
             (grid_points[2] == 64) && (no_time_steps == 400)) {
    *Class = 'A';
    dtref = 1.5e-3;
    xcrref[0] = 2.4799822399300195;
    xcrref[1] = 1.1276337964368832;
    xcrref[2] = 1.5028977888770491;
    xcrref[3] = 1.4217816211695179;
    xcrref[4] = 2.1292113035138280;
    xceref[0] = 1.0900140297820550e-04;
    xceref[1] = 3.7343951769282091e-05;
    xceref[2] = 5.0092785406541633e-05;
    xceref[3] = 4.7671093939528255e-05;
    xceref[4] = 1.3621613399213001e-04;
  } else if ((grid_points[0] == 102) && (grid_points[1] == 102) &&
             (grid_points[2] == 102) && (no_time_steps == 400)) {
    *Class = 'B';
    dtref = 1.0e-3;
    xcrref[0] = 0.6903293579998e+02;
    xcrref[1] = 0.3095134488084e+02;
    xcrref[2] = 0.4103336647017e+02;
    xcrref[3] = 0.3864769009604e+02;
    xcrref[4] = 0.5643482272596e+02;
    xceref[0] = 0.9810006190188e-02;
    xceref[1] = 0.1022827905670e-02;
    xceref[2] = 0.1720597911692e-02;
    xceref[3] = 0.1694479428231e-02;
    xceref[4] = 0.1847456263981e-01;
  } else if ((grid_points[0] == 162) && (grid_points[1] == 162) &&
             (grid_points[2] == 162) && (no_time_steps == 400)) {
    *Class = 'C';
    dtref = 0.67e-3;
    xcrref[0] = 0.5881691581829e+03;
    xcrref[1] = 0.2454417603569e+03;
    xcrref[2] = 0.3293829191851e+03;
    xcrref[3] = 0.3081924971891e+03;
    xcrref[4] = 0.4597223799176e+03;
    xceref[0] = 0.2598120500183e+00;
    xceref[1] = 0.2590888922315e-01;
    xceref[2] = 0.5132886416320e-01;
    xceref[3] = 0.4806073419454e-01;
    xceref[4] = 0.5483377491301e+00;
  } else if ((grid_points[0] == 408) && (grid_points[1] == 408) &&
             (grid_points[2] == 408) && (no_time_steps == 500)) {
    *Class = 'D';
    dtref = 0.30e-3;
    xcrref[0] = 0.1044696216887e+05;
    xcrref[1] = 0.3204427762578e+04;
    xcrref[2] = 0.4648680733032e+04;
    xcrref[3] = 0.4238923283697e+04;
    xcrref[4] = 0.7588412036136e+04;
    xceref[0] = 0.5089471423669e+01;
    xceref[1] = 0.5323514855894e+00;
    xceref[2] = 0.1187051008971e+01;
    xceref[3] = 0.1083734951938e+01;
    xceref[4] = 0.1164108338568e+02;
  } else if ((grid_points[0] == 1020) && (grid_points[1] == 1020) &&
             (grid_points[2] == 1020) && (no_time_steps == 500)) {
    *Class = 'E';
    dtref = 0.10e-3;
    xcrref[0] = 0.6255387422609e+05;
    xcrref[1] = 0.1495317020012e+05;
    xcrref[2] = 0.2347595750586e+05;
    xcrref[3] = 0.2091099783534e+05;
    xcrref[4] = 0.4770412841218e+05;
    xceref[0] = 0.6742735164909e+02;
    xceref[1] = 0.5390656036938e+01;
    xceref[2] = 0.1680647196477e+02;
    xceref[3] = 0.1536963126457e+02;
    xceref[4] = 0.1575330146156e+03;
  } else {
    *verified = false;
  }
  for (m = 0; m < 5; m++) {
    xcrdif[m] = fabs((xcr[m] - xcrref[m]) / xcrref[m]);
    xcedif[m] = fabs((xce[m] - xceref[m]) / xceref[m]);
  }
  if (*Class != 'U') {
    printf(" Verification being performed for class %c\n", *Class);
    printf(" accuracy setting for epsilon = %20.13E\n", epsilon);
    *verified = (fabs(dt - dtref) <= epsilon);
    if (!(*verified)) {
      *Class = 'U';
      printf(" DT does not match the reference value of %15.8E\n", dtref);
    }
  } else {
    printf(" Unknown class\n");
  }
  if (*Class != 'U') {
    printf(" Comparison of RMS-norms of residual\n");
  } else {
    printf(" RMS-norms of residual\n");
  }
  for (m = 0; m < 5; m++) {
    if (*Class == 'U') {
      printf("          %2d%20.13E\n", m + 1, xcr[m]);
    } else if (xcrdif[m] <= epsilon) {
      printf("          %2d%20.13E%20.13E%20.13E\n", m + 1, xcr[m], xcrref[m],
             xcrdif[m]);
    } else {
      *verified = false;
      printf(" FAILURE: %2d%20.13E%20.13E%20.13E\n", m + 1, xcr[m], xcrref[m],
             xcrdif[m]);
    }
  }
  if (*Class != 'U') {
    printf(" Comparison of RMS-norms of solution error\n");
  } else {
    printf(" RMS-norms of solution error\n");
  }
  for (m = 0; m < 5; m++) {
    if (*Class == 'U') {
      printf("          %2d%20.13E\n", m + 1, xce[m]);
    } else if (xcedif[m] <= epsilon) {
      printf("          %2d%20.13E%20.13E%20.13E\n", m + 1, xce[m], xceref[m],
             xcedif[m]);
    } else {
      *verified = false;
      printf(" FAILURE: %2d%20.13E%20.13E%20.13E\n", m + 1, xce[m], xceref[m],
             xcedif[m]);
    }
  }
  if (*Class == 'U') {
    printf(" No reference values provided\n");
    printf(" No verification performed\n");
  } else if (*verified) {
    printf(" Verification Successful\n");
  } else {
    printf(" Verification failed\n");
  }
}
void x_solve() {
  int i, j, k, i1, i2, m;
  double ru1, fac1, fac2;
  if (timeron) {
    timer_start(t_xsolve);
  }
#pragma omp parallel for default(shared) private(i, j, k, i1, i2, m, ru1,      \
                                                     fac1, fac2)
  for (k = 1; k <= nz2; k++) { //phase id:13
    drace_read(&nx2, omp_get_thread_num(), 13, 1689);
    drace_read(&ny2, omp_get_thread_num(), 13, 1689);
    lhsinit(nx2 + 1, ny2); //phase id:13
    for (j = 1; j <= ny2; j++) { //phase id:13
      for (i = 0; i <= grid_points[0] - 1; i++) { //phase id:13
        drace_read(&rho_i[k][j][i], omp_get_thread_num(), 13, 1692);
        drace_read(&c3c4, omp_get_thread_num(), 13, 1692);
        ru1 = c3c4 * rho_i[k][j][i]; //phase id:13
        drace_read(&us[k][j][i], omp_get_thread_num(), 13, 1693);
        cv[i] = us[k][j][i]; //phase id:13
        rhon[i] = max(max(dx2 + con43 * ru1, dx5 + c1c5 * ru1), //phase id:13
                      max(dxmax + ru1, dx1)); //phase id:13
      } //phase id:13
      for (i = 1; i <= nx2; i++) { //phase id:13
        lhs[j][i][0] = 0.0; //phase id:13
        lhs[j][i][1] = -dttx2 * cv[i - 1] - dttx1 * rhon[i - 1]; //phase id:13
        drace_read(&c2dttx1, omp_get_thread_num(), 13, 1700);
        lhs[j][i][2] = 1.0 + c2dttx1 * rhon[i]; //phase id:13
        drace_read(&dttx2, omp_get_thread_num(), 13, 1701);
        drace_read(&dttx1, omp_get_thread_num(), 13, 1701);
        lhs[j][i][3] = dttx2 * cv[i + 1] - dttx1 * rhon[i + 1]; //phase id:13
        lhs[j][i][4] = 0.0; //phase id:13
      } //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1705);
    for (j = 1; j <= ny2; j++) { //phase id:13
      i = 1; //phase id:13
      drace_read(&comz5, omp_get_thread_num(), 13, 1707);
      lhs[j][i][2] = lhs[j][i][2] + comz5; //phase id:13
      drace_read(&comz4, omp_get_thread_num(), 13, 1708);
      lhs[j][i][3] = lhs[j][i][3] - comz4; //phase id:13
      drace_read(&comz1, omp_get_thread_num(), 13, 1709);
      lhs[j][i][4] = lhs[j][i][4] + comz1; //phase id:13
      drace_read(&comz4, omp_get_thread_num(), 13, 1710);
      lhs[j][i + 1][1] = lhs[j][i + 1][1] - comz4; //phase id:13
      drace_read(&comz6, omp_get_thread_num(), 13, 1711);
      lhs[j][i + 1][2] = lhs[j][i + 1][2] + comz6; //phase id:13
      drace_read(&comz4, omp_get_thread_num(), 13, 1712);
      lhs[j][i + 1][3] = lhs[j][i + 1][3] - comz4; //phase id:13
      drace_read(&comz1, omp_get_thread_num(), 13, 1713);
      lhs[j][i + 1][4] = lhs[j][i + 1][4] + comz1; //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1715);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1716);
      for (i = 3; i <= grid_points[0] - 4; i++) { //phase id:13
        drace_read(&comz1, omp_get_thread_num(), 13, 1717);
        lhs[j][i][0] = lhs[j][i][0] + comz1; //phase id:13
        drace_read(&comz4, omp_get_thread_num(), 13, 1718);
        lhs[j][i][1] = lhs[j][i][1] - comz4; //phase id:13
        drace_read(&comz6, omp_get_thread_num(), 13, 1719);
        lhs[j][i][2] = lhs[j][i][2] + comz6; //phase id:13
        drace_read(&comz4, omp_get_thread_num(), 13, 1720);
        lhs[j][i][3] = lhs[j][i][3] - comz4; //phase id:13
        drace_read(&comz1, omp_get_thread_num(), 13, 1721);
        lhs[j][i][4] = lhs[j][i][4] + comz1; //phase id:13
      } //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1724);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1725);
      i = grid_points[0] - 3; //phase id:13
      drace_read(&comz1, omp_get_thread_num(), 13, 1726);
      lhs[j][i][0] = lhs[j][i][0] + comz1; //phase id:13
      drace_read(&comz4, omp_get_thread_num(), 13, 1727);
      lhs[j][i][1] = lhs[j][i][1] - comz4; //phase id:13
      drace_read(&comz6, omp_get_thread_num(), 13, 1728);
      lhs[j][i][2] = lhs[j][i][2] + comz6; //phase id:13
      drace_read(&comz4, omp_get_thread_num(), 13, 1729);
      lhs[j][i][3] = lhs[j][i][3] - comz4; //phase id:13
      drace_read(&comz1, omp_get_thread_num(), 13, 1730);
      lhs[j][i + 1][0] = lhs[j][i + 1][0] + comz1; //phase id:13
      drace_read(&comz4, omp_get_thread_num(), 13, 1731);
      lhs[j][i + 1][1] = lhs[j][i + 1][1] - comz4; //phase id:13
      drace_read(&comz5, omp_get_thread_num(), 13, 1732);
      lhs[j][i + 1][2] = lhs[j][i + 1][2] + comz5; //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1734);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&nx2, omp_get_thread_num(), 13, 1735);
      for (i = 1; i <= nx2; i++) { //phase id:13
        lhsp[j][i][0] = lhs[j][i][0]; //phase id:13
        drace_read(&dttx2, omp_get_thread_num(), 13, 1737);
        drace_read(&speed[k][j][i - 1], omp_get_thread_num(), 13, 1737);
        lhsp[j][i][1] = lhs[j][i][1] - dttx2 * speed[k][j][i - 1]; //phase id:13
        lhsp[j][i][2] = lhs[j][i][2]; //phase id:13
        drace_read(&dttx2, omp_get_thread_num(), 13, 1739);
        drace_read(&speed[k][j][i + 1], omp_get_thread_num(), 13, 1739);
        lhsp[j][i][3] = lhs[j][i][3] + dttx2 * speed[k][j][i + 1]; //phase id:13
        lhsp[j][i][4] = lhs[j][i][4]; //phase id:13
        lhsm[j][i][0] = lhs[j][i][0]; //phase id:13
        drace_read(&dttx2, omp_get_thread_num(), 13, 1742);
        drace_read(&speed[k][j][i - 1], omp_get_thread_num(), 13, 1742);
        lhsm[j][i][1] = lhs[j][i][1] + dttx2 * speed[k][j][i - 1]; //phase id:13
        lhsm[j][i][2] = lhs[j][i][2]; //phase id:13
        drace_read(&dttx2, omp_get_thread_num(), 13, 1744);
        drace_read(&speed[k][j][i + 1], omp_get_thread_num(), 13, 1744);
        lhsm[j][i][3] = lhs[j][i][3] - dttx2 * speed[k][j][i + 1]; //phase id:13
        lhsm[j][i][4] = lhs[j][i][4]; //phase id:13
      } //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1748);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1749);
      for (i = 0; i <= grid_points[0] - 3; i++) { //phase id:13
        i1 = i + 1; //phase id:13
        i2 = i + 2; //phase id:13
        fac1 = 1.0 / lhs[j][i][2]; //phase id:13
        lhs[j][i][3] = fac1 * lhs[j][i][3]; //phase id:13
        lhs[j][i][4] = fac1 * lhs[j][i][4]; //phase id:13
        for (m = 0; m < 3; m++) { //phase id:13
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1756);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1756);
          rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:13
        } //phase id:13
        lhs[j][i1][2] = lhs[j][i1][2] - lhs[j][i1][1] * lhs[j][i][3]; //phase id:13
        lhs[j][i1][3] = lhs[j][i1][3] - lhs[j][i1][1] * lhs[j][i][4]; //phase id:13
        for (m = 0; m < 3; m++) { //phase id:13
          drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1761);
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1761);
          drace_write(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1761);
          rhs[k][j][i1][m] = rhs[k][j][i1][m] - lhs[j][i1][1] * rhs[k][j][i][m]; //phase id:13
        } //phase id:13
        lhs[j][i2][1] = lhs[j][i2][1] - lhs[j][i2][0] * lhs[j][i][3]; //phase id:13
        lhs[j][i2][2] = lhs[j][i2][2] - lhs[j][i2][0] * lhs[j][i][4]; //phase id:13
        for (m = 0; m < 3; m++) { //phase id:13
          drace_read(&rhs[k][j][i2][m], omp_get_thread_num(), 13, 1766);
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1766);
          drace_write(&rhs[k][j][i2][m], omp_get_thread_num(), 13, 1766);
          rhs[k][j][i2][m] = rhs[k][j][i2][m] - lhs[j][i2][0] * rhs[k][j][i][m]; //phase id:13
        } //phase id:13
      } //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1770);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1771);
      i = grid_points[0] - 2; //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1772);
      i1 = grid_points[0] - 1; //phase id:13
      fac1 = 1.0 / lhs[j][i][2]; //phase id:13
      lhs[j][i][3] = fac1 * lhs[j][i][3]; //phase id:13
      lhs[j][i][4] = fac1 * lhs[j][i][4]; //phase id:13
      for (m = 0; m < 3; m++) { //phase id:13
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1777);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1777);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:13
      } //phase id:13
      lhs[j][i1][2] = lhs[j][i1][2] - lhs[j][i1][1] * lhs[j][i][3]; //phase id:13
      lhs[j][i1][3] = lhs[j][i1][3] - lhs[j][i1][1] * lhs[j][i][4]; //phase id:13
      for (m = 0; m < 3; m++) { //phase id:13
        drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1782);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1782);
        drace_write(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1782);
        rhs[k][j][i1][m] = rhs[k][j][i1][m] - lhs[j][i1][1] * rhs[k][j][i][m]; //phase id:13
      } //phase id:13
      fac2 = 1.0 / lhs[j][i1][2]; //phase id:13
      for (m = 0; m < 3; m++) { //phase id:13
        drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1786);
        drace_write(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1786);
        rhs[k][j][i1][m] = fac2 * rhs[k][j][i1][m]; //phase id:13
      } //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1789);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1790);
      for (i = 0; i <= grid_points[0] - 3; i++) { //phase id:13
        i1 = i + 1; //phase id:13
        i2 = i + 2; //phase id:13
        m = 3; //phase id:13
        fac1 = 1.0 / lhsp[j][i][2]; //phase id:13
        lhsp[j][i][3] = fac1 * lhsp[j][i][3]; //phase id:13
        lhsp[j][i][4] = fac1 * lhsp[j][i][4]; //phase id:13
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1797);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1797);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:13
        lhsp[j][i1][2] = lhsp[j][i1][2] - lhsp[j][i1][1] * lhsp[j][i][3]; //phase id:13
        lhsp[j][i1][3] = lhsp[j][i1][3] - lhsp[j][i1][1] * lhsp[j][i][4]; //phase id:13
        drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1800);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1800);
        drace_write(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1800);
        rhs[k][j][i1][m] = rhs[k][j][i1][m] - lhsp[j][i1][1] * rhs[k][j][i][m]; //phase id:13
        lhsp[j][i2][1] = lhsp[j][i2][1] - lhsp[j][i2][0] * lhsp[j][i][3]; //phase id:13
        lhsp[j][i2][2] = lhsp[j][i2][2] - lhsp[j][i2][0] * lhsp[j][i][4]; //phase id:13
        drace_read(&rhs[k][j][i2][m], omp_get_thread_num(), 13, 1803);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1803);
        drace_write(&rhs[k][j][i2][m], omp_get_thread_num(), 13, 1803);
        rhs[k][j][i2][m] = rhs[k][j][i2][m] - lhsp[j][i2][0] * rhs[k][j][i][m]; //phase id:13
        m = 4; //phase id:13
        fac1 = 1.0 / lhsm[j][i][2]; //phase id:13
        lhsm[j][i][3] = fac1 * lhsm[j][i][3]; //phase id:13
        lhsm[j][i][4] = fac1 * lhsm[j][i][4]; //phase id:13
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1808);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1808);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:13
        lhsm[j][i1][2] = lhsm[j][i1][2] - lhsm[j][i1][1] * lhsm[j][i][3]; //phase id:13
        lhsm[j][i1][3] = lhsm[j][i1][3] - lhsm[j][i1][1] * lhsm[j][i][4]; //phase id:13
        drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1811);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1811);
        drace_write(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1811);
        rhs[k][j][i1][m] = rhs[k][j][i1][m] - lhsm[j][i1][1] * rhs[k][j][i][m]; //phase id:13
        lhsm[j][i2][1] = lhsm[j][i2][1] - lhsm[j][i2][0] * lhsm[j][i][3]; //phase id:13
        lhsm[j][i2][2] = lhsm[j][i2][2] - lhsm[j][i2][0] * lhsm[j][i][4]; //phase id:13
        drace_read(&rhs[k][j][i2][m], omp_get_thread_num(), 13, 1814);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1814);
        drace_write(&rhs[k][j][i2][m], omp_get_thread_num(), 13, 1814);
        rhs[k][j][i2][m] = rhs[k][j][i2][m] - lhsm[j][i2][0] * rhs[k][j][i][m]; //phase id:13
      } //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1817);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1818);
      i = grid_points[0] - 2; //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1819);
      i1 = grid_points[0] - 1; //phase id:13
      m = 3; //phase id:13
      fac1 = 1.0 / lhsp[j][i][2]; //phase id:13
      lhsp[j][i][3] = fac1 * lhsp[j][i][3]; //phase id:13
      lhsp[j][i][4] = fac1 * lhsp[j][i][4]; //phase id:13
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1824);
      drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1824);
      rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:13
      lhsp[j][i1][2] = lhsp[j][i1][2] - lhsp[j][i1][1] * lhsp[j][i][3]; //phase id:13
      lhsp[j][i1][3] = lhsp[j][i1][3] - lhsp[j][i1][1] * lhsp[j][i][4]; //phase id:13
      drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1827);
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1827);
      drace_write(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1827);
      rhs[k][j][i1][m] = rhs[k][j][i1][m] - lhsp[j][i1][1] * rhs[k][j][i][m]; //phase id:13
      m = 4; //phase id:13
      fac1 = 1.0 / lhsm[j][i][2]; //phase id:13
      lhsm[j][i][3] = fac1 * lhsm[j][i][3]; //phase id:13
      lhsm[j][i][4] = fac1 * lhsm[j][i][4]; //phase id:13
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1832);
      drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1832);
      rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:13
      lhsm[j][i1][2] = lhsm[j][i1][2] - lhsm[j][i1][1] * lhsm[j][i][3]; //phase id:13
      lhsm[j][i1][3] = lhsm[j][i1][3] - lhsm[j][i1][1] * lhsm[j][i][4]; //phase id:13
      drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1835);
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1835);
      drace_write(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1835);
      rhs[k][j][i1][m] = rhs[k][j][i1][m] - lhsm[j][i1][1] * rhs[k][j][i][m]; //phase id:13
      drace_read(&rhs[k][j][i1][3], omp_get_thread_num(), 13, 1836);
      drace_write(&rhs[k][j][i1][3], omp_get_thread_num(), 13, 1836);
      rhs[k][j][i1][3] = rhs[k][j][i1][3] / lhsp[j][i1][2]; //phase id:13
      drace_read(&rhs[k][j][i1][4], omp_get_thread_num(), 13, 1837);
      drace_write(&rhs[k][j][i1][4], omp_get_thread_num(), 13, 1837);
      rhs[k][j][i1][4] = rhs[k][j][i1][4] / lhsm[j][i1][2]; //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1839);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1840);
      i = grid_points[0] - 2; //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1841);
      i1 = grid_points[0] - 1; //phase id:13
      for (m = 0; m < 3; m++) { //phase id:13
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1843);
        drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1843);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1843);
        rhs[k][j][i][m] = rhs[k][j][i][m] - lhs[j][i][3] * rhs[k][j][i1][m]; //phase id:13
      } //phase id:13
      drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 13, 1845);
      drace_read(&rhs[k][j][i1][3], omp_get_thread_num(), 13, 1845);
      drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 13, 1845);
      rhs[k][j][i][3] = rhs[k][j][i][3] - lhsp[j][i][3] * rhs[k][j][i1][3]; //phase id:13
      drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 13, 1846);
      drace_read(&rhs[k][j][i1][4], omp_get_thread_num(), 13, 1846);
      drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 13, 1846);
      rhs[k][j][i][4] = rhs[k][j][i][4] - lhsm[j][i][3] * rhs[k][j][i1][4]; //phase id:13
    } //phase id:13
    drace_read(&ny2, omp_get_thread_num(), 13, 1848);
    for (j = 1; j <= ny2; j++) { //phase id:13
      drace_read(&grid_points[0], omp_get_thread_num(), 13, 1849);
      for (i = grid_points[0] - 3; i >= 0; i--) { //phase id:13
        i1 = i + 1; //phase id:13
        i2 = i + 2; //phase id:13
        for (m = 0; m < 3; m++) { //phase id:13
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1853);
          drace_read(&rhs[k][j][i1][m], omp_get_thread_num(), 13, 1853);
          drace_read(&rhs[k][j][i2][m], omp_get_thread_num(), 13, 1854);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 13, 1853);
          rhs[k][j][i][m] = rhs[k][j][i][m] - lhs[j][i][3] * rhs[k][j][i1][m] - //phase id:13
                            lhs[j][i][4] * rhs[k][j][i2][m]; //phase id:13
        } //phase id:13
        drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 13, 1856);
        drace_read(&rhs[k][j][i1][3], omp_get_thread_num(), 13, 1856);
        drace_read(&rhs[k][j][i2][3], omp_get_thread_num(), 13, 1857);
        drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 13, 1856);
        rhs[k][j][i][3] = rhs[k][j][i][3] - lhsp[j][i][3] * rhs[k][j][i1][3] - //phase id:13
                          lhsp[j][i][4] * rhs[k][j][i2][3]; //phase id:13
        drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 13, 1858);
        drace_read(&rhs[k][j][i1][4], omp_get_thread_num(), 13, 1858);
        drace_read(&rhs[k][j][i2][4], omp_get_thread_num(), 13, 1859);
        drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 13, 1858);
        rhs[k][j][i][4] = rhs[k][j][i][4] - lhsm[j][i][3] * rhs[k][j][i1][4] - //phase id:13
                          lhsm[j][i][4] * rhs[k][j][i2][4]; //phase id:13
      } //phase id:13
    } //phase id:13
  } //phase id:13
  if (timeron) {
    timer_stop(t_xsolve);
  }
  ninvr();
}
void y_solve() {
  int i, j, k, j1, j2, m;
  double ru1, fac1, fac2;
  if (timeron) {
    timer_start(t_ysolve);
  }
#pragma omp parallel for default(shared) private(i, j, k, j1, j2, m, ru1,      \
                                                     fac1, fac2)
  for (k = 1; k <= nz2; k++) { //phase id:15
    drace_read(&ny2, omp_get_thread_num(), 15, 1877);
    drace_read(&nx2, omp_get_thread_num(), 15, 1877);
    lhsinitj(ny2 + 1, nx2); //phase id:15
    drace_read(&grid_points[0], omp_get_thread_num(), 15, 1878);
    for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
      drace_read(&grid_points[1], omp_get_thread_num(), 15, 1879);
      for (j = 0; j <= grid_points[1] - 1; j++) { //phase id:15
        drace_read(&c3c4, omp_get_thread_num(), 15, 1880);
        drace_read(&rho_i[k][j][i], omp_get_thread_num(), 15, 1880);
        ru1 = c3c4 * rho_i[k][j][i]; //phase id:15
        drace_read(&vs[k][j][i], omp_get_thread_num(), 15, 1881);
        cv[j] = vs[k][j][i]; //phase id:15
        drace_read(&dy3, omp_get_thread_num(), 15, 1882);
        drace_read(&con43, omp_get_thread_num(), 15, 1882);
        drace_read(&dy5, omp_get_thread_num(), 15, 1882);
        drace_read(&c1c5, omp_get_thread_num(), 15, 1882);
        drace_read(&dymax, omp_get_thread_num(), 15, 1883);
        drace_read(&dy1, omp_get_thread_num(), 15, 1883);
        rhoq[j] = max(max(dy3 + con43 * ru1, dy5 + c1c5 * ru1), //phase id:15
                      max(dymax + ru1, dy1)); //phase id:15
      } //phase id:15
      drace_read(&grid_points[1], omp_get_thread_num(), 15, 1885);
      for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:15
        lhs[j][i][0] = 0.0; //phase id:15
        drace_read(&dtty2, omp_get_thread_num(), 15, 1887);
        drace_read(&dtty1, omp_get_thread_num(), 15, 1887);
        lhs[j][i][1] = -dtty2 * cv[j - 1] - dtty1 * rhoq[j - 1]; //phase id:15
        drace_read(&c2dtty1, omp_get_thread_num(), 15, 1888);
        lhs[j][i][2] = 1.0 + c2dtty1 * rhoq[j]; //phase id:15
        drace_read(&dtty2, omp_get_thread_num(), 15, 1889);
        drace_read(&dtty1, omp_get_thread_num(), 15, 1889);
        lhs[j][i][3] = dtty2 * cv[j + 1] - dtty1 * rhoq[j + 1]; //phase id:15
        lhs[j][i][4] = 0.0; //phase id:15
      } //phase id:15
    } //phase id:15
    drace_read(&grid_points[0], omp_get_thread_num(), 15, 1893);
    for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
      j = 1; //phase id:15
      drace_read(&comz5, omp_get_thread_num(), 15, 1895);
      lhs[j][i][2] = lhs[j][i][2] + comz5; //phase id:15
      drace_read(&comz4, omp_get_thread_num(), 15, 1896);
      lhs[j][i][3] = lhs[j][i][3] - comz4; //phase id:15
      drace_read(&comz1, omp_get_thread_num(), 15, 1897);
      lhs[j][i][4] = lhs[j][i][4] + comz1; //phase id:15
      drace_read(&comz4, omp_get_thread_num(), 15, 1898);
      lhs[j + 1][i][1] = lhs[j + 1][i][1] - comz4; //phase id:15
      drace_read(&comz6, omp_get_thread_num(), 15, 1899);
      lhs[j + 1][i][2] = lhs[j + 1][i][2] + comz6; //phase id:15
      drace_read(&comz4, omp_get_thread_num(), 15, 1900);
      lhs[j + 1][i][3] = lhs[j + 1][i][3] - comz4; //phase id:15
      drace_read(&comz1, omp_get_thread_num(), 15, 1901);
      lhs[j + 1][i][4] = lhs[j + 1][i][4] + comz1; //phase id:15
    } //phase id:15
    drace_read(&grid_points[1], omp_get_thread_num(), 15, 1903);
    for (j = 3; j <= grid_points[1] - 4; j++) { //phase id:15
      drace_read(&grid_points[0], omp_get_thread_num(), 15, 1904);
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
        drace_read(&comz1, omp_get_thread_num(), 15, 1905);
        lhs[j][i][0] = lhs[j][i][0] + comz1; //phase id:15
        drace_read(&comz4, omp_get_thread_num(), 15, 1906);
        lhs[j][i][1] = lhs[j][i][1] - comz4; //phase id:15
        drace_read(&comz6, omp_get_thread_num(), 15, 1907);
        lhs[j][i][2] = lhs[j][i][2] + comz6; //phase id:15
        drace_read(&comz4, omp_get_thread_num(), 15, 1908);
        lhs[j][i][3] = lhs[j][i][3] - comz4; //phase id:15
        drace_read(&comz1, omp_get_thread_num(), 15, 1909);
        lhs[j][i][4] = lhs[j][i][4] + comz1; //phase id:15
      } //phase id:15
    } //phase id:15
    drace_read(&grid_points[0], omp_get_thread_num(), 15, 1912);
    for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
      drace_read(&grid_points[1], omp_get_thread_num(), 15, 1913);
      j = grid_points[1] - 3; //phase id:15
      drace_read(&comz1, omp_get_thread_num(), 15, 1914);
      lhs[j][i][0] = lhs[j][i][0] + comz1; //phase id:15
      drace_read(&comz4, omp_get_thread_num(), 15, 1915);
      lhs[j][i][1] = lhs[j][i][1] - comz4; //phase id:15
      drace_read(&comz6, omp_get_thread_num(), 15, 1916);
      lhs[j][i][2] = lhs[j][i][2] + comz6; //phase id:15
      drace_read(&comz4, omp_get_thread_num(), 15, 1917);
      lhs[j][i][3] = lhs[j][i][3] - comz4; //phase id:15
      lhs[j + 1][i][0] = lhs[j + 1][i][0] + comz1; //phase id:15
      lhs[j + 1][i][1] = lhs[j + 1][i][1] - comz4; //phase id:15
      lhs[j + 1][i][2] = lhs[j + 1][i][2] + comz5; //phase id:15
    } //phase id:15
    for (j = 1; j <= grid_points[1] - 2; j++) { //phase id:15
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
        lhsp[j][i][0] = lhs[j][i][0]; //phase id:15
        drace_read(&speed[k][j - 1][i], omp_get_thread_num(), 15, 1925);
        lhsp[j][i][1] = lhs[j][i][1] - dtty2 * speed[k][j - 1][i]; //phase id:15
        lhsp[j][i][2] = lhs[j][i][2]; //phase id:15
        drace_read(&speed[k][j + 1][i], omp_get_thread_num(), 15, 1927);
        lhsp[j][i][3] = lhs[j][i][3] + dtty2 * speed[k][j + 1][i]; //phase id:15
        lhsp[j][i][4] = lhs[j][i][4]; //phase id:15
        lhsm[j][i][0] = lhs[j][i][0]; //phase id:15
        drace_read(&speed[k][j - 1][i], omp_get_thread_num(), 15, 1930);
        lhsm[j][i][1] = lhs[j][i][1] + dtty2 * speed[k][j - 1][i]; //phase id:15
        lhsm[j][i][2] = lhs[j][i][2]; //phase id:15
        drace_read(&speed[k][j + 1][i], omp_get_thread_num(), 15, 1932);
        lhsm[j][i][3] = lhs[j][i][3] - dtty2 * speed[k][j + 1][i]; //phase id:15
        lhsm[j][i][4] = lhs[j][i][4]; //phase id:15
      } //phase id:15
    } //phase id:15
    for (j = 0; j <= grid_points[1] - 3; j++) { //phase id:15
      j1 = j + 1; //phase id:15
      j2 = j + 2; //phase id:15
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
        fac1 = 1.0 / lhs[j][i][2]; //phase id:15
        lhs[j][i][3] = fac1 * lhs[j][i][3]; //phase id:15
        lhs[j][i][4] = fac1 * lhs[j][i][4]; //phase id:15
        for (m = 0; m < 3; m++) { //phase id:15
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1944);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1944);
          rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:15
        } //phase id:15
        lhs[j1][i][2] = lhs[j1][i][2] - lhs[j1][i][1] * lhs[j][i][3]; //phase id:15
        lhs[j1][i][3] = lhs[j1][i][3] - lhs[j1][i][1] * lhs[j][i][4]; //phase id:15
        for (m = 0; m < 3; m++) { //phase id:15
          drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1949);
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1949);
          drace_write(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1949);
          rhs[k][j1][i][m] = rhs[k][j1][i][m] - lhs[j1][i][1] * rhs[k][j][i][m]; //phase id:15
        } //phase id:15
        lhs[j2][i][1] = lhs[j2][i][1] - lhs[j2][i][0] * lhs[j][i][3]; //phase id:15
        lhs[j2][i][2] = lhs[j2][i][2] - lhs[j2][i][0] * lhs[j][i][4]; //phase id:15
        for (m = 0; m < 3; m++) { //phase id:15
          drace_read(&rhs[k][j2][i][m], omp_get_thread_num(), 15, 1954);
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1954);
          drace_write(&rhs[k][j2][i][m], omp_get_thread_num(), 15, 1954);
          rhs[k][j2][i][m] = rhs[k][j2][i][m] - lhs[j2][i][0] * rhs[k][j][i][m]; //phase id:15
        } //phase id:15
      } //phase id:15
    } //phase id:15
    drace_read(&grid_points[1], omp_get_thread_num(), 15, 1958);
    j = grid_points[1] - 2; //phase id:15
    drace_read(&grid_points[1], omp_get_thread_num(), 15, 1959);
    j1 = grid_points[1] - 1; //phase id:15
    for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
      fac1 = 1.0 / lhs[j][i][2]; //phase id:15
      lhs[j][i][3] = fac1 * lhs[j][i][3]; //phase id:15
      lhs[j][i][4] = fac1 * lhs[j][i][4]; //phase id:15
      for (m = 0; m < 3; m++) { //phase id:15
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1965);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1965);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:15
      } //phase id:15
      lhs[j1][i][2] = lhs[j1][i][2] - lhs[j1][i][1] * lhs[j][i][3]; //phase id:15
      lhs[j1][i][3] = lhs[j1][i][3] - lhs[j1][i][1] * lhs[j][i][4]; //phase id:15
      for (m = 0; m < 3; m++) { //phase id:15
        drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1970);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1970);
        drace_write(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1970);
        rhs[k][j1][i][m] = rhs[k][j1][i][m] - lhs[j1][i][1] * rhs[k][j][i][m]; //phase id:15
      } //phase id:15
      fac2 = 1.0 / lhs[j1][i][2]; //phase id:15
      for (m = 0; m < 3; m++) { //phase id:15
        drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1974);
        drace_write(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1974);
        rhs[k][j1][i][m] = fac2 * rhs[k][j1][i][m]; //phase id:15
      } //phase id:15
    } //phase id:15
    for (j = 0; j <= grid_points[1] - 3; j++) { //phase id:15
      j1 = j + 1; //phase id:15
      j2 = j + 2; //phase id:15
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
        m = 3; //phase id:15
        fac1 = 1.0 / lhsp[j][i][2]; //phase id:15
        lhsp[j][i][3] = fac1 * lhsp[j][i][3]; //phase id:15
        lhsp[j][i][4] = fac1 * lhsp[j][i][4]; //phase id:15
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1985);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1985);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:15
        lhsp[j1][i][2] = lhsp[j1][i][2] - lhsp[j1][i][1] * lhsp[j][i][3]; //phase id:15
        lhsp[j1][i][3] = lhsp[j1][i][3] - lhsp[j1][i][1] * lhsp[j][i][4]; //phase id:15
        drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1988);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1988);
        drace_write(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1988);
        rhs[k][j1][i][m] = rhs[k][j1][i][m] - lhsp[j1][i][1] * rhs[k][j][i][m]; //phase id:15
        lhsp[j2][i][1] = lhsp[j2][i][1] - lhsp[j2][i][0] * lhsp[j][i][3]; //phase id:15
        lhsp[j2][i][2] = lhsp[j2][i][2] - lhsp[j2][i][0] * lhsp[j][i][4]; //phase id:15
        drace_read(&rhs[k][j2][i][m], omp_get_thread_num(), 15, 1991);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1991);
        drace_write(&rhs[k][j2][i][m], omp_get_thread_num(), 15, 1991);
        rhs[k][j2][i][m] = rhs[k][j2][i][m] - lhsp[j2][i][0] * rhs[k][j][i][m]; //phase id:15
        m = 4; //phase id:15
        fac1 = 1.0 / lhsm[j][i][2]; //phase id:15
        lhsm[j][i][3] = fac1 * lhsm[j][i][3]; //phase id:15
        lhsm[j][i][4] = fac1 * lhsm[j][i][4]; //phase id:15
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1996);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1996);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:15
        lhsm[j1][i][2] = lhsm[j1][i][2] - lhsm[j1][i][1] * lhsm[j][i][3]; //phase id:15
        lhsm[j1][i][3] = lhsm[j1][i][3] - lhsm[j1][i][1] * lhsm[j][i][4]; //phase id:15
        drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1999);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 1999);
        drace_write(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 1999);
        rhs[k][j1][i][m] = rhs[k][j1][i][m] - lhsm[j1][i][1] * rhs[k][j][i][m]; //phase id:15
        lhsm[j2][i][1] = lhsm[j2][i][1] - lhsm[j2][i][0] * lhsm[j][i][3]; //phase id:15
        lhsm[j2][i][2] = lhsm[j2][i][2] - lhsm[j2][i][0] * lhsm[j][i][4]; //phase id:15
        drace_read(&rhs[k][j2][i][m], omp_get_thread_num(), 15, 2002);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2002);
        drace_write(&rhs[k][j2][i][m], omp_get_thread_num(), 15, 2002);
        rhs[k][j2][i][m] = rhs[k][j2][i][m] - lhsm[j2][i][0] * rhs[k][j][i][m]; //phase id:15
      } //phase id:15
    } //phase id:15
    drace_read(&grid_points[1], omp_get_thread_num(), 15, 2005);
    j = grid_points[1] - 2; //phase id:15
    drace_read(&grid_points[1], omp_get_thread_num(), 15, 2006);
    j1 = grid_points[1] - 1; //phase id:15
    for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
      m = 3; //phase id:15
      fac1 = 1.0 / lhsp[j][i][2]; //phase id:15
      lhsp[j][i][3] = fac1 * lhsp[j][i][3]; //phase id:15
      lhsp[j][i][4] = fac1 * lhsp[j][i][4]; //phase id:15
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2012);
      drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2012);
      rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:15
      lhsp[j1][i][2] = lhsp[j1][i][2] - lhsp[j1][i][1] * lhsp[j][i][3]; //phase id:15
      lhsp[j1][i][3] = lhsp[j1][i][3] - lhsp[j1][i][1] * lhsp[j][i][4]; //phase id:15
      drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 2015);
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2015);
      drace_write(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 2015);
      rhs[k][j1][i][m] = rhs[k][j1][i][m] - lhsp[j1][i][1] * rhs[k][j][i][m]; //phase id:15
      m = 4; //phase id:15
      fac1 = 1.0 / lhsm[j][i][2]; //phase id:15
      lhsm[j][i][3] = fac1 * lhsm[j][i][3]; //phase id:15
      lhsm[j][i][4] = fac1 * lhsm[j][i][4]; //phase id:15
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2020);
      drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2020);
      rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:15
      lhsm[j1][i][2] = lhsm[j1][i][2] - lhsm[j1][i][1] * lhsm[j][i][3]; //phase id:15
      lhsm[j1][i][3] = lhsm[j1][i][3] - lhsm[j1][i][1] * lhsm[j][i][4]; //phase id:15
      drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 2023);
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2023);
      drace_write(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 2023);
      rhs[k][j1][i][m] = rhs[k][j1][i][m] - lhsm[j1][i][1] * rhs[k][j][i][m]; //phase id:15
      drace_read(&rhs[k][j1][i][3], omp_get_thread_num(), 15, 2024);
      drace_write(&rhs[k][j1][i][3], omp_get_thread_num(), 15, 2024);
      rhs[k][j1][i][3] = rhs[k][j1][i][3] / lhsp[j1][i][2]; //phase id:15
      drace_read(&rhs[k][j1][i][4], omp_get_thread_num(), 15, 2025);
      drace_write(&rhs[k][j1][i][4], omp_get_thread_num(), 15, 2025);
      rhs[k][j1][i][4] = rhs[k][j1][i][4] / lhsm[j1][i][2]; //phase id:15
    } //phase id:15
    drace_read(&grid_points[1], omp_get_thread_num(), 15, 2027);
    j = grid_points[1] - 2; //phase id:15
    drace_read(&grid_points[1], omp_get_thread_num(), 15, 2028);
    j1 = grid_points[1] - 1; //phase id:15
    for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
      for (m = 0; m < 3; m++) { //phase id:15
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2031);
        drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 2031);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2031);
        rhs[k][j][i][m] = rhs[k][j][i][m] - lhs[j][i][3] * rhs[k][j1][i][m]; //phase id:15
      } //phase id:15
      drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 15, 2033);
      drace_read(&rhs[k][j1][i][3], omp_get_thread_num(), 15, 2033);
      drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 15, 2033);
      rhs[k][j][i][3] = rhs[k][j][i][3] - lhsp[j][i][3] * rhs[k][j1][i][3]; //phase id:15
      drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 15, 2034);
      drace_read(&rhs[k][j1][i][4], omp_get_thread_num(), 15, 2034);
      drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 15, 2034);
      rhs[k][j][i][4] = rhs[k][j][i][4] - lhsm[j][i][3] * rhs[k][j1][i][4]; //phase id:15
    } //phase id:15
    for (j = grid_points[1] - 3; j >= 0; j--) { //phase id:15
      j1 = j + 1; //phase id:15
      j2 = j + 2; //phase id:15
      for (i = 1; i <= grid_points[0] - 2; i++) { //phase id:15
        for (m = 0; m < 3; m++) { //phase id:15
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2041);
          drace_read(&rhs[k][j1][i][m], omp_get_thread_num(), 15, 2041);
          drace_read(&rhs[k][j2][i][m], omp_get_thread_num(), 15, 2042);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 15, 2041);
          rhs[k][j][i][m] = rhs[k][j][i][m] - lhs[j][i][3] * rhs[k][j1][i][m] - //phase id:15
                            lhs[j][i][4] * rhs[k][j2][i][m]; //phase id:15
        } //phase id:15
        drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 15, 2044);
        drace_read(&rhs[k][j1][i][3], omp_get_thread_num(), 15, 2044);
        drace_read(&rhs[k][j2][i][3], omp_get_thread_num(), 15, 2045);
        drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 15, 2044);
        rhs[k][j][i][3] = rhs[k][j][i][3] - lhsp[j][i][3] * rhs[k][j1][i][3] - //phase id:15
                          lhsp[j][i][4] * rhs[k][j2][i][3]; //phase id:15
        drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 15, 2046);
        drace_read(&rhs[k][j1][i][4], omp_get_thread_num(), 15, 2046);
        drace_read(&rhs[k][j2][i][4], omp_get_thread_num(), 15, 2047);
        drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 15, 2046);
        rhs[k][j][i][4] = rhs[k][j][i][4] - lhsm[j][i][3] * rhs[k][j1][i][4] - //phase id:15
                          lhsm[j][i][4] * rhs[k][j2][i][4]; //phase id:15
      } //phase id:15
    } //phase id:15
  } //phase id:15
  if (timeron) {
    timer_stop(t_ysolve);
  }
  pinvr();
}
void z_solve() {
  int i, j, k, k1, k2, m;
  double ru1, fac1, fac2;
  if (timeron) {
    timer_start(t_zsolve);
  }
#pragma omp parallel for default(shared) private(i, j, k, k1, k2, m, ru1,      \
                                                     fac1, fac2)
  for (j = 1; j <= ny2; j++) { //phase id:17
    drace_read(&nz2, omp_get_thread_num(), 17, 2065);
    drace_read(&nx2, omp_get_thread_num(), 17, 2065);
    lhsinitj(nz2 + 1, nx2); //phase id:17
    for (i = 1; i <= nx2; i++) { //phase id:17
      for (k = 0; k <= nz2 + 1; k++) { //phase id:17
        drace_read(&rho_i[k][j][i], omp_get_thread_num(), 17, 2068);
        ru1 = c3c4 * rho_i[k][j][i]; //phase id:17
        drace_read(&ws[k][j][i], omp_get_thread_num(), 17, 2069);
        cv[k] = ws[k][j][i]; //phase id:17
        drace_read(&dz4, omp_get_thread_num(), 17, 2070);
        drace_read(&con43, omp_get_thread_num(), 17, 2070);
        drace_read(&dz5, omp_get_thread_num(), 17, 2070);
        drace_read(&c1c5, omp_get_thread_num(), 17, 2070);
        drace_read(&dzmax, omp_get_thread_num(), 17, 2071);
        drace_read(&dz1, omp_get_thread_num(), 17, 2071);
        rhos[k] = max(max(dz4 + con43 * ru1, dz5 + c1c5 * ru1), //phase id:17
                      max(dzmax + ru1, dz1)); //phase id:17
      } //phase id:17
      for (k = 1; k <= nz2; k++) { //phase id:17
        lhs[k][i][0] = 0.0; //phase id:17
        drace_read(&dttz2, omp_get_thread_num(), 17, 2075);
        drace_read(&dttz1, omp_get_thread_num(), 17, 2075);
        lhs[k][i][1] = -dttz2 * cv[k - 1] - dttz1 * rhos[k - 1]; //phase id:17
        drace_read(&c2dttz1, omp_get_thread_num(), 17, 2076);
        lhs[k][i][2] = 1.0 + c2dttz1 * rhos[k]; //phase id:17
        drace_read(&dttz2, omp_get_thread_num(), 17, 2077);
        drace_read(&dttz1, omp_get_thread_num(), 17, 2077);
        lhs[k][i][3] = dttz2 * cv[k + 1] - dttz1 * rhos[k + 1]; //phase id:17
        lhs[k][i][4] = 0.0; //phase id:17
      } //phase id:17
    } //phase id:17
    for (i = 1; i <= nx2; i++) { //phase id:17
      k = 1; //phase id:17
      drace_read(&comz5, omp_get_thread_num(), 17, 2083);
      lhs[k][i][2] = lhs[k][i][2] + comz5; //phase id:17
      drace_read(&comz4, omp_get_thread_num(), 17, 2084);
      lhs[k][i][3] = lhs[k][i][3] - comz4; //phase id:17
      drace_read(&comz1, omp_get_thread_num(), 17, 2085);
      lhs[k][i][4] = lhs[k][i][4] + comz1; //phase id:17
      k = 2; //phase id:17
      drace_read(&comz4, omp_get_thread_num(), 17, 2087);
      lhs[k][i][1] = lhs[k][i][1] - comz4; //phase id:17
      drace_read(&comz6, omp_get_thread_num(), 17, 2088);
      lhs[k][i][2] = lhs[k][i][2] + comz6; //phase id:17
      drace_read(&comz4, omp_get_thread_num(), 17, 2089);
      lhs[k][i][3] = lhs[k][i][3] - comz4; //phase id:17
      drace_read(&comz1, omp_get_thread_num(), 17, 2090);
      lhs[k][i][4] = lhs[k][i][4] + comz1; //phase id:17
    } //phase id:17
    for (k = 3; k <= nz2 - 2; k++) { //phase id:17
      for (i = 1; i <= nx2; i++) { //phase id:17
        drace_read(&comz1, omp_get_thread_num(), 17, 2094);
        lhs[k][i][0] = lhs[k][i][0] + comz1; //phase id:17
        drace_read(&comz4, omp_get_thread_num(), 17, 2095);
        lhs[k][i][1] = lhs[k][i][1] - comz4; //phase id:17
        drace_read(&comz6, omp_get_thread_num(), 17, 2096);
        lhs[k][i][2] = lhs[k][i][2] + comz6; //phase id:17
        drace_read(&comz4, omp_get_thread_num(), 17, 2097);
        lhs[k][i][3] = lhs[k][i][3] - comz4; //phase id:17
        drace_read(&comz1, omp_get_thread_num(), 17, 2098);
        lhs[k][i][4] = lhs[k][i][4] + comz1; //phase id:17
      } //phase id:17
    } //phase id:17
    for (i = 1; i <= nx2; i++) { //phase id:17
      drace_read(&nz2, omp_get_thread_num(), 17, 2102);
      k = nz2 - 1; //phase id:17
      drace_read(&comz1, omp_get_thread_num(), 17, 2103);
      lhs[k][i][0] = lhs[k][i][0] + comz1; //phase id:17
      drace_read(&comz4, omp_get_thread_num(), 17, 2104);
      lhs[k][i][1] = lhs[k][i][1] - comz4; //phase id:17
      drace_read(&comz6, omp_get_thread_num(), 17, 2105);
      lhs[k][i][2] = lhs[k][i][2] + comz6; //phase id:17
      drace_read(&comz4, omp_get_thread_num(), 17, 2106);
      lhs[k][i][3] = lhs[k][i][3] - comz4; //phase id:17
      drace_read(&nz2, omp_get_thread_num(), 17, 2107);
      k = nz2; //phase id:17
      drace_read(&comz1, omp_get_thread_num(), 17, 2108);
      lhs[k][i][0] = lhs[k][i][0] + comz1; //phase id:17
      drace_read(&comz4, omp_get_thread_num(), 17, 2109);
      lhs[k][i][1] = lhs[k][i][1] - comz4; //phase id:17
      drace_read(&comz5, omp_get_thread_num(), 17, 2110);
      lhs[k][i][2] = lhs[k][i][2] + comz5; //phase id:17
    } //phase id:17
    for (k = 1; k <= nz2; k++) { //phase id:17
      for (i = 1; i <= nx2; i++) { //phase id:17
        lhsp[k][i][0] = lhs[k][i][0]; //phase id:17
        drace_read(&dttz2, omp_get_thread_num(), 17, 2115);
        drace_read(&speed[k - 1][j][i], omp_get_thread_num(), 17, 2115);
        lhsp[k][i][1] = lhs[k][i][1] - dttz2 * speed[k - 1][j][i]; //phase id:17
        lhsp[k][i][2] = lhs[k][i][2]; //phase id:17
        drace_read(&dttz2, omp_get_thread_num(), 17, 2117);
        drace_read(&speed[k + 1][j][i], omp_get_thread_num(), 17, 2117);
        lhsp[k][i][3] = lhs[k][i][3] + dttz2 * speed[k + 1][j][i]; //phase id:17
        lhsp[k][i][4] = lhs[k][i][4]; //phase id:17
        lhsm[k][i][0] = lhs[k][i][0]; //phase id:17
        drace_read(&dttz2, omp_get_thread_num(), 17, 2120);
        drace_read(&speed[k - 1][j][i], omp_get_thread_num(), 17, 2120);
        lhsm[k][i][1] = lhs[k][i][1] + dttz2 * speed[k - 1][j][i]; //phase id:17
        lhsm[k][i][2] = lhs[k][i][2]; //phase id:17
        drace_read(&dttz2, omp_get_thread_num(), 17, 2122);
        drace_read(&speed[k + 1][j][i], omp_get_thread_num(), 17, 2122);
        lhsm[k][i][3] = lhs[k][i][3] - dttz2 * speed[k + 1][j][i]; //phase id:17
        lhsm[k][i][4] = lhs[k][i][4]; //phase id:17
      } //phase id:17
    } //phase id:17
    for (k = 0; k <= grid_points[2] - 3; k++) { //phase id:17
      k1 = k + 1; //phase id:17
      k2 = k + 2; //phase id:17
      for (i = 1; i <= nx2; i++) { //phase id:17
        fac1 = 1.0 / lhs[k][i][2]; //phase id:17
        lhs[k][i][3] = fac1 * lhs[k][i][3]; //phase id:17
        lhs[k][i][4] = fac1 * lhs[k][i][4]; //phase id:17
        for (m = 0; m < 3; m++) { //phase id:17
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2134);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2134);
          rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:17
        } //phase id:17
        lhs[k1][i][2] = lhs[k1][i][2] - lhs[k1][i][1] * lhs[k][i][3]; //phase id:17
        lhs[k1][i][3] = lhs[k1][i][3] - lhs[k1][i][1] * lhs[k][i][4]; //phase id:17
        for (m = 0; m < 3; m++) { //phase id:17
          drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2139);
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2139);
          drace_write(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2139);
          rhs[k1][j][i][m] = rhs[k1][j][i][m] - lhs[k1][i][1] * rhs[k][j][i][m]; //phase id:17
        } //phase id:17
        lhs[k2][i][1] = lhs[k2][i][1] - lhs[k2][i][0] * lhs[k][i][3]; //phase id:17
        lhs[k2][i][2] = lhs[k2][i][2] - lhs[k2][i][0] * lhs[k][i][4]; //phase id:17
        for (m = 0; m < 3; m++) { //phase id:17
          drace_read(&rhs[k2][j][i][m], omp_get_thread_num(), 17, 2144);
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2144);
          drace_write(&rhs[k2][j][i][m], omp_get_thread_num(), 17, 2144);
          rhs[k2][j][i][m] = rhs[k2][j][i][m] - lhs[k2][i][0] * rhs[k][j][i][m]; //phase id:17
        } //phase id:17
      } //phase id:17
    } //phase id:17
    drace_read(&grid_points[2], omp_get_thread_num(), 17, 2148);
    k = grid_points[2] - 2; //phase id:17
    drace_read(&grid_points[2], omp_get_thread_num(), 17, 2149);
    k1 = grid_points[2] - 1; //phase id:17
    for (i = 1; i <= nx2; i++) { //phase id:17
      fac1 = 1.0 / lhs[k][i][2]; //phase id:17
      lhs[k][i][3] = fac1 * lhs[k][i][3]; //phase id:17
      lhs[k][i][4] = fac1 * lhs[k][i][4]; //phase id:17
      for (m = 0; m < 3; m++) { //phase id:17
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2155);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2155);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:17
      } //phase id:17
      lhs[k1][i][2] = lhs[k1][i][2] - lhs[k1][i][1] * lhs[k][i][3]; //phase id:17
      lhs[k1][i][3] = lhs[k1][i][3] - lhs[k1][i][1] * lhs[k][i][4]; //phase id:17
      for (m = 0; m < 3; m++) { //phase id:17
        drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2160);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2160);
        drace_write(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2160);
        rhs[k1][j][i][m] = rhs[k1][j][i][m] - lhs[k1][i][1] * rhs[k][j][i][m]; //phase id:17
      } //phase id:17
      fac2 = 1.0 / lhs[k1][i][2]; //phase id:17
      for (m = 0; m < 3; m++) { //phase id:17
        drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2164);
        drace_write(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2164);
        rhs[k1][j][i][m] = fac2 * rhs[k1][j][i][m]; //phase id:17
      } //phase id:17
    } //phase id:17
    for (k = 0; k <= grid_points[2] - 3; k++) { //phase id:17
      k1 = k + 1; //phase id:17
      k2 = k + 2; //phase id:17
      for (i = 1; i <= nx2; i++) { //phase id:17
        m = 3; //phase id:17
        fac1 = 1.0 / lhsp[k][i][2]; //phase id:17
        lhsp[k][i][3] = fac1 * lhsp[k][i][3]; //phase id:17
        lhsp[k][i][4] = fac1 * lhsp[k][i][4]; //phase id:17
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2175);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2175);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:17
        lhsp[k1][i][2] = lhsp[k1][i][2] - lhsp[k1][i][1] * lhsp[k][i][3]; //phase id:17
        lhsp[k1][i][3] = lhsp[k1][i][3] - lhsp[k1][i][1] * lhsp[k][i][4]; //phase id:17
        drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2178);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2178);
        drace_write(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2178);
        rhs[k1][j][i][m] = rhs[k1][j][i][m] - lhsp[k1][i][1] * rhs[k][j][i][m]; //phase id:17
        lhsp[k2][i][1] = lhsp[k2][i][1] - lhsp[k2][i][0] * lhsp[k][i][3]; //phase id:17
        lhsp[k2][i][2] = lhsp[k2][i][2] - lhsp[k2][i][0] * lhsp[k][i][4]; //phase id:17
        drace_read(&rhs[k2][j][i][m], omp_get_thread_num(), 17, 2181);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2181);
        drace_write(&rhs[k2][j][i][m], omp_get_thread_num(), 17, 2181);
        rhs[k2][j][i][m] = rhs[k2][j][i][m] - lhsp[k2][i][0] * rhs[k][j][i][m]; //phase id:17
        m = 4; //phase id:17
        fac1 = 1.0 / lhsm[k][i][2]; //phase id:17
        lhsm[k][i][3] = fac1 * lhsm[k][i][3]; //phase id:17
        lhsm[k][i][4] = fac1 * lhsm[k][i][4]; //phase id:17
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2186);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2186);
        rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:17
        lhsm[k1][i][2] = lhsm[k1][i][2] - lhsm[k1][i][1] * lhsm[k][i][3]; //phase id:17
        lhsm[k1][i][3] = lhsm[k1][i][3] - lhsm[k1][i][1] * lhsm[k][i][4]; //phase id:17
        drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2189);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2189);
        drace_write(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2189);
        rhs[k1][j][i][m] = rhs[k1][j][i][m] - lhsm[k1][i][1] * rhs[k][j][i][m]; //phase id:17
        lhsm[k2][i][1] = lhsm[k2][i][1] - lhsm[k2][i][0] * lhsm[k][i][3]; //phase id:17
        lhsm[k2][i][2] = lhsm[k2][i][2] - lhsm[k2][i][0] * lhsm[k][i][4]; //phase id:17
        drace_read(&rhs[k2][j][i][m], omp_get_thread_num(), 17, 2192);
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2192);
        drace_write(&rhs[k2][j][i][m], omp_get_thread_num(), 17, 2192);
        rhs[k2][j][i][m] = rhs[k2][j][i][m] - lhsm[k2][i][0] * rhs[k][j][i][m]; //phase id:17
      } //phase id:17
    } //phase id:17
    drace_read(&grid_points[2], omp_get_thread_num(), 17, 2195);
    k = grid_points[2] - 2; //phase id:17
    drace_read(&grid_points[2], omp_get_thread_num(), 17, 2196);
    k1 = grid_points[2] - 1; //phase id:17
    for (i = 1; i <= nx2; i++) { //phase id:17
      m = 3; //phase id:17
      fac1 = 1.0 / lhsp[k][i][2]; //phase id:17
      lhsp[k][i][3] = fac1 * lhsp[k][i][3]; //phase id:17
      lhsp[k][i][4] = fac1 * lhsp[k][i][4]; //phase id:17
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2202);
      drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2202);
      rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:17
      lhsp[k1][i][2] = lhsp[k1][i][2] - lhsp[k1][i][1] * lhsp[k][i][3]; //phase id:17
      lhsp[k1][i][3] = lhsp[k1][i][3] - lhsp[k1][i][1] * lhsp[k][i][4]; //phase id:17
      drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2205);
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2205);
      drace_write(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2205);
      rhs[k1][j][i][m] = rhs[k1][j][i][m] - lhsp[k1][i][1] * rhs[k][j][i][m]; //phase id:17
      m = 4; //phase id:17
      fac1 = 1.0 / lhsm[k][i][2]; //phase id:17
      lhsm[k][i][3] = fac1 * lhsm[k][i][3]; //phase id:17
      lhsm[k][i][4] = fac1 * lhsm[k][i][4]; //phase id:17
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2210);
      drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2210);
      rhs[k][j][i][m] = fac1 * rhs[k][j][i][m]; //phase id:17
      lhsm[k1][i][2] = lhsm[k1][i][2] - lhsm[k1][i][1] * lhsm[k][i][3]; //phase id:17
      lhsm[k1][i][3] = lhsm[k1][i][3] - lhsm[k1][i][1] * lhsm[k][i][4]; //phase id:17
      drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2213);
      drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2213);
      drace_write(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2213);
      rhs[k1][j][i][m] = rhs[k1][j][i][m] - lhsm[k1][i][1] * rhs[k][j][i][m]; //phase id:17
      drace_read(&rhs[k1][j][i][3], omp_get_thread_num(), 17, 2214);
      drace_write(&rhs[k1][j][i][3], omp_get_thread_num(), 17, 2214);
      rhs[k1][j][i][3] = rhs[k1][j][i][3] / lhsp[k1][i][2]; //phase id:17
      drace_read(&rhs[k1][j][i][4], omp_get_thread_num(), 17, 2215);
      drace_write(&rhs[k1][j][i][4], omp_get_thread_num(), 17, 2215);
      rhs[k1][j][i][4] = rhs[k1][j][i][4] / lhsm[k1][i][2]; //phase id:17
    } //phase id:17
    drace_read(&grid_points[2], omp_get_thread_num(), 17, 2217);
    k = grid_points[2] - 2; //phase id:17
    drace_read(&grid_points[2], omp_get_thread_num(), 17, 2218);
    k1 = grid_points[2] - 1; //phase id:17
    for (i = 1; i <= nx2; i++) { //phase id:17
      for (m = 0; m < 3; m++) { //phase id:17
        drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2221);
        drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2221);
        drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2221);
        rhs[k][j][i][m] = rhs[k][j][i][m] - lhs[k][i][3] * rhs[k1][j][i][m]; //phase id:17
      } //phase id:17
      drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 17, 2223);
      drace_read(&rhs[k1][j][i][3], omp_get_thread_num(), 17, 2223);
      drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 17, 2223);
      rhs[k][j][i][3] = rhs[k][j][i][3] - lhsp[k][i][3] * rhs[k1][j][i][3]; //phase id:17
      drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 17, 2224);
      drace_read(&rhs[k1][j][i][4], omp_get_thread_num(), 17, 2224);
      drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 17, 2224);
      rhs[k][j][i][4] = rhs[k][j][i][4] - lhsm[k][i][3] * rhs[k1][j][i][4]; //phase id:17
    } //phase id:17
    for (k = grid_points[2] - 3; k >= 0; k--) { //phase id:17
      k1 = k + 1; //phase id:17
      k2 = k + 2; //phase id:17
      for (i = 1; i <= nx2; i++) { //phase id:17
        for (m = 0; m < 3; m++) { //phase id:17
          drace_read(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2231);
          drace_read(&rhs[k1][j][i][m], omp_get_thread_num(), 17, 2231);
          drace_read(&rhs[k2][j][i][m], omp_get_thread_num(), 17, 2232);
          drace_write(&rhs[k][j][i][m], omp_get_thread_num(), 17, 2231);
          rhs[k][j][i][m] = rhs[k][j][i][m] - lhs[k][i][3] * rhs[k1][j][i][m] - //phase id:17
                            lhs[k][i][4] * rhs[k2][j][i][m]; //phase id:17
        } //phase id:17
        drace_read(&rhs[k][j][i][3], omp_get_thread_num(), 17, 2234);
        drace_read(&rhs[k1][j][i][3], omp_get_thread_num(), 17, 2234);
        drace_read(&rhs[k2][j][i][3], omp_get_thread_num(), 17, 2235);
        drace_write(&rhs[k][j][i][3], omp_get_thread_num(), 17, 2234);
        rhs[k][j][i][3] = rhs[k][j][i][3] - lhsp[k][i][3] * rhs[k1][j][i][3] - //phase id:17
                          lhsp[k][i][4] * rhs[k2][j][i][3]; //phase id:17
        drace_read(&rhs[k][j][i][4], omp_get_thread_num(), 17, 2236);
        drace_read(&rhs[k1][j][i][4], omp_get_thread_num(), 17, 2236);
        drace_read(&rhs[k2][j][i][4], omp_get_thread_num(), 17, 2237);
        drace_write(&rhs[k][j][i][4], omp_get_thread_num(), 17, 2236);
        rhs[k][j][i][4] = rhs[k][j][i][4] - lhsm[k][i][3] * rhs[k1][j][i][4] - //phase id:17
                          lhsm[k][i][4] * rhs[k2][j][i][4]; //phase id:17
      } //phase id:17
    } //phase id:17
  } //phase id:17
  if (timeron) {
    timer_stop(t_zsolve);
  }
  tzetar();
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
  int num_threads, max_threads;
  max_threads = 1;
  num_threads = 1;
#ifdef _OPENMP
  max_threads = omp_get_max_threads();
#pragma omp parallel shared(num_threads)
  {
#pragma omp master
    {
      drace_write(&num_threads, omp_get_thread_num(), 1, 2264);
      num_threads = omp_get_num_threads();
    }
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
  printf(" Avail threads   =             %12d\n", max_threads);
  if (num_threads != max_threads) {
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
  int num_threads, max_threads;
  max_threads = 1;
  num_threads = 1;
#ifdef _OPENMP
  max_threads = omp_get_max_threads();
#pragma omp parallel shared(num_threads)
  { //phase id:24
#pragma omp master
    {
      drace_write(&num_threads, omp_get_thread_num(), 24, 2431);
      num_threads = omp_get_num_threads(); //phase id:24
    }
  } //phase id:24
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
  printf(" Avail threads   =             %12d\n", max_threads);
  if (num_threads != max_threads) {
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
