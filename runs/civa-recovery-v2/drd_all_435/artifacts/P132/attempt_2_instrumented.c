#define MANUAL_CUTOFF
#define CDATE "2026"
#define CC "clang"
#define LD "clang"
#define CMESSAGE ""
#define LDFLAGS "-fopenmp"
#define CFLAGS "-fopenmp"
#include "drace_c.h"
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define MODEL OMP - TASKS
#ifdef FORCE_TIED_TASKS
#define BOTS_MODEL_DESC "OpenMP (using tied tasks)"
#else
#define BOTS_MODEL_DESC "OpenMP (using tasks)"
#endif
#define BOTS_APP_NAME "Strassen"
#define BOTS_APP_PARAMETERS_DESC "N=%d:Y=%d"
#define BOTS_APP_PARAMETERS_LIST , bots_arg_size, bots_app_cutoff_value
#define BOTS_APP_USES_ARG_SIZE
#define BOTS_APP_DEF_ARG_SIZE 1024
#define BOTS_APP_DESC_ARG_SIZE "Matrix Size"
#define BOTS_APP_USES_ARG_BLOCK
#define BOTS_APP_DEF_ARG_BLOCK 32
#define BOTS_APP_DESC_ARG_BLOCK "Matrix Block Size"
#define BOTS_APP_USES_ARG_CUTOFF
#define BOTS_APP_DEF_ARG_CUTOFF 64
#define BOTS_APP_DESC_ARG_CUTOFF "Strassen Cutoff"
#define BOTS_CUTOFF_DEF_VALUE 3
typedef double REAL;
typedef unsigned long PTR;
void init_matrix(int n, REAL *A, int an);
void strassen_main_par(REAL *A, REAL *B, REAL *C, int n);
void strassen_main_seq(REAL *A, REAL *B, REAL *C, int n);
int compare_matrix(int n, REAL *A, int an, REAL *B, int bn);
#define BOTS_APP_INIT                                                          \
  double *A, *B, *C, *D;                                                       \
  if ((bots_arg_size & (bots_arg_size - 1)) != 0 ||                            \
      (bots_arg_size % 16) != 0) {                                             \
    bots_message(                                                              \
        "Error: matrix size (%d) must be a power of 2 and a multiple of %d\n", \
        bots_arg_size, 16);                                                    \
    exit(1);                                                                   \
  }                                                                            \
  A = (double *)malloc(bots_arg_size * bots_arg_size * sizeof(double));        \
  B = (double *)malloc(bots_arg_size * bots_arg_size * sizeof(double));        \
  C = (double *)malloc(bots_arg_size * bots_arg_size * sizeof(double));        \
  D = (double *)malloc(bots_arg_size * bots_arg_size * sizeof(double));        \
  init_matrix(bots_arg_size, A, bots_arg_size);                                \
  init_matrix(bots_arg_size, B, bots_arg_size);
#define KERNEL_CALL strassen_main_par(C, A, B, bots_arg_size);
#define KERNEL_SEQ_CALL strassen_main_seq(D, A, B, bots_arg_size);
#define BOTS_APP_CHECK_USES_SEQ_RESULT
#define KERNEL_CHECK                                                           \
  compare_matrix(bots_arg_size, C, bots_arg_size, D, bots_arg_size);
