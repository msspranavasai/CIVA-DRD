#define ENABLE_THREADS
#define register
#include "drace_c.h"
#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#ifndef __TYPE__
#define __TYPE__
#if defined(BASELINE) && defined(ENABLE_SSE4)
#error BASELINE and ENABLE_SSE4 are mutually exclusive
#endif
#define FTYPE double
#define BLOCK_SIZE 16
#define RANDSEEDVAL 100
#define DEFAULT_NUM_TRIALS 102400
typedef struct {
  int Id;
  FTYPE dSimSwaptionMeanPrice;
  FTYPE dSimSwaptionStdError;
  FTYPE dStrike;
  FTYPE dCompounding;
  FTYPE dMaturity;
  FTYPE dTenor;
  FTYPE dPaymentInterval;
  int iN;
  FTYPE dYears;
  int iFactors;
  FTYPE *pdYield;
  FTYPE **ppdFactors;
} parm;
#endif
int choldc(FTYPE **a, int n);
void gaussj(FTYPE **a, int n, FTYPE **b, int m);
void nrerror(char error_text[]);
int *ivector(long nl, long nh);
void free_ivector(int *v, long nl, long nh);
FTYPE *dvector(long nl, long nh);
void free_dvector(FTYPE *v, long nl, long nh);
FTYPE **dmatrix(long nrl, long nrh, long ncl, long nch);
void free_dmatrix(FTYPE **m, long nrl, long nrh, long ncl, long nch);
#include <assert.h>
#include <cstring>
FTYPE RanUnif(long *s);
FTYPE CumNormalInv(FTYPE u);
void icdf_SSE(const int N, FTYPE *in, FTYPE *out);
void icdf_baseline(const int N, FTYPE *in, FTYPE *out);
int HJM_SimPath_Forward_SSE(FTYPE **ppdHJMPath, int iN, int iFactors,
                            FTYPE dYears, FTYPE *pdForward, FTYPE *pdTotalDrift,
                            FTYPE **ppdFactors, long *lRndSeed);
int Discount_Factors_SSE(FTYPE *pdDiscountFactors, int iN, FTYPE dYears,
                         FTYPE *pdRatePath);
int Discount_Factors_opt(FTYPE *pdDiscountFactors, int iN, FTYPE dYears,
                         FTYPE *pdRatePath);
int HJM_SimPath_Forward_Blocking_SSE(FTYPE **ppdHJMPath, int iN, int iFactors,
                                     FTYPE dYears, FTYPE *pdForward,
                                     FTYPE *pdTotalDrift, FTYPE **ppdFactors,
                                     long *lRndSeed, int BLOCKSIZE);
int HJM_SimPath_Forward_Blocking(FTYPE **ppdHJMPath, int iN, int iFactors,
                                 FTYPE dYears, FTYPE *pdForward,
                                 FTYPE *pdTotalDrift, FTYPE **ppdFactors,
                                 long *lRndSeed, int BLOCKSIZE);
int Discount_Factors_Blocking(FTYPE *pdDiscountFactors, int iN, FTYPE dYears,
                              FTYPE *pdRatePath, int BLOCKSIZE);
int Discount_Factors_Blocking_SSE(FTYPE *pdDiscountFactors, int iN,
                                  FTYPE dYears, FTYPE *pdRatePath,
                                  int BLOCKSIZE);
int HJM_Swaption_Blocking_SSE(FTYPE *pdSwaptionPrice,
                              FTYPE dStrike, FTYPE dCompounding,
                              FTYPE dMaturity, FTYPE dTenor,
                              FTYPE dPaymentInterval,
                              int iN, int iFactors, FTYPE dYears,
                              FTYPE *pdYield, FTYPE **ppdFactors,
                              long iRndSeed, long lTrials, int blocksize,
                              int tid);
int HJM_Swaption_Blocking(FTYPE *pdSwaptionPrice,
                          FTYPE dStrike, FTYPE dCompounding,
                          FTYPE dMaturity, FTYPE dTenor, FTYPE dPaymentInterval,
                          int iN, int iFactors, FTYPE dYears, FTYPE *pdYield,
                          FTYPE **ppdFactors,
                          long iRndSeed, long lTrials, int blocksize, int tid);
#ifndef __HJM_SECURITIES__
#define __HJM_SECURITIES__
int HJM_SimPath_Yield(FTYPE **ppdHJMPath, int iN, int iFactors, FTYPE dYears,
                      FTYPE *pdYield, FTYPE **ppdFactors);
int HJM_SimPath_Forward(FTYPE **ppdHJMPath, int iN, int iFactors, FTYPE dYears,
                        FTYPE *pdForward, FTYPE *pdTotalDrift,
                        FTYPE **ppdFactors, long *iSeed);
int HJM_Yield_to_Forward(FTYPE *pdForward, int iN, FTYPE *pdYield);
int HJM_Factors(FTYPE **ppdFactors, int iN, int iFactors, FTYPE *pdVol,
                FTYPE **ppdFacBreak);
int HJM_Drifts(FTYPE *pdTotalDrift, FTYPE **ppdDrifts, int iN, int iFactors,
               FTYPE dYears, FTYPE **ppdFactors);
int HJM_Correlations(FTYPE **ppdHJMCorr, int iN, int iFactors,
                     FTYPE **ppdFactors);
int HJM_Forward_to_Yield(FTYPE *pdYield, int iN, FTYPE *pdForward);
int Discount_Factors(FTYPE *pdDiscountFactors, int iN, FTYPE dYears,
                     FTYPE *pdRatePath);
