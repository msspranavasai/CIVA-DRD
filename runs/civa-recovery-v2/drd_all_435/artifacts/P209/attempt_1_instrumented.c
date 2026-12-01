#include "drace_c.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define OUTPUT
#ifdef __cplusplus
extern "C" {
#endif
long long get_time();
#ifdef __cplusplus
}
#endif
#ifdef __cplusplus
extern "C" {
#endif
int isInteger(char *str);
#ifdef __cplusplus
}
#endif
#define fp double
#define NUMBER_PAR_PER_BOX 100
#define NUMBER_THREADS 128
#define DOT(A, B) ((A.x) * (B.x) + (A.y) * (B.y) + (A.z) * (B.z))
typedef struct {
  fp x, y, z;
} THREE_VECTOR;
typedef struct {
  fp v, x, y, z;
} FOUR_VECTOR;
typedef struct nei_str {
  int x, y, z;
  int number;
  long offset;
} nei_str;
typedef struct box_str {
  int x, y, z;
  int number;
  long offset;
  int nn;
  nei_str nei[26];
} box_str;
typedef struct par_str {
  fp alpha;
} par_str;
typedef struct dim_str {
  int cur_arg;
  int arch_arg;
  int cores_arg;
  int boxes1d_arg;
  long number_boxes;
  long box_mem;
  long space_elem;
  long space_mem;
  long space_mem2;
} dim_str;
int main(int argc, char *argv[]);
#ifdef __cplusplus
extern "C" {
#endif
void kernel_cpu(par_str par, dim_str dim, box_str *box, FOUR_VECTOR *rv, fp *qv,
                FOUR_VECTOR *fv);
#ifdef __cplusplus
}
#endif
int main(int argc, char *argv[]) {
  long long time0;
  time0 = get_time();
  long long time1;
  long long time2;
  long long time3;
  long long time4;
  long long time5;
  long long time6;
  long long time7;
  int i, j, k, l, m, n;
  par_str par_cpu;
  dim_str dim_cpu;
  box_str *box_cpu;
  FOUR_VECTOR *rv_cpu;
  fp *qv_cpu;
  FOUR_VECTOR *fv_cpu;
  int nh;
  time1 = get_time();
  dim_cpu.cores_arg = 1;
  dim_cpu.boxes1d_arg = 1;
  for (dim_cpu.cur_arg = 1; dim_cpu.cur_arg < argc; dim_cpu.cur_arg++) {
    if (strcmp(argv[dim_cpu.cur_arg], "-cores") == 0) {
      if (argc >= dim_cpu.cur_arg + 1) {
        if (isInteger(argv[dim_cpu.cur_arg + 1]) == 1) {
          dim_cpu.cores_arg = atoi(argv[dim_cpu.cur_arg + 1]);
          if (dim_cpu.cores_arg < 0) {
            printf("ERROR: Wrong value to -cores parameter, cannot be <=0\n");
            return 0;
          }
          dim_cpu.cur_arg = dim_cpu.cur_arg + 1;
        }
        else {
          printf("ERROR: Value to -cores parameter in not a number\n");
          return 0;
        }
      }
      else {
        printf("ERROR: Missing value to -cores parameter\n");
        return 0;
      }
    }
    else if (strcmp(argv[dim_cpu.cur_arg], "-boxes1d") == 0) {
      if (argc >= dim_cpu.cur_arg + 1) {
        if (isInteger(argv[dim_cpu.cur_arg + 1]) == 1) {
          dim_cpu.boxes1d_arg = atoi(argv[dim_cpu.cur_arg + 1]);
          if (dim_cpu.boxes1d_arg < 0) {
            printf("ERROR: Wrong value to -boxes1d parameter, cannot be <=0\n");
            return 0;
          }
          dim_cpu.cur_arg = dim_cpu.cur_arg + 1;
        }
        else {
          printf("ERROR: Value to -boxes1d parameter in not a number\n");
          return 0;
        }
      }
      else {
        printf("ERROR: Missing value to -boxes1d parameter\n");
        return 0;
      }
    }
    else {
      printf("ERROR: Unknown parameter\n");
      return 0;
    }
  }
  printf("Configuration used: cores = %d, boxes1d = %d\n", dim_cpu.cores_arg,
         dim_cpu.boxes1d_arg);
  time2 = get_time();
  par_cpu.alpha = 0.5;
  time3 = get_time();
  dim_cpu.number_boxes =
      dim_cpu.boxes1d_arg * dim_cpu.boxes1d_arg * dim_cpu.boxes1d_arg;
  dim_cpu.space_elem = dim_cpu.number_boxes * NUMBER_PAR_PER_BOX;
  dim_cpu.space_mem = dim_cpu.space_elem * sizeof(FOUR_VECTOR);
  dim_cpu.space_mem2 = dim_cpu.space_elem * sizeof(fp);
  dim_cpu.box_mem = dim_cpu.number_boxes * sizeof(box_str);
  time4 = get_time();
  box_cpu = (box_str *)malloc(dim_cpu.box_mem);
  nh = 0;
  for (i = 0; i < dim_cpu.boxes1d_arg; i++) {
    for (j = 0; j < dim_cpu.boxes1d_arg; j++) {
      for (k = 0; k < dim_cpu.boxes1d_arg; k++) {
        box_cpu[nh].x = k;
        box_cpu[nh].y = j;
        box_cpu[nh].z = i;
        box_cpu[nh].number = nh;
        box_cpu[nh].offset = nh * NUMBER_PAR_PER_BOX;
        box_cpu[nh].nn = 0;
        for (l = -1; l < 2; l++) {
          for (m = -1; m < 2; m++) {
            for (n = -1; n < 2; n++) {
              if ((((i + l) >= 0 && (j + m) >= 0 && (k + n) >= 0) == true &&
                   ((i + l) < dim_cpu.boxes1d_arg &&
                    (j + m) < dim_cpu.boxes1d_arg &&
                    (k + n) < dim_cpu.boxes1d_arg) == true) &&
                  (l == 0 && m == 0 && n == 0) == false) {
                box_cpu[nh].nei[box_cpu[nh].nn].x = (k + n);
                box_cpu[nh].nei[box_cpu[nh].nn].y = (j + m);
                box_cpu[nh].nei[box_cpu[nh].nn].z = (i + l);
                box_cpu[nh].nei[box_cpu[nh].nn].number =
                    (box_cpu[nh].nei[box_cpu[nh].nn].z * dim_cpu.boxes1d_arg *
                     dim_cpu.boxes1d_arg) +
                    (box_cpu[nh].nei[box_cpu[nh].nn].y * dim_cpu.boxes1d_arg) +
                    box_cpu[nh].nei[box_cpu[nh].nn].x;
                box_cpu[nh].nei[box_cpu[nh].nn].offset =
                    box_cpu[nh].nei[box_cpu[nh].nn].number * NUMBER_PAR_PER_BOX;
                box_cpu[nh].nn = box_cpu[nh].nn + 1;
              }
            }
          }
        }
        nh = nh + 1;
      }
    }
  }
  srand(7);
  rv_cpu = (FOUR_VECTOR *)malloc(dim_cpu.space_mem);
  for (i = 0; i < dim_cpu.space_elem; i = i + 1) {
    rv_cpu[i].v = (rand() % 10 + 1) / 10.0;
    rv_cpu[i].x = (rand() % 10 + 1) / 10.0;
    rv_cpu[i].y = (rand() % 10 + 1) / 10.0;
    rv_cpu[i].z = (rand() % 10 + 1) / 10.0;
  }
  qv_cpu = (fp *)malloc(dim_cpu.space_mem2);
  for (i = 0; i < dim_cpu.space_elem; i = i + 1) {
    qv_cpu[i] = (rand() % 10 + 1) / 10.0;
  }
  fv_cpu = (FOUR_VECTOR *)malloc(dim_cpu.space_mem);
  for (i = 0; i < dim_cpu.space_elem; i = i + 1) {
    fv_cpu[i].v = 0;
    fv_cpu[i].x = 0;
    fv_cpu[i].y = 0;
    fv_cpu[i].z = 0;
  }
  time5 = get_time();
  kernel_cpu(par_cpu, dim_cpu, box_cpu, rv_cpu, qv_cpu, fv_cpu);
  time6 = get_time();
#ifdef OUTPUT
  FILE *fptr;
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
      return EXIT_FAILURE;
    }
  }
  fptr = fopen(output_path, "w");
  for (i = 0; i < dim_cpu.space_elem; i = i + 1) {
    fprintf(fptr, "%f, %f, %f, %f\n", fv_cpu[i].v, fv_cpu[i].x, fv_cpu[i].y,
            fv_cpu[i].z);
  }
  fclose(fptr);