#ifndef _BOTS_H_
#include <stdio.h>
#include <stdlib.h>
extern int bots_sequential_flag;
extern int bots_benchmark_flag;
extern int bots_check_flag;
extern int bots_result;
extern int bots_output_format;
extern int bots_print_header;
extern char bots_name[];
extern char bots_parameters[];
extern char bots_model[];
extern char bots_resources[];
extern char bots_exec_date[];
extern char bots_exec_message[];
extern char bots_comp_date[];
extern char bots_comp_message[];
extern char bots_cc[];
extern char bots_cflags[];
extern char bots_ld[];
extern char bots_ldflags[];
extern double bots_time_program;
extern double bots_time_sequential;
extern unsigned long long bots_number_of_tasks;
extern char bots_cutoff[];
extern int bots_cutoff_value;
extern int bots_app_cutoff_value;
extern int bots_app_cutoff_value_1;
extern int bots_app_cutoff_value_2;
extern int bots_arg_size;
extern int bots_arg_size_1;
extern int bots_arg_size_2;
long bots_usecs();
void bots_error(int error, char *message);
void bots_warning(int warning, char *message);
#define BOTS_RESULT_NA 0
#define BOTS_RESULT_SUCCESSFUL 1
#define BOTS_RESULT_UNSUCCESSFUL 2
#define BOTS_RESULT_NOT_REQUESTED 3
typedef enum {
  BOTS_VERBOSE_NONE = 0,
  BOTS_VERBOSE_DEFAULT,
  BOTS_VERBOSE_DEBUG
} bots_verbose_mode_t;
extern bots_verbose_mode_t bots_verbose_mode;
#define bots_message(msg, ...)                                                 \
  {                                                                            \
    if (bots_verbose_mode >= BOTS_VERBOSE_DEFAULT) {                           \
      fprintf(stdout, msg, ##__VA_ARGS__);                                     \
    }                                                                          \
  }
#ifdef BOTS_DEBUG
#define bots_debug(msg, ...)                                                   \
  {                                                                            \
    if (bots_verbose_mode >= BOTS_VERBOSE_DEBUG) {                             \
      fprintf(stdout, msg, ##__VA_ARGS__);                                     \
    }                                                                          \
  }
#define bots_debug_with_location_info(msg, ...)                                \
  {                                                                            \
    if (bots_verbose_mode >= BOTS_VERBOSE_DEBUG) {                             \
      fprintf(stdout, "%s:%d:%s:" msg, __FILE__, __LINE__, __func__,           \
              ##__VA_ARGS__);                                                  \
    }                                                                          \
  }
#else
#define bots_debug(msg, ...)
#define bots_debug_with_location_info(msg, ...)
#endif
#define FALSE 0
#define TRUE 1
#endif
#ifndef _STRASSEN_H
#define _STRASSEN_H
#define SizeAtWhichNaiveAlgorithmIsMoreEfficient 16
#define EPSILON (1.0E-6)
#define ELEM(A, an, i, j) (A[(i) * (an) + (j)])
void matrixmul(int n, REAL *A, int an, REAL *B, int bn, REAL *C, int cn);
void FastNaiveMatrixMultiply(REAL *C, REAL *A, REAL *B, unsigned MatrixSize,
                             unsigned RowWidthC, unsigned RowWidthA,
                             unsigned RowWidthB);
void FastAdditiveNaiveMatrixMultiply(REAL *C, REAL *A, REAL *B,
                                     unsigned MatrixSize, unsigned RowWidthC,
                                     unsigned RowWidthA, unsigned RowWidthB);
void MultiplyByDivideAndConquer(REAL *C, REAL *A, REAL *B, unsigned MatrixSize,
                                unsigned RowWidthC, unsigned RowWidthA,
                                unsigned RowWidthB, int AdditiveMode);
void OptimizedStrassenMultiply_par(REAL *C, REAL *A, REAL *B,
                                   unsigned MatrixSize, unsigned RowWidthC,
                                   unsigned RowWidthA, unsigned RowWidthB,
                                   int Depth);
void OptimizedStrassenMultiply_seq(REAL *C, REAL *A, REAL *B,
                                   unsigned MatrixSize, unsigned RowWidthC,
                                   unsigned RowWidthA, unsigned RowWidthB,
                                   int Depth);
REAL *alloc_matrix(int n);
#endif
void matrixmul(int n, REAL *A, int an, REAL *B, int bn, REAL *C, int cn) {
  int i, j, k;
  REAL s;
  for (i = 0; i < n; ++i) {
    for (j = 0; j < n; ++j) {
      s = 0.0;
      for (k = 0; k < n; ++k) {
        s += ELEM(A, an, i, k) * ELEM(B, bn, k, j);
      }
      ELEM(C, cn, i, j) = s;
    }
  }
}
void FastNaiveMatrixMultiply(REAL *C, REAL *A, REAL *B, unsigned MatrixSize,
                             unsigned RowWidthC, unsigned RowWidthA,
                             unsigned RowWidthB) {
  int tid = omp_get_thread_num();
  PTR RowWidthBInBytes = RowWidthB << 3;
  PTR RowWidthAInBytes = RowWidthA << 3;
  PTR MatrixWidthInBytes = MatrixSize << 3;
  PTR RowIncrementC = (RowWidthC - MatrixSize) << 3;
  unsigned Horizontal, Vertical;
  REAL *ARowStart = A;
  for (Vertical = 0; Vertical < MatrixSize; Vertical++) {
    for (Horizontal = 0; Horizontal < MatrixSize; Horizontal += 8) {
      REAL *BColumnStart = B + Horizontal;
      drace_read(ARowStart, tid, 1, 179);
      REAL FirstARowValue = *ARowStart++;
      drace_read(BColumnStart, tid, 1, 180);
      REAL Sum0 = FirstARowValue * (*BColumnStart);
      drace_read(BColumnStart + 1, tid, 1, 181);
      REAL Sum1 = FirstARowValue * (*(BColumnStart + 1));
      drace_read(BColumnStart + 2, tid, 1, 182);
      REAL Sum2 = FirstARowValue * (*(BColumnStart + 2));
      drace_read(BColumnStart + 3, tid, 1, 183);
      REAL Sum3 = FirstARowValue * (*(BColumnStart + 3));
      drace_read(BColumnStart + 4, tid, 1, 184);
      REAL Sum4 = FirstARowValue * (*(BColumnStart + 4));
      drace_read(BColumnStart + 5, tid, 1, 185);
      REAL Sum5 = FirstARowValue * (*(BColumnStart + 5));
      drace_read(BColumnStart + 6, tid, 1, 186);
      REAL Sum6 = FirstARowValue * (*(BColumnStart + 6));
      drace_read(BColumnStart + 7, tid, 1, 187);
      REAL Sum7 = FirstARowValue * (*(BColumnStart + 7));
      unsigned Products;
      for (Products = 1; Products < MatrixSize; Products++) {
        drace_read(ARowStart, tid, 1, 190);
        REAL ARowValue = *ARowStart++;
        BColumnStart = (REAL *)(((PTR)BColumnStart) + RowWidthBInBytes);
        drace_read(BColumnStart, tid, 1, 192);
        Sum0 += ARowValue * (*BColumnStart);
        drace_read(BColumnStart + 1, tid, 1, 193);
        Sum1 += ARowValue * (*(BColumnStart + 1));
        drace_read(BColumnStart + 2, tid, 1, 194);
        Sum2 += ARowValue * (*(BColumnStart + 2));
        drace_read(BColumnStart + 3, tid, 1, 195);
        Sum3 += ARowValue * (*(BColumnStart + 3));
        drace_read(BColumnStart + 4, tid, 1, 196);
        Sum4 += ARowValue * (*(BColumnStart + 4));
        drace_read(BColumnStart + 5, tid, 1, 197);
        Sum5 += ARowValue * (*(BColumnStart + 5));
        drace_read(BColumnStart + 6, tid, 1, 198);
        Sum6 += ARowValue * (*(BColumnStart + 6));
        drace_read(BColumnStart + 7, tid, 1, 199);
        Sum7 += ARowValue * (*(BColumnStart + 7));
      }
      ARowStart = (REAL *)(((PTR)ARowStart) - MatrixWidthInBytes);
      drace_write(C, tid, 1, 202);
      *(C) = Sum0;
      drace_write(C + 1, tid, 1, 203);
      *(C + 1) = Sum1;
      drace_write(C + 2, tid, 1, 204);
      *(C + 2) = Sum2;
      drace_write(C + 3, tid, 1, 205);
      *(C + 3) = Sum3;
      drace_write(C + 4, tid, 1, 206);
      *(C + 4) = Sum4;
      drace_write(C + 5, tid, 1, 207);
      *(C + 5) = Sum5;
      drace_write(C + 6, tid, 1, 208);
      *(C + 6) = Sum6;
      drace_write(C + 7, tid, 1, 209);
      *(C + 7) = Sum7;
      C += 8;
    }
    ARowStart = (REAL *)(((PTR)ARowStart) + RowWidthAInBytes);
    C = (REAL *)(((PTR)C) + RowIncrementC);
  }
}
void FastAdditiveNaiveMatrixMultiply(REAL *C, REAL *A, REAL *B,
                                     unsigned MatrixSize, unsigned RowWidthC,
                                     unsigned RowWidthA, unsigned RowWidthB) {
  int tid = omp_get_thread_num();
  PTR RowWidthBInBytes = RowWidthB << 3;
  PTR RowWidthAInBytes = RowWidthA << 3;
  PTR MatrixWidthInBytes = MatrixSize << 3;
  PTR RowIncrementC = (RowWidthC - MatrixSize) << 3;
  unsigned Horizontal, Vertical;
  REAL *ARowStart = A;
  for (Vertical = 0; Vertical < MatrixSize; Vertical++) {
    for (Horizontal = 0; Horizontal < MatrixSize; Horizontal += 8) {
      REAL *BColumnStart = B + Horizontal;
      drace_read(C, tid, 1, 228);
      REAL Sum0 = *C;
      drace_read(C + 1, tid, 1, 229);
      REAL Sum1 = *(C + 1);
      drace_read(C + 2, tid, 1, 230);
      REAL Sum2 = *(C + 2);
      drace_read(C + 3, tid, 1, 231);
      REAL Sum3 = *(C + 3);
      drace_read(C + 4, tid, 1, 232);
      REAL Sum4 = *(C + 4);
      drace_read(C + 5, tid, 1, 233);
      REAL Sum5 = *(C + 5);
      drace_read(C + 6, tid, 1, 234);
      REAL Sum6 = *(C + 6);
      drace_read(C + 7, tid, 1, 235);
      REAL Sum7 = *(C + 7);
      unsigned Products;
      for (Products = 0; Products < MatrixSize; Products++) {
        drace_read(ARowStart, tid, 1, 238);
        REAL ARowValue = *ARowStart++;
        drace_read(BColumnStart, tid, 1, 239);
        Sum0 += ARowValue * (*BColumnStart);
        drace_read(BColumnStart + 1, tid, 1, 240);
        Sum1 += ARowValue * (*(BColumnStart + 1));
        drace_read(BColumnStart + 2, tid, 1, 241);
        Sum2 += ARowValue * (*(BColumnStart + 2));
        drace_read(BColumnStart + 3, tid, 1, 242);
        Sum3 += ARowValue * (*(BColumnStart + 3));
        drace_read(BColumnStart + 4, tid, 1, 243);
        Sum4 += ARowValue * (*(BColumnStart + 4));
        drace_read(BColumnStart + 5, tid, 1, 244);
        Sum5 += ARowValue * (*(BColumnStart + 5));
        drace_read(BColumnStart + 6, tid, 1, 245);
        Sum6 += ARowValue * (*(BColumnStart + 6));
        drace_read(BColumnStart + 7, tid, 1, 246);
        Sum7 += ARowValue * (*(BColumnStart + 7));
        BColumnStart = (REAL *)(((PTR)BColumnStart) + RowWidthBInBytes);
      }
      ARowStart = (REAL *)(((PTR)ARowStart) - MatrixWidthInBytes);
      drace_write(C, tid, 1, 250);
      *(C) = Sum0;
      drace_write(C + 1, tid, 1, 251);
      *(C + 1) = Sum1;
      drace_write(C + 2, tid, 1, 252);
      *(C + 2) = Sum2;
      drace_write(C + 3, tid, 1, 253);
      *(C + 3) = Sum3;
      drace_write(C + 4, tid, 1, 254);
      *(C + 4) = Sum4;
      drace_write(C + 5, tid, 1, 255);
      *(C + 5) = Sum5;
      drace_write(C + 6, tid, 1, 256);
      *(C + 6) = Sum6;
      drace_write(C + 7, tid, 1, 257);
      *(C + 7) = Sum7;
      C += 8;
    }
    ARowStart = (REAL *)(((PTR)ARowStart) + RowWidthAInBytes);
    C = (REAL *)(((PTR)C) + RowIncrementC);
  }
}
void MultiplyByDivideAndConquer(REAL *C, REAL *A, REAL *B, unsigned MatrixSize,
                                unsigned RowWidthC, unsigned RowWidthA,
                                unsigned RowWidthB, int AdditiveMode) {
#define A00 A
#define B00 B
#define C00 C
  REAL *A01, *A10, *A11, *B01, *B10, *B11, *C01, *C10, *C11;
  unsigned QuadrantSize = MatrixSize >> 1;
  A01 = A00 + QuadrantSize;
  A10 = A00 + RowWidthA * QuadrantSize;
  A11 = A10 + QuadrantSize;
  B01 = B00 + QuadrantSize;
  B10 = B00 + RowWidthB * QuadrantSize;
  B11 = B10 + QuadrantSize;
  C01 = C00 + QuadrantSize;
  C10 = C00 + RowWidthC * QuadrantSize;
  C11 = C10 + QuadrantSize;
  if (QuadrantSize > SizeAtWhichNaiveAlgorithmIsMoreEfficient) {
    MultiplyByDivideAndConquer(C00, A00, B00, QuadrantSize, RowWidthC,
                               RowWidthA, RowWidthB, AdditiveMode);
    MultiplyByDivideAndConquer(C01, A00, B01, QuadrantSize, RowWidthC,
                               RowWidthA, RowWidthB, AdditiveMode);
    MultiplyByDivideAndConquer(C11, A10, B01, QuadrantSize, RowWidthC,
                               RowWidthA, RowWidthB, AdditiveMode);
    MultiplyByDivideAndConquer(C10, A10, B00, QuadrantSize, RowWidthC,
                               RowWidthA, RowWidthB, AdditiveMode);
    MultiplyByDivideAndConquer(C00, A01, B10, QuadrantSize, RowWidthC,
                               RowWidthA, RowWidthB, 1);
    MultiplyByDivideAndConquer(C01, A01, B11, QuadrantSize, RowWidthC,
                               RowWidthA, RowWidthB, 1);
    MultiplyByDivideAndConquer(C11, A11, B11, QuadrantSize, RowWidthC,
                               RowWidthA, RowWidthB, 1);
    MultiplyByDivideAndConquer(C10, A11, B10, QuadrantSize, RowWidthC,
                               RowWidthA, RowWidthB, 1);
  } else {
    if (AdditiveMode) {
      FastAdditiveNaiveMatrixMultiply(C00, A00, B00, QuadrantSize, RowWidthC,
                                      RowWidthA, RowWidthB);
      FastAdditiveNaiveMatrixMultiply(C01, A00, B01, QuadrantSize, RowWidthC,
                                      RowWidthA, RowWidthB);
      FastAdditiveNaiveMatrixMultiply(C11, A10, B01, QuadrantSize, RowWidthC,
                                      RowWidthA, RowWidthB);
      FastAdditiveNaiveMatrixMultiply(C10, A10, B00, QuadrantSize, RowWidthC,
                                      RowWidthA, RowWidthB);
    } else {
      FastNaiveMatrixMultiply(C00, A00, B00, QuadrantSize, RowWidthC, RowWidthA,
                              RowWidthB);
      FastNaiveMatrixMultiply(C01, A00, B01, QuadrantSize, RowWidthC, RowWidthA,
                              RowWidthB);
      FastNaiveMatrixMultiply(C11, A10, B01, QuadrantSize, RowWidthC, RowWidthA,
                              RowWidthB);
      FastNaiveMatrixMultiply(C10, A10, B00, QuadrantSize, RowWidthC, RowWidthA,
                              RowWidthB);
    }
    FastAdditiveNaiveMatrixMultiply(C00, A01, B10, QuadrantSize, RowWidthC,
                                    RowWidthA, RowWidthB);
    FastAdditiveNaiveMatrixMultiply(C01, A01, B11, QuadrantSize, RowWidthC,
                                    RowWidthA, RowWidthB);
    FastAdditiveNaiveMatrixMultiply(C11, A11, B11, QuadrantSize, RowWidthC,
                                    RowWidthA, RowWidthB);
    FastAdditiveNaiveMatrixMultiply(C10, A11, B10, QuadrantSize, RowWidthC,
                                    RowWidthA, RowWidthB);
  }
  return;
}
void OptimizedStrassenMultiply_seq(REAL *C, REAL *A, REAL *B,
                                   unsigned MatrixSize, unsigned RowWidthC,
                                   unsigned RowWidthA, unsigned RowWidthB,
                                   int Depth) {
  unsigned QuadrantSize = MatrixSize >> 1;
  unsigned QuadrantSizeInBytes =
      sizeof(REAL) * QuadrantSize * QuadrantSize + 32;
  unsigned Column, Row;
  REAL *A12, *B12, *C12, *A21, *B21, *C21, *A22, *B22, *C22;
  REAL *S1, *S2, *S3, *S4, *S5, *S6, *S7, *S8, *M2, *M5, *T1sMULT;
#define T2sMULT C22
#define NumberOfVariables 11
  PTR TempMatrixOffset = 0;
  PTR MatrixOffsetA = 0;
  PTR MatrixOffsetB = 0;
  char *Heap;
  void *StartHeap;
  PTR RowIncrementA = (RowWidthA - QuadrantSize) << 3;
  PTR RowIncrementB = (RowWidthB - QuadrantSize) << 3;
  PTR RowIncrementC = (RowWidthC - QuadrantSize) << 3;
  if (MatrixSize <= bots_app_cutoff_value) {
    MultiplyByDivideAndConquer(C, A, B, MatrixSize, RowWidthC, RowWidthA,
                               RowWidthB, 0);
    return;
  }
#define A11 A
#define B11 B
#define C11 C
  A12 = A11 + QuadrantSize;
  B12 = B11 + QuadrantSize;
  C12 = C11 + QuadrantSize;
  A21 = A + (RowWidthA * QuadrantSize);
  B21 = B + (RowWidthB * QuadrantSize);
  C21 = C + (RowWidthC * QuadrantSize);
  A22 = A21 + QuadrantSize;
  B22 = B21 + QuadrantSize;
  C22 = C21 + QuadrantSize;
  StartHeap = Heap = (char *)malloc(QuadrantSizeInBytes * NumberOfVariables);
  if (((PTR)Heap) & 31) {
    Heap = (char *)(((PTR)Heap) + 32 - (((PTR)Heap) & 31));
  }
  S1 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S2 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S3 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S4 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S5 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S6 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S7 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S8 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  M2 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  M5 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  T1sMULT = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  for (Row = 0; Row < QuadrantSize; Row++) {
    for (Column = 0; Column < QuadrantSize; Column++) {
#define E(Matrix) (*(REAL *)(((PTR)Matrix) + TempMatrixOffset))
#define EA(Matrix) (*(REAL *)(((PTR)Matrix) + MatrixOffsetA))
#define EB(Matrix) (*(REAL *)(((PTR)Matrix) + MatrixOffsetB))
      E(S4) = EA(A12) - (E(S2) = (E(S1) = EA(A21) + EA(A22)) - EA(A11));
      E(S8) = (E(S6) = EB(B22) - (E(S5) = EB(B12) - EB(B11))) - EB(B21);
      E(S3) = EA(A11) - EA(A21);
      E(S7) = EB(B22) - EB(B12);
      TempMatrixOffset += sizeof(REAL);
      MatrixOffsetA += sizeof(REAL);
      MatrixOffsetB += sizeof(REAL);
    }
    MatrixOffsetA += RowIncrementA;
    MatrixOffsetB += RowIncrementB;
  }
  OptimizedStrassenMultiply_seq(M2, A11, B11, QuadrantSize, QuadrantSize,
                                RowWidthA, RowWidthB, Depth + 1);
  OptimizedStrassenMultiply_seq(M5, S1, S5, QuadrantSize, QuadrantSize,
                                QuadrantSize, QuadrantSize, Depth + 1);
  OptimizedStrassenMultiply_seq(T1sMULT, S2, S6, QuadrantSize, QuadrantSize,
                                QuadrantSize, QuadrantSize, Depth + 1);
  OptimizedStrassenMultiply_seq(C22, S3, S7, QuadrantSize, RowWidthC,
                                QuadrantSize, QuadrantSize, Depth + 1);
  OptimizedStrassenMultiply_seq(C11, A12, B21, QuadrantSize, RowWidthC,
                                RowWidthA, RowWidthB, Depth + 1);
  OptimizedStrassenMultiply_seq(C12, S4, B22, QuadrantSize, RowWidthC,
                                QuadrantSize, RowWidthB, Depth + 1);
  OptimizedStrassenMultiply_seq(C21, A22, S8, QuadrantSize, RowWidthC,
                                RowWidthA, QuadrantSize, Depth + 1);
  for (Row = 0; Row < QuadrantSize; Row++) {
    for (Column = 0; Column < QuadrantSize; Column += 4) {
      REAL LocalM5_0 = *(M5);
      REAL LocalM5_1 = *(M5 + 1);
      REAL LocalM5_2 = *(M5 + 2);
      REAL LocalM5_3 = *(M5 + 3);
      REAL LocalM2_0 = *(M2);
      REAL LocalM2_1 = *(M2 + 1);
      REAL LocalM2_2 = *(M2 + 2);
      REAL LocalM2_3 = *(M2 + 3);
      REAL T1_0 = *(T1sMULT) + LocalM2_0;
      REAL T1_1 = *(T1sMULT + 1) + LocalM2_1;
      REAL T1_2 = *(T1sMULT + 2) + LocalM2_2;
      REAL T1_3 = *(T1sMULT + 3) + LocalM2_3;
      REAL T2_0 = *(C22) + T1_0;
      REAL T2_1 = *(C22 + 1) + T1_1;
      REAL T2_2 = *(C22 + 2) + T1_2;
      REAL T2_3 = *(C22 + 3) + T1_3;
      (*(C11)) += LocalM2_0;
      (*(C11 + 1)) += LocalM2_1;
      (*(C11 + 2)) += LocalM2_2;
      (*(C11 + 3)) += LocalM2_3;
      (*(C12)) += LocalM5_0 + T1_0;
      (*(C12 + 1)) += LocalM5_1 + T1_1;
      (*(C12 + 2)) += LocalM5_2 + T1_2;
      (*(C12 + 3)) += LocalM5_3 + T1_3;
      (*(C22)) = LocalM5_0 + T2_0;
      (*(C22 + 1)) = LocalM5_1 + T2_1;
      (*(C22 + 2)) = LocalM5_2 + T2_2;
      (*(C22 + 3)) = LocalM5_3 + T2_3;
      (*(C21)) = (-*(C21)) + T2_0;
      (*(C21 + 1)) = (-*(C21 + 1)) + T2_1;
      (*(C21 + 2)) = (-*(C21 + 2)) + T2_2;
      (*(C21 + 3)) = (-*(C21 + 3)) + T2_3;
      M5 += 4;
      M2 += 4;
      T1sMULT += 4;
      C11 += 4;
      C12 += 4;
      C21 += 4;
      C22 += 4;
    }
    C11 = (REAL *)(((PTR)C11) + RowIncrementC);
    C12 = (REAL *)(((PTR)C12) + RowIncrementC);
    C21 = (REAL *)(((PTR)C21) + RowIncrementC);
    C22 = (REAL *)(((PTR)C22) + RowIncrementC);
  }
  free(StartHeap);
}
#if defined(IF_CUTOFF)
void OptimizedStrassenMultiply_par(REAL *C, REAL *A, REAL *B,
                                   unsigned MatrixSize, unsigned RowWidthC,
                                   unsigned RowWidthA, unsigned RowWidthB,
                                   int Depth) {
  unsigned QuadrantSize = MatrixSize >> 1;
  unsigned QuadrantSizeInBytes =
      sizeof(REAL) * QuadrantSize * QuadrantSize + 32;
  unsigned Column, Row;
  REAL *A12, *B12, *C12, *A21, *B21, *C21, *A22, *B22, *C22;
  REAL *S1, *S2, *S3, *S4, *S5, *S6, *S7, *S8, *M2, *M5, *T1sMULT;
#define T2sMULT C22
#define NumberOfVariables 11
  PTR TempMatrixOffset = 0;
  PTR MatrixOffsetA = 0;
  PTR MatrixOffsetB = 0;
  char *Heap;
  void *StartHeap;
  PTR RowIncrementA = (RowWidthA - QuadrantSize) << 3;
  PTR RowIncrementB = (RowWidthB - QuadrantSize) << 3;
  PTR RowIncrementC = (RowWidthC - QuadrantSize) << 3;
  if (MatrixSize <= bots_app_cutoff_value) {
    MultiplyByDivideAndConquer(C, A, B, MatrixSize, RowWidthC, RowWidthA,
                               RowWidthB, 0);
    return;
  }
#define A11 A
#define B11 B
#define C11 C
  A12 = A11 + QuadrantSize;
  B12 = B11 + QuadrantSize;
  C12 = C11 + QuadrantSize;
  A21 = A + (RowWidthA * QuadrantSize);
  B21 = B + (RowWidthB * QuadrantSize);
  C21 = C + (RowWidthC * QuadrantSize);
  A22 = A21 + QuadrantSize;
  B22 = B21 + QuadrantSize;
  C22 = C21 + QuadrantSize;
  StartHeap = Heap = (char *)malloc(QuadrantSizeInBytes * NumberOfVariables);
  if (((PTR)Heap) & 31) {
    Heap = (char *)(((PTR)Heap) + 32 - (((PTR)Heap) & 31));
  }
  S1 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S2 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S3 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S4 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S5 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S6 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S7 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S8 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  M2 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  M5 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  T1sMULT = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  for (Row = 0; Row < QuadrantSize; Row++) {
    for (Column = 0; Column < QuadrantSize; Column++) {
#define E(Matrix) (*(REAL *)(((PTR)Matrix) + TempMatrixOffset))
#define EA(Matrix) (*(REAL *)(((PTR)Matrix) + MatrixOffsetA))
#define EB(Matrix) (*(REAL *)(((PTR)Matrix) + MatrixOffsetB))
      E(S4) = EA(A12) - (E(S2) = (E(S1) = EA(A21) + EA(A22)) - EA(A11));
      E(S8) = (E(S6) = EB(B22) - (E(S5) = EB(B12) - EB(B11))) - EB(B21);
      E(S3) = EA(A11) - EA(A21);
      E(S7) = EB(B22) - EB(B12);
      TempMatrixOffset += sizeof(REAL);
      MatrixOffsetA += sizeof(REAL);
      MatrixOffsetB += sizeof(REAL);
    }
    MatrixOffsetA += RowIncrementA;
    MatrixOffsetB += RowIncrementB;
  }
#pragma omp task untied if (Depth < bots_cutoff_value)
  OptimizedStrassenMultiply_par(M2, A11, B11, QuadrantSize, QuadrantSize,
                                RowWidthA, RowWidthB, Depth + 1);
#pragma omp task untied if (Depth < bots_cutoff_value)
  OptimizedStrassenMultiply_par(M5, S1, S5, QuadrantSize, QuadrantSize,
                                QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied if (Depth < bots_cutoff_value)
  OptimizedStrassenMultiply_par(T1sMULT, S2, S6, QuadrantSize, QuadrantSize,
                                QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied if (Depth < bots_cutoff_value)
  OptimizedStrassenMultiply_par(C22, S3, S7, QuadrantSize, RowWidthC,
                                QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied if (Depth < bots_cutoff_value)
  OptimizedStrassenMultiply_par(C11, A12, B21, QuadrantSize, RowWidthC,
                                RowWidthA, RowWidthB, Depth + 1);
#pragma omp task untied if (Depth < bots_cutoff_value)
  OptimizedStrassenMultiply_par(C12, S4, B22, QuadrantSize, RowWidthC,
                                QuadrantSize, RowWidthB, Depth + 1);
#pragma omp task untied if (Depth < bots_cutoff_value)
  OptimizedStrassenMultiply_par(C21, A22, S8, QuadrantSize, RowWidthC,
                                RowWidthA, QuadrantSize, Depth + 1);
#pragma omp taskwait
  for (Row = 0; Row < QuadrantSize; Row++) {
    for (Column = 0; Column < QuadrantSize; Column += 4) {
      REAL LocalM5_0 = *(M5);
      REAL LocalM5_1 = *(M5 + 1);
      REAL LocalM5_2 = *(M5 + 2);
      REAL LocalM5_3 = *(M5 + 3);
      REAL LocalM2_0 = *(M2);
      REAL LocalM2_1 = *(M2 + 1);
      REAL LocalM2_2 = *(M2 + 2);
      REAL LocalM2_3 = *(M2 + 3);
      REAL T1_0 = *(T1sMULT) + LocalM2_0;
      REAL T1_1 = *(T1sMULT + 1) + LocalM2_1;
      REAL T1_2 = *(T1sMULT + 2) + LocalM2_2;
      REAL T1_3 = *(T1sMULT + 3) + LocalM2_3;
      REAL T2_0 = *(C22) + T1_0;
      REAL T2_1 = *(C22 + 1) + T1_1;
      REAL T2_2 = *(C22 + 2) + T1_2;
      REAL T2_3 = *(C22 + 3) + T1_3;
      (*(C11)) += LocalM2_0;
      (*(C11 + 1)) += LocalM2_1;
      (*(C11 + 2)) += LocalM2_2;
      (*(C11 + 3)) += LocalM2_3;
      (*(C12)) += LocalM5_0 + T1_0;
      (*(C12 + 1)) += LocalM5_1 + T1_1;
      (*(C12 + 2)) += LocalM5_2 + T1_2;
      (*(C12 + 3)) += LocalM5_3 + T1_3;
      (*(C22)) = LocalM5_0 + T2_0;
      (*(C22 + 1)) = LocalM5_1 + T2_1;
      (*(C22 + 2)) = LocalM5_2 + T2_2;
      (*(C22 + 3)) = LocalM5_3 + T2_3;
      (*(C21)) = (-*(C21)) + T2_0;
      (*(C21 + 1)) = (-*(C21 + 1)) + T2_1;
      (*(C21 + 2)) = (-*(C21 + 2)) + T2_2;
      (*(C21 + 3)) = (-*(C21 + 3)) + T2_3;
      M5 += 4;
      M2 += 4;
      T1sMULT += 4;
      C11 += 4;
      C12 += 4;
      C21 += 4;
      C22 += 4;
    }
    C11 = (REAL *)(((PTR)C11) + RowIncrementC);
    C12 = (REAL *)(((PTR)C12) + RowIncrementC);
    C21 = (REAL *)(((PTR)C21) + RowIncrementC);
    C22 = (REAL *)(((PTR)C22) + RowIncrementC);
  }
  free(StartHeap);
}
#elif defined(MANUAL_CUTOFF)
void OptimizedStrassenMultiply_par(REAL *C, REAL *A, REAL *B,
                                   unsigned MatrixSize, unsigned RowWidthC,
                                   unsigned RowWidthA, unsigned RowWidthB,
                                   int Depth) {
  int tid = omp_get_thread_num();
  unsigned QuadrantSize = MatrixSize >> 1;
  unsigned QuadrantSizeInBytes =
      sizeof(REAL) * QuadrantSize * QuadrantSize + 32;
  unsigned Column, Row;
  REAL *A12, *B12, *C12, *A21, *B21, *C21, *A22, *B22, *C22;
  REAL *S1, *S2, *S3, *S4, *S5, *S6, *S7, *S8, *M2, *M5, *T1sMULT;
#define T2sMULT C22
#define NumberOfVariables 11
  PTR TempMatrixOffset = 0;
  PTR MatrixOffsetA = 0;
  PTR MatrixOffsetB = 0;
  char *Heap;
  void *StartHeap;
  PTR RowIncrementA = (RowWidthA - QuadrantSize) << 3;
  PTR RowIncrementB = (RowWidthB - QuadrantSize) << 3;
  PTR RowIncrementC = (RowWidthC - QuadrantSize) << 3;
  drace_read(&bots_app_cutoff_value, tid, 1, 643);
  if (MatrixSize <= bots_app_cutoff_value) {
    MultiplyByDivideAndConquer(C, A, B, MatrixSize, RowWidthC, RowWidthA,
                               RowWidthB, 0);
    return;
  }
#define A11 A
#define B11 B
#define C11 C
  A12 = A11 + QuadrantSize;
  B12 = B11 + QuadrantSize;
  C12 = C11 + QuadrantSize;
  A21 = A + (RowWidthA * QuadrantSize);
  B21 = B + (RowWidthB * QuadrantSize);
  C21 = C + (RowWidthC * QuadrantSize);
  A22 = A21 + QuadrantSize;
  B22 = B21 + QuadrantSize;
  C22 = C21 + QuadrantSize;
  StartHeap = Heap = (char *)malloc(QuadrantSizeInBytes * NumberOfVariables);
  if (((PTR)Heap) & 31) {
    Heap = (char *)(((PTR)Heap) + 32 - (((PTR)Heap) & 31));
  }
  S1 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S2 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S3 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S4 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S5 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S6 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S7 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S8 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  M2 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  M5 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  T1sMULT = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  for (Row = 0; Row < QuadrantSize; Row++) {
    for (Column = 0; Column < QuadrantSize; Column++) {
#define E(Matrix) (*(REAL *)(((PTR)Matrix) + TempMatrixOffset))
#define EA(Matrix) (*(REAL *)(((PTR)Matrix) + MatrixOffsetA))
#define EB(Matrix) (*(REAL *)(((PTR)Matrix) + MatrixOffsetB))
      drace_read((REAL *)(((PTR)A12) + MatrixOffsetA), tid, 1, 691);
      drace_read((REAL *)(((PTR)A21) + MatrixOffsetA), tid, 1, 691);
      drace_read((REAL *)(((PTR)A22) + MatrixOffsetA), tid, 1, 691);
      drace_read((REAL *)(((PTR)A11) + MatrixOffsetA), tid, 1, 691);
      drace_write((REAL *)(((PTR)S1) + TempMatrixOffset), tid, 1, 691);
      drace_write((REAL *)(((PTR)S2) + TempMatrixOffset), tid, 1, 691);
      drace_write((REAL *)(((PTR)S4) + TempMatrixOffset), tid, 1, 691);
      E(S4) = EA(A12) - (E(S2) = (E(S1) = EA(A21) + EA(A22)) - EA(A11));
      drace_read((REAL *)(((PTR)B22) + MatrixOffsetB), tid, 1, 692);
      drace_read((REAL *)(((PTR)B12) + MatrixOffsetB), tid, 1, 692);
      drace_read((REAL *)(((PTR)B11) + MatrixOffsetB), tid, 1, 692);
      drace_read((REAL *)(((PTR)B21) + MatrixOffsetB), tid, 1, 692);
      drace_write((REAL *)(((PTR)S5) + TempMatrixOffset), tid, 1, 692);
      drace_write((REAL *)(((PTR)S6) + TempMatrixOffset), tid, 1, 692);
      drace_write((REAL *)(((PTR)S8) + TempMatrixOffset), tid, 1, 692);
      E(S8) = (E(S6) = EB(B22) - (E(S5) = EB(B12) - EB(B11))) - EB(B21);
      drace_read((REAL *)(((PTR)A11) + MatrixOffsetA), tid, 1, 693);
      drace_read((REAL *)(((PTR)A21) + MatrixOffsetA), tid, 1, 693);
      drace_write((REAL *)(((PTR)S3) + TempMatrixOffset), tid, 1, 693);
      E(S3) = EA(A11) - EA(A21);
      drace_read((REAL *)(((PTR)B22) + MatrixOffsetB), tid, 1, 694);
      drace_read((REAL *)(((PTR)B12) + MatrixOffsetB), tid, 1, 694);
      drace_write((REAL *)(((PTR)S7) + TempMatrixOffset), tid, 1, 694);
      E(S7) = EB(B22) - EB(B12);
      TempMatrixOffset += sizeof(REAL);
      MatrixOffsetA += sizeof(REAL);
      MatrixOffsetB += sizeof(REAL);
    }
    MatrixOffsetA += RowIncrementA;
    MatrixOffsetB += RowIncrementB;
  }
  drace_read(&bots_cutoff_value, tid, 1, 702);
  if (Depth < bots_cutoff_value) {
#pragma omp task untied
    OptimizedStrassenMultiply_par(M2, A11, B11, QuadrantSize, QuadrantSize,
                                  RowWidthA, RowWidthB, Depth + 1);
#pragma omp task untied
    OptimizedStrassenMultiply_par(M2, S1, S5, QuadrantSize, QuadrantSize,
                                  QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied
    OptimizedStrassenMultiply_par(T1sMULT, S2, S6, QuadrantSize, QuadrantSize,
                                  QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied
    OptimizedStrassenMultiply_par(C22, S3, S7, QuadrantSize, RowWidthC,
                                  QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied
    OptimizedStrassenMultiply_par(C11, A12, B21, QuadrantSize, RowWidthC,
                                  RowWidthA, RowWidthB, Depth + 1);
#pragma omp task untied
    OptimizedStrassenMultiply_par(C12, S4, B22, QuadrantSize, RowWidthC,
                                  QuadrantSize, RowWidthB, Depth + 1);
#pragma omp task untied
    OptimizedStrassenMultiply_par(C21, A22, S8, QuadrantSize, RowWidthC,
                                  RowWidthA, QuadrantSize, Depth + 1);
#pragma omp taskwait
  } else {
    OptimizedStrassenMultiply_par(M2, A11, B11, QuadrantSize, QuadrantSize,
                                  RowWidthA, RowWidthB, Depth + 1);
    OptimizedStrassenMultiply_par(M5, S1, S5, QuadrantSize, QuadrantSize,
                                  QuadrantSize, QuadrantSize, Depth + 1);
    OptimizedStrassenMultiply_par(T1sMULT, S2, S6, QuadrantSize, QuadrantSize,
                                  QuadrantSize, QuadrantSize, Depth + 1);
    OptimizedStrassenMultiply_par(C22, S3, S7, QuadrantSize, RowWidthC,
                                  QuadrantSize, QuadrantSize, Depth + 1);
    OptimizedStrassenMultiply_par(C11, A12, B21, QuadrantSize, RowWidthC,
                                  RowWidthA, RowWidthB, Depth + 1);
    OptimizedStrassenMultiply_par(C12, S4, B22, QuadrantSize, RowWidthC,
                                  QuadrantSize, RowWidthB, Depth + 1);
    OptimizedStrassenMultiply_par(C21, A22, S8, QuadrantSize, RowWidthC,
                                  RowWidthA, QuadrantSize, Depth + 1);
  }
  tid = omp_get_thread_num();
  for (Row = 0; Row < QuadrantSize; Row++) {
    for (Column = 0; Column < QuadrantSize; Column += 4) {
      drace_read(M5, tid, 1, 743);
      REAL LocalM5_0 = *(M5);
      drace_read(M5 + 1, tid, 1, 744);
      REAL LocalM5_1 = *(M5 + 1);
      drace_read(M5 + 2, tid, 1, 745);
      REAL LocalM5_2 = *(M5 + 2);
      drace_read(M5 + 3, tid, 1, 746);
      REAL LocalM5_3 = *(M5 + 3);
      drace_read(M2, tid, 1, 747);
      REAL LocalM2_0 = *(M2);
      drace_read(M2 + 1, tid, 1, 748);
      REAL LocalM2_1 = *(M2 + 1);
      drace_read(M2 + 2, tid, 1, 749);
      REAL LocalM2_2 = *(M2 + 2);
      drace_read(M2 + 3, tid, 1, 750);
      REAL LocalM2_3 = *(M2 + 3);
      drace_read(T1sMULT, tid, 1, 751);
      REAL T1_0 = *(T1sMULT) + LocalM2_0;
      drace_read(T1sMULT + 1, tid, 1, 752);
      REAL T1_1 = *(T1sMULT + 1) + LocalM2_1;
      drace_read(T1sMULT + 2, tid, 1, 753);
      REAL T1_2 = *(T1sMULT + 2) + LocalM2_2;
      drace_read(T1sMULT + 3, tid, 1, 754);
      REAL T1_3 = *(T1sMULT + 3) + LocalM2_3;
      drace_read(C22, tid, 1, 755);
      REAL T2_0 = *(C22) + T1_0;
      drace_read(C22 + 1, tid, 1, 756);
      REAL T2_1 = *(C22 + 1) + T1_1;
      drace_read(C22 + 2, tid, 1, 757);
      REAL T2_2 = *(C22 + 2) + T1_2;
      drace_read(C22 + 3, tid, 1, 758);
      REAL T2_3 = *(C22 + 3) + T1_3;
      drace_read(C11, tid, 1, 759);
      drace_write(C11, tid, 1, 759);
      (*(C11)) += LocalM2_0;
      drace_read(C11 + 1, tid, 1, 760);
      drace_write(C11 + 1, tid, 1, 760);
      (*(C11 + 1)) += LocalM2_1;
      drace_read(C11 + 2, tid, 1, 761);
      drace_write(C11 + 2, tid, 1, 761);
      (*(C11 + 2)) += LocalM2_2;
      drace_read(C11 + 3, tid, 1, 762);
      drace_write(C11 + 3, tid, 1, 762);
      (*(C11 + 3)) += LocalM2_3;
      drace_read(C12, tid, 1, 763);
      drace_write(C12, tid, 1, 763);
      (*(C12)) += LocalM5_0 + T1_0;
      drace_read(C12 + 1, tid, 1, 764);
      drace_write(C12 + 1, tid, 1, 764);
      (*(C12 + 1)) += LocalM5_1 + T1_1;
      drace_read(C12 + 2, tid, 1, 765);
      drace_write(C12 + 2, tid, 1, 765);
      (*(C12 + 2)) += LocalM5_2 + T1_2;
      drace_read(C12 + 3, tid, 1, 766);
      drace_write(C12 + 3, tid, 1, 766);
      (*(C12 + 3)) += LocalM5_3 + T1_3;
      drace_write(C22, tid, 1, 767);
      (*(C22)) = LocalM5_0 + T2_0;
      drace_write(C22 + 1, tid, 1, 768);
      (*(C22 + 1)) = LocalM5_1 + T2_1;
      drace_write(C22 + 2, tid, 1, 769);
      (*(C22 + 2)) = LocalM5_2 + T2_2;
      drace_write(C22 + 3, tid, 1, 770);
      (*(C22 + 3)) = LocalM5_3 + T2_3;
      drace_read(C21, tid, 1, 771);
      drace_write(C21, tid, 1, 771);
      (*(C21)) = (-*(C21)) + T2_0;
      drace_read(C21 + 1, tid, 1, 772);
      drace_write(C21 + 1, tid, 1, 772);
      (*(C21 + 1)) = (-*(C21 + 1)) + T2_1;
      drace_read(C21 + 2, tid, 1, 773);
      drace_write(C21 + 2, tid, 1, 773);
      (*(C21 + 2)) = (-*(C21 + 2)) + T2_2;
      drace_read(C21 + 3, tid, 1, 774);
      drace_write(C21 + 3, tid, 1, 774);
      (*(C21 + 3)) = (-*(C21 + 3)) + T2_3;
      M5 += 4;
      M2 += 4;
      T1sMULT += 4;
      C11 += 4;
      C12 += 4;
      C21 += 4;
      C22 += 4;
    }
    C11 = (REAL *)(((PTR)C11) + RowIncrementC);
    C12 = (REAL *)(((PTR)C12) + RowIncrementC);
    C21 = (REAL *)(((PTR)C21) + RowIncrementC);
    C22 = (REAL *)(((PTR)C22) + RowIncrementC);
  }
  free(StartHeap);
}
#else
void OptimizedStrassenMultiply_par(REAL *C, REAL *A, REAL *B,
                                   unsigned MatrixSize, unsigned RowWidthC,
                                   unsigned RowWidthA, unsigned RowWidthB,
                                   int Depth) {
  unsigned QuadrantSize = MatrixSize >> 1;
  unsigned QuadrantSizeInBytes =
      sizeof(REAL) * QuadrantSize * QuadrantSize + 32;
  unsigned Column, Row;
  REAL *A12, *B12, *C12, *A21, *B21, *C21, *A22, *B22, *C22;
  REAL *S1, *S2, *S3, *S4, *S5, *S6, *S7, *S8, *M2, *M5, *T1sMULT;
#define T2sMULT C22
#define NumberOfVariables 11
  PTR TempMatrixOffset = 0;
  PTR MatrixOffsetA = 0;
  PTR MatrixOffsetB = 0;
  char *Heap;
  void *StartHeap;
  PTR RowIncrementA = (RowWidthA - QuadrantSize) << 3;
  PTR RowIncrementB = (RowWidthB - QuadrantSize) << 3;
  PTR RowIncrementC = (RowWidthC - QuadrantSize) << 3;
  if (MatrixSize <= bots_app_cutoff_value) {
    MultiplyByDivideAndConquer(C, A, B, MatrixSize, RowWidthC, RowWidthA,
                               RowWidthB, 0);
    return;
  }
#define A11 A
#define B11 B
#define C11 C
  A12 = A11 + QuadrantSize;
  B12 = B11 + QuadrantSize;
  C12 = C11 + QuadrantSize;
  A21 = A + (RowWidthA * QuadrantSize);
  B21 = B + (RowWidthB * QuadrantSize);
  C21 = C + (RowWidthC * QuadrantSize);
  A22 = A21 + QuadrantSize;
  B22 = B21 + QuadrantSize;
  C22 = C21 + QuadrantSize;
  StartHeap = Heap = (char *)malloc(QuadrantSizeInBytes * NumberOfVariables);
  if (((PTR)Heap) & 31) {
    Heap = (char *)(((PTR)Heap) + 32 - (((PTR)Heap) & 31));
  }
  S1 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S2 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S3 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S4 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S5 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S6 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S7 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  S8 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  M2 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  M5 = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  T1sMULT = (REAL *)Heap;
  Heap += QuadrantSizeInBytes;
  for (Row = 0; Row < QuadrantSize; Row++) {
    for (Column = 0; Column < QuadrantSize; Column++) {
#define E(Matrix) (*(REAL *)(((PTR)Matrix) + TempMatrixOffset))
#define EA(Matrix) (*(REAL *)(((PTR)Matrix) + MatrixOffsetA))
#define EB(Matrix) (*(REAL *)(((PTR)Matrix) + MatrixOffsetB))
      E(S4) = EA(A12) - (E(S2) = (E(S1) = EA(A21) + EA(A22)) - EA(A11));
      E(S8) = (E(S6) = EB(B22) - (E(S5) = EB(B12) - EB(B11))) - EB(B21);
      E(S3) = EA(A11) - EA(A21);
      E(S7) = EB(B22) - EB(B12);
      TempMatrixOffset += sizeof(REAL);
      MatrixOffsetA += sizeof(REAL);
      MatrixOffsetB += sizeof(REAL);
    }
    MatrixOffsetA += RowIncrementA;
    MatrixOffsetB += RowIncrementB;
  }
#pragma omp task untied
  OptimizedStrassenMultiply_par(M2, A11, B11, QuadrantSize, QuadrantSize,
                                RowWidthA, RowWidthB, Depth + 1);
#pragma omp task untied
  OptimizedStrassenMultiply_par(M5, S1, S5, QuadrantSize, QuadrantSize,
                                QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied
  OptimizedStrassenMultiply_par(T1sMULT, S2, S6, QuadrantSize, QuadrantSize,
                                QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied
  OptimizedStrassenMultiply_par(C22, S3, S7, QuadrantSize, RowWidthC,
                                QuadrantSize, QuadrantSize, Depth + 1);
#pragma omp task untied
  OptimizedStrassenMultiply_par(C11, A12, B21, QuadrantSize, RowWidthC,
                                RowWidthA, RowWidthB, Depth + 1);
#pragma omp task untied
  OptimizedStrassenMultiply_par(C12, S4, B22, QuadrantSize, RowWidthC,
                                QuadrantSize, RowWidthB, Depth + 1);
#pragma omp task untied
  OptimizedStrassenMultiply_par(C21, A22, S8, QuadrantSize, RowWidthC,
                                RowWidthA, QuadrantSize, Depth + 1);
#pragma omp taskwait
  for (Row = 0; Row < QuadrantSize; Row++) {
    for (Column = 0; Column < QuadrantSize; Column += 4) {
      REAL LocalM5_0 = *(M5);
      REAL LocalM5_1 = *(M5 + 1);
      REAL LocalM5_2 = *(M5 + 2);
      REAL LocalM5_3 = *(M5 + 3);
      REAL LocalM2_0 = *(M2);
      REAL LocalM2_1 = *(M2 + 1);
      REAL LocalM2_2 = *(M2 + 2);
      REAL LocalM2_3 = *(M2 + 3);
      REAL T1_0 = *(T1sMULT) + LocalM2_0;
      REAL T1_1 = *(T1sMULT + 1) + LocalM2_1;
      REAL T1_2 = *(T1sMULT + 2) + LocalM2_2;
      REAL T1_3 = *(T1sMULT + 3) + LocalM2_3;
      REAL T2_0 = *(C22) + T1_0;
      REAL T2_1 = *(C22 + 1) + T1_1;
      REAL T2_2 = *(C22 + 2) + T1_2;
      REAL T2_3 = *(C22 + 3) + T1_3;
      (*(C11)) += LocalM2_0;
      (*(C11 + 1)) += LocalM2_1;
      (*(C11 + 2)) += LocalM2_2;
      (*(C11 + 3)) += LocalM2_3;
      (*(C12)) += LocalM5_0 + T1_0;
      (*(C12 + 1)) += LocalM5_1 + T1_1;
      (*(C12 + 2)) += LocalM5_2 + T1_2;
      (*(C12 + 3)) += LocalM5_3 + T1_3;
      (*(C22)) = LocalM5_0 + T2_0;
      (*(C22 + 1)) = LocalM5_1 + T2_1;
      (*(C22 + 2)) = LocalM5_2 + T2_2;
      (*(C22 + 3)) = LocalM5_3 + T2_3;
      (*(C21)) = (-*(C21)) + T2_0;
      (*(C21 + 1)) = (-*(C21 + 1)) + T2_1;
      (*(C21 + 2)) = (-*(C21 + 2)) + T2_2;
      (*(C21 + 3)) = (-*(C21 + 3)) + T2_3;
      M5 += 4;
      M2 += 4;
      T1sMULT += 4;
      C11 += 4;
      C12 += 4;
      C21 += 4;
      C22 += 4;
    }
    C11 = (REAL *)(((PTR)C11) + RowIncrementC);
    C12 = (REAL *)(((PTR)C12) + RowIncrementC);
    C21 = (REAL *)(((PTR)C21) + RowIncrementC);
    C22 = (REAL *)(((PTR)C22) + RowIncrementC);
  }
  free(StartHeap);
}
#endif
void init_matrix(int n, REAL *A, int an) {
  int i, j;
  for (i = 0; i < n; ++i) {
    for (j = 0; j < n; ++j) {
      ELEM(A, an, i, j) = ((double)rand()) / (double)RAND_MAX;
    }
  }
}
int compare_matrix(int n, REAL *A, int an, REAL *B, int bn) {
  int i, j;
  REAL c;
  for (i = 0; i < n; ++i) {
    for (j = 0; j < n; ++j) {
      c = ELEM(A, an, i, j) - ELEM(B, bn, i, j);
      if (c < 0.0) {
        c = -c;
      }
      c = c / ELEM(A, an, i, j);
      if (c > EPSILON) {
        bots_message("Strassen: Wrong answer!\n");
        return BOTS_RESULT_UNSUCCESSFUL;
      }
    }
  }
  return BOTS_RESULT_SUCCESSFUL;
}
REAL *alloc_matrix(int n) { return (REAL *)malloc(n * n * sizeof(REAL)); }
void strassen_main_par(REAL *A, REAL *B, REAL *C, int n) {
  bots_message("Computing parallel Strassen algorithm (n=%d) ", n);
#pragma omp parallel
#pragma omp single
#pragma omp task untied
  {
    int tid = omp_get_thread_num();
    drace_read(&C, tid, 1, 974);
    drace_read(&A, tid, 1, 974);
    drace_read(&B, tid, 1, 974);
    OptimizedStrassenMultiply_par(C, A, B, n, n, n, n, 1); //phase id:1
  }
  bots_message(" completed!\n");
}
void strassen_main_seq(REAL *A, REAL *B, REAL *C, int n) {
  bots_message("Computing sequential Strassen algorithm (n=%d) ", n);
  OptimizedStrassenMultiply_seq(C, A, B, n, n, n, n, 1);
  bots_message(" completed!\n");
}
#include <libgen.h>
#include <math.h>
#include <memory.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#ifndef _COMMON_H
#define _COMMON_H
#ifndef CC
#define CC ""
#endif
#ifndef CFLAGS
#define CFLAGS ""
#endif
#ifndef LD
#define LD ""
#endif
#ifndef LDFLAGS
#define LDFLAGS ""
#endif
#ifndef CDATE
#define CDATE ""
#endif
#ifndef CMESSAGE
#define CMESSAGE ""
#endif
#define BOTS_ERROR 0
#define BOTS_ERROR_NOT_ENOUGH_MEMORY 1
#define BOTS_ERROR_UNRECOGNIZED_PARAMETER 2
#define BOTS_WARNING 0
void bots_get_date(char *str);
void bots_get_architecture(char *str);
void bots_get_load_average(char *str);
void bots_print_results(void);
#define BOTS_TMP_STR_SZ 256
#endif
#define BOTS_PARAM_TYPE_NONE 0
#define BOTS_PARAM_TYPE_INT 1
#define BOTS_PARAM_TYPE_BOOL 2
#define BOTS_PARAM_TYPE_STR 3
#ifdef _OPENMP
#include <omp.h>
#else
#define omp_get_max_threads() 1
#define omp_get_thread_num() 0
#define omp_set_num_threads(x)
#endif
void bots_print_usage(void);
void bots_print_usage_option(char opt, int type, char *description, char *val,
                             int subc, char **subv);
void bots_initialize();
void bots_finalize();
void bots_sequential_ini();
long bots_sequential();
void bots_sequential_fini();
int bots_check_result();
void bots_print_usage_specific();
void bots_get_params_specific(int argc, char **argv);
void bots_set_info();
void bots_get_params_common(int argc, char **argv);
void bots_get_params(int argc, char **argv);
int bots_sequential_flag = FALSE;
int bots_check_flag = FALSE;
bots_verbose_mode_t bots_verbose_mode = BOTS_VERBOSE_DEFAULT;
int bots_result = BOTS_RESULT_NOT_REQUESTED;
int bots_output_format = 1;
int bots_print_header = FALSE;
char bots_name[BOTS_TMP_STR_SZ];
char bots_execname[BOTS_TMP_STR_SZ];
char bots_parameters[BOTS_TMP_STR_SZ];
char bots_model[BOTS_TMP_STR_SZ];
char bots_resources[BOTS_TMP_STR_SZ];
char bots_exec_date[BOTS_TMP_STR_SZ];
char bots_exec_message[BOTS_TMP_STR_SZ];
char bots_comp_date[BOTS_TMP_STR_SZ];
char bots_comp_message[BOTS_TMP_STR_SZ];
char bots_cc[BOTS_TMP_STR_SZ];
char bots_cflags[BOTS_TMP_STR_SZ];
char bots_ld[BOTS_TMP_STR_SZ];
char bots_ldflags[BOTS_TMP_STR_SZ];
char bots_cutoff[BOTS_TMP_STR_SZ];
double bots_time_program = 0.0;
double bots_time_sequential = 0.0;
unsigned long long bots_number_of_tasks = 0;
#ifndef BOTS_APP_NAME
#error "Application name must be defined (#define BOTS_APP_NAME)"
#endif
#ifndef BOTS_APP_PARAMETERS_DESC
#define BOTS_APP_PARAMETERS_DESC ""
#endif
#ifndef BOTS_APP_PARAMETERS_LIST
#define BOTS_APP_PARAMETERS_LIST
#endif
#ifndef BOTS_APP_INIT
#define BOTS_APP_INIT
#endif
#ifndef BOTS_APP_FINI
#define BOTS_APP_FINI
#endif
#ifndef KERNEL_CALL
#error "Initial kernell call must be specified (#define KERNEL_CALL)"
#endif
#ifndef KERNEL_INIT
#define KERNEL_INIT
#endif
#ifndef KERNEL_FINI
#define KERNEL_FINI
#endif
#ifndef KERNEL_SEQ_INIT
#define KERNEL_SEQ_INIT
#endif
#ifndef KERNEL_SEQ_FINI
#define KERNEL_SEQ_FINI
#endif
#ifndef BOTS_MODEL_DESC
#define BOTS_MODEL_DESC "Unknown"
#endif
#ifdef BOTS_APP_USES_ARG_SIZE
#ifndef BOTS_APP_DEF_ARG_SIZE
#error                                                                         \
    "Default vaule for argument size must be specified (#define BOTS_APP_DEF_ARG_SIZE)"
#endif
#ifndef BOTS_APP_DESC_ARG_SIZE
#error                                                                         \
    "Help description for argument size must be specified (#define BOTS_APP_DESC_ARG_SIZE)"
#endif
int bots_arg_size = BOTS_APP_DEF_ARG_SIZE;
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_1
#ifndef BOTS_APP_DEF_ARG_SIZE_1
#error                                                                         \
    "Default vaule for argument size must be specified (#define BOTS_APP_DEF_ARG_SIZE_1)"
#endif
#ifndef BOTS_APP_DESC_ARG_SIZE_1
#error                                                                         \
    "Help description for argument size must be specified (#define BOTS_APP_DESC_ARG_SIZE_1)"
#endif
int bots_arg_size_1 = BOTS_APP_DEF_ARG_SIZE_1;
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_2
#ifndef BOTS_APP_DEF_ARG_SIZE_2
#error                                                                         \
    "Default vaule for argument size must be specified (#define BOTS_APP_DEF_ARG_SIZE_2)"
#endif
#ifndef BOTS_APP_DESC_ARG_SIZE_2
#error                                                                         \
    "Help description for argument size must be specified (#define BOTS_APP_DESC_ARG_SIZE_2)"
#endif
int bots_arg_size_2 = BOTS_APP_DEF_ARG_SIZE_2;
#endif
#ifdef BOTS_APP_USES_ARG_REPETITIONS
#ifndef BOTS_APP_DEF_ARG_REPETITIONS
#error                                                                         \
    "Default vaule for argument repetitions must be specified (#define BOTS_APP_DEF_ARG_REPETITIONS)"
#endif
#ifndef BOTS_APP_DESC_ARG_REPETITIONS
#error                                                                         \
    "Help description for argument repetitions must be specified (#define BOTS_APP_DESC_ARG_REPETITIONS)"
#endif
int bots_arg_repetitions = BOTS_APP_DEF_ARG_REPETITIONS;
#endif
#ifdef BOTS_APP_USES_ARG_FILE
#ifndef BOTS_APP_DESC_ARG_FILE
#error                                                                         \
    "Help description for argument file must be specified (#define BOTS_APP_DESC_ARG_FILE)"
#endif
char bots_arg_file[255] = "";
#endif
#ifdef BOTS_APP_USES_ARG_BLOCK
#ifndef BOTS_APP_DEF_ARG_BLOCK
#error                                                                         \
    "Default value for argument block must be specified (#define BOTS_APP_DEF_ARG_BLOCK)"
#endif
#ifndef BOTS_APP_DESC_ARG_BLOCK
#error                                                                         \
    "Help description for argument block must be specified (#define BOTS_APP_DESC_ARG_BLOCK)"
#endif
int bots_arg_block = BOTS_APP_DEF_ARG_BLOCK;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF
#ifndef BOTS_APP_DEF_ARG_CUTOFF
#error                                                                         \
    "Default value for argument cutoff  must be specified (#define BOTS_APP_DEF_ARG_CUTOFF)"
#endif
#ifndef BOTS_APP_DESC_ARG_CUTOFF
#error                                                                         \
    "Help description for argument cutoff must be specified (#define BOTS_APP_DESC_ARG_CUTOFF)"
#endif
int bots_app_cutoff_value = BOTS_APP_DEF_ARG_CUTOFF;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_1
#ifndef BOTS_APP_DEF_ARG_CUTOFF_1
#error                                                                         \
    "Default value for argument cutoff  must be specified (#define BOTS_APP_DEF_ARG_CUTOFF_1)"
#endif
#ifndef BOTS_APP_DESC_ARG_CUTOFF_1
#error                                                                         \
    "Help description for argument cutoff must be specified (#define BOTS_APP_DESC_ARG_CUTOFF_1)"
#endif
int bots_app_cutoff_value_1 = BOTS_APP_DEF_ARG_CUTOFF_1;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_2
#ifndef BOTS_APP_DEF_ARG_CUTOFF_2
#error                                                                         \
    "Default value for argument cutoff  must be specified (#define BOTS_APP_DEF_ARG_CUTOFF_2)"
#endif
#ifndef BOTS_APP_DESC_ARG_CUTOFF_2
#error                                                                         \
    "Help description for argument cutoff must be specified (#define BOTS_APP_DESC_ARG_CUTOFF_2)"
#endif
int bots_app_cutoff_value_2 = BOTS_APP_DEF_ARG_CUTOFF_2;
#endif
#if defined(MANUAL_CUTOFF) || defined(IF_CUTOFF) || defined(FINAL_CUTOFF)
int bots_cutoff_value = BOTS_CUTOFF_DEF_VALUE;
#endif
void bots_print_usage() {
  fprintf(stderr, "\n");
  fprintf(stderr, "Usage: %s -[options]\n", bots_execname);
  fprintf(stderr, "\n");
  fprintf(stderr, "Where options are:\n");
#ifdef BOTS_APP_USES_REPETITIONS
  fprintf(stderr,
          "  -r <value> : Set the number of repetitions (default = 1).\n");
#endif
#ifdef BOTS_APP_USES_ARG_SIZE
  fprintf(stderr, "  -n <size>  : " BOTS_APP_DESC_ARG_SIZE "\n");
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_1
  fprintf(stderr, "  -m <size>  : " BOTS_APP_DESC_ARG_SIZE_1 "\n");
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_2
  fprintf(stderr, "  -l <size>  : " BOTS_APP_DESC_ARG_SIZE_2 "\n");
#endif
#ifdef BOTS_APP_USES_ARG_FILE
  fprintf(stderr, "  -f <file>  : " BOTS_APP_DESC_ARG_FILE "\n");
#endif
#if defined(MANUAL_CUTOFF) || defined(IF_CUTOFF) || defined(FINAL_CUTOFF)
  fprintf(stderr, "  -x <value> : OpenMP tasks cut-off value (default=%d)\n",
          BOTS_CUTOFF_DEF_VALUE);
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF
  fprintf(stderr, "  -y <value> : " BOTS_APP_DESC_ARG_CUTOFF "(default=%d)\n",
          BOTS_APP_DEF_ARG_CUTOFF);
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_1
  fprintf(stderr, "  -a <value> : " BOTS_APP_DESC_ARG_CUTOFF_1 "(default=%d)\n",
          BOTS_APP_DEF_ARG_CUTOFF_1);
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_2
  fprintf(stderr, "  -b <value> : " BOTS_APP_DESC_ARG_CUTOFF_2 "(default=%d)\n",
          BOTS_APP_DEF_ARG_CUTOFF_2);
#endif
  fprintf(stderr, "\n");
  fprintf(stderr, "  -e <str>   : Include 'str' execution message.\n");
  fprintf(stderr, "  -v <level> : Set verbose level (default = 1).\n");
  fprintf(stderr, "               0 - none.\n");
  fprintf(stderr, "               1 - default.\n");
  fprintf(stderr, "               2 - debug.\n");
  fprintf(stderr, "  -o <value> : Set output format mode (default = 1).\n");
  fprintf(stderr, "               0 - no benchmark output.\n");
  fprintf(stderr, "               1 - detailed list format.\n");
  fprintf(stderr, "               2 - detailed row format.\n");
  fprintf(stderr, "               3 - abridged list format.\n");
  fprintf(stderr, "               4 - abridged row format.\n");
  fprintf(
      stderr,
      "  -z         : Print row header (if output format is a row variant).\n");
  fprintf(stderr, "\n");
#ifdef KERNEL_SEQ_CALL
  fprintf(stderr, "  -s         : Run sequential version.\n");
#endif
#ifdef BOTS_APP_CHECK_USES_SEQ_RESULT
  fprintf(
      stderr,
      "  -c         : Check mode ON (implies running sequential version).\n");
#else
  fprintf(stderr, "  -c         : Check mode ON.\n");
#endif
  fprintf(stderr, "\n");
  fprintf(stderr, "  -h         : Print program's usage (this help).\n");
  fprintf(stderr, "\n");
}
void bots_get_params_common(int argc, char **argv) {
  int i;
  strcpy(bots_execname, basename(argv[0]));
  bots_get_date(bots_exec_date);
  strcpy(bots_exec_message, "");
  for (i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      switch (argv[i][1]) {
#ifdef BOTS_APP_USES_ARG_CUTOFF_1
      case 'a':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_app_cutoff_value_1 = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_2
      case 'b':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_app_cutoff_value_2 = atoi(argv[i]);
        break;
#endif
      case 'c':
        argv[i][1] = '*';
        bots_check_flag = TRUE;
        break;
      case 'e':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        strcpy(bots_exec_message, argv[i]);
        break;
#ifdef BOTS_APP_USES_ARG_FILE
      case 'f':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        strcpy(bots_arg_file, argv[i]);
        break;
#endif
      case 'h':
        argv[i][1] = '*';
        bots_print_usage();
        exit(100);
#ifdef BOTS_APP_USES_ARG_SIZE_2
      case 'l':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_arg_size_2 = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_1
      case 'm':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_arg_size_1 = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_SIZE
      case 'n':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_arg_size = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_BLOCK
#endif
      case 'o':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_output_format = atoi(argv[i]);
        break;
#ifdef BOTS_APP_USES_REPETITIONS
      case 'r':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_arg_repetition = atoi(argv[i]);
        break;
#endif
#ifdef KERNEL_SEQ_CALL
      case 's':
        argv[i][1] = '*';
        bots_sequential_flag = TRUE;
        break;
#endif
      case 'v':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_verbose_mode = (bots_verbose_mode_t)atoi(argv[i]);
#ifndef BOTS_DEBUG
        if (bots_verbose_mode > 1) {
          fprintf(stderr, "Error: Configure the suite using '--debug' option "
                          "in order to use a verbose level greather than 1.\n");
          exit(100);
        }
#endif
        break;
#if defined(MANUAL_CUTOFF) || defined(IF_CUTOFF) || defined(FINAL_CUTOFF)
      case 'x':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_cutoff_value = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF
      case 'y':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_app_cutoff_value = atoi(argv[i]);
        break;
#endif
      case 'z':
        argv[i][1] = '*';
        bots_print_header = TRUE;
        break;
      default:
        fprintf(stderr, "Error: Unrecognized parameter.\n");
        bots_print_usage();
        exit(100);
      }
    } else {
      fprintf(stderr, "Error: Unrecognized parameter.\n");
      bots_print_usage();
      exit(100);
    }
  }
}
void bots_get_params(int argc, char **argv) {
  bots_get_params_common(argc, argv);
}
void bots_set_info() {
  snprintf(bots_name, BOTS_TMP_STR_SZ, BOTS_APP_NAME);
  snprintf(bots_parameters, BOTS_TMP_STR_SZ,
           BOTS_APP_PARAMETERS_DESC BOTS_APP_PARAMETERS_LIST);
  snprintf(bots_model, BOTS_TMP_STR_SZ, BOTS_MODEL_DESC);
  snprintf(bots_resources, BOTS_TMP_STR_SZ, "%d", omp_get_max_threads());
  snprintf(bots_comp_date, BOTS_TMP_STR_SZ, CDATE);
  snprintf(bots_comp_message, BOTS_TMP_STR_SZ, CMESSAGE);
  snprintf(bots_cc, BOTS_TMP_STR_SZ, CC);
  snprintf(bots_cflags, BOTS_TMP_STR_SZ, CFLAGS);
  snprintf(bots_ld, BOTS_TMP_STR_SZ, LD);
  snprintf(bots_ldflags, BOTS_TMP_STR_SZ, LDFLAGS);
#if defined(MANUAL_CUTOFF)
  snprintf(bots_cutoff, BOTS_TMP_STR_SZ, "manual (%d)", bots_cutoff_value);
#elif defined(IF_CUTOFF)
  snprintf(bots_cutoff, BOTS_TMP_STR_SZ, "pragma-if (%d)", bots_cutoff_value);
#elif defined(FINAL_CUTOFF)
  snprintf(bots_cutoff, BOTS_TMP_STR_SZ, "final (%d)", bots_cutoff_value);
#else
  strcpy(bots_cutoff, "none");
#endif
}
int main(int argc, char *argv[]) {
#ifndef BOTS_APP_SELF_TIMING
  long bots_t_start;
  long bots_t_end;
#endif
  bots_get_params(argc, argv);
  BOTS_APP_INIT;
  bots_set_info();
#ifdef KERNEL_SEQ_CALL
#ifdef BOTS_APP_CHECK_USES_SEQ_RESULT
  if (bots_sequential_flag || bots_check_flag)
#else
  if (bots_sequential_flag)
#endif
  {
    bots_sequential_flag = 1;
    KERNEL_SEQ_INIT;
#ifdef BOTS_APP_SELF_TIMING
    bots_time_sequential = KERNEL_SEQ_CALL;
#else
    bots_t_start = bots_usecs();
    KERNEL_SEQ_CALL;
    bots_t_end = bots_usecs();
    bots_time_sequential = ((double)(bots_t_end - bots_t_start)) / 1000000;
#endif
    KERNEL_SEQ_FINI;
  }
#endif
  KERNEL_INIT;
#ifdef BOTS_APP_SELF_TIMING
  bots_time_program = KERNEL_CALL;
#else
  bots_t_start = bots_usecs();
  KERNEL_CALL;
  bots_t_end = bots_usecs();
  bots_time_program = ((double)(bots_t_end - bots_t_start)) / 1000000;
#endif
  KERNEL_FINI;
#ifdef KERNEL_CHECK
  if (bots_check_flag) {
    bots_result = KERNEL_CHECK;
  }
#endif
  BOTS_APP_FINI;
  bots_print_results();
  return (0);
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/utsname.h>
#include <time.h>
#include <unistd.h>
void bots_error(int error, char *message) {
  if (message == NULL) {
    switch (error) {
    case BOTS_ERROR:
      fprintf(stderr, "Error (%d): %s\n", error, "Unspecified error.");
      break;
    case BOTS_ERROR_NOT_ENOUGH_MEMORY:
      fprintf(stderr, "Error (%d): %s\n", error, "Not enough memory.");
      break;
    case BOTS_ERROR_UNRECOGNIZED_PARAMETER:
      fprintf(stderr, "Error (%d): %s\n", error, "Unrecognized parameter.");
      bots_print_usage();
      break;
    default:
      fprintf(stderr, "Error (%d): %s\n", error, "Invalid error code.");
      break;
    }
  } else {
    fprintf(stderr, "Error (%d): %s\n", error, message);
  }
  exit(100 + error);
}
void bots_warning(int warning, char *message) {
  if (message == NULL) {
    switch (warning) {
    case BOTS_WARNING:
      fprintf(stderr, "Warning (%d): %s\n", warning, "Unspecified warning.");
      break;
    default:
      fprintf(stderr, "Warning (%d): %s\n", warning, "Invalid warning code.");
      break;
    }
  } else {
    fprintf(stderr, "Warning (%d): %s\n", warning, message);
  }
}
long bots_usecs(void) {
  struct timeval t;
  gettimeofday(&t, NULL);
  return t.tv_sec * 1000000 + t.tv_usec;
}
void bots_get_date(char *str) {
  time_t now;
  time(&now);
  strftime(str, 32, "%Y/%m/%d;%H:%M", gmtime(&now));
}
void bots_get_architecture(char *str) {
  int ncpus = sysconf(_SC_NPROCESSORS_CONF);
  struct utsname architecture;
  uname(&architecture);
  snprintf(str, BOTS_TMP_STR_SZ, "%s-%s;%d", architecture.sysname,
           architecture.machine, ncpus);
}
#if defined(__linux)
void bots_get_load_average(char *str) {
  double loadavg[3];
  getloadavg(loadavg, 3);
  snprintf(str, BOTS_TMP_STR_SZ, "%.2f;%.2f;%.2f", loadavg[0], loadavg[1],
           loadavg[2]);
}
#else
void bots_get_load_average(char *str) { sprintf(str, ";;"); }
#endif
void bots_print_results() {
  char str_name[BOTS_TMP_STR_SZ];
  char str_parameters[BOTS_TMP_STR_SZ];
  char str_model[BOTS_TMP_STR_SZ];
  char str_resources[BOTS_TMP_STR_SZ];
  char str_result[15];
  char str_time_program[15];
  char str_time_sequential[15];
  char str_speed_up[15];
  char str_number_of_tasks[15];
  char str_number_of_tasks_per_second[15];
  char str_exec_date[BOTS_TMP_STR_SZ];
  char str_exec_message[BOTS_TMP_STR_SZ];
  char str_architecture[BOTS_TMP_STR_SZ];
  char str_load_avg[BOTS_TMP_STR_SZ];
  char str_comp_date[BOTS_TMP_STR_SZ];
  char str_comp_message[BOTS_TMP_STR_SZ];
  char str_cc[BOTS_TMP_STR_SZ];
  char str_cflags[BOTS_TMP_STR_SZ];
  char str_ld[BOTS_TMP_STR_SZ];
  char str_ldflags[BOTS_TMP_STR_SZ];
  char str_cutoff[BOTS_TMP_STR_SZ];
  sprintf(str_name, "%s", bots_name);
  sprintf(str_parameters, "%s", bots_parameters);
  sprintf(str_model, "%s", bots_model);
  sprintf(str_cutoff, "%s", bots_cutoff);
  sprintf(str_resources, "%s", bots_resources);
  switch (bots_result) {
  case BOTS_RESULT_NA:
    sprintf(str_result, "n/a");
    break;
  case BOTS_RESULT_SUCCESSFUL:
    sprintf(str_result, "successful");
    break;
  case BOTS_RESULT_UNSUCCESSFUL:
    sprintf(str_result, "UNSUCCESSFUL");
    break;
  case BOTS_RESULT_NOT_REQUESTED:
    sprintf(str_result, "Not requested");
    break;
  default:
    sprintf(str_result, "error");
    break;
  }
  sprintf(str_time_program, "%f", bots_time_program);
  if (bots_sequential_flag) {
    sprintf(str_time_sequential, "%f", bots_time_sequential);
  } else {
    sprintf(str_time_sequential, "n/a");
  }
  if (bots_sequential_flag) {
    sprintf(str_speed_up, "%3.2f", bots_time_sequential / bots_time_program);
  } else {
    sprintf(str_speed_up, "n/a");
  }
  sprintf(str_number_of_tasks, "%3.2f", (float)bots_number_of_tasks);
  sprintf(str_number_of_tasks_per_second, "%3.2f",
          (float)bots_number_of_tasks / bots_time_program);
  sprintf(str_exec_date, "%s", bots_exec_date);
  sprintf(str_exec_message, "%s", bots_exec_message);
  bots_get_architecture(str_architecture);
  bots_get_load_average(str_load_avg);
  sprintf(str_comp_date, "%s", bots_comp_date);
  sprintf(str_comp_message, "%s", bots_comp_message);
  sprintf(str_cc, "%s", bots_cc);
  sprintf(str_cflags, "%s", bots_cflags);
  sprintf(str_ld, "%s", bots_ld);
  sprintf(str_ldflags, "%s", bots_ldflags);
  if (bots_print_header) {
    switch (bots_output_format) {
    case 0:
      break;
    case 1:
      break;
    case 2:
      fprintf(stdout, "Benchmark;Parameters;Model;Cutoff;Resources;Result;\
Time;Sequential;Speed-up;\
Nodes;Nodes/Sec;\
Exec Date;Exec Time;Exec Message;\
Architecture;Processors;Load Avg-1;Load Avg-5;Load Avg-15;\
Comp Date;Comp Time;Comp Message;CC;CFLAGS;LD;LDFLAGS\n");
      break;
    case 3:
      break;
    case 4:
      fprintf(stdout, "Benchmark;Parameters;Model;Cutoff;Resources;Result;\
Time;Sequential;Speed-up;\
Nodes;Nodes/Sec;\n");
      break;
    default:
      break;
    }
  }
  switch (bots_output_format) {
  case 0:
    break;
  case 1:
    fprintf(stdout, "\n");
    fprintf(stdout, "Program             = %s\n", str_name);
    fprintf(stdout, "Parameters          = %s\n", str_parameters);
    fprintf(stdout, "Model               = %s\n", str_model);
    fprintf(stdout, "Embedded cut-off    = %s\n", str_cutoff);
    fprintf(stdout, "# of Threads        = %s\n", str_resources);
    fprintf(stdout, "Verification        = %s\n", str_result);
    fprintf(stdout, "Time Program        = %s seconds\n", str_time_program);
    if (bots_sequential_flag) {
      fprintf(stdout, "Time Sequential     = %s seconds\n",
              str_time_sequential);
      fprintf(stdout, "Speed-up            = %s\n", str_speed_up);
    }
    if (bots_number_of_tasks > 0) {
      fprintf(stdout, "Nodes               = %s\n", str_number_of_tasks);
      fprintf(stdout, "Nodes/Sec           = %s\n",
              str_number_of_tasks_per_second);
    }
    fprintf(stdout, "Execution Date      = %s\n", str_exec_date);
    fprintf(stdout, "Execution Message   = %s\n", str_exec_message);
    fprintf(stdout, "Architecture        = %s\n", str_architecture);
    fprintf(stdout, "Load Avg [1:5:15]   = %s\n", str_load_avg);
    fprintf(stdout, "Compilation Date    = %s\n", str_comp_date);
    fprintf(stdout, "Compilation Message = %s\n", str_comp_message);
    fprintf(stdout, "Compiler            = %s\n", str_cc);
    fprintf(stdout, "Compiler Flags      = %s\n", str_cflags);
    fprintf(stdout, "Linker              = %s\n", str_ld);
    fprintf(stdout, "Linker Flags        = %s\n", str_ldflags);
    fflush(stdout);
    break;
  case 2:
    fprintf(stdout, "%s;%s;%s;%s;%s;%s;", str_name, str_parameters, str_model,
            str_cutoff, str_resources, str_result);
    fprintf(stdout, "%s;%s;%s;", str_time_program, str_time_sequential,
            str_speed_up);
    fprintf(stdout, "%s;%s;", str_number_of_tasks,
            str_number_of_tasks_per_second);
    fprintf(stdout, "%s;%s;", str_exec_date, str_exec_message);
    fprintf(stdout, "%s;%s;", str_architecture, str_load_avg);
    fprintf(stdout, "%s;%s;", str_comp_date, str_comp_message);
    fprintf(stdout, "%s;%s;%s;%s;", str_cc, str_cflags, str_ld, str_ldflags);
    fprintf(stdout, "\n");
    break;
  case 3:
    fprintf(stdout, "\n");
    fprintf(stdout, "Program             = %s\n", str_name);
    fprintf(stdout, "Parameters          = %s\n", str_parameters);
    fprintf(stdout, "Model               = %s\n", str_model);
    fprintf(stdout, "Embedded cut-off    = %s\n", str_cutoff);
    fprintf(stdout, "# of Threads        = %s\n", str_resources);
    fprintf(stdout, "Verification        = %s\n", str_result);
    fprintf(stdout, "Time Program        = %s seconds\n", str_time_program);
    if (bots_sequential_flag) {
      fprintf(stdout, "Time Sequential     = %s seconds\n",
              str_time_sequential);
      fprintf(stdout, "Speed-up            = %s\n", str_speed_up);
    }
    if (bots_number_of_tasks > 0) {
      fprintf(stdout, "Nodes               = %s\n", str_number_of_tasks);
      fprintf(stdout, "Nodes/Sec           = %s\n",
              str_number_of_tasks_per_second);
    }
    break;
  case 4:
    fprintf(stdout, "%s;%s;%s;%s;%s;%s;", str_name, str_parameters, str_model,
            str_cutoff, str_resources, str_result);
    fprintf(stdout, "%s;%s;%s;", str_time_program, str_time_sequential,
            str_speed_up);
    fprintf(stdout, "%s;%s;", str_number_of_tasks,
            str_number_of_tasks_per_second);
    fprintf(stdout, "\n");
    break;
  default:
    bots_error(BOTS_ERROR, "No valid output format\n");
    break;
  }
}
