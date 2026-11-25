#include <omp.h>
#include <stdio.h>
#include "drace_c.h"
#define T omp_get_thread_num()
int x;
int main(){
 #pragma omp parallel num_threads(4)
 #pragma omp single
 {
 #pragma omp task depend(out:x)
   { drace_write(&x,T,0,1); x=1; }
   #pragma omp task depend(in:x)
   { drace_read(&x,T,0,2); printf("%d\n",x); } }
 return 0; }

