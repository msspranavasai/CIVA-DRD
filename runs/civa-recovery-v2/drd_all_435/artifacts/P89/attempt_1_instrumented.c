#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int r;
int work(int k, int l) { return k + l + 1; } //phase id:1
void bar(int i) { //phase id:1
#pragma omp taskgroup task_reduction(+ : r)
  { //phase id:1
    int th_gen = omp_get_thread_num(); //phase id:1
#pragma omp task in_reduction(+ : r) firstprivate(i, th_gen)
    { //phase id:1
      drace_read(&r, omp_get_thread_num(), 1, 11);
      drace_write(&r, omp_get_thread_num(), 1, 11);
      r += work(i, 0); //phase id:1
      printf("executing task (%d, 0), th %d (gen by th %d)\n", i, //phase id:1
             omp_get_thread_num(), th_gen); //phase id:1
    } //phase id:1
#pragma omp task in_reduction(+ : r) firstprivate(i, th_gen)
    { //phase id:1
      drace_read(&r, omp_get_thread_num(), 1, 17);
      drace_write(&r, omp_get_thread_num(), 1, 17);
      r += work(i, 1); //phase id:1
      printf("executing task (%d, 1), th %d (gen by th %d)\n", i, //phase id:1
             omp_get_thread_num(), th_gen); //phase id:1
    } //phase id:1
  } //phase id:1
} //phase id:1
int foo() { //phase id:1
  int i; //phase id:1
  int th_gen = omp_get_thread_num(); //phase id:1
#pragma omp taskgroup task_reduction(+ : r)
  { //phase id:1
    bar(0); //phase id:1
  } //phase id:1
  printf("th %d passed bar0\n", th_gen); //phase id:1
#pragma omp taskloop reduction(+ : r) firstprivate(th_gen)
  for (i = 1; i < 4; ++i) { //phase id:1
    bar(i); //phase id:1
    printf("th %d (gen by th %d) passed bar%d in taskloop\n", //phase id:1
           omp_get_thread_num(), th_gen, i); //phase id:1
#pragma omp task in_reduction(+ : r)
    {
      drace_read(&r, omp_get_thread_num(), 1, 37);
      drace_write(&r, omp_get_thread_num(), 1, 37);
      r += i; //phase id:1
    }
  } //phase id:1
  return 0; //phase id:1
} //phase id:1
#define res 30
int main() {
  r = 0;
#pragma omp parallel num_threads(2)
  { //phase id:0
#pragma omp barrier
#pragma omp single nowait
    foo(); //phase id:1
  } //phase id:1
  if (r == res) {
    return 0;
  } else {
    printf("error r = %d (!= %d)\n", r, res);
    return 1;
  }
}
