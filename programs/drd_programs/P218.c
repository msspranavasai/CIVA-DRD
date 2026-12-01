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

void foo() {

  int x = 0, y = 2, sem = 0;

#pragma omp task depend(inout : x) shared(x, sem)
  {
    OMPT_SIGNAL(sem);
    x++;
  }

#pragma omp task shared(y, sem)
  {
    OMPT_SIGNAL(sem);
    y--;
  }

  OMPT_WAIT(sem, 2);

  printf("x=%d\n", x);

#pragma omp taskwait

  printf("y=%d\n", y);
}

int main() {
#pragma omp parallel num_threads(2)
#pragma omp single
  foo();

  return 0;
}
