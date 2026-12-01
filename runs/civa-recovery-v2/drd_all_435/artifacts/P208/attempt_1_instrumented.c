#include "drace_c.h"
#define OPEN
#define OPEN
#define ITERATION
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void random_matrix(float *I, int rows, int cols);
void usage(int argc, char **argv) {
  fprintf(stderr,
          "Usage: %s <rows> <cols> <y1> <y2> <x1> <x2> <no. of threads><lamda> "
          "<no. of iter>\n",
          argv[0]);
  fprintf(stderr, "\t<rows>   - number of rows\n");
  fprintf(stderr, "\t<cols>    - number of cols\n");
  fprintf(stderr, "\t<y1> 	 - y1 value of the speckle\n");
  fprintf(stderr, "\t<y2>      - y2 value of the speckle\n");
  fprintf(stderr, "\t<x1>       - x1 value of the speckle\n");
  fprintf(stderr, "\t<x2>       - x2 value of the speckle\n");
  fprintf(stderr, "\t<no. of threads>  - no. of threads\n");
  fprintf(stderr, "\t<lamda>   - lambda (0,1)\n");
  fprintf(stderr, "\t<no. of iter>   - number of iterations\n");
  exit(1);
}
int main(int argc, char *argv[]) {
  int rows, cols, size_I, size_R, niter = 10, iter, k;
  float *I, *J, q0sqr, sum, sum2, tmp, meanROI, varROI;
  float Jc, G2, L, num, den, qsqr;
  int *iN, *iS, *jE, *jW;
  float *dN, *dS, *dW, *dE;
  int r1, r2, c1, c2;
  float cN, cS, cW, cE;
  float *c, D;
  float lambda;
  int i, j;
  int nthreads;
  if (argc == 10) {
    rows = atoi(argv[1]);
    cols = atoi(argv[2]);
    if ((rows % 16 != 0) || (cols % 16 != 0)) {
      fprintf(stderr, "rows and cols must be multiples of 16\n");
      exit(1);
    }
    r1 = atoi(argv[3]);
    r2 = atoi(argv[4]);
    c1 = atoi(argv[5]);
    c2 = atoi(argv[6]);
    nthreads = atoi(argv[7]);
    lambda = atof(argv[8]);
    niter = atoi(argv[9]);
  } else {
    usage(argc, argv);
  }
  size_I = cols * rows;
  size_R = (r2 - r1 + 1) * (c2 - c1 + 1);
  I = (float *)malloc(size_I * sizeof(float));
  J = (float *)malloc(size_I * sizeof(float));
  c = (float *)malloc(sizeof(float) * size_I);
  iN = (int *)malloc(sizeof(unsigned int *) * rows);
  iS = (int *)malloc(sizeof(unsigned int *) * rows);
  jW = (int *)malloc(sizeof(unsigned int *) * cols);
  jE = (int *)malloc(sizeof(unsigned int *) * cols);
  dN = (float *)malloc(sizeof(float) * size_I);
  dS = (float *)malloc(sizeof(float) * size_I);
  dW = (float *)malloc(sizeof(float) * size_I);
  dE = (float *)malloc(sizeof(float) * size_I);
  for (int i = 0; i < rows; i++) {
    iN[i] = i - 1;
    iS[i] = i + 1;
  }
  for (int j = 0; j < cols; j++) {
    jW[j] = j - 1;
    jE[j] = j + 1;
  }
  iN[0] = 0;
  iS[rows - 1] = rows - 1;
  jW[0] = 0;
  jE[cols - 1] = cols - 1;
  printf("Randomizing the input matrix\n");
  random_matrix(I, rows, cols);
  for (k = 0; k < size_I; k++) {
    J[k] = (float)exp(I[k]);
  }
  printf("Start the SRAD main loop\n");
#ifdef ITERATION
  for (iter = 0; iter < niter; iter++) {
#endif
    sum = 0;
    sum2 = 0;
    for (i = r1; i <= r2; i++) {
      for (j = c1; j <= c2; j++) {
        tmp = J[i * cols + j];
        sum += tmp;
        sum2 += tmp * tmp;
      }
    }
    meanROI = sum / size_R;
    varROI = (sum2 / size_R) - meanROI * meanROI;
    q0sqr = varROI / (meanROI * meanROI);
#ifdef OPEN
    omp_set_num_threads(nthreads);
#pragma omp parallel for shared(J, dN, dS, dW, dE, c, rows, cols, iN, iS, jW,  \
                                    jE) private(i, j, k, Jc, G2, L, num, den,  \
                                                    qsqr)
#endif
    for (int i = 0; i < rows; i++) { //phase id:0
      for (int j = 0; j < cols; j++) { //phase id:0
        k = i * cols + j; //phase id:0
        drace_read(&J[k], omp_get_thread_num(), 0, 110);
        Jc = J[k]; //phase id:0
        drace_read(&iN[i], omp_get_thread_num(), 0, 111);
        drace_read(&J[iN[i] * cols + j], omp_get_thread_num(), 0, 111);
        drace_write(&dN[k], omp_get_thread_num(), 0, 111);
        dN[k] = J[iN[i] * cols + j] - Jc; //phase id:0
        drace_read(&iS[i], omp_get_thread_num(), 0, 112);
        drace_read(&J[iS[i] * cols + j], omp_get_thread_num(), 0, 112);
        drace_write(&dS[k], omp_get_thread_num(), 0, 112);
        dS[k] = J[iS[i] * cols + j] - Jc; //phase id:0
        drace_read(&jW[j], omp_get_thread_num(), 0, 113);
        drace_read(&J[i * cols + jW[j]], omp_get_thread_num(), 0, 113);
        drace_write(&dW[k], omp_get_thread_num(), 0, 113);
        dW[k] = J[i * cols + jW[j]] - Jc; //phase id:0
        drace_read(&jE[j], omp_get_thread_num(), 0, 114);
        drace_read(&J[i * cols + jE[j]], omp_get_thread_num(), 0, 114);
        drace_write(&dE[k], omp_get_thread_num(), 0, 114);
        dE[k] = J[i * cols + jE[j]] - Jc; //phase id:0
        drace_read(&dN[k], omp_get_thread_num(), 0, 115);
        drace_read(&dS[k], omp_get_thread_num(), 0, 115);
        drace_read(&dW[k], omp_get_thread_num(), 0, 115);
        drace_read(&dE[k], omp_get_thread_num(), 0, 115);
        G2 = (dN[k] * dN[k] + dS[k] * dS[k] + dW[k] * dW[k] + dE[k] * dE[k]) / //phase id:0
             (Jc * Jc); //phase id:0
        drace_read(&dN[k], omp_get_thread_num(), 0, 117);
        drace_read(&dS[k], omp_get_thread_num(), 0, 117);
        drace_read(&dW[k], omp_get_thread_num(), 0, 117);
        drace_read(&dE[k], omp_get_thread_num(), 0, 117);
        L = (dN[k] + dS[k] + dW[k] + dE[k]) / Jc; //phase id:0
        num = (0.5 * G2) - ((1.0 / 16.0) * (L * L)); //phase id:0
        den = 1 + (.25 * L); //phase id:0
        qsqr = num / (den * den); //phase id:0
        drace_read(&q0sqr, omp_get_thread_num(), 0, 121);
        den = (qsqr - q0sqr) / (q0sqr * (1 + q0sqr)); //phase id:0
        drace_write(&c[k], omp_get_thread_num(), 0, 122);
        c[k] = 1.0 / (1.0 + den); //phase id:0
        drace_read(&c[k], omp_get_thread_num(), 0, 123);
        if (c[k] < 0) { //phase id:0
          drace_write(&c[k], omp_get_thread_num(), 0, 124);
          c[k] = 0; //phase id:0
        } else {
          drace_read(&c[k], omp_get_thread_num(), 0, 125);
          if (c[k] > 1) { //phase id:0
            drace_write(&c[k], omp_get_thread_num(), 0, 126);
            c[k] = 1; //phase id:0
          } //phase id:0
        }
      } //phase id:0
    } //phase id:0
#ifdef OPEN
    omp_set_num_threads(nthreads);
#pragma omp parallel for shared(J, c, rows, cols,                              \
                                    lambda) private(i, j, k, cS, cN, cW, cE)
