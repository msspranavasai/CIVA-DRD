#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#define mysleep(n) Sleep(n)
#else
#include <unistd.h>
#define mysleep(n) usleep((n) * 1000)
#endif
static int checker = 0;
static int err = 0;
#ifndef DELAY
#define DELAY 100
#endif
typedef struct DEP {
  size_t addr;
  size_t len;
  unsigned char flags;
} dep;
#define DEP_ALL_MEM 0x80
typedef struct task {
  void **shareds;
  void *entry;
  int part_id;
  void *destr_thunk;
  int priority;
  long long device_id;
  int f_priv;
} task_t;
#define TIED 1
typedef int (*entry_t)(int, task_t *);
typedef struct ID {
  int reserved_1;
  int flags;
  int reserved_2;
  int reserved_3;
  char *psource;
} id;
int thunk_m(int gtid, task_t *ptask) {
  int lcheck, th;
  drace_atomic_read(&checker, omp_get_thread_num(), 0, 42);
  drace_atomic_write(&checker, omp_get_thread_num(), 0, 42);
#pragma omp atomic capture
  lcheck = ++checker;
  th = omp_get_thread_num();
  printf("task m_%d, th %d, checker %d\n", ptask->f_priv, th, lcheck);
  if (lcheck != 1) {
    drace_read(&err, omp_get_thread_num(), 0, 46);
    drace_write(&err, omp_get_thread_num(), 0, 46);
    err++;
    printf("Error m1, checker %d != 1\n", lcheck);
  }
  mysleep(DELAY);
  drace_atomic_read(&checker, omp_get_thread_num(), 0, 51);
#pragma omp atomic read
  lcheck = checker;
  if (lcheck != 1) {
    drace_read(&err, omp_get_thread_num(), 0, 53);
    drace_write(&err, omp_get_thread_num(), 0, 53);
    err++;
    printf("Error m2, checker %d != 1\n", lcheck);
  }
  drace_atomic_read(&checker, omp_get_thread_num(), 0, 57);
  drace_atomic_write(&checker, omp_get_thread_num(), 0, 57);
#pragma omp atomic
  --checker;
  return 0;
}
int thunk_s(int gtid, task_t *ptask) {
  int lcheck, th;
  drace_atomic_read(&checker, omp_get_thread_num(), 0, 63);
  drace_atomic_write(&checker, omp_get_thread_num(), 0, 63);
#pragma omp atomic capture
  lcheck = ++checker;
  th = omp_get_thread_num();
  printf("task 2_%d, th %d, checker %d\n", ptask->f_priv, th, lcheck);
  if (lcheck != 1) {
    drace_read(&err, omp_get_thread_num(), 0, 67);
    drace_write(&err, omp_get_thread_num(), 0, 67);
    err++;
    printf("Error s1, checker %d != 1\n", lcheck);
  }
  mysleep(DELAY);
  drace_atomic_read(&checker, omp_get_thread_num(), 0, 72);
#pragma omp atomic read
  lcheck = checker;
  if (lcheck != 1) {
    drace_read(&err, omp_get_thread_num(), 0, 74);
    drace_write(&err, omp_get_thread_num(), 0, 74);
    err++;
    printf("Error s2, checker %d != 1\n", lcheck);
  }
  drace_atomic_read(&checker, omp_get_thread_num(), 0, 78);
  drace_atomic_write(&checker, omp_get_thread_num(), 0, 78);
#pragma omp atomic
  --checker;
  return 0;
}
#ifdef __cplusplus
extern "C" {
#endif
int __kmpc_global_thread_num(id *);
task_t *__kmpc_omp_task_alloc(id *loc, int gtid, int flags, size_t sz,
                              size_t shar, entry_t rtn);
int __kmpc_omp_task_with_deps(id *loc, int gtid, task_t *task, int ndeps,
                              dep *dep_lst, int nd_noalias, dep *noalias_lst);
static id loc = {0, 2, 0, 0, ";file;func;0;0;;"};
#ifdef __cplusplus
}
#endif
int main() {
  char *ompx_all_memory = (void *)0xffffffffffffffff;
  int i1, i2, i3;
  omp_set_num_threads(8);
  omp_set_dynamic(0);
#pragma omp parallel
  { //phase id:0
#pragma omp single nowait
    { //phase id:0
      dep sdep[2]; //phase id:0
      task_t *ptr; //phase id:0
      int gtid = __kmpc_global_thread_num(&loc); //phase id:0
      int t = omp_get_thread_num(); //phase id:0
#pragma omp task depend(in : i1, i2)
      { //phase id:0
        int lcheck, th; //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 110);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 110);
#pragma omp atomic capture
        lcheck = ++checker; //phase id:0
        th = omp_get_thread_num(); //phase id:0
        printf("task 0_%d, th %d, checker %d\n", t, th, lcheck); //phase id:0
        if (lcheck > 2 || lcheck < 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 114);
          drace_write(&err, omp_get_thread_num(), 0, 114);
          err++; //phase id:0
          printf("Error1, checker %d, not 1 or 2\n", lcheck); //phase id:0
        } //phase id:0
        mysleep(DELAY); //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 119);
#pragma omp atomic read
        lcheck = checker; //phase id:0
        if (lcheck > 2 || lcheck < 1) { //phase id:0
          drace_atomic_read(&err, omp_get_thread_num(), 0, 122);
          drace_atomic_write(&err, omp_get_thread_num(), 0, 122);
#pragma omp atomic
          err++; //phase id:0
          printf("Error2, checker %d, not 1 or 2\n", lcheck); //phase id:0
        } //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 126);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 126);
#pragma omp atomic
        --checker; //phase id:0
      } //phase id:0
#pragma omp task depend(in : i1, i2)
      { //phase id:0
        int lcheck, th; //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 132);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 132);
#pragma omp atomic capture
        lcheck = ++checker; //phase id:0
        th = omp_get_thread_num(); //phase id:0
        printf("task 1_%d, th %d, checker %d\n", t, th, lcheck); //phase id:0
        if (lcheck > 2 || lcheck < 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 136);
          drace_write(&err, omp_get_thread_num(), 0, 136);
          err++; //phase id:0
          printf("Error3, checker %d, not 1 or 2\n", lcheck); //phase id:0
        } //phase id:0
        mysleep(DELAY); //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 141);
#pragma omp atomic read
        lcheck = checker; //phase id:0
        if (lcheck > 2 || lcheck < 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 143);
          drace_write(&err, omp_get_thread_num(), 0, 143);
          err++; //phase id:0
          printf("Error4, checker %d, not 1 or 2\n", lcheck); //phase id:0
        } //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 147);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 147);
#pragma omp atomic
        --checker; //phase id:0
      } //phase id:0
      ptr = __kmpc_omp_task_alloc(&loc, gtid, TIED, sizeof(task_t), 0, thunk_s); //phase id:0
      sdep[0].addr = (size_t)&i1; //phase id:0
      sdep[0].len = 0; //phase id:0
      sdep[0].flags = 1; //phase id:0
      sdep[1].addr = (size_t)&i2; //phase id:0
      sdep[1].len = 0; //phase id:0
      sdep[1].flags = 8; //phase id:0
      ptr->f_priv = t + 10; //phase id:0
      __kmpc_omp_task_with_deps(&loc, gtid, ptr, 2, sdep, 0, 0); //phase id:0
