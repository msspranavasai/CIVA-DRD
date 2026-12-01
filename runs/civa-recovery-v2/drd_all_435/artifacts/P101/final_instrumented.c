#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main() {
  int a = 1, d = 1;
#pragma omp parallel masked num_threads(5)
  { //phase id:0
#pragma omp task
    { //phase id:0
      printf("T1\n"); //phase id:0
    } //phase id:0
#pragma omp task depend(out : a)
    { //phase id:0
      drace_read(&a, omp_get_thread_num(), 0, 12);
      drace_write(&a, omp_get_thread_num(), 0, 12);
      a++; //phase id:0
      drace_read(&a, omp_get_thread_num(), 0, 13);
      printf("T2 a=%i\n", a); //phase id:0
    } //phase id:0
#pragma omp task depend(out : d)
    { //phase id:0
      drace_read(&d, omp_get_thread_num(), 0, 17);
      drace_write(&d, omp_get_thread_num(), 0, 17);
      d++; //phase id:0
      drace_read(&d, omp_get_thread_num(), 0, 18);
      printf("T3 d=%i\n", d); //phase id:0
    } //phase id:0
#pragma omp task depend(inout : a)
    { //phase id:0
      drace_read(&a, omp_get_thread_num(), 0, 22);
      drace_write(&a, omp_get_thread_num(), 0, 22);
      a++; //phase id:0
      drace_read(&d, omp_get_thread_num(), 0, 23);
      drace_write(&d, omp_get_thread_num(), 0, 23);
      d++; //phase id:0
      drace_read(&a, omp_get_thread_num(), 0, 24);
      drace_read(&d, omp_get_thread_num(), 0, 24);
      printf("T4 a=%i d=%i\n", a, d); //phase id:0
    } //phase id:0
#pragma omp task
    { //phase id:0
      printf("T5\n"); //phase id:0
    } //phase id:0
#pragma omp task depend(in : a, d)
    { //phase id:0
      drace_read(&a, omp_get_thread_num(), 0, 32);
      drace_write(&a, omp_get_thread_num(), 0, 32);
      a++; //phase id:0
      drace_read(&d, omp_get_thread_num(), 0, 33);
      drace_write(&d, omp_get_thread_num(), 0, 33);
      d++; //phase id:0
      drace_read(&a, omp_get_thread_num(), 0, 34);
      drace_read(&d, omp_get_thread_num(), 0, 34);
      printf("T6 a=%i d=%i\n", a, d); //phase id:0
    } //phase id:0
  } //phase id:0
}
