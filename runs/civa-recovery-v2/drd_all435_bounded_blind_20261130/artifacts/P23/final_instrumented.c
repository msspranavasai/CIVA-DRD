#include "drace_c.h"
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#define NTH 8
#define AL0 64
#define AL1 128
int main() {
  int err = 0;
  omp_alloctrait_t at[3];
  omp_allocator_handle_t a;
  void *p[NTH];
  at[0].key = omp_atk_pool_size;
  at[0].value = 16 * 1024 * 1024;
  at[1].key = omp_atk_fallback;
  at[1].value = omp_atv_null_fb;
  a = omp_init_allocator(omp_large_cap_mem_space, 2, at);
  printf("allocator large created: %p\n", (void *)a);
#pragma omp parallel num_threads(8)
  { //phase id:0
    int i = omp_get_thread_num(); //phase id:0
    drace_read(&a, omp_get_thread_num(), 0, 21);
    drace_write(&p[i], omp_get_thread_num(), 0, 21);
    p[i] = omp_aligned_alloc(AL0, 1024 * 1024, a); //phase id:0
#pragma omp barrier
    drace_read(&p[i], omp_get_thread_num(), 1, 23);
    printf("th %d, ptr %p\n", i, p[i]); //phase id:1
    drace_read(&p[i], omp_get_thread_num(), 1, 24);
    if ((size_t)p[i] % AL0) { //phase id:1
      drace_atomic_read(&err, omp_get_thread_num(), 1, 26);
      drace_atomic_write(&err, omp_get_thread_num(), 1, 26);
#pragma omp atomic
      err++; //phase id:1
      drace_read(&p[i], omp_get_thread_num(), 1, 27);
      printf("Error param: th %d, ptr %p is not %d-byte aligned\n", i, p[i], //phase id:1
             AL0); //phase id:1
    } //phase id:1
    drace_read(&p[i], omp_get_thread_num(), 1, 30);
    drace_read(&a, omp_get_thread_num(), 1, 30);
    omp_free(p[i], a); //phase id:1
  } //phase id:1
  omp_destroy_allocator(a);
  at[2].key = omp_atk_alignment;
  at[2].value = AL1;
  a = omp_init_allocator(omp_large_cap_mem_space, 3, at);
  printf("allocator large aligned %d created: %p\n", AL1, (void *)a);
  if (a != omp_null_allocator)
#pragma omp parallel num_threads(8)
  {
    int i = omp_get_thread_num();
    drace_read(&a, omp_get_thread_num(), 1, 41);
    drace_write(&p[i], omp_get_thread_num(), 1, 41);
    p[i] = omp_aligned_alloc(AL0, 1024 * 1024, a);
#pragma omp barrier
    drace_read(&p[i], omp_get_thread_num(), 1, 43);
    printf("th %d, ptr %p\n", i, p[i]);
    drace_read(&p[i], omp_get_thread_num(), 1, 44);
    if ((size_t)p[i] % AL1) {
      drace_atomic_read(&err, omp_get_thread_num(), 1, 46);
      drace_atomic_write(&err, omp_get_thread_num(), 1, 46);
#pragma omp atomic
      err++;
      drace_read(&p[i], omp_get_thread_num(), 1, 47);
      printf("Error allocator: th %d, ptr %p is not %d-byte aligned\n", i, p[i],
             AL1);
    }
    drace_read(&p[i], omp_get_thread_num(), 1, 50);
    drace_read(&a, omp_get_thread_num(), 1, 50);
    omp_free(p[i], a);
  }
  omp_destroy_allocator(a);
  at[2].key = omp_atk_alignment;
  at[2].value = AL0;
  a = omp_init_allocator(omp_large_cap_mem_space, 3, at);
  printf("allocator large aligned %d created: %p\n", AL0, (void *)a);
#pragma omp parallel num_threads(8)
  { //phase id:2
    int i = omp_get_thread_num(); //phase id:2
    drace_read(&a, omp_get_thread_num(), 2, 60);
    drace_write(&p[i], omp_get_thread_num(), 2, 60);
    p[i] = omp_aligned_alloc(AL1, 1024 * 1024, a); //phase id:2
#pragma omp barrier
    drace_read(&p[i], omp_get_thread_num(), 3, 62);
    printf("th %d, ptr %p\n", i, p[i]); //phase id:3
    drace_read(&p[i], omp_get_thread_num(), 3, 63);
    if ((size_t)p[i] % AL1) { //phase id:3
      drace_atomic_read(&err, omp_get_thread_num(), 3, 65);
      drace_atomic_write(&err, omp_get_thread_num(), 3, 65);
#pragma omp atomic
      err++; //phase id:3
      drace_read(&p[i], omp_get_thread_num(), 3, 66);
      printf("Error param: th %d, ptr %p is not %d-byte aligned\n", i, p[i], //phase id:3
             AL1); //phase id:3
    } //phase id:3
    drace_read(&p[i], omp_get_thread_num(), 3, 69);
    drace_read(&a, omp_get_thread_num(), 3, 69);
    omp_free(p[i], a); //phase id:3
  } //phase id:3
  omp_destroy_allocator(a);
  if (err == 0) {
    printf("passed\n");
    return 0;
  } else {
    printf("failed\n");
    return 1;
  }
}