#pragma omp task depend(in : i1) depend(inout : ompx_all_memory[0])
      { //phase id:0
        int lcheck, th; //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 162);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 162);
#pragma omp atomic capture
        lcheck = ++checker; //phase id:0
        th = omp_get_thread_num(); //phase id:0
        printf("task 3_%d, th %d, checker %d\n", t, th, lcheck); //phase id:0
        if (lcheck != 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 166);
          drace_write(&err, omp_get_thread_num(), 0, 166);
          err++; //phase id:0
          printf("Error m1, checker %d != 1\n", lcheck); //phase id:0
        } //phase id:0
        mysleep(DELAY); //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 171);
#pragma omp atomic read
        lcheck = checker; //phase id:0
        if (lcheck != 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 173);
          drace_write(&err, omp_get_thread_num(), 0, 173);
          err++; //phase id:0
          printf("Error m2, checker %d != 1\n", lcheck); //phase id:0
        } //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 177);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 177);
#pragma omp atomic
        --checker; //phase id:0
      } //phase id:0
#pragma omp task depend(in : i1, i2)
      { //phase id:0
        int lcheck, th; //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 183);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 183);
#pragma omp atomic capture
        lcheck = ++checker; //phase id:0
        th = omp_get_thread_num(); //phase id:0
        printf("task 4_%d, th %d, checker %d\n", t, th, lcheck); //phase id:0
        if (lcheck > 2 || lcheck < 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 187);
          drace_write(&err, omp_get_thread_num(), 0, 187);
          err++; //phase id:0
          printf("Error5, checker %d, not 1 or 2\n", lcheck); //phase id:0
        } //phase id:0
        mysleep(DELAY); //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 192);
#pragma omp atomic read
        lcheck = checker; //phase id:0
        if (lcheck > 2 || lcheck < 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 194);
          drace_write(&err, omp_get_thread_num(), 0, 194);
          err++; //phase id:0
          printf("Error6, checker %d, not 1 or 2\n", lcheck); //phase id:0
        } //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 198);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 198);
