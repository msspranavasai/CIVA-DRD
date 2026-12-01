#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#include <unistd.h>
#if defined(WIN32) || defined(_WIN32)
#include <windows.h>
#define delay() Sleep(1);
#else
#include <unistd.h>
#define delay(t) usleep(t);
#endif
#define OMPT_SIGNAL(s) ompt_signal(&s)
void ompt_signal(int *s) {
#pragma omp atomic
  (*s)++;
}
#define OMPT_WAIT(s, v) ompt_wait(&s, v)
void ompt_wait(int *s, int v) {
  int wait = 0;
  do {
    delay(10);
#pragma omp atomic read
    wait = (*s);
  } while (wait < v);
}
int main(int argc, char *argv[]) {
  int var = 0, a = 0;
#pragma omp parallel num_threads(2) shared(var, a)
#pragma omp master
  { //phase id:0
#pragma omp task shared(var, a) depend(in : var)
    { //phase id:0
      drace_read(&var, omp_get_thread_num(), 0, 32);
      drace_write(&var, omp_get_thread_num(), 0, 32);
      var++; //phase id:0
      OMPT_SIGNAL(a); //phase id:0
    } //phase id:0
#pragma omp task shared(var, a) depend(in : var)
    { //phase id:0
      OMPT_WAIT(a, 2); //phase id:0
    } //phase id:0
#pragma omp task shared(var, a) depend(in : var)
    { //phase id:0
      OMPT_SIGNAL(a); //phase id:0
      drace_read(&var, omp_get_thread_num(), 0, 42);
      drace_write(&var, omp_get_thread_num(), 0, 42);
      var++; //phase id:0
    } //phase id:0
    OMPT_WAIT(a, 1); //phase id:0
  } //phase id:0
  fprintf(stderr, "DONE\n");
  int error = (var != 2);
  return error;
}
