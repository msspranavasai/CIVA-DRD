#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
int main() {
#pragma omp parallel
#pragma omp master
  { //phase id:0
    omp_event_handle_t event; //phase id:0
#pragma omp task detach(event) if (0)
    { //phase id:0
      omp_fulfill_event(event); //phase id:0
    } //phase id:0
#pragma omp taskwait
  } //phase id:0
  return 0;
}