FTYPE dMax(FTYPE dA, FTYPE dB);
#endif
#ifdef ENABLE_THREADS
#include <pthread.h>
#define MAX_THREAD 1024
#ifdef TBB_VERSION
#include "tbb/blocked_range.h"
#include "tbb/cache_aligned_allocator.h"
#include "tbb/parallel_for.h"
#include "tbb/task_scheduler_init.h"
tbb::cache_aligned_allocator<FTYPE> memory_ftype;
tbb::cache_aligned_allocator<parm> memory_parm;
#define TBB_GRAINSIZE 1
#endif
#endif
#ifdef ENABLE_PARSEC_HOOKS
#include <hooks.h>
#endif
int NUM_TRIALS = DEFAULT_NUM_TRIALS;
int nThreads = 1;
int nSwaptions = 1;
int iN = 11;
FTYPE dYears = 5.5;
int iFactors = 3;
parm *swaptions;
FTYPE *dSumSimSwaptionPrice_global_ptr;
FTYPE *dSumSquareSimSwaptionPrice_global_ptr;
int chunksize;
#ifdef TBB_VERSION
struct Worker {
  Worker() {}
  void operator()(const tbb::blocked_range<int> &range) const {
    FTYPE pdSwaptionPrice[2];
    int begin = range.begin();
    int end = range.end();
    for (int i = begin; i != end; i++) {
      int iSuccess = HJM_Swaption_Blocking(
          pdSwaptionPrice, swaptions[i].dStrike, swaptions[i].dCompounding,
          swaptions[i].dMaturity, swaptions[i].dTenor,
          swaptions[i].dPaymentInterval, swaptions[i].iN, swaptions[i].iFactors,
          swaptions[i].dYears, swaptions[i].pdYield, swaptions[i].ppdFactors,
          100, NUM_TRIALS, BLOCK_SIZE, 0);
      assert(iSuccess == 1);
      swaptions[i].dSimSwaptionMeanPrice = pdSwaptionPrice[0];
      swaptions[i].dSimSwaptionStdError = pdSwaptionPrice[1];
    }
  }
};
#endif
void *worker(void *arg) {
  int tid = *((int *)arg);
  FTYPE pdSwaptionPrice[2];
  drace_read(&nSwaptions, drace_tid(), 0, 149);
  drace_read(&nThreads, drace_tid(), 0, 149);
  int chunksize = nSwaptions / nThreads;
  int beg = tid * chunksize;
  int end = (tid + 1) * chunksize + 1;
  drace_read(&nThreads, drace_tid(), 0, 152);
  if (tid == nThreads - 1) {
    drace_read(&nSwaptions, drace_tid(), 0, 153);
    end = nSwaptions;
  }
  for (int i = beg; i < end; i++) {
    drace_read(&swaptions, drace_tid(), 0, 157);
    drace_read(&swaptions[i].dStrike, drace_tid(), 0, 157);
    drace_read(&swaptions[i].dCompounding, drace_tid(), 0, 157);
    drace_read(&swaptions[i].dMaturity, drace_tid(), 0, 158);
    drace_read(&swaptions[i].dTenor, drace_tid(), 0, 158);
    drace_read(&swaptions[i].dPaymentInterval, drace_tid(), 0, 159);
    drace_read(&swaptions[i].iN, drace_tid(), 0, 159);
    drace_read(&swaptions[i].iFactors, drace_tid(), 0, 159);
    drace_read(&swaptions[i].dYears, drace_tid(), 0, 160);
    drace_read(&swaptions[i].pdYield, drace_tid(), 0, 160);
    drace_read(&swaptions[i].ppdFactors, drace_tid(), 0, 160);
    drace_read(&NUM_TRIALS, drace_tid(), 0, 161);
    int iSuccess = HJM_Swaption_Blocking(
        pdSwaptionPrice, swaptions[i].dStrike, swaptions[i].dCompounding,
        swaptions[i].dMaturity, swaptions[i].dTenor,
        swaptions[i].dPaymentInterval, swaptions[i].iN, swaptions[i].iFactors,
        swaptions[i].dYears, swaptions[i].pdYield, swaptions[i].ppdFactors, 100,
        NUM_TRIALS, BLOCK_SIZE, 0);
    assert(iSuccess == 1);
    drace_read(&swaptions, drace_tid(), 0, 163);
    drace_write(&swaptions[i].dSimSwaptionMeanPrice, drace_tid(), 0, 163);
    swaptions[i].dSimSwaptionMeanPrice = pdSwaptionPrice[0];
    drace_read(&swaptions, drace_tid(), 0, 164);
    drace_write(&swaptions[i].dSimSwaptionStdError, drace_tid(), 0, 164);
    swaptions[i].dSimSwaptionStdError = pdSwaptionPrice[1];
  }
  return NULL;
}
int main(int argc, char *argv[]) {
  int iSuccess = 0;
  int i, j;
  FTYPE **factors = NULL;
#ifdef PARSEC_VERSION
#define __PARSEC_STRING(x) #x
#define __PARSEC_XSTRING(x) __PARSEC_STRING(x)
  printf(
      "PARSEC Benchmark Suite Version "__PARSEC_XSTRING(PARSEC_VERSION) "\n");
  fflush(NULL);
#else
  printf("PARSEC Benchmark Suite\n");
  fflush(NULL);
#endif
#ifdef ENABLE_PARSEC_HOOKS
  __parsec_bench_begin(__parsec_swaptions);
#endif
  if (argc == 1) {
    fprintf(
        stderr,
        " usage: \n\t-ns [number of swaptions (should be > number of "
        "threads]\n\t-sm [number of simulations]\n\t-nt [number of threads]\n");
    exit(1);
  }
  for (int j = 1; j < argc; j++) {
    if (!strcmp("-sm", argv[j])) {
      NUM_TRIALS = atoi(argv[++j]);
    } else if (!strcmp("-nt", argv[j])) {
      nThreads = atoi(argv[++j]);
    } else if (!strcmp("-ns", argv[j])) {
      nSwaptions = atoi(argv[++j]);
    } else {
      fprintf(stderr, " usage: \n\t-ns [number of swaptions (should be > "
                      "number of threads]\n\t-sm [number of "
                      "simulations]\n\t-nt [number of threads]\n");
    }
  }
  if (nSwaptions < nThreads) {
    nSwaptions = nThreads;
  }
  printf("Number of Simulations: %d,  Number of threads: %d Number of "
         "swaptions: %d\n",
         NUM_TRIALS, nThreads, nSwaptions);
#ifdef ENABLE_THREADS
#ifdef TBB_VERSION
  tbb::task_scheduler_init init(nThreads);
#else
  pthread_t *threads;
  pthread_attr_t pthread_custom_attr;
  if ((nThreads < 1) || (nThreads > MAX_THREAD)) {
    fprintf(stderr, "Number of threads must be between 1 and %d.\n",
            MAX_THREAD);
    exit(1);
  }
  threads = (pthread_t *)malloc(nThreads * sizeof(pthread_t));
  pthread_attr_init(&pthread_custom_attr);
#endif
  if ((nThreads < 1) || (nThreads > MAX_THREAD)) {
    fprintf(stderr, "Number of threads must be between 1 and %d.\n",
            MAX_THREAD);
    exit(1);
  }
#else
  if (nThreads != 1) {
    fprintf(stderr, "Number of threads must be 1 (serial version)\n");
    exit(1);
  }
#endif
  factors = dmatrix(0, iFactors - 1, 0, iN - 2);
  factors[0][0] = .01;
  factors[0][1] = .01;
  factors[0][2] = .01;
  factors[0][3] = .01;
  factors[0][4] = .01;
  factors[0][5] = .01;
  factors[0][6] = .01;
  factors[0][7] = .01;
  factors[0][8] = .01;
  factors[0][9] = .01;
  factors[1][0] = .009048;
  factors[1][1] = .008187;
  factors[1][2] = .007408;
  factors[1][3] = .006703;
  factors[1][4] = .006065;
  factors[1][5] = .005488;
  factors[1][6] = .004966;
  factors[1][7] = .004493;
  factors[1][8] = .004066;
  factors[1][9] = .003679;
  factors[2][0] = .001000;
  factors[2][1] = .000750;
  factors[2][2] = .000500;
  factors[2][3] = .000250;
  factors[2][4] = .000000;
  factors[2][5] = -.000250;
  factors[2][6] = -.000500;
  factors[2][7] = -.000750;
  factors[2][8] = -.001000;
  factors[2][9] = -.001250;
  swaptions =
#ifdef TBB_VERSION
      (parm *)memory_parm.allocate(sizeof(parm) * nSwaptions, NULL);
#else
      (parm *)malloc(sizeof(parm) * nSwaptions);
#endif
  int k;
  for (i = 0; i < nSwaptions; i++) {
    swaptions[i].Id = i;
    swaptions[i].iN = iN;
    swaptions[i].iFactors = iFactors;
    swaptions[i].dYears = dYears;
    swaptions[i].dStrike = .1;
    swaptions[i].dCompounding = 0;
    swaptions[i].dMaturity = 1;
    swaptions[i].dTenor = 2.0;
    swaptions[i].dPaymentInterval = 1.0;
    swaptions[i].pdYield = dvector(0, iN - 1);
    ;
    swaptions[i].pdYield[0] = .1;
    for (j = 1; j <= swaptions[i].iN - 1; ++j) {
      swaptions[i].pdYield[j] = swaptions[i].pdYield[j - 1] + .005;
    }
    swaptions[i].ppdFactors =
        dmatrix(0, swaptions[i].iFactors - 1, 0, swaptions[i].iN - 2);
    for (k = 0; k <= swaptions[i].iFactors - 1; ++k) {
      for (j = 0; j <= swaptions[i].iN - 2; ++j) {
        swaptions[i].ppdFactors[k][j] = factors[k][j];
      }
    }
  }
#ifdef ENABLE_PARSEC_HOOKS
  __parsec_roi_begin();
#endif
#ifdef ENABLE_THREADS
#ifdef TBB_VERSION
  Worker w;
  tbb::parallel_for(tbb::blocked_range<int>(0, nSwaptions, TBB_GRAINSIZE), w);
#else
  int threadIDs[nThreads];
  for (i = 0; i < nThreads; i++) {
    threadIDs[i] = i;
    pthread_create(&threads[i], &pthread_custom_attr, worker, &threadIDs[i]);
  }
  for (i = 0; i < nThreads; i++) {
    pthread_join(threads[i], NULL);
  }
  free(threads);
#endif
#else
  int threadID = 0;
  worker(&threadID);
#endif
#ifdef ENABLE_PARSEC_HOOKS
  __parsec_roi_end();
#endif
  for (i = 0; i < nSwaptions; i++) {
    fprintf(stderr, "Swaption%d: [SwaptionPrice: %.10lf StdError: %.10lf] \n",
            i, swaptions[i].dSimSwaptionMeanPrice,
            swaptions[i].dSimSwaptionStdError);
  }
  for (i = 0; i < nSwaptions; i++) {
    free_dvector(swaptions[i].pdYield, 0, swaptions[i].iN - 1);
    free_dmatrix(swaptions[i].ppdFactors, 0, swaptions[i].iFactors - 1, 0,
                 swaptions[i].iN - 2);
  }
#ifdef TBB_VERSION
  memory_parm.deallocate(swaptions, sizeof(parm));
#else
  free(swaptions);
#endif
#ifdef ENABLE_PARSEC_HOOKS
  __parsec_bench_end();
#endif
  return iSuccess;
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef TBB_VERSION
#include "tbb/blocked_range.h"
#include "tbb/cache_aligned_allocator.h"
#include "tbb/parallel_for.h"
#include "tbb/task_scheduler_init.h"
#include <pthread.h>
#define PARALLEL_B_GRAINSIZE 8
struct ParallelB {
  __volatile__ int l;
  FTYPE **pdZ;
  FTYPE **randZ;
  int BLOCKSIZE;
  int iN;
  ParallelB(FTYPE **pdZ_, FTYPE **randZ_, int BLOCKSIZE_, int iN_)
  {
    pdZ = pdZ_;
    randZ = randZ_;
    BLOCKSIZE = BLOCKSIZE_;
    iN = iN_;
  }
  void set_l(int l_) { l = l_; }
  void operator()(const tbb::blocked_range<int> &range) const {
    int begin = range.begin();
    int end = range.end();
    int b, j;
    for (b = begin; b != end; b++) {
      for (j = 1; j <= iN - 1; ++j) {
        pdZ[l][BLOCKSIZE * j + b] = CumNormalInv(randZ[l][BLOCKSIZE * j + b]);
      }
    }
  }
};
#endif
void serialB(FTYPE **pdZ, FTYPE **randZ, int BLOCKSIZE, int iN, int iFactors) {
  for (int l = 0; l <= iFactors - 1; ++l) {
    for (int b = 0; b < BLOCKSIZE; b++) {
      for (int j = 1; j <= iN - 1; ++j) {
        pdZ[l][BLOCKSIZE * j + b] = CumNormalInv(randZ[l][BLOCKSIZE * j + b]);
      }
    }
  }
}
int HJM_SimPath_Forward_Blocking(FTYPE **ppdHJMPath, int iN, int iFactors,
                                 FTYPE dYears, FTYPE *pdForward,
                                 FTYPE *pdTotalDrift, FTYPE **ppdFactors,
                                 long *lRndSeed, int BLOCKSIZE) {
  int iSuccess = 0;
  int i, j, l;
  FTYPE **pdZ;
  FTYPE **randZ;
  FTYPE dTotalShock;
  FTYPE ddelt, sqrt_ddelt;
  ddelt = (FTYPE)(dYears / iN);
  sqrt_ddelt = sqrt(ddelt);
  pdZ = dmatrix(0, iFactors - 1, 0, iN * BLOCKSIZE - 1);
  randZ = dmatrix(0, iFactors - 1, 0, iN * BLOCKSIZE - 1);
  for (int b = 0; b < BLOCKSIZE; b++) {
    for (j = 0; j <= iN - 1; j++) {
      ppdHJMPath[0][BLOCKSIZE * j + b] = pdForward[j];
      for (i = 1; i <= iN - 1; ++i) {
        ppdHJMPath[i][BLOCKSIZE * j + b] = 0;
      }
    }
  }
  for (int b = 0; b < BLOCKSIZE; b++) {
    for (int s = 0; s < 1; s++) {
      for (j = 1; j <= iN - 1; ++j) {
        for (l = 0; l <= iFactors - 1; ++l) {
          randZ[l][BLOCKSIZE * j + b + s] = RanUnif(lRndSeed);
        }
      }
    }
  }
#ifdef TBB_VERSION
  ParallelB B(pdZ, randZ, BLOCKSIZE, iN);
  for (l = 0; l <= iFactors - 1; ++l) {
    B.set_l(l);
    tbb::parallel_for(
        tbb::blocked_range<int>(0, BLOCKSIZE, PARALLEL_B_GRAINSIZE), B);
  }
#else
  serialB(pdZ, randZ, BLOCKSIZE, iN, iFactors);
#endif
  for (int b = 0; b < BLOCKSIZE; b++) {
    for (j = 1; j <= iN - 1; ++j) {
      for (l = 0; l <= iN - (j + 1); ++l) {
        dTotalShock = 0;
        for (i = 0; i <= iFactors - 1; ++i) {
          dTotalShock += ppdFactors[i][l] * pdZ[i][BLOCKSIZE * j + b];
        }
        ppdHJMPath[j][BLOCKSIZE * l + b] =
            ppdHJMPath[j - 1][BLOCKSIZE * (l + 1) + b] +
            pdTotalDrift[l] * ddelt + sqrt_ddelt * dTotalShock;
      }
    }
  }
  free_dmatrix(pdZ, 0, iFactors - 1, 0, iN * BLOCKSIZE - 1);
  free_dmatrix(randZ, 0, iFactors - 1, 0, iN * BLOCKSIZE - 1);
  iSuccess = 1;
  return iSuccess;
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int HJM_SimPath_Yield(FTYPE **ppdHJMPath, int iN, int iFactors, FTYPE dYears,
                      FTYPE *pdYield, FTYPE **ppdFactors, long *lRndSeed);
int HJM_SimPath_Forward(FTYPE **ppdHJMPath, int iN, int iFactors, FTYPE dYears,
                        FTYPE *pdForward, FTYPE *pdTotalDrift,
                        FTYPE **ppdFactors, long *lRndSeed);
int HJM_Yield_to_Forward(FTYPE *pdForward, int iN, FTYPE *pdYield);
int HJM_Factors(FTYPE **ppdFactors, int iN, int iFactors, FTYPE *pdVol,
                FTYPE **ppdFacBreak);
int HJM_Drifts(FTYPE *pdTotalDrift, FTYPE **ppdDrifts, int iN, int iFactors,
               FTYPE dYears, FTYPE **ppdFactors);
int HJM_Correlations(FTYPE **ppdHJMCorr, int iN, int iFactors,
                     FTYPE **ppdFactors);
int HJM_Forward_to_Yield(FTYPE *pdYield, int iN, FTYPE *pdForward);
int Discount_Factors(FTYPE *pdDiscountFactors, int iN, FTYPE dYears,
                     FTYPE *pdRatePath);
int HJM_SimPath_Yield(FTYPE **ppdHJMPath, int iN, int iFactors, FTYPE dYears,
                      FTYPE *pdYield, FTYPE **ppdFactors, long *lRndSeed) {
  int iSuccess = 0;
  FTYPE *pdForward;
  FTYPE **ppdDrifts;
  FTYPE *pdTotalDrift;
  pdForward = dvector(0, iN - 1);
  ppdDrifts = dmatrix(0, iFactors - 1, 0, iN - 2);
  pdTotalDrift = dvector(0, iN - 2);
  iSuccess = HJM_Yield_to_Forward(pdForward, iN, pdYield);
  if (iSuccess != 1) {
    free_dvector(pdForward, 0, iN - 1);
    free_dmatrix(ppdDrifts, 0, iFactors - 1, 0, iN - 2);
    free_dvector(pdTotalDrift, 0, iN - 1);
    return iSuccess;
  }
  iSuccess =
      HJM_Drifts(pdTotalDrift, ppdDrifts, iN, iFactors, dYears, ppdFactors);
  if (iSuccess != 1) {
    free_dvector(pdForward, 0, iN - 1);
    free_dmatrix(ppdDrifts, 0, iFactors - 1, 0, iN - 2);
    free_dvector(pdTotalDrift, 0, iN - 1);
    return iSuccess;
  }
  iSuccess = HJM_SimPath_Forward(ppdHJMPath, iN, iFactors, dYears, pdForward,
                                 pdTotalDrift, ppdFactors, lRndSeed);
  if (iSuccess != 1) {
    free_dvector(pdForward, 0, iN - 1);
    free_dmatrix(ppdDrifts, 0, iFactors - 1, 0, iN - 2);
    free_dvector(pdTotalDrift, 0, iN - 1);
    return iSuccess;
  }
  free_dvector(pdForward, 0, iN - 1);
  free_dmatrix(ppdDrifts, 0, iFactors - 1, 0, iN - 2);
  free_dvector(pdTotalDrift, 0, iN - 1);
  iSuccess = 1;
  return iSuccess;
}
int HJM_Yield_to_Forward(FTYPE *pdForward, int iN, FTYPE *pdYield) {
  int iSuccess = 0;
  int i;
  pdForward[0] = pdYield[0];
  for (i = 1; i <= iN - 1; ++i) {
    pdForward[i] = (i + 1) * pdYield[i] - i * pdYield[i - 1];
  }
  iSuccess = 1;
  return iSuccess;
}
int HJM_Factors(FTYPE **ppdFactors, int iN, int iFactors, FTYPE *pdVol,
                FTYPE **ppdFacBreak) {
  int i, j;
  int iSuccess = 0;
  for (i = 0; i <= iFactors - 1; ++i) {
    for (j = 0; j <= iN - 2; ++j) {
      ppdFactors[i][j] = sqrt((ppdFacBreak[i][j]) * (pdVol[j]) * (pdVol[j]));
    }
  }
  iSuccess = 1;
  return iSuccess;
}
int HJM_Drifts(FTYPE *pdTotalDrift, FTYPE **ppdDrifts, int iN, int iFactors,
               FTYPE dYears, FTYPE **ppdFactors) {
  int iSuccess = 0;
  int i, j, l;
  FTYPE ddelt = (FTYPE)(dYears / iN);
  FTYPE dSumVol;
  for (i = 0; i <= iFactors - 1; ++i) {
    ppdDrifts[i][0] = 0.5 * ddelt * (ppdFactors[i][0]) * (ppdFactors[i][0]);
  }
  for (i = 0; i <= iFactors - 1; ++i) {
    for (j = 1; j <= iN - 2; ++j) {
      ppdDrifts[i][j] = 0;
      for (l = 0; l <= j - 1; ++l) {
        ppdDrifts[i][j] -= ppdDrifts[i][l];
      }
      dSumVol = 0;
      for (l = 0; l <= j; ++l) {
        dSumVol += ppdFactors[i][l];
      }
      ppdDrifts[i][j] += 0.5 * ddelt * (dSumVol) * (dSumVol);
    }
  }
  for (i = 0; i <= iN - 2; ++i) {
    pdTotalDrift[i] = 0;
    for (j = 0; j <= iFactors - 1; ++j) {
      pdTotalDrift[i] += ppdDrifts[j][i];
    }
  }
  iSuccess = 1;
  return iSuccess;
}
int HJM_SimPath_Forward(FTYPE **ppdHJMPath, int iN, int iFactors, FTYPE dYears,
                        FTYPE *pdForward, FTYPE *pdTotalDrift,
                        FTYPE **ppdFactors, long *lRndSeed) {
  int iSuccess = 0;
  int i, j, l;
  FTYPE ddelt;
  FTYPE dTotalShock;
  FTYPE *pdZ;
  ddelt = (FTYPE)(dYears / iN);
  pdZ = dvector(0, iFactors - 1);
  for (i = 0; i <= iN - 1; ++i) {
    for (j = 0; j <= iN - 1; ++j) {
      ppdHJMPath[i][j] = 0;
    }
  }
  for (i = 0; i <= iN - 1; ++i) {
    ppdHJMPath[0][i] = pdForward[i];
  }
  for (j = 1; j <= iN - 1; ++j) {
    for (l = 0; l <= iFactors - 1; ++l) {
      pdZ[l] = CumNormalInv(RanUnif(lRndSeed));
    }
    for (l = 0; l <= iN - (j + 1); ++l) {
      dTotalShock = 0;
      for (i = 0; i <= iFactors - 1; ++i) {
        dTotalShock += ppdFactors[i][l] * pdZ[i];
      }
      ppdHJMPath[j][l] = ppdHJMPath[j - 1][l + 1] + pdTotalDrift[l] * ddelt +
                         sqrt(ddelt) * dTotalShock;
    }
  }
  free_dvector(pdZ, 0, iFactors - 1);
  iSuccess = 1;
  return iSuccess;
}
int HJM_Correlations(FTYPE **ppdHJMCorr, int iN, int iFactors,
                     FTYPE **ppdFactors) {
  int iSuccess = 0;
  int i, j, l;
  FTYPE *pdTotalVol;
  FTYPE **ppdWeights;
  pdTotalVol = dvector(0, iN - 2);
  ppdWeights = dmatrix(0, iFactors - 1, 0, iN - 2);
  for (i = 0; i <= iN - 2; ++i) {
    pdTotalVol[i] = 0;
    for (j = 0; j <= iFactors - 1; ++j) {
      pdTotalVol[i] += ppdFactors[j][i] * ppdFactors[j][i];
    }
    pdTotalVol[i] = sqrt(pdTotalVol[i]);
  }
  for (i = 0; i <= iN - 2; ++i) {
    for (j = 0; j <= iFactors - 1; ++j) {
      ppdWeights[j][i] = ppdFactors[j][i] / pdTotalVol[i];
    }
  }
  for (i = 0; i <= iN - 2; ++i) {
    for (j = 0; j <= iN - 2; ++j) {
      ppdHJMCorr[i][j] = 0;
    }
  }
  for (i = 0; i <= iN - 2; ++i) {
    for (j = i; j <= iN - 2; ++j) {
      for (l = 0; l <= iFactors - 1; ++l) {
        ppdHJMCorr[i][j] += ppdWeights[l][i] * ppdWeights[l][j];
      }
    }
  }
  free_dvector(pdTotalVol, 0, iN - 2);
  free_dmatrix(ppdWeights, 0, iFactors - 1, 0, iN - 2);
  iSuccess = 1;
  return iSuccess;
}
int HJM_Forward_to_Yield(FTYPE *pdYield, int iN, FTYPE *pdForward) {
  int iSuccess = 0;
  int i;
  pdYield[0] = pdForward[0];
  for (i = 1; i <= iN - 1; ++i) {
    pdYield[i] = (i * pdYield[i - 1] + pdForward[i]) / (i + 1);
  }
  iSuccess = 1;
  return iSuccess;
}
int Discount_Factors(FTYPE *pdDiscountFactors, int iN, FTYPE dYears,
                     FTYPE *pdRatePath) {
  int i, j;
  int iSuccess;
  FTYPE ddelt;
  ddelt = (FTYPE)(dYears / iN);
  for (i = 0; i <= iN - 1; ++i) {
    pdDiscountFactors[i] = 1.0;
  }
  for (i = 1; i <= iN - 1; ++i) {
    for (j = 0; j <= i - 1; ++j) {
      pdDiscountFactors[i] *= exp(-pdRatePath[j] * ddelt);
    }
  }
  iSuccess = 1;
  return iSuccess;
}
int Discount_Factors_opt(FTYPE *pdDiscountFactors, int iN, FTYPE dYears,
                         FTYPE *pdRatePath) {
  int i, j;
  int iSuccess;
  FTYPE ddelt;
  ddelt = (FTYPE)(dYears / iN);
  FTYPE *pdexpRes;
  pdexpRes = dvector(0, iN - 2);
  for (i = 0; i <= iN - 1; ++i) {
    pdDiscountFactors[i] = 1.0;
  }
  for (j = 0; j <= (i - 2); ++j) {
    pdexpRes[j] = -pdRatePath[j] * ddelt;
  }
  for (j = 0; j <= (i - 2); ++j) {
    pdexpRes[j] = exp(pdexpRes[j]);
  }
  for (i = 1; i <= iN - 1; ++i) {
    for (j = 0; j <= i - 1; ++j) {
      pdDiscountFactors[i] *= pdexpRes[j];
    }
  }
  free_dvector(pdexpRes, 0, iN - 2);
  iSuccess = 1;
  return iSuccess;
}
int Discount_Factors_Blocking(FTYPE *pdDiscountFactors, int iN, FTYPE dYears,
                              FTYPE *pdRatePath, int BLOCKSIZE) {
  int i, j, b;
  int iSuccess;
  FTYPE ddelt;
  ddelt = (FTYPE)(dYears / iN);
  FTYPE *pdexpRes;
  pdexpRes = dvector(0, (iN - 1) * BLOCKSIZE - 1);
  for (j = 0; j <= (iN - 1) * BLOCKSIZE - 1; ++j) {
    pdexpRes[j] = -pdRatePath[j] * ddelt;
  }
  for (j = 0; j <= (iN - 1) * BLOCKSIZE - 1; ++j) {
    pdexpRes[j] = exp(pdexpRes[j]);
  }
  for (i = 0; i < (iN)*BLOCKSIZE; ++i) {
    pdDiscountFactors[i] = 1.0;
  }
  for (i = 1; i <= iN - 1; ++i) {
    for (b = 0; b < BLOCKSIZE; b++) {
      for (j = 0; j <= i - 1; ++j) {
        pdDiscountFactors[i * BLOCKSIZE + b] *= pdexpRes[j * BLOCKSIZE + b];
      }
    }
  }
  free_dvector(pdexpRes, 0, (iN - 1) * BLOCKSIZE - 1);
  iSuccess = 1;
  return iSuccess;
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
FTYPE CumNormalInv(FTYPE u);
static FTYPE a[4] = {2.50662823884, -18.61500062529, 41.39119773534,
                     -25.44106049637};
static FTYPE b[4] = {-8.47351093090, 23.08336743743, -21.06224101826,
                     3.13082909833};
static FTYPE c[9] = {
    0.3374754822726147, 0.9761690190917186, 0.1607979714918209,
    0.0276438810333863, 0.0038405729373609, 0.0003951896511919,
    0.0000321767881768, 0.0000002888167364, 0.0000003960315187};
FTYPE CumNormalInv(FTYPE u) {
  FTYPE x, r;
  x = u - 0.5;
  if (fabs(x) < 0.42) {
    r = x * x;
    r = x * (((a[3] * r + a[2]) * r + a[1]) * r + a[0]) /
        ((((b[3] * r + b[2]) * r + b[1]) * r + b[0]) * r + 1.0);
    return (r);
  }
  r = u;
  if (x > 0.0) {
    r = 1.0 - u;
  }
  r = log(-log(r));
  r = c[0] +
      r * (c[1] +
           r * (c[2] +
                r * (c[3] +
                     r * (c[4] +
                          r * (c[5] + r * (c[6] + r * (c[7] + r * c[8])))))));
  if (x < 0.0) {
    r = -r;
  }
  return (r);
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
FTYPE RanUnif(long *s);
FTYPE RanUnif(long *s) {
  long ix, k1;
  FTYPE dRes;
  ix = *s;
  k1 = ix / 127773L;
  ix = 16807L * (ix - k1 * 127773L) - k1 * 2836L;
  if (ix < 0) {
    ix = ix + 2147483647L;
  }
  *s = ix;
  dRes = (ix * 4.656612875e-10);
  return (dRes);
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
int HJM_Swaption_Blocking(FTYPE *pdSwaptionPrice,
                          FTYPE dStrike, FTYPE dCompounding,
                          FTYPE dMaturity, FTYPE dTenor, FTYPE dPaymentInterval,
                          int iN, int iFactors, FTYPE dYears, FTYPE *pdYield,
                          FTYPE **ppdFactors,
                          long iRndSeed, long lTrials, int BLOCKSIZE, int tid)
{
  int iSuccess = 0;
  int i;
  int b;
  long l;
  FTYPE ddelt = (FTYPE)(dYears / iN);
  int iFreqRatio = (int)(dPaymentInterval / ddelt + 0.5);
  FTYPE dStrikeCont;
  if (dCompounding == 0) {
    dStrikeCont = dStrike;
  } else {
    dStrikeCont = (1 / dCompounding) * log(1 + dStrike * dCompounding);
  }
  int iSwapVectorLength;
  FTYPE **ppdHJMPath;
  FTYPE *pdForward;
  FTYPE **ppdDrifts;
  FTYPE *pdTotalDrift;
  ppdHJMPath = dmatrix(0, iN - 1, 0, iN * BLOCKSIZE - 1);
  pdForward = dvector(0, iN - 1);
  ppdDrifts = dmatrix(0, iFactors - 1, 0, iN - 2);
  pdTotalDrift = dvector(0, iN - 2);
  FTYPE *pdDiscountingRatePath;
  FTYPE *pdPayoffDiscountFactors;
  FTYPE *pdSwapRatePath;
  FTYPE *pdSwapDiscountFactors;
  FTYPE *pdSwapPayoffs;
  int iSwapStartTimeIndex;
  int iSwapTimePoints;
  FTYPE dSwapVectorYears;
  FTYPE dSwaptionPayoff;
  FTYPE dDiscSwaptionPayoff;
  FTYPE dFixedLegValue;
  FTYPE dSumSimSwaptionPrice;
  FTYPE dSumSquareSimSwaptionPrice;
  FTYPE dSimSwaptionMeanPrice;
  FTYPE dSimSwaptionStdError;
  pdPayoffDiscountFactors = dvector(0, iN * BLOCKSIZE - 1);
  pdDiscountingRatePath = dvector(0, iN * BLOCKSIZE - 1);
  iSwapVectorLength = (int)(iN - dMaturity / ddelt + 0.5);
  pdSwapRatePath = dvector(0, iSwapVectorLength * BLOCKSIZE - 1);
  pdSwapDiscountFactors = dvector(0, iSwapVectorLength * BLOCKSIZE - 1);
  pdSwapPayoffs = dvector(0, iSwapVectorLength - 1);
  iSwapStartTimeIndex = (int)(dMaturity / ddelt + 0.5);
  iSwapTimePoints = (int)(dTenor / ddelt + 0.5);
  dSwapVectorYears = (FTYPE)(iSwapVectorLength * ddelt);
  for (i = 0; i <= iSwapVectorLength - 1; ++i) {
    pdSwapPayoffs[i] = 0.0;
  }
  for (i = iFreqRatio; i <= iSwapTimePoints; i += iFreqRatio) {
    if (i != iSwapTimePoints) {
      pdSwapPayoffs[i] = exp(dStrikeCont * dPaymentInterval) - 1;
    }
    if (i == iSwapTimePoints) {
      pdSwapPayoffs[i] = exp(dStrikeCont * dPaymentInterval);
    }
  }
  iSuccess = HJM_Yield_to_Forward(pdForward, iN, pdYield);
  if (iSuccess != 1) {
    return iSuccess;
  }
  iSuccess =
      HJM_Drifts(pdTotalDrift, ppdDrifts, iN, iFactors, dYears, ppdFactors);
  if (iSuccess != 1) {
    return iSuccess;
  }
  dSumSimSwaptionPrice = 0.0;
  dSumSquareSimSwaptionPrice = 0.0;
  for (l = 0; l <= lTrials - 1; l += BLOCKSIZE) {
    iSuccess = HJM_SimPath_Forward_Blocking(ppdHJMPath, iN, iFactors, dYears,
                                            pdForward, pdTotalDrift, ppdFactors,
                                            &iRndSeed, BLOCKSIZE);
    if (iSuccess != 1) {
      return iSuccess;
    }
    for (i = 0; i <= iN - 1; ++i) {
      for (b = 0; b <= BLOCKSIZE - 1; b++) {
        pdDiscountingRatePath[BLOCKSIZE * i + b] = ppdHJMPath[i][0 + b];
      }
    }
    iSuccess = Discount_Factors_Blocking(pdPayoffDiscountFactors, iN, dYears,
                                         pdDiscountingRatePath, BLOCKSIZE);
    if (iSuccess != 1) {
      return iSuccess;
    }
    for (i = 0; i <= iSwapVectorLength - 1; ++i) {
      for (b = 0; b < BLOCKSIZE; b++) {
        pdSwapRatePath[i * BLOCKSIZE + b] =
            ppdHJMPath[iSwapStartTimeIndex][i * BLOCKSIZE + b];
      }
    }
    iSuccess =
        Discount_Factors_Blocking(pdSwapDiscountFactors, iSwapVectorLength,
                                  dSwapVectorYears, pdSwapRatePath, BLOCKSIZE);
    if (iSuccess != 1) {
      return iSuccess;
    }
    for (b = 0; b < BLOCKSIZE; b++) {
      dFixedLegValue = 0.0;
      for (i = 0; i <= iSwapVectorLength - 1; ++i) {
        dFixedLegValue +=
            pdSwapPayoffs[i] * pdSwapDiscountFactors[i * BLOCKSIZE + b];
      }
      dSwaptionPayoff = dMax(dFixedLegValue - 1.0, 0);
      dDiscSwaptionPayoff =
          dSwaptionPayoff *
          pdPayoffDiscountFactors[iSwapStartTimeIndex * BLOCKSIZE + b];
      dSumSimSwaptionPrice += dDiscSwaptionPayoff;
      dSumSquareSimSwaptionPrice += dDiscSwaptionPayoff * dDiscSwaptionPayoff;
    }
  }
  dSimSwaptionMeanPrice = dSumSimSwaptionPrice / lTrials;
  dSimSwaptionStdError =
      sqrt((dSumSquareSimSwaptionPrice -
            dSumSimSwaptionPrice * dSumSimSwaptionPrice / lTrials) /
           (lTrials - 1.0)) /
      sqrt((FTYPE)lTrials);
  pdSwaptionPrice[0] = dSimSwaptionMeanPrice;
  pdSwaptionPrice[1] = dSimSwaptionStdError;
  iSuccess = 1;
  return iSuccess;
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
void icdf_baseline(const int N, FTYPE *in, FTYPE *out) {
  register FTYPE z, r;
  const FTYPE a1 = -3.969683028665376e+01, a2 = 2.209460984245205e+02,
              a3 = -2.759285104469687e+02, a4 = 1.383577518672690e+02,
              a5 = -3.066479806614716e+01, a6 = 2.506628277459239e+00;
  const FTYPE b1 = -5.447609879822406e+01, b2 = 1.615858368580409e+02,
              b3 = -1.556989798598866e+02, b4 = 6.680131188771972e+01,
              b5 = -1.328068155288572e+01;
  const FTYPE c1 = -7.784894002430293e-03, c2 = -3.223964580411365e-01,
              c3 = -2.400758277161838e+00, c4 = -2.549732539343734e+00,
              c5 = 4.374664141464968e+00, c6 = 2.938163982698783e+00;
  const FTYPE
      d1 = 7.784695709041462e-03,
      d2 = 3.224671290700398e-01, d3 = 2.445134137142996e+00,
      d4 = 3.754408661907416e+00;
#define U_LOW 0.02425
  const FTYPE u_low = U_LOW, u_high = 1.0 - U_LOW;
  for (int i = 0; i < N; i++) {
    FTYPE u = in[i];
    if (u < u_low) {
      z = sqrt(-2.0 * log(u));
      z = (((((c1 * z + c2) * z + c3) * z + c4) * z + c5) * z + c6) /
          ((((d1 * z + d2) * z + d3) * z + d4) * z + 1.0);
    }
    else if (u <= u_high) {
      z = u - 0.5;
      r = z * z;
      z = (((((a1 * r + a2) * r + a3) * r + a4) * r + a5) * r + a6) * z /
          (((((b1 * r + b2) * r + b3) * r + b4) * r + b5) * r + 1.0);
    }
    else {
      z = sqrt(-2.0 * log(1.0 - u));
      z = -(((((c1 * z + c2) * z + c3) * z + c4) * z + c5) * z + c6) /
          ((((d1 * z + d2) * z + d3) * z + d4) * z + 1.0);
    }
    out[i] = z;
  }
  return;
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
FTYPE dMax(FTYPE dA, FTYPE dB);
FTYPE dMax(FTYPE dA, FTYPE dB) { return (dA > dB ? dA : dB); }
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define SWAP(a, b)                                                             \
  {                                                                            \
    temp = (a);                                                                \
    (a) = (b);                                                                 \
    (b) = temp;                                                                \
  }
int choldc(FTYPE **a, int n) {
  int i, j, k;
  FTYPE sum;
  for (i = 1; i <= n; i++) {
    for (j = i; j <= n; j++) {
      for (sum = a[i][j], k = i - 1; k >= 1; k--) {
        sum -= a[i][k] * a[j][k];
      }
      if (i == j) {
        if (sum <= 0.0) {
          return (0);
        }
        a[i][i] = sqrt(sum);
      } else {
        a[j][i] = sum / a[i][i];
      }
    }
  }
  for (i = 1; i <= n - 1; i++) {
    for (j = i + 1; j <= n; j++) {
      a[i][j] = 0.0;
    }
  }
  return (1);
}
void gaussj(FTYPE **a, int n, FTYPE **b, int m) {
  int *indxc, *indxr, *ipiv;
  int i, icol, irow, j, k, l, ll;
  FTYPE big, dum, pivinv, temp;
  indxc = ivector(1, n);
  indxr = ivector(1, n);
  ipiv = ivector(1, n);
  icol = -1;
  irow = -1;
  for (j = 1; j <= n; j++) {
    ipiv[j] = 0;
  }
  for (i = 1; i <= n; i++) {
    big = 0.0;
    for (j = 1; j <= n; j++) {
      if (ipiv[j] != 1) {
        for (k = 1; k <= n; k++) {
          if (ipiv[k] == 0) {
            if (fabs(a[j][k]) >= big) {
              big = fabs(a[j][k]);
              irow = j;
              icol = k;
            }
          } else if (ipiv[k] > 1) {
            nrerror("gaussj: Singular Matrix-1");
          }
        }
      }
    }
    ++(ipiv[icol]);
    if (irow != icol) {
      for (l = 1; l <= n; l++) {
        SWAP(a[irow][l], a[icol][l])
      }
      for (l = 1; l <= m; l++) {
        SWAP(b[irow][l], b[icol][l])
      }
    }
    indxr[i] = irow;
    indxc[i] = icol;
    if (a[icol][icol] == 0.0) {
      nrerror("gaussj: Singular Matrix-2");
    }
    pivinv = 1.0 / a[icol][icol];
    a[icol][icol] = 1.0;
    for (l = 1; l <= n; l++) {
      a[icol][l] *= pivinv;
    }
    for (l = 1; l <= m; l++) {
      b[icol][l] *= pivinv;
    }
    for (ll = 1; ll <= n; ll++) {
      if (ll != icol) {
        dum = a[ll][icol];
        a[ll][icol] = 0.0;
        for (l = 1; l <= n; l++) {
          a[ll][l] -= a[icol][l] * dum;
        }
        for (l = 1; l <= m; l++) {
          b[ll][l] -= b[icol][l] * dum;
        }
      }
    }
  }
  for (l = n; l >= 1; l--) {
    if (indxr[l] != indxc[l]) {
      for (k = 1; k <= n; k++) {
        SWAP(a[k][indxr[l]], a[k][indxc[l]]);
      }
    }
  }
  free_ivector(ipiv, 1, n);
  free_ivector(indxr, 1, n);
  free_ivector(indxc, 1, n);
}
#undef SWAP
#undef NRANSI
void nrerror(char error_text[]) {
  fprintf(stderr, "Numerical Recipes run-time error...\n");
  fprintf(stderr, "%s\n", error_text);
  fprintf(stderr, "...now exiting to system...\n");
  exit(1);
}
int *ivector(long nl, long nh)
{
  int *v;
  v = (int *)malloc((size_t)((nh - nl + 2) * sizeof(int)));
  if (!v) {
    nrerror("allocation failure in ivector()");
  }
  return v - nl + 1;
}
void free_ivector(int *v, long nl, long nh)
{
  free((char *)(v + nl - 1));
}
FTYPE *dvector(long nl, long nh) {
  FTYPE *v;
  v = (FTYPE *)malloc((size_t)((nh - nl + 2) * sizeof(FTYPE)));
  if (!v) {
    nrerror("allocation failure in dvector()");
  }
  return v - nl + 1;
}
void free_dvector(FTYPE *v, long nl, long nh) { free((char *)(v + nl - 1)); }
FTYPE **dmatrix(long nrl, long nrh, long ncl, long nch) {
  long i, nrow = nrh - nrl + 1, ncol = nch - ncl + 1;
  FTYPE **m;
  m = (FTYPE **)malloc((size_t)((nrow + 1) * sizeof(FTYPE *)));
  if (!m) {
    nrerror("allocation failure 1 in dmatrix()");
  }
  m += 1;
  m -= nrl;
  m[nrl] = (FTYPE *)malloc((size_t)((nrow * ncol + 1) * sizeof(FTYPE)));
  if (!m[nrl]) {
    nrerror("allocation failure 2 in dmatrix()");
  }
  m[nrl] += 1;
  m[nrl] -= ncl;
  for (i = nrl + 1; i <= nrh; i++) {
    m[i] = m[i - 1] + ncol;
  }
  return m;
}
void free_dmatrix(FTYPE **m, long nrl, long nrh, long ncl, long nch) {
  free((char *)(m[nrl] + ncl - 1));
  free((char *)(m + nrl - 1));
}