#pragma omp atomic
        --checker; //phase id:0
      } //phase id:0
#pragma omp task depend(in : i1, i2)
      { //phase id:0
        int lcheck, th; //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 204);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 204);
#pragma omp atomic capture
        lcheck = ++checker; //phase id:0
        th = omp_get_thread_num(); //phase id:0
        printf("task 5_%d, th %d, checker %d\n", t, th, lcheck); //phase id:0
        if (lcheck > 2 || lcheck < 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 208);
          drace_write(&err, omp_get_thread_num(), 0, 208);
          err++; //phase id:0
          printf("Error7, checker %d, not 1 or 2\n", lcheck); //phase id:0
        } //phase id:0
        mysleep(DELAY); //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 213);
#pragma omp atomic read
        lcheck = checker; //phase id:0
        if (lcheck > 2 || lcheck < 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 215);
          drace_write(&err, omp_get_thread_num(), 0, 215);
          err++; //phase id:0
          printf("Error8, checker %d, not 1 or 2\n", lcheck); //phase id:0
        } //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 219);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 219);
#pragma omp atomic
        --checker; //phase id:0
      } //phase id:0
#pragma omp task depend(inout : ompx_all_memory[0])
      { //phase id:0
        int lcheck, th; //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 225);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 225);
#pragma omp atomic capture
        lcheck = ++checker; //phase id:0
        th = omp_get_thread_num(); //phase id:0
        printf("task 6_%d, th %d, checker %d\n", t, th, lcheck); //phase id:0
        if (lcheck != 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 229);
          drace_write(&err, omp_get_thread_num(), 0, 229);
          err++; //phase id:0
          printf("Error m1, checker %d != 1\n", lcheck); //phase id:0
        } //phase id:0
        mysleep(DELAY); //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 234);
#pragma omp atomic read
        lcheck = checker; //phase id:0
        if (lcheck != 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 236);
          drace_write(&err, omp_get_thread_num(), 0, 236);
          err++; //phase id:0
          printf("Error m2, checker %d != 1\n", lcheck); //phase id:0
        } //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 240);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 240);
#pragma omp atomic
        --checker; //phase id:0
      } //phase id:0
#pragma omp task depend(inout : ompx_all_memory[0]) depend(mutexinoutset : i3)
      { //phase id:0
        int lcheck, th; //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 246);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 246);
#pragma omp atomic capture
        lcheck = ++checker; //phase id:0
        th = omp_get_thread_num(); //phase id:0
        printf("task 7_%d, th %d, checker %d\n", t, th, lcheck); //phase id:0
        if (lcheck != 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 250);
          drace_write(&err, omp_get_thread_num(), 0, 250);
          err++; //phase id:0
          printf("Error m1, checker %d != 1\n", lcheck); //phase id:0
        } //phase id:0
        mysleep(DELAY); //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 255);
#pragma omp atomic read
        lcheck = checker; //phase id:0
        if (lcheck != 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 257);
          drace_write(&err, omp_get_thread_num(), 0, 257);
          err++; //phase id:0
          printf("Error m2, checker %d != 1\n", lcheck); //phase id:0
        } //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 261);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 261);
#pragma omp atomic
        --checker; //phase id:0
      } //phase id:0
#pragma omp task depend(in : i3)
      { //phase id:0
        int lcheck, th; //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 267);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 267);
#pragma omp atomic capture
        lcheck = ++checker; //phase id:0
        th = omp_get_thread_num(); //phase id:0
        printf("task 8_%d, th %d, checker %d\n", t, th, lcheck); //phase id:0
        if (lcheck != 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 271);
          drace_write(&err, omp_get_thread_num(), 0, 271);
          err++; //phase id:0
          printf("Error9, checker %d, != 1\n", lcheck); //phase id:0
        } //phase id:0
        mysleep(DELAY); //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 276);
#pragma omp atomic read
        lcheck = checker; //phase id:0
        if (lcheck != 1) { //phase id:0
          drace_read(&err, omp_get_thread_num(), 0, 278);
          drace_write(&err, omp_get_thread_num(), 0, 278);
          err++; //phase id:0
          printf("Error10, checker %d, != 1\n", lcheck); //phase id:0
        } //phase id:0
        drace_atomic_read(&checker, omp_get_thread_num(), 0, 282);
        drace_atomic_write(&checker, omp_get_thread_num(), 0, 282);
#pragma omp atomic
        --checker; //phase id:0
      } //phase id:0
    } //phase id:0
  } //phase id:1
  if (err == 0 && checker == 0) {
    printf("passed\n");
    return 0;
  } else {
    printf("failed, err = %d, checker = %d\n", err, checker);
    return 1;
  }
}
