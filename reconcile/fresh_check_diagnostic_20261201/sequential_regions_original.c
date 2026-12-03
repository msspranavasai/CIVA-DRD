#include <omp.h>
#include "drace_c.h"
int x;
int main(){for(int rep=0;rep<2;rep++){
#pragma omp parallel num_threads(2)
#pragma omp single
{
#pragma omp task
{drace_write(&x,omp_get_thread_num(),1,100+rep);x=rep;}
}}
return 0;}
