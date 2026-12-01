#include "drace_c.h"
#include <aio.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <omp.h>
#define IO_SIGNAL SIGUSR1
static void callback_aioSigHandler(int sig, siginfo_t *si, void *ucontext) {
  if (si->si_code == SI_ASYNCIO) {
    printf("OUT: I/O completion signal received.\n");
    omp_fulfill_event((omp_event_handle_t)(uintptr_t)(si->si_value.sival_ptr));
  }
}
void work(int i) { printf("OUT: Executing work(%d)\n", i); }
int main() {
  char data[] = "Written Asynchronously.";
  struct aiocb cb;
  struct sigaction sa;
  omp_event_handle_t event;
  int fd = open("async_data", O_CREAT | O_RDWR | O_TRUNC, 0664);
  cb.aio_nbytes = sizeof(data) - 1;
  cb.aio_fildes = fd;
  cb.aio_buf = data;
  cb.aio_reqprio = 0;
  cb.aio_offset = 0;
  cb.aio_sigevent.sigev_notify = SIGEV_SIGNAL;
  cb.aio_sigevent.sigev_signo = IO_SIGNAL;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = SA_RESTART | SA_SIGINFO;
  sa.sa_sigaction = callback_aioSigHandler;
  sigaction(IO_SIGNAL, &sa, NULL);
#pragma omp parallel num_threads(2)
#pragma omp masked
  {
#pragma omp task detach(event) if (0)
    {
      drace_write(&cb.aio_sigevent.sigev_value.sival_ptr, omp_get_thread_num(), 1, 39);
      cb.aio_sigevent.sigev_value.sival_ptr = (void *)event;
      drace_read(&cb, omp_get_thread_num(), 1, 40);
      aio_write(&cb);
    }
#pragma omp task
    work(1);
#pragma omp task
    work(2);
  }
  while (aio_error(&cb) == EINPROGRESS) {
    printf(" INPROGRESS\n");
  }
  close(fd);
  return 0;
}
