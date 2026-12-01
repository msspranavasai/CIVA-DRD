#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
void socket_init(int socket_num) {
  int n_procs;
  drace_write(&n_procs, omp_get_thread_num(), 1, 5);
  n_procs = omp_get_place_num_procs(socket_num);
  drace_read(&n_procs, omp_get_thread_num(), 1, 6);
#pragma omp parallel num_threads(n_procs) proc_bind(close)
  { //phase id:0
    drace_read(&socket_num, omp_get_thread_num(), 0, 8);
    printf("Reporting in from socket num, thread num:  %d %d\n", socket_num, //phase id:0
           omp_get_thread_num()); //phase id:0
  } //phase id:0
}
int main() {
  int n_sockets, socket_num;
  omp_set_nested(1);
  omp_set_max_active_levels(2);
  n_sockets = omp_get_num_places();
#pragma omp parallel num_threads(n_sockets) private(socket_num)                \
    proc_bind(spread)
  {
    socket_num = omp_get_place_num();
    socket_init(socket_num);
  }
  return 0;
}
