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

#include <omp.h>
#include <stdio.h>

void foo() { //phase id:1

  int x = 0, y = 2, sem = 0; //phase id:1

#pragma omp task depend(inout : x) shared(x, sem)
  { //phase id:1
    OMPT_SIGNAL(sem); //phase id:1
    x++; //phase id:1
  } //phase id:1

#pragma omp task shared(y, sem)
  { //phase id:1
    OMPT_SIGNAL(sem); //phase id:1
    y--; //phase id:1
  } //phase id:1

  OMPT_WAIT(sem, 2); //phase id:1

  printf("x=%d\n", x); //phase id:1

#pragma omp taskwait

  printf("y=%d\n", y); //phase id:1
} //phase id:1

int main() {
#pragma omp parallel num_threads(2)
#pragma omp single
  foo(); //phase id:1

  return 0;
}
