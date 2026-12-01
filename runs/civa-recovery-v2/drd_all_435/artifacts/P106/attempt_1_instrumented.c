#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
void socket_work(int socket_num, int n_thrds);
int main(void) {
  int n_sockets, socket_num, n_thrds_on_socket;
  omp_set_nested(1);
  omp_set_max_active_levels(2);
  n_sockets = omp_get_num_places();
  n_thrds_on_socket = omp_get_place_num_procs(0);
#pragma omp parallel num_threads(n_sockets) private(socket_num)
  {
    socket_num = omp_get_place_num();
    if (socket_num == 0) {
      drace_read(&n_sockets, omp_get_thread_num(), 1, 15);
      printf(" LEVEL 1 AFFINITIES 1 thread/socket, %d sockets:\n\n", n_sockets);
    }
    omp_display_affinity(NULL);
    drace_read(&n_thrds_on_socket, omp_get_thread_num(), 1, 18);
    socket_work(socket_num, n_thrds_on_socket);
  }
  return 0;
}
void socket_work(int socket_num, int n_thrds) {
#pragma omp parallel num_threads(n_thrds)
  { //phase id:0
    if (omp_get_thread_num() == 0) { //phase id:0
      drace_read(&n_thrds, omp_get_thread_num(), 0, 26);
      drace_read(&socket_num, omp_get_thread_num(), 0, 27);
      printf(" LEVEL 2 AFFINITIES, %d threads on socket %d\n", n_thrds, //phase id:0
             socket_num); //phase id:0
    } //phase id:0
    omp_display_affinity(NULL); //phase id:0
  } //phase id:0
}
