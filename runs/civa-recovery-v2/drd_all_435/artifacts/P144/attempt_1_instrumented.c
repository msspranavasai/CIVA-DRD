#include "drace_c.h"
#include <iostream>
#include <omp.h>
using namespace std;
#pragma omp requires unified_shared_memory
typedef struct mypoints {
  double res;
  double data[500];
} mypoints_t;
void do_something_with_p(mypoints_t *p, int q);
int main() {
  mypoints_t p;
  int q = 0;
#pragma omp target
  {
    q++;
    do_something_with_p(&p, q);
  }
  cout << p.res << " " << q << endl;
  return 0;
}
void do_something_with_p(mypoints_t *p, int q) {
  drace_write(&p->res, omp_get_thread_num(), 1, 21);
  p->res = q;
  for (int i = 0; i < sizeof(p->data) / sizeof(double); i++) {
    drace_write(&p->data[i], omp_get_thread_num(), 1, 23);
    p->data[i] = q * i;
  }
}
