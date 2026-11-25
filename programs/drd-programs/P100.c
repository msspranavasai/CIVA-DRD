#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#ifndef MY_SLEEP_H
#define MY_SLEEP_H

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>

#if defined(_WIN32)
#include <windows.h>

static void my_sleep(double sleeptime) {
  DWORD ms = (DWORD)(sleeptime * 1000.0);
  Sleep(ms);
}

#else

static void my_sleep(double sleeptime) {
  struct timespec ts;
  ts.tv_sec = (time_t)sleeptime;
  ts.tv_nsec = (long)((sleeptime - (double)ts.tv_sec) * 1E9);
  nanosleep(&ts, NULL);
}

#endif

#endif

int a = 0, b = 0;
int task_grabbed = 0, task_can_proceed = 0;
int task2_grabbed = 0, task2_can_proceed = 0;

static void wait_on_flag(int *flag) {
  int flag_value;
  int timelimit = 30;
  int secs = 0;
  do {
#pragma omp atomic read
    flag_value = *flag;
    my_sleep(1.0);
    secs++;
    if (secs == timelimit) {
      fprintf(stderr, "error: timeout in wait_on_flag()\n");
      exit(EXIT_FAILURE);
    }
  } while (flag_value == 0);
}

static void signal_flag(int *flag) {
#pragma omp atomic
  (*flag)++;
}

int main(int argc, char **argv) {

  int num_threads = omp_get_max_threads();
  if (num_threads < 2)
    omp_set_num_threads(2);

#pragma omp parallel shared(a)
  {
    int a_value;

    if (omp_get_num_threads() > 1) {
#pragma omp single nowait
      {

#pragma omp task
        {
          signal_flag(&task_grabbed);
          wait_on_flag(&task_can_proceed);
        }

        wait_on_flag(&task_grabbed);

#pragma omp task if (0) depend(inout : a)
        {}

        signal_flag(&task_can_proceed);

#pragma omp task depend(inout : b)
        {
          signal_flag(&task2_grabbed);
          wait_on_flag(&task2_can_proceed);
#pragma omp atomic
          b++;
        }

        wait_on_flag(&task2_grabbed);

#pragma omp task if (0) depend(inout : a)
        {}

        signal_flag(&task2_can_proceed);

#pragma omp task shared(a) depend(inout : a)
        {
          my_sleep(1.0);
#pragma omp atomic
          a++;
        }
#pragma omp task if (0) depend(inout : a)
        {}

#pragma omp atomic read
        a_value = a;

        if (a_value != 1) {
          fprintf(stderr, "error: dependent task was not executed before "
                          "taskwait finished\n");
          exit(EXIT_FAILURE);
        }
      }
    }
  }

  return EXIT_SUCCESS;
}