#endif
    for (int i = 0; i < rows; i++) { //phase id:1
      for (int j = 0; j < cols; j++) { //phase id:1
        k = i * cols + j; //phase id:1
        drace_read(&c[k], omp_get_thread_num(), 1, 138);
        cN = c[k]; //phase id:1
        drace_read(&iS[i], omp_get_thread_num(), 1, 139);
        drace_read(&c[iS[i] * cols + j], omp_get_thread_num(), 1, 139);
        cS = c[iS[i] * cols + j]; //phase id:1
        drace_read(&c[k], omp_get_thread_num(), 1, 140);
        cW = c[k]; //phase id:1
        drace_read(&jE[j], omp_get_thread_num(), 1, 141);
        drace_read(&c[i * cols + jE[j]], omp_get_thread_num(), 1, 141);
        cE = c[i * cols + jE[j]]; //phase id:1
        drace_read(&dN[k], omp_get_thread_num(), 1, 142);
        drace_read(&dS[k], omp_get_thread_num(), 1, 142);
        drace_read(&dW[k], omp_get_thread_num(), 1, 142);
        drace_read(&dE[k], omp_get_thread_num(), 1, 142);
        drace_write(&D, omp_get_thread_num(), 1, 142);
        D = cN * dN[k] + cS * dS[k] + cW * dW[k] + cE * dE[k]; //phase id:1
        drace_read(&J[k], omp_get_thread_num(), 1, 143);
        drace_read(&lambda, omp_get_thread_num(), 1, 143);
        drace_read(&D, omp_get_thread_num(), 1, 143);
        drace_write(&J[k], omp_get_thread_num(), 1, 143);
        J[k] = J[k] + 0.25 * lambda * D; //phase id:1
#ifdef OUTPUT
#endif
      } //phase id:1
#ifdef OUTPUT
#endif
    } //phase id:1
#ifdef ITERATION
  }
#endif
#ifdef OUTPUT
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%.5f ", J[i * cols + j]);
    }
    printf("\n");
  }
#endif
  double checksum = 0.0;
  for (int idx = 0; idx < size_I; idx++) {
    checksum += J[idx];
  }
  printf("Computation Done\n");
  printf("SRAD checksum: %.8f\n", checksum);
  free(I);
  free(J);
  free(iN);
  free(iS);
  free(jW);
  free(jE);
  free(dN);
  free(dS);
  free(dW);
  free(dE);
  free(c);
  return 0;
}
void random_matrix(float *I, int rows, int cols) {
  srand(7);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      I[i * cols + j] = rand() / (float)RAND_MAX;
#ifdef OUTPUT
#endif
    }
#ifdef OUTPUT
#endif
  }
}
