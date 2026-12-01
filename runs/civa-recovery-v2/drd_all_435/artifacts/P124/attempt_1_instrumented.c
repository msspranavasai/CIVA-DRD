#include "drace_c.h"
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define N 10
typedef struct node_tag {
  int val;
  struct node_tag *next;
} node_t;
int linked_list_sum(node_t *p) { //phase id:1
  int res = 0; //phase id:1
#pragma omp taskgroup task_reduction(+ : res)
  { //phase id:1
    node_t *aux = p; //phase id:1
    while (aux != 0) { //phase id:1
#pragma omp task in_reduction(+ : res)
      {
        drace_read(&aux->val, omp_get_thread_num(), 1, 15);
        res += aux->val; //phase id:1
      }
      drace_read(&aux->next, omp_get_thread_num(), 1, 16);
      aux = aux->next; //phase id:1
    } //phase id:1
  } //phase id:1
  return res; //phase id:1
} //phase id:1
int main() {
  int i;
  node_t *root = (node_t *)malloc(sizeof(node_t));
  root->val = 1;
  node_t *aux = root;
  for (i = 2; i <= N; ++i) {
    aux->next = (node_t *)malloc(sizeof(node_t));
    aux = aux->next;
    aux->val = i;
  }
  aux->next = 0;
#pragma omp parallel
#pragma omp single
  { //phase id:1
    int result = linked_list_sum(root); //phase id:1
    printf("Calculated: %d  Analytic:%d\n", result, (N * (N + 1) / 2)); //phase id:1
  } //phase id:1
  return 0;
}
