#include <omp.h>
#include "drace_c.h"
int x;
int main(){
#pragma omp parallel num_threads(2)
#pragma omp single
{
#pragma omp task
{drace_write(&x,omp_get_thread_num(),1,10);x=1;}
#pragma omp task
{drace_write(&x,omp_get_thread_num(),1,20);x=2;}
}
return 0;}