#endif
  free(rv_cpu);
  free(qv_cpu);
  free(fv_cpu);
  free(box_cpu);
  time7 = get_time();
  return 0.0;
}
#ifdef __cplusplus
extern "C" {
#endif
int isInteger(char *str) {
  if (*str == '\0') {
    return 0;
  }
  for (; *str != '\0'; str++) {
    if (*str < 48 || *str > 57) {
      return 0;
    }
  }
  return 1;
}
#ifdef __cplusplus
}
#endif
#ifdef __cplusplus
extern "C" {
#endif
#include <stdlib.h>
#include <sys/time.h>
long long get_time() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (tv.tv_sec * 1000000) + tv.tv_usec;
}
#ifdef __cplusplus
}
#endif
#ifdef __cplusplus
extern "C" {
#endif
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
void kernel_cpu(par_str par, dim_str dim, box_str *box, FOUR_VECTOR *rv, fp *qv,
                FOUR_VECTOR *fv) {
  long long time0;
  time0 = get_time();
  long long time1;
  long long time2;
  long long time3;
  long long time4;
  fp alpha;
  fp a2;
  int i, j, k, l;
  long first_i;
  FOUR_VECTOR *rA;
  FOUR_VECTOR *fA;
  int pointer;
  long first_j;
  FOUR_VECTOR *rB;
  fp *qB;
  fp r2;
  fp u2;
  fp fs;
  fp vij;
  fp fxij, fyij, fzij;
  THREE_VECTOR d;
  time1 = get_time();
  omp_set_num_threads(dim.cores_arg);
  time2 = get_time();
  alpha = par.alpha;
  a2 = 2.0 * alpha * alpha;
  time3 = get_time();
#pragma omp parallel for private(i, j, k) private(first_i, rA, fA) private(    \
        pointer, first_j, rB, qB) private(r2, u2, fs, fxij, fyij, fzij, d)
  for (l = 0; l < dim.number_boxes; l = l + 1) { //phase id:0
    first_i = box[l].offset; //phase id:0
    rA = &rv[first_i]; //phase id:0
    fA = &fv[first_i]; //phase id:0
    for (k = 0; k < (1 + box[l].nn); k++) { //phase id:0
      if (k == 0) { //phase id:0
        pointer = l; //phase id:0
      } else { //phase id:0
        pointer = box[l].nei[k - 1].number; //phase id:0
      } //phase id:0
      first_j = box[pointer].offset; //phase id:0
      rB = &rv[first_j]; //phase id:0
      qB = &qv[first_j]; //phase id:0
      for (i = 0; i < NUMBER_PAR_PER_BOX; i = i + 1) { //phase id:0
        for (j = 0; j < NUMBER_PAR_PER_BOX; j = j + 1) { //phase id:0
          r2 = rA[i].v + rB[j].v - DOT(rA[i], rB[j]); //phase id:0
          drace_read(&a2, omp_get_thread_num(), 0, 320);
          u2 = a2 * r2; //phase id:0
          drace_write(&vij, omp_get_thread_num(), 0, 321);
          vij = exp(-u2); //phase id:0
          drace_read(&vij, omp_get_thread_num(), 0, 322);
          fs = 2. * vij; //phase id:0
          d.x = rA[i].x - rB[j].x; //phase id:0
          d.y = rA[i].y - rB[j].y; //phase id:0
          d.z = rA[i].z - rB[j].z; //phase id:0
          fxij = fs * d.x; //phase id:0
          fyij = fs * d.y; //phase id:0
          fzij = fs * d.z; //phase id:0
          drace_read(&vij, omp_get_thread_num(), 0, 329);
          fA[i].v += qB[j] * vij; //phase id:0
          fA[i].x += qB[j] * fxij; //phase id:0
          fA[i].y += qB[j] * fyij; //phase id:0
          fA[i].z += qB[j] * fzij; //phase id:0
        } //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:0
  time4 = get_time();
  printf("Time spent in different stages of CPU/MCPU KERNEL:\n");
  printf("%15.12f s, %15.12f %% : CPU/MCPU: VARIABLES\n",
         (float)(time1 - time0) / 1000000,
         (float)(time1 - time0) / (float)(time4 - time0) * 100);
  printf("%15.12f s, %15.12f %% : MCPU: SET DEVICE\n",
         (float)(time2 - time1) / 1000000,
         (float)(time2 - time1) / (float)(time4 - time0) * 100);
  printf("%15.12f s, %15.12f %% : CPU/MCPU: INPUTS\n",
         (float)(time3 - time2) / 1000000,
         (float)(time3 - time2) / (float)(time4 - time0) * 100);
  printf("%15.12f s, %15.12f %% : CPU/MCPU: KERNEL\n",
         (float)(time4 - time3) / 1000000,
         (float)(time4 - time3) / (float)(time4 - time0) * 100);
  printf("Total time:\n");
  printf("%.12f s\n", (float)(time4 - time0) / 1000000);
}
#ifdef __cplusplus
}
#endif
