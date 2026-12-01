#include <omp.h>

int main() {
#pragma omp parallel
#pragma omp master
  {
    omp_event_handle_t event;
#pragma omp task detach(event)
    { omp_fulfill_event(event); }
#pragma omp taskwait
  }
  return 0;
}
