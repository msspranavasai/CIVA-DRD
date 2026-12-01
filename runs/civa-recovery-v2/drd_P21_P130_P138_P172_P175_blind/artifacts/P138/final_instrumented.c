#include "drace_c.h"
#define CDATE "2026"
#define CC "clang"
#define LD "clang"
#define CMESSAGE ""
#define LDFLAGS "-fopenmp"
#define CFLAGS "-fopenmp"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#ifndef _BOTS_H_
#include <stdio.h>
#include <stdlib.h>
extern int bots_sequential_flag;
extern int bots_benchmark_flag;
extern int bots_check_flag;
extern int bots_result;
extern int bots_output_format;
extern int bots_print_header;
extern char bots_name[];
extern char bots_parameters[];
extern char bots_model[];
extern char bots_resources[];
extern char bots_exec_date[];
extern char bots_exec_message[];
extern char bots_comp_date[];
extern char bots_comp_message[];
extern char bots_cc[];
extern char bots_cflags[];
extern char bots_ld[];
extern char bots_ldflags[];
extern double bots_time_program;
extern double bots_time_sequential;
extern unsigned long long bots_number_of_tasks;
extern char bots_cutoff[];
extern int bots_cutoff_value;
extern int bots_app_cutoff_value;
extern int bots_app_cutoff_value_1;
extern int bots_app_cutoff_value_2;
extern int bots_arg_size;
extern int bots_arg_size_1;
extern int bots_arg_size_2;
long bots_usecs();
void bots_error(int error, char *message);
void bots_warning(int warning, char *message);
#define BOTS_RESULT_NA 0
#define BOTS_RESULT_SUCCESSFUL 1
#define BOTS_RESULT_UNSUCCESSFUL 2
#define BOTS_RESULT_NOT_REQUESTED 3
typedef enum {
  BOTS_VERBOSE_NONE = 0,
  BOTS_VERBOSE_DEFAULT,
  BOTS_VERBOSE_DEBUG
} bots_verbose_mode_t;
extern bots_verbose_mode_t bots_verbose_mode;
#define bots_message(msg, ...)                                                 \
  {                                                                            \
    if (bots_verbose_mode >= BOTS_VERBOSE_DEFAULT) {                           \
      fprintf(stdout, msg, ##__VA_ARGS__);                                     \
    }                                                                          \
  }
#ifdef BOTS_DEBUG
#define bots_debug(msg, ...)                                                   \
  {                                                                            \
    if (bots_verbose_mode >= BOTS_VERBOSE_DEBUG) {                             \
      fprintf(stdout, msg, ##__VA_ARGS__);                                     \
    }                                                                          \
  }
#define bots_debug_with_location_info(msg, ...)                                \
  {                                                                            \
    if (bots_verbose_mode >= BOTS_VERBOSE_DEBUG) {                             \
      fprintf(stdout, "%s:%d:%s:" msg, __FILE__, __LINE__, __func__,           \
              ##__VA_ARGS__);                                                  \
    }                                                                          \
  }
#else
#define bots_debug(msg, ...)
#define bots_debug_with_location_info(msg, ...)
#endif
#define FALSE 0
#define TRUE 1
#endif
#include <omp.h>
#define MODEL OMP - TASKS
#ifdef FORCE_TIED_TASKS
#define BOTS_MODEL_DESC "OpenMP (using tied tasks)"
#else
#define BOTS_MODEL_DESC "OpenMP (using tasks)"
#endif
#ifndef FFT_H
#define FFT_H
typedef double REAL;
typedef struct {
  REAL re, im;
} COMPLEX;
#define c_re(c) ((c).re)
#define c_im(c) ((c).im)
void compute_w_coefficients(int n, int a, int b, COMPLEX *W);
void compute_w_coefficients_seq(int n, int a, int b, COMPLEX *W);
int factor(int n);
void unshuffle(int a, int b, COMPLEX *in, COMPLEX *out, int r, int m);
void unshuffle_seq(int a, int b, COMPLEX *in, COMPLEX *out, int r, int m);
void fft_twiddle_gen1(COMPLEX *in, COMPLEX *out, COMPLEX *W, int r, int m,
                      int nW, int nWdnti, int nWdntm);
void fft_twiddle_gen(int i, int i1, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                     int nW, int nWdn, int r, int m);
void fft_twiddle_gen_seq(int i, int i1, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                         int nW, int nWdn, int r, int m);
void fft_base_2(COMPLEX *in, COMPLEX *out);
void fft_twiddle_2(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                   int nWdn, int m);
void fft_twiddle_2_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                       int nW, int nWdn, int m);
void fft_unshuffle_2(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_unshuffle_2_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_base_4(COMPLEX *in, COMPLEX *out);
void fft_twiddle_4(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                   int nWdn, int m);
void fft_twiddle_4_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                       int nW, int nWdn, int m);
void fft_unshuffle_4(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_unshuffle_4_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_base_8(COMPLEX *in, COMPLEX *out);
void fft_twiddle_8(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                   int nWdn, int m);
void fft_twiddle_8_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                       int nW, int nWdn, int m);
void fft_unshuffle_8(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_unshuffle_8_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_base_16(COMPLEX *in, COMPLEX *out);
void fft_twiddle_16(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                    int nWdn, int m);
void fft_twiddle_16_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                        int nW, int nWdn, int m);
void fft_unshuffle_16(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_unshuffle_16_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_base_32(COMPLEX *in, COMPLEX *out);
void fft_twiddle_32(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                    int nWdn, int m);
void fft_twiddle_32_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                        int nW, int nWdn, int m);
void fft_unshuffle_32(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_unshuffle_32_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m);
void fft_aux(int n, COMPLEX *in, COMPLEX *out, int *factors, COMPLEX *W,
             int nW);
void fft_aux_seq(int n, COMPLEX *in, COMPLEX *out, int *factors, COMPLEX *W,
                 int nW);
void fft(int n, COMPLEX *in, COMPLEX *out);
void fft_seq(int n, COMPLEX *in, COMPLEX *out);
int test_correctness(int n, COMPLEX *out1, COMPLEX *out2);
#endif
#define BOTS_APP_NAME "FFT"
#define BOTS_APP_PARAMETERS_DESC "Size=%d"
#define BOTS_APP_PARAMETERS_LIST , bots_arg_size
#define BOTS_APP_USES_ARG_SIZE
#define BOTS_APP_DEF_ARG_SIZE 32 * 1024 * 1024
#define BOTS_APP_DESC_ARG_SIZE "Matrix Size"
#define BOTS_APP_INIT                                                          \
  int i;                                                                       \
  COMPLEX *in, *out1 = NULL, *out2 = NULL;                                     \
  in = (COMPLEX *)malloc(bots_arg_size * sizeof(COMPLEX));
#define KERNEL_INIT                                                            \
  out1 = (COMPLEX *)malloc(bots_arg_size * sizeof(COMPLEX));                   \
  for (i = 0; i < bots_arg_size; ++i) {                                        \
    c_re(in[i]) = 1.0;                                                         \
    c_im(in[i]) = 1.0;                                                         \
  }
#define KERNEL_CALL fft(bots_arg_size, in, out1);
#define KERNEL_FINI
#define KERNEL_SEQ_INIT                                                        \
  out2 = (COMPLEX *)malloc(bots_arg_size * sizeof(COMPLEX));                   \
  for (i = 0; i < bots_arg_size; ++i) {                                        \
    c_re(in[i]) = 1.0;                                                         \
    c_im(in[i]) = 1.0;                                                         \
  }
#define KERNEL_SEQ_CALL fft_seq(bots_arg_size, in, out2);
#define KERNEL_SEQ_FINI
#define BOTS_APP_CHECK_USES_SEQ_RESULT
#define KERNEL_CHECK test_correctness(bots_arg_size, out1, out2)
void compute_w_coefficients(int n, int a, int b, COMPLEX *W) {
  register double twoPiOverN;
  register int k;
  register REAL s, c;
  if (b - a < 128) {
    twoPiOverN = 2.0 * 3.1415926535897932384626434 / n;
    for (k = a; k <= b; ++k) {
      c = cos(twoPiOverN * k);
      drace_write(&c_re(W[n - k]), omp_get_thread_num(), 1, 188);
      drace_write(&c_re(W[k]), omp_get_thread_num(), 1, 188);
      c_re(W[k]) = c_re(W[n - k]) = c;
      s = sin(twoPiOverN * k);
      drace_write(&c_im(W[k]), omp_get_thread_num(), 1, 190);
      c_im(W[k]) = -s;
      drace_write(&c_im(W[n - k]), omp_get_thread_num(), 1, 191);
      c_im(W[n - k]) = s;
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    compute_w_coefficients(n, a, ab, W);
#pragma omp task untied
    compute_w_coefficients(n, ab + 1, b, W);
#pragma omp taskwait
  }
}
void compute_w_coefficients_seq(int n, int a, int b, COMPLEX *W) {
  register double twoPiOverN;
  register int k;
  register REAL s, c;
  if (b - a < 128) {
    twoPiOverN = 2.0 * 3.1415926535897932384626434 / n;
    for (k = a; k <= b; ++k) {
      c = cos(twoPiOverN * k);
      c_re(W[k]) = c_re(W[n - k]) = c;
      s = sin(twoPiOverN * k);
      c_im(W[k]) = -s;
      c_im(W[n - k]) = s;
    }
  } else {
    int ab = (a + b) / 2;
    compute_w_coefficients_seq(n, a, ab, W);
    compute_w_coefficients_seq(n, ab + 1, b, W);
  }
}
int factor(int n) {
  int r;
  if (n < 2) {
    return 1;
  }
  if (n == 64 || n == 128 || n == 256 || n == 1024 || n == 2048 || n == 4096) {
    return 8;
  }
  if ((n & 15) == 0) {
    return 16;
  }
  if ((n & 7) == 0) {
    return 8;
  }
  if ((n & 3) == 0) {
    return 4;
  }
  if ((n & 1) == 0) {
    return 2;
  }
  for (r = 3; r < n; r += 2) {
    if (n % r == 0) {
      return r;
    }
  }
  return n;
}
void unshuffle(int a, int b, COMPLEX *in, COMPLEX *out, int r, int m) {
  int i, j;
  int r4 = r & (~0x3);
  const COMPLEX *ip;
  COMPLEX *jp;
  if (b - a < 16) {
    ip = in + a * r;
    for (i = a; i < b; ++i) {
      jp = out + i;
      for (j = 0; j < r4; j += 4) {
        drace_read((void *)&ip[0], omp_get_thread_num(), 3, 258);
        drace_write(&jp[0], omp_get_thread_num(), 3, 258);
        jp[0] = ip[0];
        drace_read((void*)&ip[1], omp_get_thread_num(), 0, 259);
        drace_write((void*)&jp[m], omp_get_thread_num(), 0, 259);
        jp[m] = ip[1];
        drace_read((void*)&ip[2], omp_get_thread_num(), 0, 260);
        drace_write((void*)&jp[2 * m], omp_get_thread_num(), 0, 260);
        jp[2 * m] = ip[2];
        drace_read((void*)&ip[3], omp_get_thread_num(), 0, 261);
        drace_write((void*)&jp[3 * m], omp_get_thread_num(), 0, 261);
        jp[3 * m] = ip[3];
        jp += 4 * m;
        ip += 4;
      }
      for (; j < r; ++j) {
        drace_read((void*)ip, omp_get_thread_num(), 0, 266);
        drace_write((void*)jp, omp_get_thread_num(), 0, 266);
        *jp = *ip;
        ip++;
        jp += m;
      }
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    unshuffle(a, ab, in, out, r, m);
#pragma omp task untied
    unshuffle(ab, b, in, out, r, m);
#pragma omp taskwait
  }
}
void unshuffle_seq(int a, int b, COMPLEX *in, COMPLEX *out, int r, int m) {
  int i, j;
  int r4 = r & (~0x3);
  const COMPLEX *ip;
  COMPLEX *jp;
  if (b - a < 16) {
    ip = in + a * r;
    for (i = a; i < b; ++i) {
      jp = out + i;
      for (j = 0; j < r4; j += 4) {
        drace_read((void*)&ip[0], omp_get_thread_num(), 0, 290);
        drace_write((void*)&jp[0], omp_get_thread_num(), 0, 290);
        jp[0] = ip[0];
        drace_read((void*)&ip[1], omp_get_thread_num(), 0, 291);
        drace_write((void*)&jp[m], omp_get_thread_num(), 0, 291);
        jp[m] = ip[1];
        drace_read((void*)&ip[2], omp_get_thread_num(), 0, 292);
        drace_write((void*)&jp[2 * m], omp_get_thread_num(), 0, 292);
        jp[2 * m] = ip[2];
        drace_read((void*)&ip[3], omp_get_thread_num(), 0, 293);
        drace_write((void*)&jp[3 * m], omp_get_thread_num(), 0, 293);
        jp[3 * m] = ip[3];
        jp += 4 * m;
        ip += 4;
      }
      for (; j < r; ++j) {
        drace_read((void*)ip, omp_get_thread_num(), 0, 298);
        drace_write((void*)jp, omp_get_thread_num(), 0, 298);
        *jp = *ip;
        ip++;
        jp += m;
      }
    }
  } else {
    int ab = (a + b) / 2;
    unshuffle_seq(a, ab, in, out, r, m);
    unshuffle_seq(ab, b, in, out, r, m);
  }
}
void fft_twiddle_gen1(COMPLEX *in, COMPLEX *out, COMPLEX *W, int r, int m,
                      int nW, int nWdnti, int nWdntm) {
  int j, k;
  COMPLEX *jp, *kp;
  for (k = 0, kp = out; k < r; ++k, kp += m) {
    REAL r0, i0, rt, it, rw, iw;
    int l1 = nWdnti + nWdntm * k;
    int l0;
    r0 = i0 = 0.0;
    for (j = 0, jp = in, l0 = 0; j < r; ++j, jp += m) {
      drace_read((void*)&c_re(W[l0]), omp_get_thread_num(), 0, 319);
      rw = c_re(W[l0]);
      drace_read((void*)&c_im(W[l0]), omp_get_thread_num(), 0, 320);
      iw = c_im(W[l0]);
      drace_read((void*)&c_re(*jp), omp_get_thread_num(), 0, 321);
      rt = c_re(*jp);
      drace_read((void*)&c_im(*jp), omp_get_thread_num(), 0, 322);
      it = c_im(*jp);
      r0 += rt * rw - it * iw;
      i0 += rt * iw + it * rw;
      l0 += l1;
      if (l0 > nW) {
        l0 -= nW;
      }
    }
    drace_write((void*)&c_re(*kp), omp_get_thread_num(), 0, 330);
    c_re(*kp) = r0;
    drace_write((void*)&c_im(*kp), omp_get_thread_num(), 0, 331);
    c_im(*kp) = i0;
  }
}
void fft_twiddle_gen(int i, int i1, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                     int nW, int nWdn, int r, int m) {
  if (i == i1 - 1) {
#pragma omp task untied
    fft_twiddle_gen1(in + i, out + i, W, r, m, nW, nWdn * i, nWdn * m);
  } else {
    int i2 = (i + i1) / 2;
#pragma omp task untied
    fft_twiddle_gen(i, i2, in, out, W, nW, nWdn, r, m);
#pragma omp task untied
    fft_twiddle_gen(i2, i1, in, out, W, nW, nWdn, r, m);
  }
#pragma omp taskwait
}
void fft_twiddle_gen_seq(int i, int i1, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                         int nW, int nWdn, int r, int m) {
  if (i == i1 - 1) {
    fft_twiddle_gen1(in + i, out + i, W, r, m, nW, nWdn * i, nWdn * m);
  } else {
    int i2 = (i + i1) / 2;
    fft_twiddle_gen_seq(i, i2, in, out, W, nW, nWdn, r, m);
    fft_twiddle_gen_seq(i2, i1, in, out, W, nW, nWdn, r, m);
  }
}
void fft_base_2(COMPLEX *in, COMPLEX *out) {
  REAL r1_0, i1_0;
  REAL r1_1, i1_1;
  drace_read((void*)&c_re(in[0]), omp_get_thread_num(), 0, 361);
  r1_0 = c_re(in[0]);
  drace_read((void*)&c_im(in[0]), omp_get_thread_num(), 0, 362);
  i1_0 = c_im(in[0]);
  drace_read((void*)&c_re(in[1]), omp_get_thread_num(), 0, 363);
  r1_1 = c_re(in[1]);
  drace_read((void*)&c_im(in[1]), omp_get_thread_num(), 0, 364);
  i1_1 = c_im(in[1]);
  drace_write((void*)&c_re(out[0]), omp_get_thread_num(), 0, 365);
  c_re(out[0]) = (r1_0 + r1_1);
  drace_write((void*)&c_im(out[0]), omp_get_thread_num(), 0, 366);
  c_im(out[0]) = (i1_0 + i1_1);
  drace_write((void*)&c_re(out[1]), omp_get_thread_num(), 0, 367);
  c_re(out[1]) = (r1_0 - r1_1);
  drace_write((void*)&c_im(out[1]), omp_get_thread_num(), 0, 368);
  c_im(out[1]) = (i1_0 - i1_1);
}
void fft_twiddle_2(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                   int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        drace_read((void*)&c_re(jp[0 * m]), omp_get_thread_num(), 0, 381);
        r1_0 = c_re(jp[0 * m]);
        drace_read((void*)&c_im(jp[0 * m]), omp_get_thread_num(), 0, 382);
        i1_0 = c_im(jp[0 * m]);
        drace_read((void*)&c_re(W[1 * l1]), omp_get_thread_num(), 0, 383);
        wr = c_re(W[1 * l1]);
        drace_read((void*)&c_im(W[1 * l1]), omp_get_thread_num(), 0, 384);
        wi = c_im(W[1 * l1]);
        drace_read((void*)&c_re(jp[1 * m]), omp_get_thread_num(), 0, 385);
        tmpr = c_re(jp[1 * m]);
        drace_read((void*)&c_im(jp[1 * m]), omp_get_thread_num(), 0, 386);
        tmpi = c_im(jp[1 * m]);
        r1_1 = ((wr * tmpr) - (wi * tmpi));
        i1_1 = ((wi * tmpr) + (wr * tmpi));
        drace_write((void*)&c_re(kp[0 * m]), omp_get_thread_num(), 0, 389);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write((void*)&c_im(kp[0 * m]), omp_get_thread_num(), 0, 390);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write((void*)&c_re(kp[1 * m]), omp_get_thread_num(), 0, 391);
        c_re(kp[1 * m]) = (r1_0 - r1_1);
        drace_write((void*)&c_im(kp[1 * m]), omp_get_thread_num(), 0, 392);
        c_im(kp[1 * m]) = (i1_0 - i1_1);
      }
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_twiddle_2(a, ab, in, out, W, nW, nWdn, m);
#pragma omp task untied
    fft_twiddle_2(ab, b, in, out, W, nW, nWdn, m);
#pragma omp taskwait
  }
}
void fft_twiddle_2_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                       int nW, int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        drace_read((void*)&c_re(jp[0 * m]), omp_get_thread_num(), 0, 415);
        r1_0 = c_re(jp[0 * m]);
        drace_read((void*)&c_im(jp[0 * m]), omp_get_thread_num(), 0, 416);
        i1_0 = c_im(jp[0 * m]);
        drace_read((void*)&c_re(W[1 * l1]), omp_get_thread_num(), 0, 417);
        wr = c_re(W[1 * l1]);
        drace_read((void*)&c_im(W[1 * l1]), omp_get_thread_num(), 0, 418);
        wi = c_im(W[1 * l1]);
        drace_read((void*)&c_re(jp[1 * m]), omp_get_thread_num(), 0, 419);
        tmpr = c_re(jp[1 * m]);
        drace_read((void*)&c_im(jp[1 * m]), omp_get_thread_num(), 0, 420);
        tmpi = c_im(jp[1 * m]);
        r1_1 = ((wr * tmpr) - (wi * tmpi));
        i1_1 = ((wi * tmpr) + (wr * tmpi));
        drace_write((void*)&c_re(kp[0 * m]), omp_get_thread_num(), 0, 423);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write((void*)&c_im(kp[0 * m]), omp_get_thread_num(), 0, 424);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write((void*)&c_re(kp[1 * m]), omp_get_thread_num(), 0, 425);
        c_re(kp[1 * m]) = (r1_0 - r1_1);
        drace_write((void*)&c_im(kp[1 * m]), omp_get_thread_num(), 0, 426);
        c_im(kp[1 * m]) = (i1_0 - i1_1);
      }
    }
  } else {
    int ab = (a + b) / 2;
    fft_twiddle_2_seq(a, ab, in, out, W, nW, nWdn, m);
    fft_twiddle_2_seq(ab, b, in, out, W, nW, nWdn, m);
  }
}
void fft_unshuffle_2(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 2;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void*)&ip[0], omp_get_thread_num(), 0, 443);
      drace_write((void*)&jp[0], omp_get_thread_num(), 0, 443);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 0, 444);
      drace_write((void*)&jp[m], omp_get_thread_num(), 0, 444);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_unshuffle_2(a, ab, in, out, m);
#pragma omp task untied
    fft_unshuffle_2(ab, b, in, out, m);
#pragma omp taskwait
  }
}
void fft_unshuffle_2_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 2;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void*)&ip[0], omp_get_thread_num(), 0, 464);
      drace_write((void*)&jp[0], omp_get_thread_num(), 0, 464);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 0, 465);
      drace_write((void*)&jp[m], omp_get_thread_num(), 0, 465);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
    fft_unshuffle_2_seq(a, ab, in, out, m);
    fft_unshuffle_2_seq(ab, b, in, out, m);
  }
}
void fft_base_4(COMPLEX *in, COMPLEX *out) {
  REAL r1_0, i1_0;
  REAL r1_1, i1_1;
  REAL r1_2, i1_2;
  REAL r1_3, i1_3;
  {
    REAL r2_0, i2_0;
    REAL r2_2, i2_2;
    drace_read((void*)&c_re(in[0]), omp_get_thread_num(), 0, 482);
    r2_0 = c_re(in[0]);
    drace_read((void*)&c_im(in[0]), omp_get_thread_num(), 0, 483);
    i2_0 = c_im(in[0]);
    drace_read((void*)&c_re(in[2]), omp_get_thread_num(), 0, 484);
    r2_2 = c_re(in[2]);
    drace_read((void*)&c_im(in[2]), omp_get_thread_num(), 0, 485);
    i2_2 = c_im(in[2]);
    r1_0 = (r2_0 + r2_2);
    i1_0 = (i2_0 + i2_2);
    r1_2 = (r2_0 - r2_2);
    i1_2 = (i2_0 - i2_2);
  }
  {
    REAL r2_1, i2_1;
    REAL r2_3, i2_3;
    drace_read((void*)&c_re(in[1]), omp_get_thread_num(), 0, 494);
    r2_1 = c_re(in[1]);
    drace_read((void*)&c_im(in[1]), omp_get_thread_num(), 0, 495);
    i2_1 = c_im(in[1]);
    drace_read((void*)&c_re(in[3]), omp_get_thread_num(), 0, 496);
    r2_3 = c_re(in[3]);
    drace_read((void*)&c_im(in[3]), omp_get_thread_num(), 0, 497);
    i2_3 = c_im(in[3]);
    r1_1 = (r2_1 + r2_3);
    i1_1 = (i2_1 + i2_3);
    r1_3 = (r2_1 - r2_3);
    i1_3 = (i2_1 - i2_3);
  }
  drace_write((void*)&c_re(out[0]), omp_get_thread_num(), 0, 503);
  c_re(out[0]) = (r1_0 + r1_1);
  drace_write((void*)&c_im(out[0]), omp_get_thread_num(), 0, 504);
  c_im(out[0]) = (i1_0 + i1_1);
  drace_write((void*)&c_re(out[2]), omp_get_thread_num(), 0, 505);
  c_re(out[2]) = (r1_0 - r1_1);
  drace_write((void*)&c_im(out[2]), omp_get_thread_num(), 0, 506);
  c_im(out[2]) = (i1_0 - i1_1);
  drace_write((void*)&c_re(out[1]), omp_get_thread_num(), 0, 507);
  c_re(out[1]) = (r1_2 + i1_3);
  drace_write((void*)&c_im(out[1]), omp_get_thread_num(), 0, 508);
  c_im(out[1]) = (i1_2 - r1_3);
  drace_write((void*)&c_re(out[3]), omp_get_thread_num(), 0, 509);
  c_re(out[3]) = (r1_2 - i1_3);
  drace_write((void*)&c_im(out[3]), omp_get_thread_num(), 0, 510);
  c_im(out[3]) = (i1_2 + r1_3);
}
void fft_twiddle_4(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                   int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        REAL r1_2, i1_2;
        REAL r1_3, i1_3;
        {
          REAL r2_0, i2_0;
          REAL r2_2, i2_2;
          drace_read((void*)&c_re(jp[0 * m]), omp_get_thread_num(), 0, 528);
          r2_0 = c_re(jp[0 * m]);
          drace_read((void*)&c_im(jp[0 * m]), omp_get_thread_num(), 0, 529);
          i2_0 = c_im(jp[0 * m]);
          drace_read((void*)&c_re(W[2 * l1]), omp_get_thread_num(), 0, 530);
          wr = c_re(W[2 * l1]);
          drace_read((void*)&c_im(W[2 * l1]), omp_get_thread_num(), 0, 531);
          wi = c_im(W[2 * l1]);
          drace_read((void*)&c_re(jp[2 * m]), omp_get_thread_num(), 0, 532);
          tmpr = c_re(jp[2 * m]);
          drace_read((void*)&c_im(jp[2 * m]), omp_get_thread_num(), 0, 533);
          tmpi = c_im(jp[2 * m]);
          r2_2 = ((wr * tmpr) - (wi * tmpi));
          i2_2 = ((wi * tmpr) + (wr * tmpi));
          r1_0 = (r2_0 + r2_2);
          i1_0 = (i2_0 + i2_2);
          r1_2 = (r2_0 - r2_2);
          i1_2 = (i2_0 - i2_2);
        }
        {
          REAL r2_1, i2_1;
          REAL r2_3, i2_3;
          drace_read((void*)&c_re(W[1 * l1]), omp_get_thread_num(), 0, 544);
          wr = c_re(W[1 * l1]);
          drace_read((void*)&c_im(W[1 * l1]), omp_get_thread_num(), 0, 545);
          wi = c_im(W[1 * l1]);
          drace_read((void*)&c_re(jp[1 * m]), omp_get_thread_num(), 0, 546);
          tmpr = c_re(jp[1 * m]);
          drace_read((void*)&c_im(jp[1 * m]), omp_get_thread_num(), 0, 547);
          tmpi = c_im(jp[1 * m]);
          r2_1 = ((wr * tmpr) - (wi * tmpi));
          i2_1 = ((wi * tmpr) + (wr * tmpi));
          drace_read((void*)&c_re(W[3 * l1]), omp_get_thread_num(), 0, 550);
          wr = c_re(W[3 * l1]);
          drace_read((void*)&c_im(W[3 * l1]), omp_get_thread_num(), 0, 551);
          wi = c_im(W[3 * l1]);
          drace_read((void*)&c_re(jp[3 * m]), omp_get_thread_num(), 0, 552);
          tmpr = c_re(jp[3 * m]);
          drace_read((void*)&c_im(jp[3 * m]), omp_get_thread_num(), 0, 553);
          tmpi = c_im(jp[3 * m]);
          r2_3 = ((wr * tmpr) - (wi * tmpi));
          i2_3 = ((wi * tmpr) + (wr * tmpi));
          r1_1 = (r2_1 + r2_3);
          i1_1 = (i2_1 + i2_3);
          r1_3 = (r2_1 - r2_3);
          i1_3 = (i2_1 - i2_3);
        }
        drace_write((void*)&c_re(kp[0 * m]), omp_get_thread_num(), 0, 561);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write((void*)&c_im(kp[0 * m]), omp_get_thread_num(), 0, 562);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write((void*)&c_re(kp[2 * m]), omp_get_thread_num(), 0, 563);
        c_re(kp[2 * m]) = (r1_0 - r1_1);
        drace_write((void*)&c_im(kp[2 * m]), omp_get_thread_num(), 0, 564);
        c_im(kp[2 * m]) = (i1_0 - i1_1);
        drace_write((void*)&c_re(kp[1 * m]), omp_get_thread_num(), 0, 565);
        c_re(kp[1 * m]) = (r1_2 + i1_3);
        drace_write((void*)&c_im(kp[1 * m]), omp_get_thread_num(), 0, 566);
        c_im(kp[1 * m]) = (i1_2 - r1_3);
        drace_write((void*)&c_re(kp[3 * m]), omp_get_thread_num(), 0, 567);
        c_re(kp[3 * m]) = (r1_2 - i1_3);
        drace_write((void*)&c_im(kp[3 * m]), omp_get_thread_num(), 0, 568);
        c_im(kp[3 * m]) = (i1_2 + r1_3);
      }
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_twiddle_4(a, ab, in, out, W, nW, nWdn, m);
#pragma omp task untied
    fft_twiddle_4(ab, b, in, out, W, nW, nWdn, m);
#pragma omp taskwait
  }
}
void fft_twiddle_4_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                       int nW, int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        REAL r1_2, i1_2;
        REAL r1_3, i1_3;
        {
          REAL r2_0, i2_0;
          REAL r2_2, i2_2;
          drace_read((void*)&c_re(jp[0 * m]), omp_get_thread_num(), 0, 596);
          r2_0 = c_re(jp[0 * m]);
          drace_read((void*)&c_im(jp[0 * m]), omp_get_thread_num(), 0, 597);
          i2_0 = c_im(jp[0 * m]);
          drace_read((void*)&c_re(W[2 * l1]), omp_get_thread_num(), 0, 598);
          wr = c_re(W[2 * l1]);
          drace_read((void*)&c_im(W[2 * l1]), omp_get_thread_num(), 0, 599);
          wi = c_im(W[2 * l1]);
          drace_read((void*)&c_re(jp[2 * m]), omp_get_thread_num(), 0, 600);
          tmpr = c_re(jp[2 * m]);
          drace_read((void*)&c_im(jp[2 * m]), omp_get_thread_num(), 0, 601);
          tmpi = c_im(jp[2 * m]);
          r2_2 = ((wr * tmpr) - (wi * tmpi));
          i2_2 = ((wi * tmpr) + (wr * tmpi));
          r1_0 = (r2_0 + r2_2);
          i1_0 = (i2_0 + i2_2);
          r1_2 = (r2_0 - r2_2);
          i1_2 = (i2_0 - i2_2);
        }
        {
          REAL r2_1, i2_1;
          REAL r2_3, i2_3;
          drace_read((void*)&c_re(W[1 * l1]), omp_get_thread_num(), 0, 612);
          wr = c_re(W[1 * l1]);
          drace_read((void*)&c_im(W[1 * l1]), omp_get_thread_num(), 0, 613);
          wi = c_im(W[1 * l1]);
          drace_read((void*)&c_re(jp[1 * m]), omp_get_thread_num(), 0, 614);
          tmpr = c_re(jp[1 * m]);
          drace_read((void*)&c_im(jp[1 * m]), omp_get_thread_num(), 0, 615);
          tmpi = c_im(jp[1 * m]);
          r2_1 = ((wr * tmpr) - (wi * tmpi));
          i2_1 = ((wi * tmpr) + (wr * tmpi));
          drace_read((void*)&c_re(W[3 * l1]), omp_get_thread_num(), 0, 618);
          wr = c_re(W[3 * l1]);
          drace_read((void*)&c_im(W[3 * l1]), omp_get_thread_num(), 0, 619);
          wi = c_im(W[3 * l1]);
          drace_read((void*)&c_re(jp[3 * m]), omp_get_thread_num(), 0, 620);
          tmpr = c_re(jp[3 * m]);
          drace_read(&c_im(jp[3 * m]), omp_get_thread_num(), 0, 621);
          tmpi = c_im(jp[3 * m]);
          r2_3 = ((wr * tmpr) - (wi * tmpi));
          i2_3 = ((wi * tmpr) + (wr * tmpi));
          r1_1 = (r2_1 + r2_3);
          i1_1 = (i2_1 + i2_3);
          r1_3 = (r2_1 - r2_3);
          i1_3 = (i2_1 - i2_3);
        }
        drace_write(&c_re(kp[0 * m]), omp_get_thread_num(), 0, 629);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write(&c_im(kp[0 * m]), omp_get_thread_num(), 0, 630);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write(&c_re(kp[2 * m]), omp_get_thread_num(), 0, 631);
        c_re(kp[2 * m]) = (r1_0 - r1_1);
        drace_write(&c_im(kp[2 * m]), omp_get_thread_num(), 0, 632);
        c_im(kp[2 * m]) = (i1_0 - i1_1);
        drace_write(&c_re(kp[1 * m]), omp_get_thread_num(), 0, 633);
        c_re(kp[1 * m]) = (r1_2 + i1_3);
        drace_write(&c_im(kp[1 * m]), omp_get_thread_num(), 0, 634);
        c_im(kp[1 * m]) = (i1_2 - r1_3);
        drace_write(&c_re(kp[3 * m]), omp_get_thread_num(), 0, 635);
        c_re(kp[3 * m]) = (r1_2 - i1_3);
        drace_write(&c_im(kp[3 * m]), omp_get_thread_num(), 0, 636);
        c_im(kp[3 * m]) = (i1_2 + r1_3);
      }
    }
  } else {
    int ab = (a + b) / 2;
    fft_twiddle_4_seq(a, ab, in, out, W, nW, nWdn, m);
    fft_twiddle_4_seq(ab, b, in, out, W, nW, nWdn, m);
  }
}
void fft_unshuffle_4(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 4;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void*)&ip[0], omp_get_thread_num(), 0, 653);
      drace_write(&jp[0], omp_get_thread_num(), 0, 653);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 0, 654);
      drace_write(&jp[m], omp_get_thread_num(), 0, 654);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 0, 657);
      drace_write(&jp[0], omp_get_thread_num(), 0, 657);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 0, 658);
      drace_write(&jp[m], omp_get_thread_num(), 0, 658);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_unshuffle_4(a, ab, in, out, m);
#pragma omp task untied
    fft_unshuffle_4(ab, b, in, out, m);
#pragma omp taskwait
  }
}
void fft_unshuffle_4_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 4;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void*)&ip[0], omp_get_thread_num(), 0, 678);
      drace_write(&jp[0], omp_get_thread_num(), 0, 678);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 0, 679);
      drace_write(&jp[m], omp_get_thread_num(), 0, 679);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 0, 682);
      drace_write(&jp[0], omp_get_thread_num(), 0, 682);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 0, 683);
      drace_write(&jp[m], omp_get_thread_num(), 0, 683);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
    fft_unshuffle_4_seq(a, ab, in, out, m);
    fft_unshuffle_4_seq(ab, b, in, out, m);
  }
}
void fft_base_8(COMPLEX *in, COMPLEX *out) {
  REAL tmpr, tmpi;
  {
    REAL r1_0, i1_0;
    REAL r1_1, i1_1;
    REAL r1_2, i1_2;
    REAL r1_3, i1_3;
    REAL r1_4, i1_4;
    REAL r1_5, i1_5;
    REAL r1_6, i1_6;
    REAL r1_7, i1_7;
    {
      REAL r2_0, i2_0;
      REAL r2_2, i2_2;
      REAL r2_4, i2_4;
      REAL r2_6, i2_6;
      {
        REAL r3_0, i3_0;
        REAL r3_4, i3_4;
        drace_read(&c_re(in[0]), omp_get_thread_num(), 0, 711);
        r3_0 = c_re(in[0]);
        drace_read(&c_im(in[0]), omp_get_thread_num(), 0, 712);
        i3_0 = c_im(in[0]);
        drace_read(&c_re(in[4]), omp_get_thread_num(), 0, 713);
        r3_4 = c_re(in[4]);
        drace_read(&c_im(in[4]), omp_get_thread_num(), 0, 714);
        i3_4 = c_im(in[4]);
        r2_0 = (r3_0 + r3_4);
        i2_0 = (i3_0 + i3_4);
        r2_4 = (r3_0 - r3_4);
        i2_4 = (i3_0 - i3_4);
      }
      {
        REAL r3_2, i3_2;
        REAL r3_6, i3_6;
        drace_read(&c_re(in[2]), omp_get_thread_num(), 0, 723);
        r3_2 = c_re(in[2]);
        drace_read(&c_im(in[2]), omp_get_thread_num(), 0, 724);
        i3_2 = c_im(in[2]);
        drace_read(&c_re(in[6]), omp_get_thread_num(), 0, 725);
        r3_6 = c_re(in[6]);
        drace_read(&c_im(in[6]), omp_get_thread_num(), 0, 726);
        i3_6 = c_im(in[6]);
        r2_2 = (r3_2 + r3_6);
        i2_2 = (i3_2 + i3_6);
        r2_6 = (r3_2 - r3_6);
        i2_6 = (i3_2 - i3_6);
      }
      r1_0 = (r2_0 + r2_2);
      i1_0 = (i2_0 + i2_2);
      r1_4 = (r2_0 - r2_2);
      i1_4 = (i2_0 - i2_2);
      r1_2 = (r2_4 + i2_6);
      i1_2 = (i2_4 - r2_6);
      r1_6 = (r2_4 - i2_6);
      i1_6 = (i2_4 + r2_6);
    }
    {
      REAL r2_1, i2_1;
      REAL r2_3, i2_3;
      REAL r2_5, i2_5;
      REAL r2_7, i2_7;
      {
        REAL r3_1, i3_1;
        REAL r3_5, i3_5;
        drace_read(&c_re(in[1]), omp_get_thread_num(), 0, 749);
        r3_1 = c_re(in[1]);
        drace_read(&c_im(in[1]), omp_get_thread_num(), 0, 750);
        i3_1 = c_im(in[1]);
        drace_read(&c_re(in[5]), omp_get_thread_num(), 0, 751);
        r3_5 = c_re(in[5]);
        drace_read(&c_im(in[5]), omp_get_thread_num(), 0, 752);
        i3_5 = c_im(in[5]);
        r2_1 = (r3_1 + r3_5);
        i2_1 = (i3_1 + i3_5);
        r2_5 = (r3_1 - r3_5);
        i2_5 = (i3_1 - i3_5);
      }
      {
        REAL r3_3, i3_3;
        REAL r3_7, i3_7;
        drace_read(&c_re(in[3]), omp_get_thread_num(), 0, 761);
        r3_3 = c_re(in[3]);
        drace_read(&c_im(in[3]), omp_get_thread_num(), 0, 762);
        i3_3 = c_im(in[3]);
        drace_read(&c_re(in[7]), omp_get_thread_num(), 0, 763);
        r3_7 = c_re(in[7]);
        drace_read(&c_im(in[7]), omp_get_thread_num(), 0, 764);
        i3_7 = c_im(in[7]);
        r2_3 = (r3_3 + r3_7);
        i2_3 = (i3_3 + i3_7);
        r2_7 = (r3_3 - r3_7);
        i2_7 = (i3_3 - i3_7);
      }
      r1_1 = (r2_1 + r2_3);
      i1_1 = (i2_1 + i2_3);
      r1_5 = (r2_1 - r2_3);
      i1_5 = (i2_1 - i2_3);
      r1_3 = (r2_5 + i2_7);
      i1_3 = (i2_5 - r2_7);
      r1_7 = (r2_5 - i2_7);
      i1_7 = (i2_5 + r2_7);
    }
    drace_write(&c_re(out[0]), omp_get_thread_num(), 0, 779);
    c_re(out[0]) = (r1_0 + r1_1);
    drace_write(&c_im(out[0]), omp_get_thread_num(), 0, 780);
    c_im(out[0]) = (i1_0 + i1_1);
    drace_write(&c_re(out[4]), omp_get_thread_num(), 0, 781);
    c_re(out[4]) = (r1_0 - r1_1);
    drace_write(&c_im(out[4]), omp_get_thread_num(), 0, 782);
    c_im(out[4]) = (i1_0 - i1_1);
    tmpr = (0.707106781187 * (r1_3 + i1_3));
    tmpi = (0.707106781187 * (i1_3 - r1_3));
    drace_write(&c_re(out[1]), omp_get_thread_num(), 0, 785);
    c_re(out[1]) = (r1_2 + tmpr);
    drace_write(&c_im(out[1]), omp_get_thread_num(), 0, 786);
    c_im(out[1]) = (i1_2 + tmpi);
    drace_write(&c_re(out[5]), omp_get_thread_num(), 0, 787);
    c_re(out[5]) = (r1_2 - tmpr);
    drace_write(&c_im(out[5]), omp_get_thread_num(), 0, 788);
    c_im(out[5]) = (i1_2 - tmpi);
    drace_write(&c_re(out[2]), omp_get_thread_num(), 0, 789);
    c_re(out[2]) = (r1_4 + i1_5);
    drace_write(&c_im(out[2]), omp_get_thread_num(), 0, 790);
    c_im(out[2]) = (i1_4 - r1_5);
    drace_write(&c_re(out[6]), omp_get_thread_num(), 0, 791);
    c_re(out[6]) = (r1_4 - i1_5);
    drace_write(&c_im(out[6]), omp_get_thread_num(), 0, 792);
    c_im(out[6]) = (i1_4 + r1_5);
    tmpr = (0.707106781187 * (i1_7 - r1_7));
    tmpi = (0.707106781187 * (r1_7 + i1_7));
    drace_write(&c_re(out[3]), omp_get_thread_num(), 0, 795);
    c_re(out[3]) = (r1_6 + tmpr);
    drace_write(&c_im(out[3]), omp_get_thread_num(), 0, 796);
    c_im(out[3]) = (i1_6 - tmpi);
    drace_write(&c_re(out[7]), omp_get_thread_num(), 0, 797);
    c_re(out[7]) = (r1_6 - tmpr);
    drace_write(&c_im(out[7]), omp_get_thread_num(), 0, 798);
    c_im(out[7]) = (i1_6 + tmpi);
  }
}
void fft_twiddle_8(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                   int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        REAL r1_2, i1_2;
        REAL r1_3, i1_3;
        REAL r1_4, i1_4;
        REAL r1_5, i1_5;
        REAL r1_6, i1_6;
        REAL r1_7, i1_7;
        {
          REAL r2_0, i2_0;
          REAL r2_2, i2_2;
          REAL r2_4, i2_4;
          REAL r2_6, i2_6;
          {
            REAL r3_0, i3_0;
            REAL r3_4, i3_4;
            drace_read(&c_re(jp[0 * m]), omp_get_thread_num(), 0, 826);
            r3_0 = c_re(jp[0 * m]);
            drace_read(&c_im(jp[0 * m]), omp_get_thread_num(), 0, 827);
            i3_0 = c_im(jp[0 * m]);
            drace_read(&c_re(W[4 * l1]), omp_get_thread_num(), 0, 828);
            wr = c_re(W[4 * l1]);
            drace_read(&c_im(W[4 * l1]), omp_get_thread_num(), 0, 829);
            wi = c_im(W[4 * l1]);
            drace_read(&c_re(jp[4 * m]), omp_get_thread_num(), 0, 830);
            tmpr = c_re(jp[4 * m]);
            drace_read(&c_im(jp[4 * m]), omp_get_thread_num(), 0, 831);
            tmpi = c_im(jp[4 * m]);
            r3_4 = ((wr * tmpr) - (wi * tmpi));
            i3_4 = ((wi * tmpr) + (wr * tmpi));
            r2_0 = (r3_0 + r3_4);
            i2_0 = (i3_0 + i3_4);
            r2_4 = (r3_0 - r3_4);
            i2_4 = (i3_0 - i3_4);
          }
          {
            REAL r3_2, i3_2;
            REAL r3_6, i3_6;
            drace_read(&c_re(W[2 * l1]), omp_get_thread_num(), 0, 842);
            wr = c_re(W[2 * l1]);
            drace_read(&c_im(W[2 * l1]), omp_get_thread_num(), 0, 843);
            wi = c_im(W[2 * l1]);
            drace_read(&c_re(jp[2 * m]), omp_get_thread_num(), 0, 844);
            tmpr = c_re(jp[2 * m]);
            drace_read(&c_im(jp[2 * m]), omp_get_thread_num(), 0, 845);
            tmpi = c_im(jp[2 * m]);
            r3_2 = ((wr * tmpr) - (wi * tmpi));
            i3_2 = ((wi * tmpr) + (wr * tmpi));
            drace_read(&c_re(W[6 * l1]), omp_get_thread_num(), 0, 848);
            wr = c_re(W[6 * l1]);
            drace_read(&c_im(W[6 * l1]), omp_get_thread_num(), 0, 849);
            wi = c_im(W[6 * l1]);
            drace_read(&c_re(jp[6 * m]), omp_get_thread_num(), 0, 850);
            tmpr = c_re(jp[6 * m]);
            drace_read(&c_im(jp[6 * m]), omp_get_thread_num(), 0, 851);
            tmpi = c_im(jp[6 * m]);
            r3_6 = ((wr * tmpr) - (wi * tmpi));
            i3_6 = ((wi * tmpr) + (wr * tmpi));
            r2_2 = (r3_2 + r3_6);
            i2_2 = (i3_2 + i3_6);
            r2_6 = (r3_2 - r3_6);
            i2_6 = (i3_2 - i3_6);
          }
          r1_0 = (r2_0 + r2_2);
          i1_0 = (i2_0 + i2_2);
          r1_4 = (r2_0 - r2_2);
          i1_4 = (i2_0 - i2_2);
          r1_2 = (r2_4 + i2_6);
          i1_2 = (i2_4 - r2_6);
          r1_6 = (r2_4 - i2_6);
          i1_6 = (i2_4 + r2_6);
        }
        {
          REAL r2_1, i2_1;
          REAL r2_3, i2_3;
          REAL r2_5, i2_5;
          REAL r2_7, i2_7;
          {
            REAL r3_1, i3_1;
            REAL r3_5, i3_5;
            drace_read(&c_re(W[1 * l1]), omp_get_thread_num(), 0, 876);
            wr = c_re(W[1 * l1]);
            drace_read(&c_im(W[1 * l1]), omp_get_thread_num(), 0, 877);
            wi = c_im(W[1 * l1]);
            drace_read(&c_re(jp[1 * m]), omp_get_thread_num(), 0, 878);
            tmpr = c_re(jp[1 * m]);
            drace_read(&c_im(jp[1 * m]), omp_get_thread_num(), 0, 879);
            tmpi = c_im(jp[1 * m]);
            r3_1 = ((wr * tmpr) - (wi * tmpi));
            i3_1 = ((wi * tmpr) + (wr * tmpi));
            drace_read(&c_re(W[5 * l1]), omp_get_thread_num(), 0, 882);
            wr = c_re(W[5 * l1]);
            drace_read(&c_im(W[5 * l1]), omp_get_thread_num(), 0, 883);
            wi = c_im(W[5 * l1]);
            drace_read(&c_re(jp[5 * m]), omp_get_thread_num(), 0, 884);
            tmpr = c_re(jp[5 * m]);
            drace_read(&c_im(jp[5 * m]), omp_get_thread_num(), 0, 885);
            tmpi = c_im(jp[5 * m]);
            r3_5 = ((wr * tmpr) - (wi * tmpi));
            i3_5 = ((wi * tmpr) + (wr * tmpi));
            r2_1 = (r3_1 + r3_5);
            i2_1 = (i3_1 + i3_5);
            r2_5 = (r3_1 - r3_5);
            i2_5 = (i3_1 - i3_5);
          }
          {
            REAL r3_3, i3_3;
            REAL r3_7, i3_7;
            drace_read(&c_re(W[3 * l1]), omp_get_thread_num(), 0, 896);
            wr = c_re(W[3 * l1]);
            drace_read(&c_im(W[3 * l1]), omp_get_thread_num(), 0, 897);
            wi = c_im(W[3 * l1]);
            drace_read(&c_re(jp[3 * m]), omp_get_thread_num(), 0, 898);
            tmpr = c_re(jp[3 * m]);
            drace_read(&c_im(jp[3 * m]), omp_get_thread_num(), 0, 899);
            tmpi = c_im(jp[3 * m]);
            r3_3 = ((wr * tmpr) - (wi * tmpi));
            i3_3 = ((wi * tmpr) + (wr * tmpi));
            drace_read(&c_re(W[7 * l1]), omp_get_thread_num(), 0, 902);
            wr = c_re(W[7 * l1]);
            drace_read(&c_im(W[7 * l1]), omp_get_thread_num(), 0, 903);
            wi = c_im(W[7 * l1]);
            drace_read(&c_re(jp[7 * m]), omp_get_thread_num(), 0, 904);
            tmpr = c_re(jp[7 * m]);
            drace_read(&c_im(jp[7 * m]), omp_get_thread_num(), 0, 905);
            tmpi = c_im(jp[7 * m]);
            r3_7 = ((wr * tmpr) - (wi * tmpi));
            i3_7 = ((wi * tmpr) + (wr * tmpi));
            r2_3 = (r3_3 + r3_7);
            i2_3 = (i3_3 + i3_7);
            r2_7 = (r3_3 - r3_7);
            i2_7 = (i3_3 - i3_7);
          }
          r1_1 = (r2_1 + r2_3);
          i1_1 = (i2_1 + i2_3);
          r1_5 = (r2_1 - r2_3);
          i1_5 = (i2_1 - i2_3);
          r1_3 = (r2_5 + i2_7);
          i1_3 = (i2_5 - r2_7);
          r1_7 = (r2_5 - i2_7);
          i1_7 = (i2_5 + r2_7);
        }
        drace_write(&c_re(kp[0 * m]), omp_get_thread_num(), 0, 922);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write(&c_im(kp[0 * m]), omp_get_thread_num(), 0, 923);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write(&c_re(kp[4 * m]), omp_get_thread_num(), 0, 924);
        c_re(kp[4 * m]) = (r1_0 - r1_1);
        drace_write(&c_im(kp[4 * m]), omp_get_thread_num(), 0, 925);
        c_im(kp[4 * m]) = (i1_0 - i1_1);
        tmpr = (0.707106781187 * (r1_3 + i1_3));
        tmpi = (0.707106781187 * (i1_3 - r1_3));
        drace_write(&c_re(kp[1 * m]), omp_get_thread_num(), 0, 928);
        c_re(kp[1 * m]) = (r1_2 + tmpr);
        drace_write(&c_im(kp[1 * m]), omp_get_thread_num(), 0, 929);
        c_im(kp[1 * m]) = (i1_2 + tmpi);
        drace_write(&c_re(kp[5 * m]), omp_get_thread_num(), 0, 930);
        c_re(kp[5 * m]) = (r1_2 - tmpr);
        drace_write(&c_im(kp[5 * m]), omp_get_thread_num(), 0, 931);
        c_im(kp[5 * m]) = (i1_2 - tmpi);
        drace_write(&c_re(kp[2 * m]), omp_get_thread_num(), 0, 932);
        c_re(kp[2 * m]) = (r1_4 + i1_5);
        drace_write(&c_im(kp[2 * m]), omp_get_thread_num(), 0, 933);
        c_im(kp[2 * m]) = (i1_4 - r1_5);
        drace_write(&c_re(kp[6 * m]), omp_get_thread_num(), 0, 934);
        c_re(kp[6 * m]) = (r1_4 - i1_5);
        drace_write(&c_im(kp[6 * m]), omp_get_thread_num(), 0, 935);
        c_im(kp[6 * m]) = (i1_4 + r1_5);
        tmpr = (0.707106781187 * (i1_7 - r1_7));
        tmpi = (0.707106781187 * (r1_7 + i1_7));
        drace_write(&c_re(kp[3 * m]), omp_get_thread_num(), 0, 938);
        c_re(kp[3 * m]) = (r1_6 + tmpr);
        drace_write(&c_im(kp[3 * m]), omp_get_thread_num(), 0, 939);
        c_im(kp[3 * m]) = (i1_6 - tmpi);
        drace_write(&c_re(kp[7 * m]), omp_get_thread_num(), 0, 940);
        c_re(kp[7 * m]) = (r1_6 - tmpr);
        drace_write(&c_im(kp[7 * m]), omp_get_thread_num(), 0, 941);
        c_im(kp[7 * m]) = (i1_6 + tmpi);
      }
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_twiddle_8(a, ab, in, out, W, nW, nWdn, m);
#pragma omp task untied
    fft_twiddle_8(ab, b, in, out, W, nW, nWdn, m);
#pragma omp taskwait
  }
}
void fft_twiddle_8_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                       int nW, int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        REAL r1_2, i1_2;
        REAL r1_3, i1_3;
        REAL r1_4, i1_4;
        REAL r1_5, i1_5;
        REAL r1_6, i1_6;
        REAL r1_7, i1_7;
        {
          REAL r2_0, i2_0;
          REAL r2_2, i2_2;
          REAL r2_4, i2_4;
          REAL r2_6, i2_6;
          {
            REAL r3_0, i3_0;
            REAL r3_4, i3_4;
            drace_read(&c_re(jp[0 * m]), omp_get_thread_num(), 0, 978);
            r3_0 = c_re(jp[0 * m]);
            drace_read(&c_im(jp[0 * m]), omp_get_thread_num(), 0, 979);
            i3_0 = c_im(jp[0 * m]);
            drace_read(&c_re(W[4 * l1]), omp_get_thread_num(), 0, 980);
            wr = c_re(W[4 * l1]);
            drace_read(&c_im(W[4 * l1]), omp_get_thread_num(), 0, 981);
            wi = c_im(W[4 * l1]);
            drace_read(&c_re(jp[4 * m]), omp_get_thread_num(), 0, 982);
            tmpr = c_re(jp[4 * m]);
            drace_read(&c_im(jp[4 * m]), omp_get_thread_num(), 0, 983);
            tmpi = c_im(jp[4 * m]);
            r3_4 = ((wr * tmpr) - (wi * tmpi));
            i3_4 = ((wi * tmpr) + (wr * tmpi));
            r2_0 = (r3_0 + r3_4);
            i2_0 = (i3_0 + i3_4);
            r2_4 = (r3_0 - r3_4);
            i2_4 = (i3_0 - i3_4);
          }
          {
            REAL r3_2, i3_2;
            REAL r3_6, i3_6;
            drace_read(&c_re(W[2 * l1]), omp_get_thread_num(), 0, 994);
            wr = c_re(W[2 * l1]);
            drace_read(&c_im(W[2 * l1]), omp_get_thread_num(), 0, 995);
            wi = c_im(W[2 * l1]);
            drace_read(&c_re(jp[2 * m]), omp_get_thread_num(), 0, 996);
            tmpr = c_re(jp[2 * m]);
            drace_read(&c_im(jp[2 * m]), omp_get_thread_num(), 0, 997);
            tmpi = c_im(jp[2 * m]);
            r3_2 = ((wr * tmpr) - (wi * tmpi));
            i3_2 = ((wi * tmpr) + (wr * tmpi));
            drace_read(&c_re(W[6 * l1]), omp_get_thread_num(), 0, 1000);
            wr = c_re(W[6 * l1]);
            drace_read(&c_im(W[6 * l1]), omp_get_thread_num(), 0, 1001);
            wi = c_im(W[6 * l1]);
            drace_read(&c_re(jp[6 * m]), omp_get_thread_num(), 0, 1002);
            tmpr = c_re(jp[6 * m]);
            drace_read(&c_im(jp[6 * m]), omp_get_thread_num(), 0, 1003);
            tmpi = c_im(jp[6 * m]);
            r3_6 = ((wr * tmpr) - (wi * tmpi));
            i3_6 = ((wi * tmpr) + (wr * tmpi));
            r2_2 = (r3_2 + r3_6);
            i2_2 = (i3_2 + i3_6);
            r2_6 = (r3_2 - r3_6);
            i2_6 = (i3_2 - i3_6);
          }
          r1_0 = (r2_0 + r2_2);
          i1_0 = (i2_0 + i2_2);
          r1_4 = (r2_0 - r2_2);
          i1_4 = (i2_0 - i2_2);
          r1_2 = (r2_4 + i2_6);
          i1_2 = (i2_4 - r2_6);
          r1_6 = (r2_4 - i2_6);
          i1_6 = (i2_4 + r2_6);
        }
        {
          REAL r2_1, i2_1;
          REAL r2_3, i2_3;
          REAL r2_5, i2_5;
          REAL r2_7, i2_7;
          {
            REAL r3_1, i3_1;
            REAL r3_5, i3_5;
            drace_read(&c_re(W[1 * l1]), omp_get_thread_num(), 0, 1028);
            wr = c_re(W[1 * l1]);
            drace_read(&c_im(W[1 * l1]), omp_get_thread_num(), 0, 1029);
            wi = c_im(W[1 * l1]);
            drace_read(&c_re(jp[1 * m]), omp_get_thread_num(), 0, 1030);
            tmpr = c_re(jp[1 * m]);
            drace_read(&c_im(jp[1 * m]), omp_get_thread_num(), 0, 1031);
            tmpi = c_im(jp[1 * m]);
            r3_1 = ((wr * tmpr) - (wi * tmpi));
            i3_1 = ((wi * tmpr) + (wr * tmpi));
            drace_read(&c_re(W[5 * l1]), omp_get_thread_num(), 0, 1034);
            wr = c_re(W[5 * l1]);
            drace_read(&c_im(W[5 * l1]), omp_get_thread_num(), 0, 1035);
            wi = c_im(W[5 * l1]);
            drace_read(&c_re(jp[5 * m]), omp_get_thread_num(), 0, 1036);
            tmpr = c_re(jp[5 * m]);
            drace_read(&c_im(jp[5 * m]), omp_get_thread_num(), 0, 1037);
            tmpi = c_im(jp[5 * m]);
            r3_5 = ((wr * tmpr) - (wi * tmpi));
            i3_5 = ((wi * tmpr) + (wr * tmpi));
            r2_1 = (r3_1 + r3_5);
            i2_1 = (i3_1 + i3_5);
            r2_5 = (r3_1 - r3_5);
            i2_5 = (i3_1 - i3_5);
          }
          {
            REAL r3_3, i3_3;
            REAL r3_7, i3_7;
            drace_read(&c_re(W[3 * l1]), omp_get_thread_num(), 0, 1048);
            wr = c_re(W[3 * l1]);
            drace_read(&c_im(W[3 * l1]), omp_get_thread_num(), 0, 1049);
            wi = c_im(W[3 * l1]);
            drace_read(&c_re(jp[3 * m]), omp_get_thread_num(), 0, 1050);
            tmpr = c_re(jp[3 * m]);
            drace_read(&c_im(jp[3 * m]), omp_get_thread_num(), 0, 1051);
            tmpi = c_im(jp[3 * m]);
            r3_3 = ((wr * tmpr) - (wi * tmpi));
            i3_3 = ((wi * tmpr) + (wr * tmpi));
            drace_read(&c_re(W[7 * l1]), omp_get_thread_num(), 0, 1054);
            wr = c_re(W[7 * l1]);
            drace_read(&c_im(W[7 * l1]), omp_get_thread_num(), 0, 1055);
            wi = c_im(W[7 * l1]);
            drace_read(&c_re(jp[7 * m]), omp_get_thread_num(), 0, 1056);
            tmpr = c_re(jp[7 * m]);
            drace_read(&c_im(jp[7 * m]), omp_get_thread_num(), 0, 1057);
            tmpi = c_im(jp[7 * m]);
            r3_7 = ((wr * tmpr) - (wi * tmpi));
            i3_7 = ((wi * tmpr) + (wr * tmpi));
            r2_3 = (r3_3 + r3_7);
            i2_3 = (i3_3 + i3_7);
            r2_7 = (r3_3 - r3_7);
            i2_7 = (i3_3 - i3_7);
          }
          r1_1 = (r2_1 + r2_3);
          i1_1 = (i2_1 + i2_3);
          r1_5 = (r2_1 - r2_3);
          i1_5 = (i2_1 - i2_3);
          r1_3 = (r2_5 + i2_7);
          i1_3 = (i2_5 - r2_7);
          r1_7 = (r2_5 - i2_7);
          i1_7 = (i2_5 + r2_7);
        }
        drace_write(&c_re(kp[0 * m]), omp_get_thread_num(), 0, 1074);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write(&c_im(kp[0 * m]), omp_get_thread_num(), 0, 1075);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write(&c_re(kp[4 * m]), omp_get_thread_num(), 0, 1076);
        c_re(kp[4 * m]) = (r1_0 - r1_1);
        drace_write(&c_im(kp[4 * m]), omp_get_thread_num(), 0, 1077);
        c_im(kp[4 * m]) = (i1_0 - i1_1);
        tmpr = (0.707106781187 * (r1_3 + i1_3));
        tmpi = (0.707106781187 * (i1_3 - r1_3));
        drace_write(&c_re(kp[1 * m]), omp_get_thread_num(), 0, 1080);
        c_re(kp[1 * m]) = (r1_2 + tmpr);
        drace_write(&c_im(kp[1 * m]), omp_get_thread_num(), 0, 1081);
        c_im(kp[1 * m]) = (i1_2 + tmpi);
        drace_write(&c_re(kp[5 * m]), omp_get_thread_num(), 0, 1082);
        c_re(kp[5 * m]) = (r1_2 - tmpr);
        drace_write(&c_im(kp[5 * m]), omp_get_thread_num(), 0, 1083);
        c_im(kp[5 * m]) = (i1_2 - tmpi);
        drace_write(&c_re(kp[2 * m]), omp_get_thread_num(), 0, 1084);
        c_re(kp[2 * m]) = (r1_4 + i1_5);
        drace_write(&c_im(kp[2 * m]), omp_get_thread_num(), 0, 1085);
        c_im(kp[2 * m]) = (i1_4 - r1_5);
        drace_write(&c_re(kp[6 * m]), omp_get_thread_num(), 0, 1086);
        c_re(kp[6 * m]) = (r1_4 - i1_5);
        drace_write(&c_im(kp[6 * m]), omp_get_thread_num(), 0, 1087);
        c_im(kp[6 * m]) = (i1_4 + r1_5);
        tmpr = (0.707106781187 * (i1_7 - r1_7));
        tmpi = (0.707106781187 * (r1_7 + i1_7));
        drace_write(&c_re(kp[3 * m]), omp_get_thread_num(), 0, 1090);
        c_re(kp[3 * m]) = (r1_6 + tmpr);
        drace_write(&c_im(kp[3 * m]), omp_get_thread_num(), 0, 1091);
        c_im(kp[3 * m]) = (i1_6 - tmpi);
        drace_write(&c_re(kp[7 * m]), omp_get_thread_num(), 0, 1092);
        c_re(kp[7 * m]) = (r1_6 - tmpr);
        drace_write(&c_im(kp[7 * m]), omp_get_thread_num(), 0, 1093);
        c_im(kp[7 * m]) = (i1_6 + tmpi);
      }
    }
  } else {
    int ab = (a + b) / 2;
    fft_twiddle_8_seq(a, ab, in, out, W, nW, nWdn, m);
    fft_twiddle_8_seq(ab, b, in, out, W, nW, nWdn, m);
  }
}
void fft_unshuffle_8(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 8;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void *)&ip[0], omp_get_thread_num(), 0, 1110);
      drace_write(&jp[0], omp_get_thread_num(), 0, 1110);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 0, 1111);
      drace_write(&jp[m], omp_get_thread_num(), 0, 1111);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 0, 1114);
      drace_write(&jp[0], omp_get_thread_num(), 0, 1114);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 0, 1115);
      drace_write(&jp[m], omp_get_thread_num(), 0, 1115);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 0, 1118);
      drace_write(&jp[0], omp_get_thread_num(), 0, 1118);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 0, 1119);
      drace_write(&jp[m], omp_get_thread_num(), 0, 1119);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 0, 1122);
      drace_write(&jp[0], omp_get_thread_num(), 0, 1122);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 0, 1123);
      drace_write(&jp[m], omp_get_thread_num(), 0, 1123);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_unshuffle_8(a, ab, in, out, m);
#pragma omp task untied
    fft_unshuffle_8(ab, b, in, out, m);
#pragma omp taskwait
  }
}
void fft_unshuffle_8_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 8;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void *)&ip[0], omp_get_thread_num(), 0, 1143);
      drace_write(&jp[0], omp_get_thread_num(), 0, 1143);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 0, 1144);
      drace_write(&jp[m], omp_get_thread_num(), 0, 1144);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 0, 1147);
      drace_write(&jp[0], omp_get_thread_num(), 0, 1147);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 0, 1148);
      drace_write(&jp[m], omp_get_thread_num(), 0, 1148);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 0, 1151);
      drace_write(&jp[0], omp_get_thread_num(), 0, 1151);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 0, 1152);
      drace_write(&jp[m], omp_get_thread_num(), 0, 1152);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 0, 1155);
      drace_write(&jp[0], omp_get_thread_num(), 0, 1155);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 0, 1156);
      drace_write(&jp[m], omp_get_thread_num(), 0, 1156);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
    fft_unshuffle_8_seq(a, ab, in, out, m);
    fft_unshuffle_8_seq(ab, b, in, out, m);
  }
}
void fft_base_16(COMPLEX *in, COMPLEX *out) {
  REAL tmpr, tmpi;
  {
    REAL r1_0, i1_0;
    REAL r1_1, i1_1;
    REAL r1_2, i1_2;
    REAL r1_3, i1_3;
    REAL r1_4, i1_4;
    REAL r1_5, i1_5;
    REAL r1_6, i1_6;
    REAL r1_7, i1_7;
    REAL r1_8, i1_8;
    REAL r1_9, i1_9;
    REAL r1_10, i1_10;
    REAL r1_11, i1_11;
    REAL r1_12, i1_12;
    REAL r1_13, i1_13;
    REAL r1_14, i1_14;
    REAL r1_15, i1_15;
    {
      REAL r2_0, i2_0;
      REAL r2_2, i2_2;
      REAL r2_4, i2_4;
      REAL r2_6, i2_6;
      REAL r2_8, i2_8;
      REAL r2_10, i2_10;
      REAL r2_12, i2_12;
      REAL r2_14, i2_14;
      {
        REAL r3_0, i3_0;
        REAL r3_4, i3_4;
        REAL r3_8, i3_8;
        REAL r3_12, i3_12;
        {
          REAL r4_0, i4_0;
          REAL r4_8, i4_8;
          drace_read(&c_re(in[0]), omp_get_thread_num(), 0, 1201);
          r4_0 = c_re(in[0]);
          drace_read(&c_im(in[0]), omp_get_thread_num(), 0, 1202);
          i4_0 = c_im(in[0]);
          drace_read(&c_re(in[8]), omp_get_thread_num(), 0, 1203);
          r4_8 = c_re(in[8]);
          drace_read(&c_im(in[8]), omp_get_thread_num(), 0, 1204);
          i4_8 = c_im(in[8]);
          r3_0 = (r4_0 + r4_8);
          i3_0 = (i4_0 + i4_8);
          r3_8 = (r4_0 - r4_8);
          i3_8 = (i4_0 - i4_8);
        }
        {
          REAL r4_4, i4_4;
          REAL r4_12, i4_12;
          drace_read(&c_re(in[4]), omp_get_thread_num(), 0, 1213);
          r4_4 = c_re(in[4]);
          drace_read(&c_im(in[4]), omp_get_thread_num(), 0, 1214);
          i4_4 = c_im(in[4]);
          drace_read(&c_re(in[12]), omp_get_thread_num(), 0, 1215);
          r4_12 = c_re(in[12]);
          drace_read(&c_im(in[12]), omp_get_thread_num(), 0, 1216);
          i4_12 = c_im(in[12]);
          r3_4 = (r4_4 + r4_12);
          i3_4 = (i4_4 + i4_12);
          r3_12 = (r4_4 - r4_12);
          i3_12 = (i4_4 - i4_12);
        }
        r2_0 = (r3_0 + r3_4);
        i2_0 = (i3_0 + i3_4);
        r2_8 = (r3_0 - r3_4);
        i2_8 = (i3_0 - i3_4);
        r2_4 = (r3_8 + i3_12);
        i2_4 = (i3_8 - r3_12);
        r2_12 = (r3_8 - i3_12);
        i2_12 = (i3_8 + r3_12);
      }
      {
        REAL r3_2, i3_2;
        REAL r3_6, i3_6;
        REAL r3_10, i3_10;
        REAL r3_14, i3_14;
        {
          REAL r4_2, i4_2;
          REAL r4_10, i4_10;
          drace_read(&c_re(in[2]), omp_get_thread_num(), 0, 1239);
          r4_2 = c_re(in[2]);
          drace_read(&c_im(in[2]), omp_get_thread_num(), 0, 1240);
          i4_2 = c_im(in[2]);
          drace_read(&c_re(in[10]), omp_get_thread_num(), 0, 1241);
          r4_10 = c_re(in[10]);
          drace_read(&c_im(in[10]), omp_get_thread_num(), 0, 1242);
          i4_10 = c_im(in[10]);
          r3_2 = (r4_2 + r4_10);
          i3_2 = (i4_2 + i4_10);
          r3_10 = (r4_2 - r4_10);
          i3_10 = (i4_2 - i4_10);
        }
        {
          REAL r4_6, i4_6;
          REAL r4_14, i4_14;
          drace_read(&c_re(in[6]), omp_get_thread_num(), 0, 1251);
          r4_6 = c_re(in[6]);
          drace_read(&c_im(in[6]), omp_get_thread_num(), 0, 1252);
          i4_6 = c_im(in[6]);
          drace_read(&c_re(in[14]), omp_get_thread_num(), 0, 1253);
          r4_14 = c_re(in[14]);
          drace_read(&c_im(in[14]), omp_get_thread_num(), 0, 1254);
          i4_14 = c_im(in[14]);
          r3_6 = (r4_6 + r4_14);
          i3_6 = (i4_6 + i4_14);
          r3_14 = (r4_6 - r4_14);
          i3_14 = (i4_6 - i4_14);
        }
        r2_2 = (r3_2 + r3_6);
        i2_2 = (i3_2 + i3_6);
        r2_10 = (r3_2 - r3_6);
        i2_10 = (i3_2 - i3_6);
        r2_6 = (r3_10 + i3_14);
        i2_6 = (i3_10 - r3_14);
        r2_14 = (r3_10 - i3_14);
        i2_14 = (i3_10 + r3_14);
      }
      r1_0 = (r2_0 + r2_2);
      i1_0 = (i2_0 + i2_2);
      r1_8 = (r2_0 - r2_2);
      i1_8 = (i2_0 - i2_2);
      tmpr = (0.707106781187 * (r2_6 + i2_6));
      tmpi = (0.707106781187 * (i2_6 - r2_6));
      r1_2 = (r2_4 + tmpr);
      i1_2 = (i2_4 + tmpi);
      r1_10 = (r2_4 - tmpr);
      i1_10 = (i2_4 - tmpi);
      r1_4 = (r2_8 + i2_10);
      i1_4 = (i2_8 - r2_10);
      r1_12 = (r2_8 - i2_10);
      i1_12 = (i2_8 + r2_10);
      tmpr = (0.707106781187 * (i2_14 - r2_14));
      tmpi = (0.707106781187 * (r2_14 + i2_14));
      r1_6 = (r2_12 + tmpr);
      i1_6 = (i2_12 - tmpi);
      r1_14 = (r2_12 - tmpr);
      i1_14 = (i2_12 + tmpi);
    }
    {
      REAL r2_1, i2_1;
      REAL r2_3, i2_3;
      REAL r2_5, i2_5;
      REAL r2_7, i2_7;
      REAL r2_9, i2_9;
      REAL r2_11, i2_11;
      REAL r2_13, i2_13;
      REAL r2_15, i2_15;
      {
        REAL r3_1, i3_1;
        REAL r3_5, i3_5;
        REAL r3_9, i3_9;
        REAL r3_13, i3_13;
        {
          REAL r4_1, i4_1;
          REAL r4_9, i4_9;
          drace_read(&c_re(in[1]), omp_get_thread_num(), 0, 1307);
          r4_1 = c_re(in[1]);
          drace_read(&c_im(in[1]), omp_get_thread_num(), 0, 1308);
          i4_1 = c_im(in[1]);
          drace_read(&c_re(in[9]), omp_get_thread_num(), 0, 1309);
          r4_9 = c_re(in[9]);
          drace_read(&c_im(in[9]), omp_get_thread_num(), 0, 1310);
          i4_9 = c_im(in[9]);
          r3_1 = (r4_1 + r4_9);
          i3_1 = (i4_1 + i4_9);
          r3_9 = (r4_1 - r4_9);
          i3_9 = (i4_1 - i4_9);
        }
        {
          REAL r4_5, i4_5;
          REAL r4_13, i4_13;
          drace_read(&c_re(in[5]), omp_get_thread_num(), 0, 1319);
          r4_5 = c_re(in[5]);
          drace_read(&c_im(in[5]), omp_get_thread_num(), 0, 1320);
          i4_5 = c_im(in[5]);
          drace_read(&c_re(in[13]), omp_get_thread_num(), 0, 1321);
          r4_13 = c_re(in[13]);
          drace_read(&c_im(in[13]), omp_get_thread_num(), 0, 1322);
          i4_13 = c_im(in[13]);
          r3_5 = (r4_5 + r4_13);
          i3_5 = (i4_5 + i4_13);
          r3_13 = (r4_5 - r4_13);
          i3_13 = (i4_5 - i4_13);
        }
        r2_1 = (r3_1 + r3_5);
        i2_1 = (i3_1 + i3_5);
        r2_9 = (r3_1 - r3_5);
        i2_9 = (i3_1 - i3_5);
        r2_5 = (r3_9 + i3_13);
        i2_5 = (i3_9 - r3_13);
        r2_13 = (r3_9 - i3_13);
        i2_13 = (i3_9 + r3_13);
      }
      {
        REAL r3_3, i3_3;
        REAL r3_7, i3_7;
        REAL r3_11, i3_11;
        REAL r3_15, i3_15;
        {
          REAL r4_3, i4_3;
          REAL r4_11, i4_11;
          drace_read(&c_re(in[3]), omp_get_thread_num(), 1, 1345);
          r4_3 = c_re(in[3]);
          drace_read(&c_im(in[3]), omp_get_thread_num(), 1, 1346);
          i4_3 = c_im(in[3]);
          drace_read(&c_re(in[11]), omp_get_thread_num(), 1, 1347);
          r4_11 = c_re(in[11]);
          drace_read(&c_im(in[11]), omp_get_thread_num(), 1, 1348);
          i4_11 = c_im(in[11]);
          r3_3 = (r4_3 + r4_11);
          i3_3 = (i4_3 + i4_11);
          r3_11 = (r4_3 - r4_11);
          i3_11 = (i4_3 - i4_11);
        }
        {
          REAL r4_7, i4_7;
          REAL r4_15, i4_15;
          drace_read(&c_re(in[7]), omp_get_thread_num(), 1, 1357);
          r4_7 = c_re(in[7]);
          drace_read(&c_im(in[7]), omp_get_thread_num(), 1, 1358);
          i4_7 = c_im(in[7]);
          drace_read(&c_re(in[15]), omp_get_thread_num(), 1, 1359);
          r4_15 = c_re(in[15]);
          drace_read(&c_im(in[15]), omp_get_thread_num(), 1, 1360);
          i4_15 = c_im(in[15]);
          r3_7 = (r4_7 + r4_15);
          i3_7 = (i4_7 + i4_15);
          r3_15 = (r4_7 - r4_15);
          i3_15 = (i4_7 - i4_15);
        }
        r2_3 = (r3_3 + r3_7);
        i2_3 = (i3_3 + i3_7);
        r2_11 = (r3_3 - r3_7);
        i2_11 = (i3_3 - i3_7);
        r2_7 = (r3_11 + i3_15);
        i2_7 = (i3_11 - r3_15);
        r2_15 = (r3_11 - i3_15);
        i2_15 = (i3_11 + r3_15);
      }
      r1_1 = (r2_1 + r2_3);
      i1_1 = (i2_1 + i2_3);
      r1_9 = (r2_1 - r2_3);
      i1_9 = (i2_1 - i2_3);
      tmpr = (0.707106781187 * (r2_7 + i2_7));
      tmpi = (0.707106781187 * (i2_7 - r2_7));
      r1_3 = (r2_5 + tmpr);
      i1_3 = (i2_5 + tmpi);
      r1_11 = (r2_5 - tmpr);
      i1_11 = (i2_5 - tmpi);
      r1_5 = (r2_9 + i2_11);
      i1_5 = (i2_9 - r2_11);
      r1_13 = (r2_9 - i2_11);
      i1_13 = (i2_9 + r2_11);
      tmpr = (0.707106781187 * (i2_15 - r2_15));
      tmpi = (0.707106781187 * (r2_15 + i2_15));
      r1_7 = (r2_13 + tmpr);
      i1_7 = (i2_13 - tmpi);
      r1_15 = (r2_13 - tmpr);
      i1_15 = (i2_13 + tmpi);
    }
    drace_write(&c_re(out[0]), omp_get_thread_num(), 1, 1396);
    c_re(out[0]) = (r1_0 + r1_1);
    drace_write(&c_im(out[0]), omp_get_thread_num(), 1, 1397);
    c_im(out[0]) = (i1_0 + i1_1);
    drace_write(&c_re(out[8]), omp_get_thread_num(), 1, 1398);
    c_re(out[8]) = (r1_0 - r1_1);
    drace_write(&c_im(out[8]), omp_get_thread_num(), 1, 1399);
    c_im(out[8]) = (i1_0 - i1_1);
    tmpr = ((0.923879532511 * r1_3) + (0.382683432365 * i1_3));
    tmpi = ((0.923879532511 * i1_3) - (0.382683432365 * r1_3));
    drace_write(&c_re(out[1]), omp_get_thread_num(), 1, 1402);
    c_re(out[1]) = (r1_2 + tmpr);
    drace_write(&c_im(out[1]), omp_get_thread_num(), 1, 1403);
    c_im(out[1]) = (i1_2 + tmpi);
    drace_write(&c_re(out[9]), omp_get_thread_num(), 1, 1404);
    c_re(out[9]) = (r1_2 - tmpr);
    drace_write(&c_im(out[9]), omp_get_thread_num(), 1, 1405);
    c_im(out[9]) = (i1_2 - tmpi);
    tmpr = (0.707106781187 * (r1_5 + i1_5));
    tmpi = (0.707106781187 * (i1_5 - r1_5));
    drace_write(&c_re(out[2]), omp_get_thread_num(), 1, 1408);
    c_re(out[2]) = (r1_4 + tmpr);
    drace_write(&c_im(out[2]), omp_get_thread_num(), 1, 1409);
    c_im(out[2]) = (i1_4 + tmpi);
    drace_write(&c_re(out[10]), omp_get_thread_num(), 1, 1410);
    c_re(out[10]) = (r1_4 - tmpr);
    drace_write(&c_im(out[10]), omp_get_thread_num(), 1, 1411);
    c_im(out[10]) = (i1_4 - tmpi);
    tmpr = ((0.382683432365 * r1_7) + (0.923879532511 * i1_7));
    tmpi = ((0.382683432365 * i1_7) - (0.923879532511 * r1_7));
    drace_write(&c_re(out[3]), omp_get_thread_num(), 1, 1414);
    c_re(out[3]) = (r1_6 + tmpr);
    drace_write(&c_im(out[3]), omp_get_thread_num(), 1, 1415);
    c_im(out[3]) = (i1_6 + tmpi);
    drace_write(&c_re(out[11]), omp_get_thread_num(), 1, 1416);
    c_re(out[11]) = (r1_6 - tmpr);
    drace_write(&c_im(out[11]), omp_get_thread_num(), 1, 1417);
    c_im(out[11]) = (i1_6 - tmpi);
    drace_write(&c_re(out[4]), omp_get_thread_num(), 1, 1418);
    c_re(out[4]) = (r1_8 + i1_9);
    drace_write(&c_im(out[4]), omp_get_thread_num(), 1, 1419);
    c_im(out[4]) = (i1_8 - r1_9);
    drace_write(&c_re(out[12]), omp_get_thread_num(), 1, 1420);
    c_re(out[12]) = (r1_8 - i1_9);
    drace_write(&c_im(out[12]), omp_get_thread_num(), 1, 1421);
    c_im(out[12]) = (i1_8 + r1_9);
    tmpr = ((0.923879532511 * i1_11) - (0.382683432365 * r1_11));
    tmpi = ((0.923879532511 * r1_11) + (0.382683432365 * i1_11));
    drace_write(&c_re(out[5]), omp_get_thread_num(), 1, 1424);
    c_re(out[5]) = (r1_10 + tmpr);
    drace_write(&c_im(out[5]), omp_get_thread_num(), 1, 1425);
    c_im(out[5]) = (i1_10 - tmpi);
    drace_write(&c_re(out[13]), omp_get_thread_num(), 1, 1426);
    c_re(out[13]) = (r1_10 - tmpr);
    drace_write(&c_im(out[13]), omp_get_thread_num(), 1, 1427);
    c_im(out[13]) = (i1_10 + tmpi);
    tmpr = (0.707106781187 * (i1_13 - r1_13));
    tmpi = (0.707106781187 * (r1_13 + i1_13));
    drace_write(&c_re(out[6]), omp_get_thread_num(), 1, 1430);
    c_re(out[6]) = (r1_12 + tmpr);
    drace_write(&c_im(out[6]), omp_get_thread_num(), 1, 1431);
    c_im(out[6]) = (i1_12 - tmpi);
    drace_write(&c_re(out[14]), omp_get_thread_num(), 1, 1432);
    c_re(out[14]) = (r1_12 - tmpr);
    drace_write(&c_im(out[14]), omp_get_thread_num(), 1, 1433);
    c_im(out[14]) = (i1_12 + tmpi);
    tmpr = ((0.382683432365 * i1_15) - (0.923879532511 * r1_15));
    tmpi = ((0.382683432365 * r1_15) + (0.923879532511 * i1_15));
    drace_write(&c_re(out[7]), omp_get_thread_num(), 1, 1436);
    c_re(out[7]) = (r1_14 + tmpr);
    drace_write(&c_im(out[7]), omp_get_thread_num(), 1, 1437);
    c_im(out[7]) = (i1_14 - tmpi);
    drace_write(&c_re(out[15]), omp_get_thread_num(), 1, 1438);
    c_re(out[15]) = (r1_14 - tmpr);
    drace_write(&c_im(out[15]), omp_get_thread_num(), 1, 1439);
    c_im(out[15]) = (i1_14 + tmpi);
  }
}
void fft_twiddle_16(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                    int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        REAL r1_2, i1_2;
        REAL r1_3, i1_3;
        REAL r1_4, i1_4;
        REAL r1_5, i1_5;
        REAL r1_6, i1_6;
        REAL r1_7, i1_7;
        REAL r1_8, i1_8;
        REAL r1_9, i1_9;
        REAL r1_10, i1_10;
        REAL r1_11, i1_11;
        REAL r1_12, i1_12;
        REAL r1_13, i1_13;
        REAL r1_14, i1_14;
        REAL r1_15, i1_15;
        {
          REAL r2_0, i2_0;
          REAL r2_2, i2_2;
          REAL r2_4, i2_4;
          REAL r2_6, i2_6;
          REAL r2_8, i2_8;
          REAL r2_10, i2_10;
          REAL r2_12, i2_12;
          REAL r2_14, i2_14;
          {
            REAL r3_0, i3_0;
            REAL r3_4, i3_4;
            REAL r3_8, i3_8;
            REAL r3_12, i3_12;
            {
              REAL r4_0, i4_0;
              REAL r4_8, i4_8;
              drace_read(&c_re(jp[0 * m]), omp_get_thread_num(), 1, 1484);
              r4_0 = c_re(jp[0 * m]);
              drace_read(&c_im(jp[0 * m]), omp_get_thread_num(), 1, 1485);
              i4_0 = c_im(jp[0 * m]);
              drace_read(&c_re(W[8 * l1]), omp_get_thread_num(), 1, 1486);
              wr = c_re(W[8 * l1]);
              drace_read(&c_im(W[8 * l1]), omp_get_thread_num(), 1, 1487);
              wi = c_im(W[8 * l1]);
              drace_read(&c_re(jp[8 * m]), omp_get_thread_num(), 1, 1488);
              tmpr = c_re(jp[8 * m]);
              drace_read(&c_im(jp[8 * m]), omp_get_thread_num(), 1, 1489);
              tmpi = c_im(jp[8 * m]);
              r4_8 = ((wr * tmpr) - (wi * tmpi));
              i4_8 = ((wi * tmpr) + (wr * tmpi));
              r3_0 = (r4_0 + r4_8);
              i3_0 = (i4_0 + i4_8);
              r3_8 = (r4_0 - r4_8);
              i3_8 = (i4_0 - i4_8);
            }
            {
              REAL r4_4, i4_4;
              REAL r4_12, i4_12;
              drace_read(&c_re(W[4 * l1]), omp_get_thread_num(), 1, 1500);
              wr = c_re(W[4 * l1]);
              drace_read(&c_im(W[4 * l1]), omp_get_thread_num(), 1, 1501);
              wi = c_im(W[4 * l1]);
              drace_read(&c_re(jp[4 * m]), omp_get_thread_num(), 1, 1502);
              tmpr = c_re(jp[4 * m]);
              drace_read(&c_im(jp[4 * m]), omp_get_thread_num(), 1, 1503);
              tmpi = c_im(jp[4 * m]);
              r4_4 = ((wr * tmpr) - (wi * tmpi));
              i4_4 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[12 * l1]), omp_get_thread_num(), 1, 1506);
              wr = c_re(W[12 * l1]);
              drace_read(&c_im(W[12 * l1]), omp_get_thread_num(), 1, 1507);
              wi = c_im(W[12 * l1]);
              drace_read(&c_re(jp[12 * m]), omp_get_thread_num(), 1, 1508);
              tmpr = c_re(jp[12 * m]);
              drace_read(&c_im(jp[12 * m]), omp_get_thread_num(), 1, 1509);
              tmpi = c_im(jp[12 * m]);
              r4_12 = ((wr * tmpr) - (wi * tmpi));
              i4_12 = ((wi * tmpr) + (wr * tmpi));
              r3_4 = (r4_4 + r4_12);
              i3_4 = (i4_4 + i4_12);
              r3_12 = (r4_4 - r4_12);
              i3_12 = (i4_4 - i4_12);
            }
            r2_0 = (r3_0 + r3_4);
            i2_0 = (i3_0 + i3_4);
            r2_8 = (r3_0 - r3_4);
            i2_8 = (i3_0 - i3_4);
            r2_4 = (r3_8 + i3_12);
            i2_4 = (i3_8 - r3_12);
            r2_12 = (r3_8 - i3_12);
            i2_12 = (i3_8 + r3_12);
          }
          {
            REAL r3_2, i3_2;
            REAL r3_6, i3_6;
            REAL r3_10, i3_10;
            REAL r3_14, i3_14;
            {
              REAL r4_2, i4_2;
              REAL r4_10, i4_10;
              drace_read(&c_re(W[2 * l1]), omp_get_thread_num(), 1, 1534);
              wr = c_re(W[2 * l1]);
              drace_read(&c_im(W[2 * l1]), omp_get_thread_num(), 1, 1535);
              wi = c_im(W[2 * l1]);
              drace_read(&c_re(jp[2 * m]), omp_get_thread_num(), 1, 1536);
              tmpr = c_re(jp[2 * m]);
              drace_read(&c_im(jp[2 * m]), omp_get_thread_num(), 1, 1537);
              tmpi = c_im(jp[2 * m]);
              r4_2 = ((wr * tmpr) - (wi * tmpi));
              i4_2 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[10 * l1]), omp_get_thread_num(), 1, 1540);
              wr = c_re(W[10 * l1]);
              drace_read(&c_im(W[10 * l1]), omp_get_thread_num(), 1, 1541);
              wi = c_im(W[10 * l1]);
              drace_read(&c_re(jp[10 * m]), omp_get_thread_num(), 1, 1542);
              tmpr = c_re(jp[10 * m]);
              drace_read(&c_im(jp[10 * m]), omp_get_thread_num(), 1, 1543);
              tmpi = c_im(jp[10 * m]);
              r4_10 = ((wr * tmpr) - (wi * tmpi));
              i4_10 = ((wi * tmpr) + (wr * tmpi));
              r3_2 = (r4_2 + r4_10);
              i3_2 = (i4_2 + i4_10);
              r3_10 = (r4_2 - r4_10);
              i3_10 = (i4_2 - i4_10);
            }
            {
              REAL r4_6, i4_6;
              REAL r4_14, i4_14;
              drace_read(&c_re(W[6 * l1]), omp_get_thread_num(), 1, 1554);
              wr = c_re(W[6 * l1]);
              drace_read(&c_im(W[6 * l1]), omp_get_thread_num(), 1, 1555);
              wi = c_im(W[6 * l1]);
              drace_read(&c_re(jp[6 * m]), omp_get_thread_num(), 1, 1556);
              tmpr = c_re(jp[6 * m]);
              drace_read(&c_im(jp[6 * m]), omp_get_thread_num(), 1, 1557);
              tmpi = c_im(jp[6 * m]);
              r4_6 = ((wr * tmpr) - (wi * tmpi));
              i4_6 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[14 * l1]), omp_get_thread_num(), 1, 1560);
              wr = c_re(W[14 * l1]);
              drace_read(&c_im(W[14 * l1]), omp_get_thread_num(), 1, 1561);
              wi = c_im(W[14 * l1]);
              drace_read(&c_re(jp[14 * m]), omp_get_thread_num(), 1, 1562);
              tmpr = c_re(jp[14 * m]);
              drace_read(&c_im(jp[14 * m]), omp_get_thread_num(), 1, 1563);
              tmpi = c_im(jp[14 * m]);
              r4_14 = ((wr * tmpr) - (wi * tmpi));
              i4_14 = ((wi * tmpr) + (wr * tmpi));
              r3_6 = (r4_6 + r4_14);
              i3_6 = (i4_6 + i4_14);
              r3_14 = (r4_6 - r4_14);
              i3_14 = (i4_6 - i4_14);
            }
            r2_2 = (r3_2 + r3_6);
            i2_2 = (i3_2 + i3_6);
            r2_10 = (r3_2 - r3_6);
            i2_10 = (i3_2 - i3_6);
            r2_6 = (r3_10 + i3_14);
            i2_6 = (i3_10 - r3_14);
            r2_14 = (r3_10 - i3_14);
            i2_14 = (i3_10 + r3_14);
          }
          r1_0 = (r2_0 + r2_2);
          i1_0 = (i2_0 + i2_2);
          r1_8 = (r2_0 - r2_2);
          i1_8 = (i2_0 - i2_2);
          tmpr = (0.707106781187 * (r2_6 + i2_6));
          tmpi = (0.707106781187 * (i2_6 - r2_6));
          r1_2 = (r2_4 + tmpr);
          i1_2 = (i2_4 + tmpi);
          r1_10 = (r2_4 - tmpr);
          i1_10 = (i2_4 - tmpi);
          r1_4 = (r2_8 + i2_10);
          i1_4 = (i2_8 - r2_10);
          r1_12 = (r2_8 - i2_10);
          i1_12 = (i2_8 + r2_10);
          tmpr = (0.707106781187 * (i2_14 - r2_14));
          tmpi = (0.707106781187 * (r2_14 + i2_14));
          r1_6 = (r2_12 + tmpr);
          i1_6 = (i2_12 - tmpi);
          r1_14 = (r2_12 - tmpr);
          i1_14 = (i2_12 + tmpi);
        }
        {
          REAL r2_1, i2_1;
          REAL r2_3, i2_3;
          REAL r2_5, i2_5;
          REAL r2_7, i2_7;
          REAL r2_9, i2_9;
          REAL r2_11, i2_11;
          REAL r2_13, i2_13;
          REAL r2_15, i2_15;
          {
            REAL r3_1, i3_1;
            REAL r3_5, i3_5;
            REAL r3_9, i3_9;
            REAL r3_13, i3_13;
            {
              REAL r4_1, i4_1;
              REAL r4_9, i4_9;
              drace_read(&c_re(W[1 * l1]), omp_get_thread_num(), 1, 1618);
              wr = c_re(W[1 * l1]);
              drace_read(&c_im(W[1 * l1]), omp_get_thread_num(), 1, 1619);
              wi = c_im(W[1 * l1]);
              drace_read(&c_re(jp[1 * m]), omp_get_thread_num(), 1, 1620);
              tmpr = c_re(jp[1 * m]);
              drace_read(&c_im(jp[1 * m]), omp_get_thread_num(), 1, 1621);
              tmpi = c_im(jp[1 * m]);
              r4_1 = ((wr * tmpr) - (wi * tmpi));
              i4_1 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[9 * l1]), omp_get_thread_num(), 1, 1624);
              wr = c_re(W[9 * l1]);
              drace_read(&c_im(W[9 * l1]), omp_get_thread_num(), 1, 1625);
              wi = c_im(W[9 * l1]);
              drace_read(&c_re(jp[9 * m]), omp_get_thread_num(), 1, 1626);
              tmpr = c_re(jp[9 * m]);
              drace_read(&c_im(jp[9 * m]), omp_get_thread_num(), 1, 1627);
              tmpi = c_im(jp[9 * m]);
              r4_9 = ((wr * tmpr) - (wi * tmpi));
              i4_9 = ((wi * tmpr) + (wr * tmpi));
              r3_1 = (r4_1 + r4_9);
              i3_1 = (i4_1 + i4_9);
              r3_9 = (r4_1 - r4_9);
              i3_9 = (i4_1 - i4_9);
            }
            {
              REAL r4_5, i4_5;
              REAL r4_13, i4_13;
              drace_read(&c_re(W[5 * l1]), omp_get_thread_num(), 1, 1638);
              wr = c_re(W[5 * l1]);
              drace_read(&c_im(W[5 * l1]), omp_get_thread_num(), 1, 1639);
              wi = c_im(W[5 * l1]);
              drace_read(&c_re(jp[5 * m]), omp_get_thread_num(), 1, 1640);
              tmpr = c_re(jp[5 * m]);
              drace_read(&c_im(jp[5 * m]), omp_get_thread_num(), 1, 1641);
              tmpi = c_im(jp[5 * m]);
              r4_5 = ((wr * tmpr) - (wi * tmpi));
              i4_5 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[13 * l1]), omp_get_thread_num(), 1, 1644);
              wr = c_re(W[13 * l1]);
              drace_read(&c_im(W[13 * l1]), omp_get_thread_num(), 1, 1645);
              wi = c_im(W[13 * l1]);
              drace_read(&c_re(jp[13 * m]), omp_get_thread_num(), 1, 1646);
              tmpr = c_re(jp[13 * m]);
              drace_read(&c_im(jp[13 * m]), omp_get_thread_num(), 1, 1647);
              tmpi = c_im(jp[13 * m]);
              r4_13 = ((wr * tmpr) - (wi * tmpi));
              i4_13 = ((wi * tmpr) + (wr * tmpi));
              r3_5 = (r4_5 + r4_13);
              i3_5 = (i4_5 + i4_13);
              r3_13 = (r4_5 - r4_13);
              i3_13 = (i4_5 - i4_13);
            }
            r2_1 = (r3_1 + r3_5);
            i2_1 = (i3_1 + i3_5);
            r2_9 = (r3_1 - r3_5);
            i2_9 = (i3_1 - i3_5);
            r2_5 = (r3_9 + i3_13);
            i2_5 = (i3_9 - r3_13);
            r2_13 = (r3_9 - i3_13);
            i2_13 = (i3_9 + r3_13);
          }
          {
            REAL r3_3, i3_3;
            REAL r3_7, i3_7;
            REAL r3_11, i3_11;
            REAL r3_15, i3_15;
            {
              REAL r4_3, i4_3;
              REAL r4_11, i4_11;
              drace_read(&c_re(W[3 * l1]), omp_get_thread_num(), 1, 1672);
              wr = c_re(W[3 * l1]);
              drace_read(&c_im(W[3 * l1]), omp_get_thread_num(), 1, 1673);
              wi = c_im(W[3 * l1]);
              drace_read(&c_re(jp[3 * m]), omp_get_thread_num(), 1, 1674);
              tmpr = c_re(jp[3 * m]);
              drace_read(&c_im(jp[3 * m]), omp_get_thread_num(), 1, 1675);
              tmpi = c_im(jp[3 * m]);
              r4_3 = ((wr * tmpr) - (wi * tmpi));
              i4_3 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[11 * l1]), omp_get_thread_num(), 1, 1678);
              wr = c_re(W[11 * l1]);
              drace_read(&c_im(W[11 * l1]), omp_get_thread_num(), 1, 1679);
              wi = c_im(W[11 * l1]);
              drace_read(&c_re(jp[11 * m]), omp_get_thread_num(), 1, 1680);
              tmpr = c_re(jp[11 * m]);
              drace_read(&c_im(jp[11 * m]), omp_get_thread_num(), 1, 1681);
              tmpi = c_im(jp[11 * m]);
              r4_11 = ((wr * tmpr) - (wi * tmpi));
              i4_11 = ((wi * tmpr) + (wr * tmpi));
              r3_3 = (r4_3 + r4_11);
              i3_3 = (i4_3 + i4_11);
              r3_11 = (r4_3 - r4_11);
              i3_11 = (i4_3 - i4_11);
            }
            {
              REAL r4_7, i4_7;
              REAL r4_15, i4_15;
              drace_read(&c_re(W[7 * l1]), omp_get_thread_num(), 1, 1692);
              wr = c_re(W[7 * l1]);
              drace_read(&c_im(W[7 * l1]), omp_get_thread_num(), 1, 1693);
              wi = c_im(W[7 * l1]);
              drace_read(&c_re(jp[7 * m]), omp_get_thread_num(), 1, 1694);
              tmpr = c_re(jp[7 * m]);
              drace_read(&c_im(jp[7 * m]), omp_get_thread_num(), 1, 1695);
              tmpi = c_im(jp[7 * m]);
              r4_7 = ((wr * tmpr) - (wi * tmpi));
              i4_7 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[15 * l1]), omp_get_thread_num(), 1, 1698);
              wr = c_re(W[15 * l1]);
              drace_read(&c_im(W[15 * l1]), omp_get_thread_num(), 1, 1699);
              wi = c_im(W[15 * l1]);
              drace_read(&c_re(jp[15 * m]), omp_get_thread_num(), 1, 1700);
              tmpr = c_re(jp[15 * m]);
              drace_read(&c_im(jp[15 * m]), omp_get_thread_num(), 1, 1701);
              tmpi = c_im(jp[15 * m]);
              r4_15 = ((wr * tmpr) - (wi * tmpi));
              i4_15 = ((wi * tmpr) + (wr * tmpi));
              r3_7 = (r4_7 + r4_15);
              i3_7 = (i4_7 + i4_15);
              r3_15 = (r4_7 - r4_15);
              i3_15 = (i4_7 - i4_15);
            }
            r2_3 = (r3_3 + r3_7);
            i2_3 = (i3_3 + i3_7);
            r2_11 = (r3_3 - r3_7);
            i2_11 = (i3_3 - i3_7);
            r2_7 = (r3_11 + i3_15);
            i2_7 = (i3_11 - r3_15);
            r2_15 = (r3_11 - i3_15);
            i2_15 = (i3_11 + r3_15);
          }
          r1_1 = (r2_1 + r2_3);
          i1_1 = (i2_1 + i2_3);
          r1_9 = (r2_1 - r2_3);
          i1_9 = (i2_1 - i2_3);
          tmpr = (0.707106781187 * (r2_7 + i2_7));
          tmpi = (0.707106781187 * (i2_7 - r2_7));
          r1_3 = (r2_5 + tmpr);
          i1_3 = (i2_5 + tmpi);
          r1_11 = (r2_5 - tmpr);
          i1_11 = (i2_5 - tmpi);
          r1_5 = (r2_9 + i2_11);
          i1_5 = (i2_9 - r2_11);
          r1_13 = (r2_9 - i2_11);
          i1_13 = (i2_9 + r2_11);
          tmpr = (0.707106781187 * (i2_15 - r2_15));
          tmpi = (0.707106781187 * (r2_15 + i2_15));
          r1_7 = (r2_13 + tmpr);
          i1_7 = (i2_13 - tmpi);
          r1_15 = (r2_13 - tmpr);
          i1_15 = (i2_13 + tmpi);
        }
        drace_write(&c_re(kp[0 * m]), omp_get_thread_num(), 1, 1739);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write(&c_im(kp[0 * m]), omp_get_thread_num(), 1, 1740);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write(&c_re(kp[8 * m]), omp_get_thread_num(), 1, 1741);
        c_re(kp[8 * m]) = (r1_0 - r1_1);
        drace_write(&c_im(kp[8 * m]), omp_get_thread_num(), 1, 1742);
        c_im(kp[8 * m]) = (i1_0 - i1_1);
        tmpr = ((0.923879532511 * r1_3) + (0.382683432365 * i1_3));
        tmpi = ((0.923879532511 * i1_3) - (0.382683432365 * r1_3));
        drace_write(&c_re(kp[1 * m]), omp_get_thread_num(), 1, 1745);
        c_re(kp[1 * m]) = (r1_2 + tmpr);
        drace_write(&c_im(kp[1 * m]), omp_get_thread_num(), 1, 1746);
        c_im(kp[1 * m]) = (i1_2 + tmpi);
        drace_write(&c_re(kp[9 * m]), omp_get_thread_num(), 1, 1747);
        c_re(kp[9 * m]) = (r1_2 - tmpr);
        drace_write(&c_im(kp[9 * m]), omp_get_thread_num(), 1, 1748);
        c_im(kp[9 * m]) = (i1_2 - tmpi);
        tmpr = (0.707106781187 * (r1_5 + i1_5));
        tmpi = (0.707106781187 * (i1_5 - r1_5));
        drace_write(&c_re(kp[2 * m]), omp_get_thread_num(), 1, 1751);
        c_re(kp[2 * m]) = (r1_4 + tmpr);
        drace_write(&c_im(kp[2 * m]), omp_get_thread_num(), 1, 1752);
        c_im(kp[2 * m]) = (i1_4 + tmpi);
        drace_write(&c_re(kp[10 * m]), omp_get_thread_num(), 1, 1753);
        c_re(kp[10 * m]) = (r1_4 - tmpr);
        drace_write(&c_im(kp[10 * m]), omp_get_thread_num(), 1, 1754);
        c_im(kp[10 * m]) = (i1_4 - tmpi);
        tmpr = ((0.382683432365 * r1_7) + (0.923879532511 * i1_7));
        tmpi = ((0.382683432365 * i1_7) - (0.923879532511 * r1_7));
        drace_write(&c_re(kp[3 * m]), omp_get_thread_num(), 1, 1757);
        c_re(kp[3 * m]) = (r1_6 + tmpr);
        drace_write(&c_im(kp[3 * m]), omp_get_thread_num(), 1, 1758);
        c_im(kp[3 * m]) = (i1_6 + tmpi);
        drace_write(&c_re(kp[11 * m]), omp_get_thread_num(), 1, 1759);
        c_re(kp[11 * m]) = (r1_6 - tmpr);
        drace_write(&c_im(kp[11 * m]), omp_get_thread_num(), 1, 1760);
        c_im(kp[11 * m]) = (i1_6 - tmpi);
        drace_write(&c_re(kp[4 * m]), omp_get_thread_num(), 1, 1761);
        c_re(kp[4 * m]) = (r1_8 + i1_9);
        drace_write(&c_im(kp[4 * m]), omp_get_thread_num(), 1, 1762);
        c_im(kp[4 * m]) = (i1_8 - r1_9);
        drace_write(&c_re(kp[12 * m]), omp_get_thread_num(), 1, 1763);
        c_re(kp[12 * m]) = (r1_8 - i1_9);
        drace_write(&c_im(kp[12 * m]), omp_get_thread_num(), 1, 1764);
        c_im(kp[12 * m]) = (i1_8 + r1_9);
        tmpr = ((0.923879532511 * i1_11) - (0.382683432365 * r1_11));
        tmpi = ((0.923879532511 * r1_11) + (0.382683432365 * i1_11));
        drace_write(&c_re(kp[5 * m]), omp_get_thread_num(), 1, 1767);
        c_re(kp[5 * m]) = (r1_10 + tmpr);
        drace_write(&c_im(kp[5 * m]), omp_get_thread_num(), 1, 1768);
        c_im(kp[5 * m]) = (i1_10 - tmpi);
        drace_write(&c_re(kp[13 * m]), omp_get_thread_num(), 1, 1769);
        c_re(kp[13 * m]) = (r1_10 - tmpr);
        drace_write(&c_im(kp[13 * m]), omp_get_thread_num(), 1, 1770);
        c_im(kp[13 * m]) = (i1_10 + tmpi);
        tmpr = (0.707106781187 * (i1_13 - r1_13));
        tmpi = (0.707106781187 * (r1_13 + i1_13));
        drace_write(&c_re(kp[6 * m]), omp_get_thread_num(), 1, 1773);
        c_re(kp[6 * m]) = (r1_12 + tmpr);
        drace_write(&c_im(kp[6 * m]), omp_get_thread_num(), 1, 1774);
        c_im(kp[6 * m]) = (i1_12 - tmpi);
        drace_write(&c_re(kp[14 * m]), omp_get_thread_num(), 1, 1775);
        c_re(kp[14 * m]) = (r1_12 - tmpr);
        drace_write(&c_im(kp[14 * m]), omp_get_thread_num(), 1, 1776);
        c_im(kp[14 * m]) = (i1_12 + tmpi);
        tmpr = ((0.382683432365 * i1_15) - (0.923879532511 * r1_15));
        tmpi = ((0.382683432365 * r1_15) + (0.923879532511 * i1_15));
        drace_write(&c_re(kp[7 * m]), omp_get_thread_num(), 1, 1779);
        c_re(kp[7 * m]) = (r1_14 + tmpr);
        drace_write(&c_im(kp[7 * m]), omp_get_thread_num(), 1, 1780);
        c_im(kp[7 * m]) = (i1_14 - tmpi);
        drace_write(&c_re(kp[15 * m]), omp_get_thread_num(), 1, 1781);
        c_re(kp[15 * m]) = (r1_14 - tmpr);
        drace_write(&c_im(kp[15 * m]), omp_get_thread_num(), 1, 1782);
        c_im(kp[15 * m]) = (i1_14 + tmpi);
      }
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_twiddle_16(a, ab, in, out, W, nW, nWdn, m);
#pragma omp task untied
    fft_twiddle_16(ab, b, in, out, W, nW, nWdn, m);
#pragma omp taskwait
  }
}
void fft_twiddle_16_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                        int nW, int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        REAL r1_2, i1_2;
        REAL r1_3, i1_3;
        REAL r1_4, i1_4;
        REAL r1_5, i1_5;
        REAL r1_6, i1_6;
        REAL r1_7, i1_7;
        REAL r1_8, i1_8;
        REAL r1_9, i1_9;
        REAL r1_10, i1_10;
        REAL r1_11, i1_11;
        REAL r1_12, i1_12;
        REAL r1_13, i1_13;
        REAL r1_14, i1_14;
        REAL r1_15, i1_15;
        {
          REAL r2_0, i2_0;
          REAL r2_2, i2_2;
          REAL r2_4, i2_4;
          REAL r2_6, i2_6;
          REAL r2_8, i2_8;
          REAL r2_10, i2_10;
          REAL r2_12, i2_12;
          REAL r2_14, i2_14;
          {
            REAL r3_0, i3_0;
            REAL r3_4, i3_4;
            REAL r3_8, i3_8;
            REAL r3_12, i3_12;
            {
              REAL r4_0, i4_0;
              REAL r4_8, i4_8;
              drace_read(&c_re(jp[0 * m]), omp_get_thread_num(), 1, 1836);
              r4_0 = c_re(jp[0 * m]);
              drace_read(&c_im(jp[0 * m]), omp_get_thread_num(), 1, 1837);
              i4_0 = c_im(jp[0 * m]);
              drace_read(&c_re(W[8 * l1]), omp_get_thread_num(), 1, 1838);
              wr = c_re(W[8 * l1]);
              drace_read(&c_im(W[8 * l1]), omp_get_thread_num(), 1, 1839);
              wi = c_im(W[8 * l1]);
              drace_read(&c_re(jp[8 * m]), omp_get_thread_num(), 1, 1840);
              tmpr = c_re(jp[8 * m]);
              drace_read(&c_im(jp[8 * m]), omp_get_thread_num(), 1, 1841);
              tmpi = c_im(jp[8 * m]);
              r4_8 = ((wr * tmpr) - (wi * tmpi));
              i4_8 = ((wi * tmpr) + (wr * tmpi));
              r3_0 = (r4_0 + r4_8);
              i3_0 = (i4_0 + i4_8);
              r3_8 = (r4_0 - r4_8);
              i3_8 = (i4_0 - i4_8);
            }
            {
              REAL r4_4, i4_4;
              REAL r4_12, i4_12;
              drace_read(&c_re(W[4 * l1]), omp_get_thread_num(), 1, 1852);
              wr = c_re(W[4 * l1]);
              drace_read(&c_im(W[4 * l1]), omp_get_thread_num(), 1, 1853);
              wi = c_im(W[4 * l1]);
              drace_read(&c_re(jp[4 * m]), omp_get_thread_num(), 1, 1854);
              tmpr = c_re(jp[4 * m]);
              drace_read(&c_im(jp[4 * m]), omp_get_thread_num(), 1, 1855);
              tmpi = c_im(jp[4 * m]);
              r4_4 = ((wr * tmpr) - (wi * tmpi));
              i4_4 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[12 * l1]), omp_get_thread_num(), 1, 1858);
              wr = c_re(W[12 * l1]);
              drace_read(&c_im(W[12 * l1]), omp_get_thread_num(), 1, 1859);
              wi = c_im(W[12 * l1]);
              drace_read(&c_re(jp[12 * m]), omp_get_thread_num(), 1, 1860);
              tmpr = c_re(jp[12 * m]);
              drace_read(&c_im(jp[12 * m]), omp_get_thread_num(), 1, 1861);
              tmpi = c_im(jp[12 * m]);
              r4_12 = ((wr * tmpr) - (wi * tmpi));
              i4_12 = ((wi * tmpr) + (wr * tmpi));
              r3_4 = (r4_4 + r4_12);
              i3_4 = (i4_4 + i4_12);
              r3_12 = (r4_4 - r4_12);
              i3_12 = (i4_4 - i4_12);
            }
            r2_0 = (r3_0 + r3_4);
            i2_0 = (i3_0 + i3_4);
            r2_8 = (r3_0 - r3_4);
            i2_8 = (i3_0 - i3_4);
            r2_4 = (r3_8 + i3_12);
            i2_4 = (i3_8 - r3_12);
            r2_12 = (r3_8 - i3_12);
            i2_12 = (i3_8 + r3_12);
          }
          {
            REAL r3_2, i3_2;
            REAL r3_6, i3_6;
            REAL r3_10, i3_10;
            REAL r3_14, i3_14;
            {
              REAL r4_2, i4_2;
              REAL r4_10, i4_10;
              drace_read(&c_re(W[2 * l1]), omp_get_thread_num(), 1, 1886);
              wr = c_re(W[2 * l1]);
              drace_read(&c_im(W[2 * l1]), omp_get_thread_num(), 1, 1887);
              wi = c_im(W[2 * l1]);
              drace_read(&c_re(jp[2 * m]), omp_get_thread_num(), 1, 1888);
              tmpr = c_re(jp[2 * m]);
              drace_read(&c_im(jp[2 * m]), omp_get_thread_num(), 1, 1889);
              tmpi = c_im(jp[2 * m]);
              r4_2 = ((wr * tmpr) - (wi * tmpi));
              i4_2 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[10 * l1]), omp_get_thread_num(), 1, 1892);
              wr = c_re(W[10 * l1]);
              drace_read(&c_im(W[10 * l1]), omp_get_thread_num(), 1, 1893);
              wi = c_im(W[10 * l1]);
              drace_read(&c_re(jp[10 * m]), omp_get_thread_num(), 1, 1894);
              tmpr = c_re(jp[10 * m]);
              drace_read(&c_im(jp[10 * m]), omp_get_thread_num(), 1, 1895);
              tmpi = c_im(jp[10 * m]);
              r4_10 = ((wr * tmpr) - (wi * tmpi));
              i4_10 = ((wi * tmpr) + (wr * tmpi));
              r3_2 = (r4_2 + r4_10);
              i3_2 = (i4_2 + i4_10);
              r3_10 = (r4_2 - r4_10);
              i3_10 = (i4_2 - i4_10);
            }
            {
              REAL r4_6, i4_6;
              REAL r4_14, i4_14;
              drace_read(&c_re(W[6 * l1]), omp_get_thread_num(), 1, 1906);
              wr = c_re(W[6 * l1]);
              drace_read(&c_im(W[6 * l1]), omp_get_thread_num(), 1, 1907);
              wi = c_im(W[6 * l1]);
              drace_read(&c_re(jp[6 * m]), omp_get_thread_num(), 1, 1908);
              tmpr = c_re(jp[6 * m]);
              drace_read(&c_im(jp[6 * m]), omp_get_thread_num(), 1, 1909);
              tmpi = c_im(jp[6 * m]);
              r4_6 = ((wr * tmpr) - (wi * tmpi));
              i4_6 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[14 * l1]), omp_get_thread_num(), 1, 1912);
              wr = c_re(W[14 * l1]);
              drace_read(&c_im(W[14 * l1]), omp_get_thread_num(), 1, 1913);
              wi = c_im(W[14 * l1]);
              drace_read(&c_re(jp[14 * m]), omp_get_thread_num(), 1, 1914);
              tmpr = c_re(jp[14 * m]);
              drace_read(&c_im(jp[14 * m]), omp_get_thread_num(), 1, 1915);
              tmpi = c_im(jp[14 * m]);
              r4_14 = ((wr * tmpr) - (wi * tmpi));
              i4_14 = ((wi * tmpr) + (wr * tmpi));
              r3_6 = (r4_6 + r4_14);
              i3_6 = (i4_6 + i4_14);
              r3_14 = (r4_6 - r4_14);
              i3_14 = (i4_6 - i4_14);
            }
            r2_2 = (r3_2 + r3_6);
            i2_2 = (i3_2 + i3_6);
            r2_10 = (r3_2 - r3_6);
            i2_10 = (i3_2 - i3_6);
            r2_6 = (r3_10 + i3_14);
            i2_6 = (i3_10 - r3_14);
            r2_14 = (r3_10 - i3_14);
            i2_14 = (i3_10 + r3_14);
          }
          r1_0 = (r2_0 + r2_2);
          i1_0 = (i2_0 + i2_2);
          r1_8 = (r2_0 - r2_2);
          i1_8 = (i2_0 - i2_2);
          tmpr = (0.707106781187 * (r2_6 + i2_6));
          tmpi = (0.707106781187 * (i2_6 - r2_6));
          r1_2 = (r2_4 + tmpr);
          i1_2 = (i2_4 + tmpi);
          r1_10 = (r2_4 - tmpr);
          i1_10 = (i2_4 - tmpi);
          r1_4 = (r2_8 + i2_10);
          i1_4 = (i2_8 - r2_10);
          r1_12 = (r2_8 - i2_10);
          i1_12 = (i2_8 + r2_10);
          tmpr = (0.707106781187 * (i2_14 - r2_14));
          tmpi = (0.707106781187 * (r2_14 + i2_14));
          r1_6 = (r2_12 + tmpr);
          i1_6 = (i2_12 - tmpi);
          r1_14 = (r2_12 - tmpr);
          i1_14 = (i2_12 + tmpi);
        }
        {
          REAL r2_1, i2_1;
          REAL r2_3, i2_3;
          REAL r2_5, i2_5;
          REAL r2_7, i2_7;
          REAL r2_9, i2_9;
          REAL r2_11, i2_11;
          REAL r2_13, i2_13;
          REAL r2_15, i2_15;
          {
            REAL r3_1, i3_1;
            REAL r3_5, i3_5;
            REAL r3_9, i3_9;
            REAL r3_13, i3_13;
            {
              REAL r4_1, i4_1;
              REAL r4_9, i4_9;
              drace_read(&c_re(W[1 * l1]), omp_get_thread_num(), 1, 1970);
              wr = c_re(W[1 * l1]);
              drace_read(&c_im(W[1 * l1]), omp_get_thread_num(), 1, 1971);
              wi = c_im(W[1 * l1]);
              drace_read(&c_re(jp[1 * m]), omp_get_thread_num(), 1, 1972);
              tmpr = c_re(jp[1 * m]);
              drace_read(&c_im(jp[1 * m]), omp_get_thread_num(), 1, 1973);
              tmpi = c_im(jp[1 * m]);
              r4_1 = ((wr * tmpr) - (wi * tmpi));
              i4_1 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[9 * l1]), omp_get_thread_num(), 1, 1976);
              wr = c_re(W[9 * l1]);
              drace_read(&c_im(W[9 * l1]), omp_get_thread_num(), 1, 1977);
              wi = c_im(W[9 * l1]);
              drace_read(&c_re(jp[9 * m]), omp_get_thread_num(), 1, 1978);
              tmpr = c_re(jp[9 * m]);
              drace_read(&c_im(jp[9 * m]), omp_get_thread_num(), 1, 1979);
              tmpi = c_im(jp[9 * m]);
              r4_9 = ((wr * tmpr) - (wi * tmpi));
              i4_9 = ((wi * tmpr) + (wr * tmpi));
              r3_1 = (r4_1 + r4_9);
              i3_1 = (i4_1 + i4_9);
              r3_9 = (r4_1 - r4_9);
              i3_9 = (i4_1 - i4_9);
            }
            {
              REAL r4_5, i4_5;
              REAL r4_13, i4_13;
              drace_read(&c_re(W[5 * l1]), omp_get_thread_num(), 1, 1990);
              wr = c_re(W[5 * l1]);
              drace_read(&c_im(W[5 * l1]), omp_get_thread_num(), 1, 1991);
              wi = c_im(W[5 * l1]);
              drace_read(&c_re(jp[5 * m]), omp_get_thread_num(), 1, 1992);
              tmpr = c_re(jp[5 * m]);
              drace_read(&c_im(jp[5 * m]), omp_get_thread_num(), 1, 1993);
              tmpi = c_im(jp[5 * m]);
              r4_5 = ((wr * tmpr) - (wi * tmpi));
              i4_5 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[13 * l1]), omp_get_thread_num(), 1, 1996);
              wr = c_re(W[13 * l1]);
              drace_read(&c_im(W[13 * l1]), omp_get_thread_num(), 1, 1997);
              wi = c_im(W[13 * l1]);
              drace_read(&c_re(jp[13 * m]), omp_get_thread_num(), 1, 1998);
              tmpr = c_re(jp[13 * m]);
              drace_read(&c_im(jp[13 * m]), omp_get_thread_num(), 1, 1999);
              tmpi = c_im(jp[13 * m]);
              r4_13 = ((wr * tmpr) - (wi * tmpi));
              i4_13 = ((wi * tmpr) + (wr * tmpi));
              r3_5 = (r4_5 + r4_13);
              i3_5 = (i4_5 + i4_13);
              r3_13 = (r4_5 - r4_13);
              i3_13 = (i4_5 - i4_13);
            }
            r2_1 = (r3_1 + r3_5);
            i2_1 = (i3_1 + i3_5);
            r2_9 = (r3_1 - r3_5);
            i2_9 = (i3_1 - i3_5);
            r2_5 = (r3_9 + i3_13);
            i2_5 = (i3_9 - r3_13);
            r2_13 = (r3_9 - i3_13);
            i2_13 = (i3_9 + r3_13);
          }
          {
            REAL r3_3, i3_3;
            REAL r3_7, i3_7;
            REAL r3_11, i3_11;
            REAL r3_15, i3_15;
            {
              REAL r4_3, i4_3;
              REAL r4_11, i4_11;
              drace_read(&c_re(W[3 * l1]), omp_get_thread_num(), 1, 2024);
              wr = c_re(W[3 * l1]);
              drace_read(&c_im(W[3 * l1]), omp_get_thread_num(), 1, 2025);
              wi = c_im(W[3 * l1]);
              drace_read(&c_re(jp[3 * m]), omp_get_thread_num(), 1, 2026);
              tmpr = c_re(jp[3 * m]);
              drace_read(&c_im(jp[3 * m]), omp_get_thread_num(), 1, 2027);
              tmpi = c_im(jp[3 * m]);
              r4_3 = ((wr * tmpr) - (wi * tmpi));
              i4_3 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[11 * l1]), omp_get_thread_num(), 1, 2030);
              wr = c_re(W[11 * l1]);
              drace_read(&c_im(W[11 * l1]), omp_get_thread_num(), 1, 2031);
              wi = c_im(W[11 * l1]);
              drace_read(&c_re(jp[11 * m]), omp_get_thread_num(), 1, 2032);
              tmpr = c_re(jp[11 * m]);
              drace_read(&c_im(jp[11 * m]), omp_get_thread_num(), 1, 2033);
              tmpi = c_im(jp[11 * m]);
              r4_11 = ((wr * tmpr) - (wi * tmpi));
              i4_11 = ((wi * tmpr) + (wr * tmpi));
              r3_3 = (r4_3 + r4_11);
              i3_3 = (i4_3 + i4_11);
              r3_11 = (r4_3 - r4_11);
              i3_11 = (i4_3 - i4_11);
            }
            {
              REAL r4_7, i4_7;
              REAL r4_15, i4_15;
              drace_read(&c_re(W[7 * l1]), omp_get_thread_num(), 1, 2044);
              wr = c_re(W[7 * l1]);
              drace_read(&c_im(W[7 * l1]), omp_get_thread_num(), 1, 2045);
              wi = c_im(W[7 * l1]);
              drace_read(&c_re(jp[7 * m]), omp_get_thread_num(), 1, 2046);
              tmpr = c_re(jp[7 * m]);
              drace_read(&c_im(jp[7 * m]), omp_get_thread_num(), 1, 2047);
              tmpi = c_im(jp[7 * m]);
              r4_7 = ((wr * tmpr) - (wi * tmpi));
              i4_7 = ((wi * tmpr) + (wr * tmpi));
              drace_read(&c_re(W[15 * l1]), omp_get_thread_num(), 1, 2050);
              wr = c_re(W[15 * l1]);
              drace_read(&c_im(W[15 * l1]), omp_get_thread_num(), 1, 2051);
              wi = c_im(W[15 * l1]);
              drace_read(&c_re(jp[15 * m]), omp_get_thread_num(), 1, 2052);
              tmpr = c_re(jp[15 * m]);
              drace_read(&c_im(jp[15 * m]), omp_get_thread_num(), 1, 2053);
              tmpi = c_im(jp[15 * m]);
              r4_15 = ((wr * tmpr) - (wi * tmpi));
              i4_15 = ((wi * tmpr) + (wr * tmpi));
              r3_7 = (r4_7 + r4_15);
              i3_7 = (i4_7 + i4_15);
              r3_15 = (r4_7 - r4_15);
              i3_15 = (i4_7 - i4_15);
            }
            r2_3 = (r3_3 + r3_7);
            i2_3 = (i3_3 + i3_7);
            r2_11 = (r3_3 - r3_7);
            i2_11 = (i3_3 - i3_7);
            r2_7 = (r3_11 + i3_15);
            i2_7 = (i3_11 - r3_15);
            r2_15 = (r3_11 - i3_15);
            i2_15 = (i3_11 + r3_15);
          }
          r1_1 = (r2_1 + r2_3);
          i1_1 = (i2_1 + i2_3);
          r1_9 = (r2_1 - r2_3);
          i1_9 = (i2_1 - i2_3);
          tmpr = (0.707106781187 * (r2_7 + i2_7));
          tmpi = (0.707106781187 * (i2_7 - r2_7));
          r1_3 = (r2_5 + tmpr);
          i1_3 = (i2_5 + tmpi);
          r1_11 = (r2_5 - tmpr);
          i1_11 = (i2_5 - tmpi);
          r1_5 = (r2_9 + i2_11);
          i1_5 = (i2_9 - r2_11);
          r1_13 = (r2_9 - i2_11);
          i1_13 = (i2_9 + r2_11);
          tmpr = (0.707106781187 * (i2_15 - r2_15));
          tmpi = (0.707106781187 * (r2_15 + i2_15));
          r1_7 = (r2_13 + tmpr);
          i1_7 = (i2_13 - tmpi);
          r1_15 = (r2_13 - tmpr);
          i1_15 = (i2_13 + tmpi);
        }
        drace_write(&c_re(kp[0 * m]), omp_get_thread_num(), 1, 2091);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write(&c_im(kp[0 * m]), omp_get_thread_num(), 1, 2092);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write(&c_re(kp[8 * m]), omp_get_thread_num(), 1, 2093);
        c_re(kp[8 * m]) = (r1_0 - r1_1);
        drace_write(&c_im(kp[8 * m]), omp_get_thread_num(), 1, 2094);
        c_im(kp[8 * m]) = (i1_0 - i1_1);
        tmpr = ((0.923879532511 * r1_3) + (0.382683432365 * i1_3));
        tmpi = ((0.923879532511 * i1_3) - (0.382683432365 * r1_3));
        drace_write(&c_re(kp[1 * m]), omp_get_thread_num(), 1, 2097);
        c_re(kp[1 * m]) = (r1_2 + tmpr);
        drace_write(&c_im(kp[1 * m]), omp_get_thread_num(), 1, 2098);
        c_im(kp[1 * m]) = (i1_2 + tmpi);
        drace_write(&c_re(kp[9 * m]), omp_get_thread_num(), 1, 2099);
        c_re(kp[9 * m]) = (r1_2 - tmpr);
        drace_write(&c_im(kp[9 * m]), omp_get_thread_num(), 1, 2100);
        c_im(kp[9 * m]) = (i1_2 - tmpi);
        tmpr = (0.707106781187 * (r1_5 + i1_5));
        tmpi = (0.707106781187 * (i1_5 - r1_5));
        drace_write(&c_re(kp[2 * m]), omp_get_thread_num(), 1, 2103);
        c_re(kp[2 * m]) = (r1_4 + tmpr);
        drace_write(&c_im(kp[2 * m]), omp_get_thread_num(), 1, 2104);
        c_im(kp[2 * m]) = (i1_4 + tmpi);
        drace_write(&c_re(kp[10 * m]), omp_get_thread_num(), 1, 2105);
        c_re(kp[10 * m]) = (r1_4 - tmpr);
        drace_write(&c_im(kp[10 * m]), omp_get_thread_num(), 1, 2106);
        c_im(kp[10 * m]) = (i1_4 - tmpi);
        tmpr = ((0.382683432365 * r1_7) + (0.923879532511 * i1_7));
        tmpi = ((0.382683432365 * i1_7) - (0.923879532511 * r1_7));
        drace_write(&c_re(kp[3 * m]), omp_get_thread_num(), 1, 2109);
        c_re(kp[3 * m]) = (r1_6 + tmpr);
        drace_write(&c_im(kp[3 * m]), omp_get_thread_num(), 1, 2110);
        c_im(kp[3 * m]) = (i1_6 + tmpi);
        drace_write(&c_re(kp[11 * m]), omp_get_thread_num(), 1, 2111);
        c_re(kp[11 * m]) = (r1_6 - tmpr);
        drace_write(&c_im(kp[11 * m]), omp_get_thread_num(), 1, 2112);
        c_im(kp[11 * m]) = (i1_6 - tmpi);
        drace_write(&c_re(kp[4 * m]), omp_get_thread_num(), 1, 2113);
        c_re(kp[4 * m]) = (r1_8 + i1_9);
        drace_write(&c_im(kp[4 * m]), omp_get_thread_num(), 1, 2114);
        c_im(kp[4 * m]) = (i1_8 - r1_9);
        drace_write(&c_re(kp[12 * m]), omp_get_thread_num(), 1, 2115);
        c_re(kp[12 * m]) = (r1_8 - i1_9);
        drace_write(&c_im(kp[12 * m]), omp_get_thread_num(), 1, 2116);
        c_im(kp[12 * m]) = (i1_8 + r1_9);
        tmpr = ((0.923879532511 * i1_11) - (0.382683432365 * r1_11));
        tmpi = ((0.923879532511 * r1_11) + (0.382683432365 * i1_11));
        drace_write(&c_re(kp[5 * m]), omp_get_thread_num(), 1, 2119);
        c_re(kp[5 * m]) = (r1_10 + tmpr);
        drace_write(&c_im(kp[5 * m]), omp_get_thread_num(), 1, 2120);
        c_im(kp[5 * m]) = (i1_10 - tmpi);
        drace_write(&c_re(kp[13 * m]), omp_get_thread_num(), 1, 2121);
        c_re(kp[13 * m]) = (r1_10 - tmpr);
        drace_write(&c_im(kp[13 * m]), omp_get_thread_num(), 1, 2122);
        c_im(kp[13 * m]) = (i1_10 + tmpi);
        tmpr = (0.707106781187 * (i1_13 - r1_13));
        tmpi = (0.707106781187 * (r1_13 + i1_13));
        drace_write(&c_re(kp[6 * m]), omp_get_thread_num(), 1, 2125);
        c_re(kp[6 * m]) = (r1_12 + tmpr);
        drace_write(&c_im(kp[6 * m]), omp_get_thread_num(), 1, 2126);
        c_im(kp[6 * m]) = (i1_12 - tmpi);
        drace_write(&c_re(kp[14 * m]), omp_get_thread_num(), 1, 2127);
        c_re(kp[14 * m]) = (r1_12 - tmpr);
        drace_write(&c_im(kp[14 * m]), omp_get_thread_num(), 1, 2128);
        c_im(kp[14 * m]) = (i1_12 + tmpi);
        tmpr = ((0.382683432365 * i1_15) - (0.923879532511 * r1_15));
        tmpi = ((0.382683432365 * r1_15) + (0.923879532511 * i1_15));
        drace_write(&c_re(kp[7 * m]), omp_get_thread_num(), 1, 2131);
        c_re(kp[7 * m]) = (r1_14 + tmpr);
        drace_write(&c_im(kp[7 * m]), omp_get_thread_num(), 1, 2132);
        c_im(kp[7 * m]) = (i1_14 - tmpi);
        drace_write(&c_re(kp[15 * m]), omp_get_thread_num(), 1, 2133);
        c_re(kp[15 * m]) = (r1_14 - tmpr);
        drace_write(&c_im(kp[15 * m]), omp_get_thread_num(), 1, 2134);
        c_im(kp[15 * m]) = (i1_14 + tmpi);
      }
    }
  } else {
    int ab = (a + b) / 2;
    fft_twiddle_16_seq(a, ab, in, out, W, nW, nWdn, m);
    fft_twiddle_16_seq(ab, b, in, out, W, nW, nWdn, m);
  }
}
void fft_unshuffle_16(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 16;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2151);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2151);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 2152);
      drace_write(&jp[m], omp_get_thread_num(), 1, 2152);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2155);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2155);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 2156);
      drace_write(&jp[m], omp_get_thread_num(), 1, 2156);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2159);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2159);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 2160);
      drace_write(&jp[m], omp_get_thread_num(), 1, 2160);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2163);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2163);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 2164);
      drace_write(&jp[m], omp_get_thread_num(), 1, 2164);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2167);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2167);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 2168);
      drace_write(&jp[m], omp_get_thread_num(), 1, 2168);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2171);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2171);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 2172);
      drace_write(&jp[m], omp_get_thread_num(), 1, 2172);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2175);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2175);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 2176);
      drace_write(&jp[m], omp_get_thread_num(), 1, 2176);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2179);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2179);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 2180);
      drace_write(&jp[m], omp_get_thread_num(), 1, 2180);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_unshuffle_16(a, ab, in, out, m);
#pragma omp task untied
    fft_unshuffle_16(ab, b, in, out, m);
#pragma omp taskwait
  }
}
void fft_unshuffle_16_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 16;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 2200);
      drace_write(&jp[0], omp_get_thread_num(), 1, 2200);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 1, 2201);
      drace_write((void*)&jp[m], omp_get_thread_num(), 1, 2201);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 1, 2204);
      drace_write((void*)&jp[0], omp_get_thread_num(), 1, 2204);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 1, 2205);
      drace_write((void*)&jp[m], omp_get_thread_num(), 1, 2205);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 1, 2208);
      drace_write((void*)&jp[0], omp_get_thread_num(), 1, 2208);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 1, 2209);
      drace_write((void*)&jp[m], omp_get_thread_num(), 1, 2209);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 1, 2212);
      drace_write((void*)&jp[0], omp_get_thread_num(), 1, 2212);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 1, 2213);
      drace_write((void*)&jp[m], omp_get_thread_num(), 1, 2213);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 1, 2216);
      drace_write((void*)&jp[0], omp_get_thread_num(), 1, 2216);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 1, 2217);
      drace_write((void*)&jp[m], omp_get_thread_num(), 1, 2217);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 1, 2220);
      drace_write((void*)&jp[0], omp_get_thread_num(), 1, 2220);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 1, 2221);
      drace_write((void*)&jp[m], omp_get_thread_num(), 1, 2221);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 1, 2224);
      drace_write((void*)&jp[0], omp_get_thread_num(), 1, 2224);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 1, 2225);
      drace_write((void*)&jp[m], omp_get_thread_num(), 1, 2225);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void*)&ip[0], omp_get_thread_num(), 1, 2228);
      drace_write((void*)&jp[0], omp_get_thread_num(), 1, 2228);
      jp[0] = ip[0];
      drace_read((void*)&ip[1], omp_get_thread_num(), 1, 2229);
      drace_write((void*)&jp[m], omp_get_thread_num(), 1, 2229);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
    fft_unshuffle_16_seq(a, ab, in, out, m);
    fft_unshuffle_16_seq(ab, b, in, out, m);
  }
}
void fft_base_32(COMPLEX *in, COMPLEX *out) {
  REAL tmpr, tmpi;
  {
    REAL r1_0, i1_0;
    REAL r1_1, i1_1;
    REAL r1_2, i1_2;
    REAL r1_3, i1_3;
    REAL r1_4, i1_4;
    REAL r1_5, i1_5;
    REAL r1_6, i1_6;
    REAL r1_7, i1_7;
    REAL r1_8, i1_8;
    REAL r1_9, i1_9;
    REAL r1_10, i1_10;
    REAL r1_11, i1_11;
    REAL r1_12, i1_12;
    REAL r1_13, i1_13;
    REAL r1_14, i1_14;
    REAL r1_15, i1_15;
    REAL r1_16, i1_16;
    REAL r1_17, i1_17;
    REAL r1_18, i1_18;
    REAL r1_19, i1_19;
    REAL r1_20, i1_20;
    REAL r1_21, i1_21;
    REAL r1_22, i1_22;
    REAL r1_23, i1_23;
    REAL r1_24, i1_24;
    REAL r1_25, i1_25;
    REAL r1_26, i1_26;
    REAL r1_27, i1_27;
    REAL r1_28, i1_28;
    REAL r1_29, i1_29;
    REAL r1_30, i1_30;
    REAL r1_31, i1_31;
    {
      REAL r2_0, i2_0;
      REAL r2_2, i2_2;
      REAL r2_4, i2_4;
      REAL r2_6, i2_6;
      REAL r2_8, i2_8;
      REAL r2_10, i2_10;
      REAL r2_12, i2_12;
      REAL r2_14, i2_14;
      REAL r2_16, i2_16;
      REAL r2_18, i2_18;
      REAL r2_20, i2_20;
      REAL r2_22, i2_22;
      REAL r2_24, i2_24;
      REAL r2_26, i2_26;
      REAL r2_28, i2_28;
      REAL r2_30, i2_30;
      {
        REAL r3_0, i3_0;
        REAL r3_4, i3_4;
        REAL r3_8, i3_8;
        REAL r3_12, i3_12;
        REAL r3_16, i3_16;
        REAL r3_20, i3_20;
        REAL r3_24, i3_24;
        REAL r3_28, i3_28;
        {
          REAL r4_0, i4_0;
          REAL r4_8, i4_8;
          REAL r4_16, i4_16;
          REAL r4_24, i4_24;
          {
            REAL r5_0, i5_0;
            REAL r5_16, i5_16;
            drace_read((void*)&c_re(in[0]), omp_get_thread_num(), 1, 2307);
            r5_0 = c_re(in[0]);
            drace_read((void*)&c_im(in[0]), omp_get_thread_num(), 1, 2308);
            i5_0 = c_im(in[0]);
            drace_read((void*)&c_re(in[16]), omp_get_thread_num(), 1, 2309);
            r5_16 = c_re(in[16]);
            drace_read((void*)&c_im(in[16]), omp_get_thread_num(), 1, 2310);
            i5_16 = c_im(in[16]);
            r4_0 = (r5_0 + r5_16);
            i4_0 = (i5_0 + i5_16);
            r4_16 = (r5_0 - r5_16);
            i4_16 = (i5_0 - i5_16);
          }
          {
            REAL r5_8, i5_8;
            REAL r5_24, i5_24;
            drace_read((void*)&c_re(in[8]), omp_get_thread_num(), 1, 2319);
            r5_8 = c_re(in[8]);
            drace_read((void*)&c_im(in[8]), omp_get_thread_num(), 1, 2320);
            i5_8 = c_im(in[8]);
            drace_read((void*)&c_re(in[24]), omp_get_thread_num(), 1, 2321);
            r5_24 = c_re(in[24]);
            drace_read((void*)&c_im(in[24]), omp_get_thread_num(), 1, 2322);
            i5_24 = c_im(in[24]);
            r4_8 = (r5_8 + r5_24);
            i4_8 = (i5_8 + i5_24);
            r4_24 = (r5_8 - r5_24);
            i4_24 = (i5_8 - i5_24);
          }
          r3_0 = (r4_0 + r4_8);
          i3_0 = (i4_0 + i4_8);
          r3_16 = (r4_0 - r4_8);
          i3_16 = (i4_0 - i4_8);
          r3_8 = (r4_16 + i4_24);
          i3_8 = (i4_16 - r4_24);
          r3_24 = (r4_16 - i4_24);
          i3_24 = (i4_16 + r4_24);
        }
        {
          REAL r4_4, i4_4;
          REAL r4_12, i4_12;
          REAL r4_20, i4_20;
          REAL r4_28, i4_28;
          {
            REAL r5_4, i5_4;
            REAL r5_20, i5_20;
            drace_read((void*)&c_re(in[4]), omp_get_thread_num(), 1, 2345);
            r5_4 = c_re(in[4]);
            drace_read((void*)&c_im(in[4]), omp_get_thread_num(), 1, 2346);
            i5_4 = c_im(in[4]);
            drace_read((void*)&c_re(in[20]), omp_get_thread_num(), 1, 2347);
            r5_20 = c_re(in[20]);
            drace_read((void*)&c_im(in[20]), omp_get_thread_num(), 1, 2348);
            i5_20 = c_im(in[20]);
            r4_4 = (r5_4 + r5_20);
            i4_4 = (i5_4 + i5_20);
            r4_20 = (r5_4 - r5_20);
            i4_20 = (i5_4 - i5_20);
          }
          {
            REAL r5_12, i5_12;
            REAL r5_28, i5_28;
            drace_read((void*)&c_re(in[12]), omp_get_thread_num(), 1, 2357);
            r5_12 = c_re(in[12]);
            drace_read((void*)&c_im(in[12]), omp_get_thread_num(), 1, 2358);
            i5_12 = c_im(in[12]);
            drace_read((void*)&c_re(in[28]), omp_get_thread_num(), 1, 2359);
            r5_28 = c_re(in[28]);
            drace_read((void*)&c_im(in[28]), omp_get_thread_num(), 1, 2360);
            i5_28 = c_im(in[28]);
            r4_12 = (r5_12 + r5_28);
            i4_12 = (i5_12 + i5_28);
            r4_28 = (r5_12 - r5_28);
            i4_28 = (i5_12 - i5_28);
          }
          r3_4 = (r4_4 + r4_12);
          i3_4 = (i4_4 + i4_12);
          r3_20 = (r4_4 - r4_12);
          i3_20 = (i4_4 - i4_12);
          r3_12 = (r4_20 + i4_28);
          i3_12 = (i4_20 - r4_28);
          r3_28 = (r4_20 - i4_28);
          i3_28 = (i4_20 + r4_28);
        }
        r2_0 = (r3_0 + r3_4);
        i2_0 = (i3_0 + i3_4);
        r2_16 = (r3_0 - r3_4);
        i2_16 = (i3_0 - i3_4);
        tmpr = (0.707106781187 * (r3_12 + i3_12));
        tmpi = (0.707106781187 * (i3_12 - r3_12));
        r2_4 = (r3_8 + tmpr);
        i2_4 = (i3_8 + tmpi);
        r2_20 = (r3_8 - tmpr);
        i2_20 = (i3_8 - tmpi);
        r2_8 = (r3_16 + i3_20);
        i2_8 = (i3_16 - r3_20);
        r2_24 = (r3_16 - i3_20);
        i2_24 = (i3_16 + r3_20);
        tmpr = (0.707106781187 * (i3_28 - r3_28));
        tmpi = (0.707106781187 * (r3_28 + i3_28));
        r2_12 = (r3_24 + tmpr);
        i2_12 = (i3_24 - tmpi);
        r2_28 = (r3_24 - tmpr);
        i2_28 = (i3_24 + tmpi);
      }
      {
        REAL r3_2, i3_2;
        REAL r3_6, i3_6;
        REAL r3_10, i3_10;
        REAL r3_14, i3_14;
        REAL r3_18, i3_18;
        REAL r3_22, i3_22;
        REAL r3_26, i3_26;
        REAL r3_30, i3_30;
        {
          REAL r4_2, i4_2;
          REAL r4_10, i4_10;
          REAL r4_18, i4_18;
          REAL r4_26, i4_26;
          {
            REAL r5_2, i5_2;
            REAL r5_18, i5_18;
            drace_read((void*)&c_re(in[2]), omp_get_thread_num(), 1, 2413);
            r5_2 = c_re(in[2]);
            drace_read((void*)&c_im(in[2]), omp_get_thread_num(), 1, 2414);
            i5_2 = c_im(in[2]);
            drace_read((void*)&c_re(in[18]), omp_get_thread_num(), 1, 2415);
            r5_18 = c_re(in[18]);
            drace_read((void*)&c_im(in[18]), omp_get_thread_num(), 1, 2416);
            i5_18 = c_im(in[18]);
            r4_2 = (r5_2 + r5_18);
            i4_2 = (i5_2 + i5_18);
            r4_18 = (r5_2 - r5_18);
            i4_18 = (i5_2 - i5_18);
          }
          {
            REAL r5_10, i5_10;
            REAL r5_26, i5_26;
            drace_read((void*)&c_re(in[10]), omp_get_thread_num(), 1, 2425);
            r5_10 = c_re(in[10]);
            drace_read((void*)&c_im(in[10]), omp_get_thread_num(), 1, 2426);
            i5_10 = c_im(in[10]);
            drace_read((void*)&c_re(in[26]), omp_get_thread_num(), 1, 2427);
            r5_26 = c_re(in[26]);
            drace_read((void*)&c_im(in[26]), omp_get_thread_num(), 1, 2428);
            i5_26 = c_im(in[26]);
            r4_10 = (r5_10 + r5_26);
            i4_10 = (i5_10 + i5_26);
            r4_26 = (r5_10 - r5_26);
            i4_26 = (i5_10 - i5_26);
          }
          r3_2 = (r4_2 + r4_10);
          i3_2 = (i4_2 + i4_10);
          r3_18 = (r4_2 - r4_10);
          i3_18 = (i4_2 - i4_10);
          r3_10 = (r4_18 + i4_26);
          i3_10 = (i4_18 - r4_26);
          r3_26 = (r4_18 - i4_26);
          i3_26 = (i4_18 + r4_26);
        }
        {
          REAL r4_6, i4_6;
          REAL r4_14, i4_14;
          REAL r4_22, i4_22;
          REAL r4_30, i4_30;
          {
            REAL r5_6, i5_6;
            REAL r5_22, i5_22;
            drace_read((void*)&c_re(in[6]), omp_get_thread_num(), 1, 2451);
            r5_6 = c_re(in[6]);
            drace_read((void*)&c_im(in[6]), omp_get_thread_num(), 1, 2452);
            i5_6 = c_im(in[6]);
            drace_read((void*)&c_re(in[22]), omp_get_thread_num(), 1, 2453);
            r5_22 = c_re(in[22]);
            drace_read((void*)&c_im(in[22]), omp_get_thread_num(), 1, 2454);
            i5_22 = c_im(in[22]);
            r4_6 = (r5_6 + r5_22);
            i4_6 = (i5_6 + i5_22);
            r4_22 = (r5_6 - r5_22);
            i4_22 = (i5_6 - i5_22);
          }
          {
            REAL r5_14, i5_14;
            REAL r5_30, i5_30;
            drace_read((void*)&c_re(in[14]), omp_get_thread_num(), 1, 2463);
            r5_14 = c_re(in[14]);
            drace_read((void*)&c_im(in[14]), omp_get_thread_num(), 1, 2464);
            i5_14 = c_im(in[14]);
            drace_read((void*)&c_re(in[30]), omp_get_thread_num(), 1, 2465);
            r5_30 = c_re(in[30]);
            drace_read((void*)&c_im(in[30]), omp_get_thread_num(), 1, 2466);
            i5_30 = c_im(in[30]);
            r4_14 = (r5_14 + r5_30);
            i4_14 = (i5_14 + i5_30);
            r4_30 = (r5_14 - r5_30);
            i4_30 = (i5_14 - i5_30);
          }
          r3_6 = (r4_6 + r4_14);
          i3_6 = (i4_6 + i4_14);
          r3_22 = (r4_6 - r4_14);
          i3_22 = (i4_6 - i4_14);
          r3_14 = (r4_22 + i4_30);
          i3_14 = (i4_22 - r4_30);
          r3_30 = (r4_22 - i4_30);
          i3_30 = (i4_22 + r4_30);
        }
        r2_2 = (r3_2 + r3_6);
        i2_2 = (i3_2 + i3_6);
        r2_18 = (r3_2 - r3_6);
        i2_18 = (i3_2 - i3_6);
        tmpr = (0.707106781187 * (r3_14 + i3_14));
        tmpi = (0.707106781187 * (i3_14 - r3_14));
        r2_6 = (r3_10 + tmpr);
        i2_6 = (i3_10 + tmpi);
        r2_22 = (r3_10 - tmpr);
        i2_22 = (i3_10 - tmpi);
        r2_10 = (r3_18 + i3_22);
        i2_10 = (i3_18 - r3_22);
        r2_26 = (r3_18 - i3_22);
        i2_26 = (i3_18 + r3_22);
        tmpr = (0.707106781187 * (i3_30 - r3_30));
        tmpi = (0.707106781187 * (r3_30 + i3_30));
        r2_14 = (r3_26 + tmpr);
        i2_14 = (i3_26 - tmpi);
        r2_30 = (r3_26 - tmpr);
        i2_30 = (i3_26 + tmpi);
      }
      r1_0 = (r2_0 + r2_2);
      i1_0 = (i2_0 + i2_2);
      r1_16 = (r2_0 - r2_2);
      i1_16 = (i2_0 - i2_2);
      tmpr = ((0.923879532511 * r2_6) + (0.382683432365 * i2_6));
      tmpi = ((0.923879532511 * i2_6) - (0.382683432365 * r2_6));
      r1_2 = (r2_4 + tmpr);
      i1_2 = (i2_4 + tmpi);
      r1_18 = (r2_4 - tmpr);
      i1_18 = (i2_4 - tmpi);
      tmpr = (0.707106781187 * (r2_10 + i2_10));
      tmpi = (0.707106781187 * (i2_10 - r2_10));
      r1_4 = (r2_8 + tmpr);
      i1_4 = (i2_8 + tmpi);
      r1_20 = (r2_8 - tmpr);
      i1_20 = (i2_8 - tmpi);
      tmpr = ((0.382683432365 * r2_14) + (0.923879532511 * i2_14));
      tmpi = ((0.382683432365 * i2_14) - (0.923879532511 * r2_14));
      r1_6 = (r2_12 + tmpr);
      i1_6 = (i2_12 + tmpi);
      r1_22 = (r2_12 - tmpr);
      i1_22 = (i2_12 - tmpi);
      r1_8 = (r2_16 + i2_18);
      i1_8 = (i2_16 - r2_18);
      r1_24 = (r2_16 - i2_18);
      i1_24 = (i2_16 + r2_18);
      tmpr = ((0.923879532511 * i2_22) - (0.382683432365 * r2_22));
      tmpi = ((0.923879532511 * r2_22) + (0.382683432365 * i2_22));
      r1_10 = (r2_20 + tmpr);
      i1_10 = (i2_20 - tmpi);
      r1_26 = (r2_20 - tmpr);
      i1_26 = (i2_20 + tmpi);
      tmpr = (0.707106781187 * (i2_26 - r2_26));
      tmpi = (0.707106781187 * (r2_26 + i2_26));
      r1_12 = (r2_24 + tmpr);
      i1_12 = (i2_24 - tmpi);
      r1_28 = (r2_24 - tmpr);
      i1_28 = (i2_24 + tmpi);
      tmpr = ((0.382683432365 * i2_30) - (0.923879532511 * r2_30));
      tmpi = ((0.382683432365 * r2_30) + (0.923879532511 * i2_30));
      r1_14 = (r2_28 + tmpr);
      i1_14 = (i2_28 - tmpi);
      r1_30 = (r2_28 - tmpr);
      i1_30 = (i2_28 + tmpi);
    }
    {
      REAL r2_1, i2_1;
      REAL r2_3, i2_3;
      REAL r2_5, i2_5;
      REAL r2_7, i2_7;
      REAL r2_9, i2_9;
      REAL r2_11, i2_11;
      REAL r2_13, i2_13;
      REAL r2_15, i2_15;
      REAL r2_17, i2_17;
      REAL r2_19, i2_19;
      REAL r2_21, i2_21;
      REAL r2_23, i2_23;
      REAL r2_25, i2_25;
      REAL r2_27, i2_27;
      REAL r2_29, i2_29;
      REAL r2_31, i2_31;
      {
        REAL r3_1, i3_1;
        REAL r3_5, i3_5;
        REAL r3_9, i3_9;
        REAL r3_13, i3_13;
        REAL r3_17, i3_17;
        REAL r3_21, i3_21;
        REAL r3_25, i3_25;
        REAL r3_29, i3_29;
        {
          REAL r4_1, i4_1;
          REAL r4_9, i4_9;
          REAL r4_17, i4_17;
          REAL r4_25, i4_25;
          {
            REAL r5_1, i5_1;
            REAL r5_17, i5_17;
            drace_read(&c_re(in[1]), omp_get_thread_num(), 1, 2581);
            r5_1 = c_re(in[1]);
            drace_read(&c_im(in[1]), omp_get_thread_num(), 1, 2582);
            i5_1 = c_im(in[1]);
            drace_read(&c_re(in[17]), omp_get_thread_num(), 1, 2583);
            r5_17 = c_re(in[17]);
            drace_read(&c_im(in[17]), omp_get_thread_num(), 1, 2584);
            i5_17 = c_im(in[17]);
            r4_1 = (r5_1 + r5_17);
            i4_1 = (i5_1 + i5_17);
            r4_17 = (r5_1 - r5_17);
            i4_17 = (i5_1 - i5_17);
          }
          {
            REAL r5_9, i5_9;
            REAL r5_25, i5_25;
            drace_read(&c_re(in[9]), omp_get_thread_num(), 1, 2593);
            r5_9 = c_re(in[9]);
            drace_read(&c_im(in[9]), omp_get_thread_num(), 1, 2594);
            i5_9 = c_im(in[9]);
            drace_read(&c_re(in[25]), omp_get_thread_num(), 1, 2595);
            r5_25 = c_re(in[25]);
            drace_read(&c_im(in[25]), omp_get_thread_num(), 1, 2596);
            i5_25 = c_im(in[25]);
            r4_9 = (r5_9 + r5_25);
            i4_9 = (i5_9 + i5_25);
            r4_25 = (r5_9 - r5_25);
            i4_25 = (i5_9 - i5_25);
          }
          r3_1 = (r4_1 + r4_9);
          i3_1 = (i4_1 + i4_9);
          r3_17 = (r4_1 - r4_9);
          i3_17 = (i4_1 - i4_9);
          r3_9 = (r4_17 + i4_25);
          i3_9 = (i4_17 - r4_25);
          r3_25 = (r4_17 - i4_25);
          i3_25 = (i4_17 + r4_25);
        }
        {
          REAL r4_5, i4_5;
          REAL r4_13, i4_13;
          REAL r4_21, i4_21;
          REAL r4_29, i4_29;
          {
            REAL r5_5, i5_5;
            REAL r5_21, i5_21;
            drace_read(&c_re(in[5]), omp_get_thread_num(), 1, 2619);
            r5_5 = c_re(in[5]);
            drace_read(&c_im(in[5]), omp_get_thread_num(), 1, 2620);
            i5_5 = c_im(in[5]);
            drace_read(&c_re(in[21]), omp_get_thread_num(), 1, 2621);
            r5_21 = c_re(in[21]);
            drace_read(&c_im(in[21]), omp_get_thread_num(), 1, 2622);
            i5_21 = c_im(in[21]);
            r4_5 = (r5_5 + r5_21);
            i4_5 = (i5_5 + i5_21);
            r4_21 = (r5_5 - r5_21);
            i4_21 = (i5_5 - i5_21);
          }
          {
            REAL r5_13, i5_13;
            REAL r5_29, i5_29;
            drace_read(&c_re(in[13]), omp_get_thread_num(), 1, 2631);
            r5_13 = c_re(in[13]);
            drace_read(&c_im(in[13]), omp_get_thread_num(), 1, 2632);
            i5_13 = c_im(in[13]);
            drace_read(&c_re(in[29]), omp_get_thread_num(), 1, 2633);
            r5_29 = c_re(in[29]);
            drace_read(&c_im(in[29]), omp_get_thread_num(), 1, 2634);
            i5_29 = c_im(in[29]);
            r4_13 = (r5_13 + r5_29);
            i4_13 = (i5_13 + i5_29);
            r4_29 = (r5_13 - r5_29);
            i4_29 = (i5_13 - i5_29);
          }
          r3_5 = (r4_5 + r4_13);
          i3_5 = (i4_5 + i4_13);
          r3_21 = (r4_5 - r4_13);
          i3_21 = (i4_5 - i4_13);
          r3_13 = (r4_21 + i4_29);
          i3_13 = (i4_21 - r4_29);
          r3_29 = (r4_21 - i4_29);
          i3_29 = (i4_21 + r4_29);
        }
        r2_1 = (r3_1 + r3_5);
        i2_1 = (i3_1 + i3_5);
        r2_17 = (r3_1 - r3_5);
        i2_17 = (i3_1 - i3_5);
        tmpr = (0.707106781187 * (r3_13 + i3_13));
        tmpi = (0.707106781187 * (i3_13 - r3_13));
        r2_5 = (r3_9 + tmpr);
        i2_5 = (i3_9 + tmpi);
        r2_21 = (r3_9 - tmpr);
        i2_21 = (i3_9 - tmpi);
        r2_9 = (r3_17 + i3_21);
        i2_9 = (i3_17 - r3_21);
        r2_25 = (r3_17 - i3_21);
        i2_25 = (i3_17 + r3_21);
        tmpr = (0.707106781187 * (i3_29 - r3_29));
        tmpi = (0.707106781187 * (r3_29 + i3_29));
        r2_13 = (r3_25 + tmpr);
        i2_13 = (i3_25 - tmpi);
        r2_29 = (r3_25 - tmpr);
        i2_29 = (i3_25 + tmpi);
      }
      {
        REAL r3_3, i3_3;
        REAL r3_7, i3_7;
        REAL r3_11, i3_11;
        REAL r3_15, i3_15;
        REAL r3_19, i3_19;
        REAL r3_23, i3_23;
        REAL r3_27, i3_27;
        REAL r3_31, i3_31;
        {
          REAL r4_3, i4_3;
          REAL r4_11, i4_11;
          REAL r4_19, i4_19;
          REAL r4_27, i4_27;
          {
            REAL r5_3, i5_3;
            REAL r5_19, i5_19;
            drace_read(&c_re(in[3]), omp_get_thread_num(), 1, 2687);
            r5_3 = c_re(in[3]);
            drace_read(&c_im(in[3]), omp_get_thread_num(), 1, 2688);
            i5_3 = c_im(in[3]);
            drace_read(&c_re(in[19]), omp_get_thread_num(), 1, 2689);
            r5_19 = c_re(in[19]);
            drace_read(&c_im(in[19]), omp_get_thread_num(), 1, 2690);
            i5_19 = c_im(in[19]);
            r4_3 = (r5_3 + r5_19);
            i4_3 = (i5_3 + i5_19);
            r4_19 = (r5_3 - r5_19);
            i4_19 = (i5_3 - i5_19);
          }
          {
            REAL r5_11, i5_11;
            REAL r5_27, i5_27;
            drace_read(&c_re(in[11]), omp_get_thread_num(), 1, 2699);
            r5_11 = c_re(in[11]);
            drace_read(&c_im(in[11]), omp_get_thread_num(), 1, 2700);
            i5_11 = c_im(in[11]);
            drace_read(&c_re(in[27]), omp_get_thread_num(), 1, 2701);
            r5_27 = c_re(in[27]);
            drace_read(&c_im(in[27]), omp_get_thread_num(), 1, 2702);
            i5_27 = c_im(in[27]);
            r4_11 = (r5_11 + r5_27);
            i4_11 = (i5_11 + i5_27);
            r4_27 = (r5_11 - r5_27);
            i4_27 = (i5_11 - i5_27);
          }
          r3_3 = (r4_3 + r4_11);
          i3_3 = (i4_3 + i4_11);
          r3_19 = (r4_3 - r4_11);
          i3_19 = (i4_3 - i4_11);
          r3_11 = (r4_19 + i4_27);
          i3_11 = (i4_19 - r4_27);
          r3_27 = (r4_19 - i4_27);
          i3_27 = (i4_19 + r4_27);
        }
        {
          REAL r4_7, i4_7;
          REAL r4_15, i4_15;
          REAL r4_23, i4_23;
          REAL r4_31, i4_31;
          {
            REAL r5_7, i5_7;
            REAL r5_23, i5_23;
            drace_read(&c_re(in[7]), omp_get_thread_num(), 1, 2725);
            r5_7 = c_re(in[7]);
            drace_read(&c_im(in[7]), omp_get_thread_num(), 1, 2726);
            i5_7 = c_im(in[7]);
            drace_read(&c_re(in[23]), omp_get_thread_num(), 1, 2727);
            r5_23 = c_re(in[23]);
            drace_read(&c_im(in[23]), omp_get_thread_num(), 1, 2728);
            i5_23 = c_im(in[23]);
            r4_7 = (r5_7 + r5_23);
            i4_7 = (i5_7 + i5_23);
            r4_23 = (r5_7 - r5_23);
            i4_23 = (i5_7 - i5_23);
          }
          {
            REAL r5_15, i5_15;
            REAL r5_31, i5_31;
            drace_read(&c_re(in[15]), omp_get_thread_num(), 1, 2737);
            r5_15 = c_re(in[15]);
            drace_read(&c_im(in[15]), omp_get_thread_num(), 1, 2738);
            i5_15 = c_im(in[15]);
            drace_read(&c_re(in[31]), omp_get_thread_num(), 1, 2739);
            r5_31 = c_re(in[31]);
            drace_read(&c_im(in[31]), omp_get_thread_num(), 1, 2740);
            i5_31 = c_im(in[31]);
            r4_15 = (r5_15 + r5_31);
            i4_15 = (i5_15 + i5_31);
            r4_31 = (r5_15 - r5_31);
            i4_31 = (i5_15 - i5_31);
          }
          r3_7 = (r4_7 + r4_15);
          i3_7 = (i4_7 + i4_15);
          r3_23 = (r4_7 - r4_15);
          i3_23 = (i4_7 - i4_15);
          r3_15 = (r4_23 + i4_31);
          i3_15 = (i4_23 - r4_31);
          r3_31 = (r4_23 - i4_31);
          i3_31 = (i4_23 + r4_31);
        }
        r2_3 = (r3_3 + r3_7);
        i2_3 = (i3_3 + i3_7);
        r2_19 = (r3_3 - r3_7);
        i2_19 = (i3_3 - i3_7);
        tmpr = (0.707106781187 * (r3_15 + i3_15));
        tmpi = (0.707106781187 * (i3_15 - r3_15));
        r2_7 = (r3_11 + tmpr);
        i2_7 = (i3_11 + tmpi);
        r2_23 = (r3_11 - tmpr);
        i2_23 = (i3_11 - tmpi);
        r2_11 = (r3_19 + i3_23);
        i2_11 = (i3_19 - r3_23);
        r2_27 = (r3_19 - i3_23);
        i2_27 = (i3_19 + r3_23);
        tmpr = (0.707106781187 * (i3_31 - r3_31));
        tmpi = (0.707106781187 * (r3_31 + i3_31));
        r2_15 = (r3_27 + tmpr);
        i2_15 = (i3_27 - tmpi);
        r2_31 = (r3_27 - tmpr);
        i2_31 = (i3_27 + tmpi);
      }
      r1_1 = (r2_1 + r2_3);
      i1_1 = (i2_1 + i2_3);
      r1_17 = (r2_1 - r2_3);
      i1_17 = (i2_1 - i2_3);
      tmpr = ((0.923879532511 * r2_7) + (0.382683432365 * i2_7));
      tmpi = ((0.923879532511 * i2_7) - (0.382683432365 * r2_7));
      r1_3 = (r2_5 + tmpr);
      i1_3 = (i2_5 + tmpi);
      r1_19 = (r2_5 - tmpr);
      i1_19 = (i2_5 - tmpi);
      tmpr = (0.707106781187 * (r2_11 + i2_11));
      tmpi = (0.707106781187 * (i2_11 - r2_11));
      r1_5 = (r2_9 + tmpr);
      i1_5 = (i2_9 + tmpi);
      r1_21 = (r2_9 - tmpr);
      i1_21 = (i2_9 - tmpi);
      tmpr = ((0.382683432365 * r2_15) + (0.923879532511 * i2_15));
      tmpi = ((0.382683432365 * i2_15) - (0.923879532511 * r2_15));
      r1_7 = (r2_13 + tmpr);
      i1_7 = (i2_13 + tmpi);
      r1_23 = (r2_13 - tmpr);
      i1_23 = (i2_13 - tmpi);
      r1_9 = (r2_17 + i2_19);
      i1_9 = (i2_17 - r2_19);
      r1_25 = (r2_17 - i2_19);
      i1_25 = (i2_17 + r2_19);
      tmpr = ((0.923879532511 * i2_23) - (0.382683432365 * r2_23));
      tmpi = ((0.923879532511 * r2_23) + (0.382683432365 * i2_23));
      r1_11 = (r2_21 + tmpr);
      i1_11 = (i2_21 - tmpi);
      r1_27 = (r2_21 - tmpr);
      i1_27 = (i2_21 + tmpi);
      tmpr = (0.707106781187 * (i2_27 - r2_27));
      tmpi = (0.707106781187 * (r2_27 + i2_27));
      r1_13 = (r2_25 + tmpr);
      i1_13 = (i2_25 - tmpi);
      r1_29 = (r2_25 - tmpr);
      i1_29 = (i2_25 + tmpi);
      tmpr = ((0.382683432365 * i2_31) - (0.923879532511 * r2_31));
      tmpi = ((0.382683432365 * r2_31) + (0.923879532511 * i2_31));
      r1_15 = (r2_29 + tmpr);
      i1_15 = (i2_29 - tmpi);
      r1_31 = (r2_29 - tmpr);
      i1_31 = (i2_29 + tmpi);
    }
    drace_write(&c_re(out[0]), omp_get_thread_num(), 1, 2821);
    c_re(out[0]) = (r1_0 + r1_1);
    drace_write(&c_im(out[0]), omp_get_thread_num(), 1, 2822);
    c_im(out[0]) = (i1_0 + i1_1);
    drace_write(&c_re(out[16]), omp_get_thread_num(), 1, 2823);
    c_re(out[16]) = (r1_0 - r1_1);
    drace_write(&c_im(out[16]), omp_get_thread_num(), 1, 2824);
    c_im(out[16]) = (i1_0 - i1_1);
    tmpr = ((0.980785280403 * r1_3) + (0.195090322016 * i1_3));
    tmpi = ((0.980785280403 * i1_3) - (0.195090322016 * r1_3));
    drace_write(&c_re(out[1]), omp_get_thread_num(), 1, 2827);
    c_re(out[1]) = (r1_2 + tmpr);
    drace_write(&c_im(out[1]), omp_get_thread_num(), 1, 2828);
    c_im(out[1]) = (i1_2 + tmpi);
    drace_write(&c_re(out[17]), omp_get_thread_num(), 1, 2829);
    c_re(out[17]) = (r1_2 - tmpr);
    drace_write(&c_im(out[17]), omp_get_thread_num(), 1, 2830);
    c_im(out[17]) = (i1_2 - tmpi);
    tmpr = ((0.923879532511 * r1_5) + (0.382683432365 * i1_5));
    tmpi = ((0.923879532511 * i1_5) - (0.382683432365 * r1_5));
    drace_write(&c_re(out[2]), omp_get_thread_num(), 1, 2833);
    c_re(out[2]) = (r1_4 + tmpr);
    drace_write(&c_im(out[2]), omp_get_thread_num(), 1, 2834);
    c_im(out[2]) = (i1_4 + tmpi);
    drace_write(&c_re(out[18]), omp_get_thread_num(), 1, 2835);
    c_re(out[18]) = (r1_4 - tmpr);
    drace_write(&c_im(out[18]), omp_get_thread_num(), 1, 2836);
    c_im(out[18]) = (i1_4 - tmpi);
    tmpr = ((0.831469612303 * r1_7) + (0.55557023302 * i1_7));
    tmpi = ((0.831469612303 * i1_7) - (0.55557023302 * r1_7));
    drace_write(&c_re(out[3]), omp_get_thread_num(), 1, 2839);
    c_re(out[3]) = (r1_6 + tmpr);
    drace_write(&c_im(out[3]), omp_get_thread_num(), 1, 2840);
    c_im(out[3]) = (i1_6 + tmpi);
    drace_write(&c_re(out[19]), omp_get_thread_num(), 1, 2841);
    c_re(out[19]) = (r1_6 - tmpr);
    drace_write(&c_im(out[19]), omp_get_thread_num(), 1, 2842);
    c_im(out[19]) = (i1_6 - tmpi);
    tmpr = (0.707106781187 * (r1_9 + i1_9));
    tmpi = (0.707106781187 * (i1_9 - r1_9));
    drace_write(&c_re(out[4]), omp_get_thread_num(), 1, 2845);
    c_re(out[4]) = (r1_8 + tmpr);
    drace_write(&c_im(out[4]), omp_get_thread_num(), 1, 2846);
    c_im(out[4]) = (i1_8 + tmpi);
    drace_write(&c_re(out[20]), omp_get_thread_num(), 1, 2847);
    c_re(out[20]) = (r1_8 - tmpr);
    drace_write(&c_im(out[20]), omp_get_thread_num(), 1, 2848);
    c_im(out[20]) = (i1_8 - tmpi);
    tmpr = ((0.55557023302 * r1_11) + (0.831469612303 * i1_11));
    tmpi = ((0.55557023302 * i1_11) - (0.831469612303 * r1_11));
    drace_write(&c_re(out[5]), omp_get_thread_num(), 1, 2851);
    c_re(out[5]) = (r1_10 + tmpr);
    drace_write(&c_im(out[5]), omp_get_thread_num(), 1, 2852);
    c_im(out[5]) = (i1_10 + tmpi);
    drace_write(&c_re(out[21]), omp_get_thread_num(), 1, 2853);
    c_re(out[21]) = (r1_10 - tmpr);
    drace_write(&c_im(out[21]), omp_get_thread_num(), 1, 2854);
    c_im(out[21]) = (i1_10 - tmpi);
    tmpr = ((0.382683432365 * r1_13) + (0.923879532511 * i1_13));
    tmpi = ((0.382683432365 * i1_13) - (0.923879532511 * r1_13));
    drace_write(&c_re(out[6]), omp_get_thread_num(), 0, 2857);
    c_re(out[6]) = (r1_12 + tmpr);
    drace_write(&c_im(out[6]), omp_get_thread_num(), 0, 2858);
    c_im(out[6]) = (i1_12 + tmpi);
    drace_write(&c_re(out[22]), omp_get_thread_num(), 0, 2859);
    c_re(out[22]) = (r1_12 - tmpr);
    drace_write(&c_im(out[22]), omp_get_thread_num(), 0, 2860);
    c_im(out[22]) = (i1_12 - tmpi);
    tmpr = ((0.195090322016 * r1_15) + (0.980785280403 * i1_15));
    tmpi = ((0.195090322016 * i1_15) - (0.980785280403 * r1_15));
    drace_write(&c_re(out[7]), omp_get_thread_num(), 0, 2863);
    c_re(out[7]) = (r1_14 + tmpr);
    drace_write(&c_im(out[7]), omp_get_thread_num(), 0, 2864);
    c_im(out[7]) = (i1_14 + tmpi);
    drace_write(&c_re(out[23]), omp_get_thread_num(), 0, 2865);
    c_re(out[23]) = (r1_14 - tmpr);
    drace_write(&c_im(out[23]), omp_get_thread_num(), 0, 2866);
    c_im(out[23]) = (i1_14 - tmpi);
    drace_write(&c_re(out[8]), omp_get_thread_num(), 0, 2867);
    c_re(out[8]) = (r1_16 + i1_17);
    drace_write(&c_im(out[8]), omp_get_thread_num(), 0, 2868);
    c_im(out[8]) = (i1_16 - r1_17);
    drace_write(&c_re(out[24]), omp_get_thread_num(), 0, 2869);
    c_re(out[24]) = (r1_16 - i1_17);
    drace_write(&c_im(out[24]), omp_get_thread_num(), 0, 2870);
    c_im(out[24]) = (i1_16 + r1_17);
    tmpr = ((0.980785280403 * i1_19) - (0.195090322016 * r1_19));
    tmpi = ((0.980785280403 * r1_19) + (0.195090322016 * i1_19));
    drace_write(&c_re(out[9]), omp_get_thread_num(), 0, 2873);
    c_re(out[9]) = (r1_18 + tmpr);
    drace_write(&c_im(out[9]), omp_get_thread_num(), 0, 2874);
    c_im(out[9]) = (i1_18 - tmpi);
    drace_write(&c_re(out[25]), omp_get_thread_num(), 0, 2875);
    c_re(out[25]) = (r1_18 - tmpr);
    drace_write(&c_im(out[25]), omp_get_thread_num(), 0, 2876);
    c_im(out[25]) = (i1_18 + tmpi);
    tmpr = ((0.923879532511 * i1_21) - (0.382683432365 * r1_21));
    tmpi = ((0.923879532511 * r1_21) + (0.382683432365 * i1_21));
    drace_write(&c_re(out[10]), omp_get_thread_num(), 0, 2879);
    c_re(out[10]) = (r1_20 + tmpr);
    drace_write(&c_im(out[10]), omp_get_thread_num(), 0, 2880);
    c_im(out[10]) = (i1_20 - tmpi);
    drace_write(&c_re(out[26]), omp_get_thread_num(), 0, 2881);
    c_re(out[26]) = (r1_20 - tmpr);
    drace_write(&c_im(out[26]), omp_get_thread_num(), 0, 2882);
    c_im(out[26]) = (i1_20 + tmpi);
    tmpr = ((0.831469612303 * i1_23) - (0.55557023302 * r1_23));
    tmpi = ((0.831469612303 * r1_23) + (0.55557023302 * i1_23));
    drace_write(&c_re(out[11]), omp_get_thread_num(), 0, 2885);
    c_re(out[11]) = (r1_22 + tmpr);
    drace_write(&c_im(out[11]), omp_get_thread_num(), 0, 2886);
    c_im(out[11]) = (i1_22 - tmpi);
    drace_write(&c_re(out[27]), omp_get_thread_num(), 0, 2887);
    c_re(out[27]) = (r1_22 - tmpr);
    drace_write(&c_im(out[27]), omp_get_thread_num(), 0, 2888);
    c_im(out[27]) = (i1_22 + tmpi);
    tmpr = (0.707106781187 * (i1_25 - r1_25));
    tmpi = (0.707106781187 * (r1_25 + i1_25));
    drace_write(&c_re(out[12]), omp_get_thread_num(), 0, 2891);
    c_re(out[12]) = (r1_24 + tmpr);
    drace_write(&c_im(out[12]), omp_get_thread_num(), 0, 2892);
    c_im(out[12]) = (i1_24 - tmpi);
    drace_write(&c_re(out[28]), omp_get_thread_num(), 0, 2893);
    c_re(out[28]) = (r1_24 - tmpr);
    drace_write(&c_im(out[28]), omp_get_thread_num(), 0, 2894);
    c_im(out[28]) = (i1_24 + tmpi);
    tmpr = ((0.55557023302 * i1_27) - (0.831469612303 * r1_27));
    tmpi = ((0.55557023302 * r1_27) + (0.831469612303 * i1_27));
    drace_write(&c_re(out[13]), omp_get_thread_num(), 0, 2897);
    c_re(out[13]) = (r1_26 + tmpr);
    drace_write(&c_im(out[13]), omp_get_thread_num(), 0, 2898);
    c_im(out[13]) = (i1_26 - tmpi);
    drace_write(&c_re(out[29]), omp_get_thread_num(), 0, 2899);
    c_re(out[29]) = (r1_26 - tmpr);
    drace_write(&c_im(out[29]), omp_get_thread_num(), 0, 2900);
    c_im(out[29]) = (i1_26 + tmpi);
    tmpr = ((0.382683432365 * i1_29) - (0.923879532511 * r1_29));
    tmpi = ((0.382683432365 * r1_29) + (0.923879532511 * i1_29));
    drace_write(&c_re(out[14]), omp_get_thread_num(), 0, 2903);
    c_re(out[14]) = (r1_28 + tmpr);
    drace_write(&c_im(out[14]), omp_get_thread_num(), 0, 2904);
    c_im(out[14]) = (i1_28 - tmpi);
    drace_write(&c_re(out[30]), omp_get_thread_num(), 0, 2905);
    c_re(out[30]) = (r1_28 - tmpr);
    drace_write(&c_im(out[30]), omp_get_thread_num(), 0, 2906);
    c_im(out[30]) = (i1_28 + tmpi);
    tmpr = ((0.195090322016 * i1_31) - (0.980785280403 * r1_31));
    tmpi = ((0.195090322016 * r1_31) + (0.980785280403 * i1_31));
    drace_write(&c_re(out[15]), omp_get_thread_num(), 0, 2909);
    c_re(out[15]) = (r1_30 + tmpr);
    drace_write(&c_im(out[15]), omp_get_thread_num(), 0, 2910);
    c_im(out[15]) = (i1_30 - tmpi);
    drace_write(&c_re(out[31]), omp_get_thread_num(), 0, 2911);
    c_re(out[31]) = (r1_30 - tmpr);
    drace_write(&c_im(out[31]), omp_get_thread_num(), 0, 2912);
    c_im(out[31]) = (i1_30 + tmpi);
  }
}
void fft_twiddle_32(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W, int nW,
                    int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        REAL r1_2, i1_2;
        REAL r1_3, i1_3;
        REAL r1_4, i1_4;
        REAL r1_5, i1_5;
        REAL r1_6, i1_6;
        REAL r1_7, i1_7;
        REAL r1_8, i1_8;
        REAL r1_9, i1_9;
        REAL r1_10, i1_10;
        REAL r1_11, i1_11;
        REAL r1_12, i1_12;
        REAL r1_13, i1_13;
        REAL r1_14, i1_14;
        REAL r1_15, i1_15;
        REAL r1_16, i1_16;
        REAL r1_17, i1_17;
        REAL r1_18, i1_18;
        REAL r1_19, i1_19;
        REAL r1_20, i1_20;
        REAL r1_21, i1_21;
        REAL r1_22, i1_22;
        REAL r1_23, i1_23;
        REAL r1_24, i1_24;
        REAL r1_25, i1_25;
        REAL r1_26, i1_26;
        REAL r1_27, i1_27;
        REAL r1_28, i1_28;
        REAL r1_29, i1_29;
        REAL r1_30, i1_30;
        REAL r1_31, i1_31;
        {
          REAL r2_0, i2_0;
          REAL r2_2, i2_2;
          REAL r2_4, i2_4;
          REAL r2_6, i2_6;
          REAL r2_8, i2_8;
          REAL r2_10, i2_10;
          REAL r2_12, i2_12;
          REAL r2_14, i2_14;
          REAL r2_16, i2_16;
          REAL r2_18, i2_18;
          REAL r2_20, i2_20;
          REAL r2_22, i2_22;
          REAL r2_24, i2_24;
          REAL r2_26, i2_26;
          REAL r2_28, i2_28;
          REAL r2_30, i2_30;
          {
            REAL r3_0, i3_0;
            REAL r3_4, i3_4;
            REAL r3_8, i3_8;
            REAL r3_12, i3_12;
            REAL r3_16, i3_16;
            REAL r3_20, i3_20;
            REAL r3_24, i3_24;
            REAL r3_28, i3_28;
            {
              REAL r4_0, i4_0;
              REAL r4_8, i4_8;
              REAL r4_16, i4_16;
              REAL r4_24, i4_24;
              {
                REAL r5_0, i5_0;
                REAL r5_16, i5_16;
                drace_read(&c_re(jp[0 * m]), omp_get_thread_num(), 0, 2990);
                r5_0 = c_re(jp[0 * m]);
                drace_read(&c_im(jp[0 * m]), omp_get_thread_num(), 0, 2991);
                i5_0 = c_im(jp[0 * m]);
                drace_read(&c_re(W[16 * l1]), omp_get_thread_num(), 0, 2992);
                wr = c_re(W[16 * l1]);
                drace_read(&c_im(W[16 * l1]), omp_get_thread_num(), 0, 2993);
                wi = c_im(W[16 * l1]);
                drace_read(&c_re(jp[16 * m]), omp_get_thread_num(), 0, 2994);
                tmpr = c_re(jp[16 * m]);
                drace_read(&c_im(jp[16 * m]), omp_get_thread_num(), 0, 2995);
                tmpi = c_im(jp[16 * m]);
                r5_16 = ((wr * tmpr) - (wi * tmpi));
                i5_16 = ((wi * tmpr) + (wr * tmpi));
                r4_0 = (r5_0 + r5_16);
                i4_0 = (i5_0 + i5_16);
                r4_16 = (r5_0 - r5_16);
                i4_16 = (i5_0 - i5_16);
              }
              {
                REAL r5_8, i5_8;
                REAL r5_24, i5_24;
                drace_read(&c_re(W[8 * l1]), omp_get_thread_num(), 0, 3006);
                wr = c_re(W[8 * l1]);
                drace_read(&c_im(W[8 * l1]), omp_get_thread_num(), 0, 3007);
                wi = c_im(W[8 * l1]);
                drace_read(&c_re(jp[8 * m]), omp_get_thread_num(), 0, 3008);
                tmpr = c_re(jp[8 * m]);
                drace_read(&c_im(jp[8 * m]), omp_get_thread_num(), 0, 3009);
                tmpi = c_im(jp[8 * m]);
                r5_8 = ((wr * tmpr) - (wi * tmpi));
                i5_8 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[24 * l1]), omp_get_thread_num(), 0, 3012);
                wr = c_re(W[24 * l1]);
                drace_read(&c_im(W[24 * l1]), omp_get_thread_num(), 0, 3013);
                wi = c_im(W[24 * l1]);
                drace_read(&c_re(jp[24 * m]), omp_get_thread_num(), 0, 3014);
                tmpr = c_re(jp[24 * m]);
                drace_read(&c_im(jp[24 * m]), omp_get_thread_num(), 0, 3015);
                tmpi = c_im(jp[24 * m]);
                r5_24 = ((wr * tmpr) - (wi * tmpi));
                i5_24 = ((wi * tmpr) + (wr * tmpi));
                r4_8 = (r5_8 + r5_24);
                i4_8 = (i5_8 + i5_24);
                r4_24 = (r5_8 - r5_24);
                i4_24 = (i5_8 - i5_24);
              }
              r3_0 = (r4_0 + r4_8);
              i3_0 = (i4_0 + i4_8);
              r3_16 = (r4_0 - r4_8);
              i3_16 = (i4_0 - i4_8);
              r3_8 = (r4_16 + i4_24);
              i3_8 = (i4_16 - r4_24);
              r3_24 = (r4_16 - i4_24);
              i3_24 = (i4_16 + r4_24);
            }
            {
              REAL r4_4, i4_4;
              REAL r4_12, i4_12;
              REAL r4_20, i4_20;
              REAL r4_28, i4_28;
              {
                REAL r5_4, i5_4;
                REAL r5_20, i5_20;
                drace_read(&c_re(W[4 * l1]), omp_get_thread_num(), 0, 3040);
                wr = c_re(W[4 * l1]);
                drace_read(&c_im(W[4 * l1]), omp_get_thread_num(), 0, 3041);
                wi = c_im(W[4 * l1]);
                drace_read(&c_re(jp[4 * m]), omp_get_thread_num(), 0, 3042);
                tmpr = c_re(jp[4 * m]);
                drace_read(&c_im(jp[4 * m]), omp_get_thread_num(), 0, 3043);
                tmpi = c_im(jp[4 * m]);
                r5_4 = ((wr * tmpr) - (wi * tmpi));
                i5_4 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[20 * l1]), omp_get_thread_num(), 0, 3046);
                wr = c_re(W[20 * l1]);
                drace_read(&c_im(W[20 * l1]), omp_get_thread_num(), 0, 3047);
                wi = c_im(W[20 * l1]);
                drace_read(&c_re(jp[20 * m]), omp_get_thread_num(), 0, 3048);
                tmpr = c_re(jp[20 * m]);
                drace_read(&c_im(jp[20 * m]), omp_get_thread_num(), 0, 3049);
                tmpi = c_im(jp[20 * m]);
                r5_20 = ((wr * tmpr) - (wi * tmpi));
                i5_20 = ((wi * tmpr) + (wr * tmpi));
                r4_4 = (r5_4 + r5_20);
                i4_4 = (i5_4 + i5_20);
                r4_20 = (r5_4 - r5_20);
                i4_20 = (i5_4 - i5_20);
              }
              {
                REAL r5_12, i5_12;
                REAL r5_28, i5_28;
                drace_read(&c_re(W[12 * l1]), omp_get_thread_num(), 0, 3060);
                wr = c_re(W[12 * l1]);
                drace_read(&c_im(W[12 * l1]), omp_get_thread_num(), 0, 3061);
                wi = c_im(W[12 * l1]);
                drace_read(&c_re(jp[12 * m]), omp_get_thread_num(), 0, 3062);
                tmpr = c_re(jp[12 * m]);
                drace_read(&c_im(jp[12 * m]), omp_get_thread_num(), 0, 3063);
                tmpi = c_im(jp[12 * m]);
                r5_12 = ((wr * tmpr) - (wi * tmpi));
                i5_12 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[28 * l1]), omp_get_thread_num(), 0, 3066);
                wr = c_re(W[28 * l1]);
                drace_read(&c_im(W[28 * l1]), omp_get_thread_num(), 0, 3067);
                wi = c_im(W[28 * l1]);
                drace_read(&c_re(jp[28 * m]), omp_get_thread_num(), 0, 3068);
                tmpr = c_re(jp[28 * m]);
                drace_read(&c_im(jp[28 * m]), omp_get_thread_num(), 0, 3069);
                tmpi = c_im(jp[28 * m]);
                r5_28 = ((wr * tmpr) - (wi * tmpi));
                i5_28 = ((wi * tmpr) + (wr * tmpi));
                r4_12 = (r5_12 + r5_28);
                i4_12 = (i5_12 + i5_28);
                r4_28 = (r5_12 - r5_28);
                i4_28 = (i5_12 - i5_28);
              }
              r3_4 = (r4_4 + r4_12);
              i3_4 = (i4_4 + i4_12);
              r3_20 = (r4_4 - r4_12);
              i3_20 = (i4_4 - i4_12);
              r3_12 = (r4_20 + i4_28);
              i3_12 = (i4_20 - r4_28);
              r3_28 = (r4_20 - i4_28);
              i3_28 = (i4_20 + r4_28);
            }
            r2_0 = (r3_0 + r3_4);
            i2_0 = (i3_0 + i3_4);
            r2_16 = (r3_0 - r3_4);
            i2_16 = (i3_0 - i3_4);
            tmpr = (0.707106781187 * (r3_12 + i3_12));
            tmpi = (0.707106781187 * (i3_12 - r3_12));
            r2_4 = (r3_8 + tmpr);
            i2_4 = (i3_8 + tmpi);
            r2_20 = (r3_8 - tmpr);
            i2_20 = (i3_8 - tmpi);
            r2_8 = (r3_16 + i3_20);
            i2_8 = (i3_16 - r3_20);
            r2_24 = (r3_16 - i3_20);
            i2_24 = (i3_16 + r3_20);
            tmpr = (0.707106781187 * (i3_28 - r3_28));
            tmpi = (0.707106781187 * (r3_28 + i3_28));
            r2_12 = (r3_24 + tmpr);
            i2_12 = (i3_24 - tmpi);
            r2_28 = (r3_24 - tmpr);
            i2_28 = (i3_24 + tmpi);
          }
          {
            REAL r3_2, i3_2;
            REAL r3_6, i3_6;
            REAL r3_10, i3_10;
            REAL r3_14, i3_14;
            REAL r3_18, i3_18;
            REAL r3_22, i3_22;
            REAL r3_26, i3_26;
            REAL r3_30, i3_30;
            {
              REAL r4_2, i4_2;
              REAL r4_10, i4_10;
              REAL r4_18, i4_18;
              REAL r4_26, i4_26;
              {
                REAL r5_2, i5_2;
                REAL r5_18, i5_18;
                drace_read(&c_re(W[2 * l1]), omp_get_thread_num(), 0, 3124);
                wr = c_re(W[2 * l1]);
                drace_read(&c_im(W[2 * l1]), omp_get_thread_num(), 0, 3125);
                wi = c_im(W[2 * l1]);
                drace_read(&c_re(jp[2 * m]), omp_get_thread_num(), 0, 3126);
                tmpr = c_re(jp[2 * m]);
                drace_read(&c_im(jp[2 * m]), omp_get_thread_num(), 0, 3127);
                tmpi = c_im(jp[2 * m]);
                r5_2 = ((wr * tmpr) - (wi * tmpi));
                i5_2 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[18 * l1]), omp_get_thread_num(), 0, 3130);
                wr = c_re(W[18 * l1]);
                drace_read(&c_im(W[18 * l1]), omp_get_thread_num(), 0, 3131);
                wi = c_im(W[18 * l1]);
                drace_read(&c_re(jp[18 * m]), omp_get_thread_num(), 0, 3132);
                tmpr = c_re(jp[18 * m]);
                drace_read(&c_im(jp[18 * m]), omp_get_thread_num(), 0, 3133);
                tmpi = c_im(jp[18 * m]);
                r5_18 = ((wr * tmpr) - (wi * tmpi));
                i5_18 = ((wi * tmpr) + (wr * tmpi));
                r4_2 = (r5_2 + r5_18);
                i4_2 = (i5_2 + i5_18);
                r4_18 = (r5_2 - r5_18);
                i4_18 = (i5_2 - i5_18);
              }
              {
                REAL r5_10, i5_10;
                REAL r5_26, i5_26;
                drace_read(&c_re(W[10 * l1]), omp_get_thread_num(), 0, 3144);
                wr = c_re(W[10 * l1]);
                drace_read(&c_im(W[10 * l1]), omp_get_thread_num(), 0, 3145);
                wi = c_im(W[10 * l1]);
                drace_read(&c_re(jp[10 * m]), omp_get_thread_num(), 0, 3146);
                tmpr = c_re(jp[10 * m]);
                drace_read(&c_im(jp[10 * m]), omp_get_thread_num(), 0, 3147);
                tmpi = c_im(jp[10 * m]);
                r5_10 = ((wr * tmpr) - (wi * tmpi));
                i5_10 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[26 * l1]), omp_get_thread_num(), 0, 3150);
                wr = c_re(W[26 * l1]);
                drace_read(&c_im(W[26 * l1]), omp_get_thread_num(), 0, 3151);
                wi = c_im(W[26 * l1]);
                drace_read(&c_re(jp[26 * m]), omp_get_thread_num(), 0, 3152);
                tmpr = c_re(jp[26 * m]);
                drace_read(&c_im(jp[26 * m]), omp_get_thread_num(), 0, 3153);
                tmpi = c_im(jp[26 * m]);
                r5_26 = ((wr * tmpr) - (wi * tmpi));
                i5_26 = ((wi * tmpr) + (wr * tmpi));
                r4_10 = (r5_10 + r5_26);
                i4_10 = (i5_10 + i5_26);
                r4_26 = (r5_10 - r5_26);
                i4_26 = (i5_10 - i5_26);
              }
              r3_2 = (r4_2 + r4_10);
              i3_2 = (i4_2 + i4_10);
              r3_18 = (r4_2 - r4_10);
              i3_18 = (i4_2 - i4_10);
              r3_10 = (r4_18 + i4_26);
              i3_10 = (i4_18 - r4_26);
              r3_26 = (r4_18 - i4_26);
              i3_26 = (i4_18 + r4_26);
            }
            {
              REAL r4_6, i4_6;
              REAL r4_14, i4_14;
              REAL r4_22, i4_22;
              REAL r4_30, i4_30;
              {
                REAL r5_6, i5_6;
                REAL r5_22, i5_22;
                drace_read(&c_re(W[6 * l1]), omp_get_thread_num(), 0, 3178);
                wr = c_re(W[6 * l1]);
                drace_read(&c_im(W[6 * l1]), omp_get_thread_num(), 0, 3179);
                wi = c_im(W[6 * l1]);
                drace_read(&c_re(jp[6 * m]), omp_get_thread_num(), 0, 3180);
                tmpr = c_re(jp[6 * m]);
                drace_read(&c_im(jp[6 * m]), omp_get_thread_num(), 0, 3181);
                tmpi = c_im(jp[6 * m]);
                r5_6 = ((wr * tmpr) - (wi * tmpi));
                i5_6 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[22 * l1]), omp_get_thread_num(), 0, 3184);
                wr = c_re(W[22 * l1]);
                drace_read(&c_im(W[22 * l1]), omp_get_thread_num(), 0, 3185);
                wi = c_im(W[22 * l1]);
                drace_read(&c_re(jp[22 * m]), omp_get_thread_num(), 0, 3186);
                tmpr = c_re(jp[22 * m]);
                drace_read(&c_im(jp[22 * m]), omp_get_thread_num(), 0, 3187);
                tmpi = c_im(jp[22 * m]);
                r5_22 = ((wr * tmpr) - (wi * tmpi));
                i5_22 = ((wi * tmpr) + (wr * tmpi));
                r4_6 = (r5_6 + r5_22);
                i4_6 = (i5_6 + i5_22);
                r4_22 = (r5_6 - r5_22);
                i4_22 = (i5_6 - i5_22);
              }
              {
                REAL r5_14, i5_14;
                REAL r5_30, i5_30;
                drace_read(&c_re(W[14 * l1]), omp_get_thread_num(), 0, 3198);
                wr = c_re(W[14 * l1]);
                drace_read(&c_im(W[14 * l1]), omp_get_thread_num(), 0, 3199);
                wi = c_im(W[14 * l1]);
                drace_read(&c_re(jp[14 * m]), omp_get_thread_num(), 0, 3200);
                tmpr = c_re(jp[14 * m]);
                drace_read(&c_im(jp[14 * m]), omp_get_thread_num(), 0, 3201);
                tmpi = c_im(jp[14 * m]);
                r5_14 = ((wr * tmpr) - (wi * tmpi));
                i5_14 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[30 * l1]), omp_get_thread_num(), 0, 3204);
                wr = c_re(W[30 * l1]);
                drace_read(&c_im(W[30 * l1]), omp_get_thread_num(), 0, 3205);
                wi = c_im(W[30 * l1]);
                drace_read(&c_re(jp[30 * m]), omp_get_thread_num(), 0, 3206);
                tmpr = c_re(jp[30 * m]);
                drace_read(&c_im(jp[30 * m]), omp_get_thread_num(), 0, 3207);
                tmpi = c_im(jp[30 * m]);
                r5_30 = ((wr * tmpr) - (wi * tmpi));
                i5_30 = ((wi * tmpr) + (wr * tmpi));
                r4_14 = (r5_14 + r5_30);
                i4_14 = (i5_14 + i5_30);
                r4_30 = (r5_14 - r5_30);
                i4_30 = (i5_14 - i5_30);
              }
              r3_6 = (r4_6 + r4_14);
              i3_6 = (i4_6 + i4_14);
              r3_22 = (r4_6 - r4_14);
              i3_22 = (i4_6 - i4_14);
              r3_14 = (r4_22 + i4_30);
              i3_14 = (i4_22 - r4_30);
              r3_30 = (r4_22 - i4_30);
              i3_30 = (i4_22 + r4_30);
            }
            r2_2 = (r3_2 + r3_6);
            i2_2 = (i3_2 + i3_6);
            r2_18 = (r3_2 - r3_6);
            i2_18 = (i3_2 - i3_6);
            tmpr = (0.707106781187 * (r3_14 + i3_14));
            tmpi = (0.707106781187 * (i3_14 - r3_14));
            r2_6 = (r3_10 + tmpr);
            i2_6 = (i3_10 + tmpi);
            r2_22 = (r3_10 - tmpr);
            i2_22 = (i3_10 - tmpi);
            r2_10 = (r3_18 + i3_22);
            i2_10 = (i3_18 - r3_22);
            r2_26 = (r3_18 - i3_22);
            i2_26 = (i3_18 + r3_22);
            tmpr = (0.707106781187 * (i3_30 - r3_30));
            tmpi = (0.707106781187 * (r3_30 + i3_30));
            r2_14 = (r3_26 + tmpr);
            i2_14 = (i3_26 - tmpi);
            r2_30 = (r3_26 - tmpr);
            i2_30 = (i3_26 + tmpi);
          }
          r1_0 = (r2_0 + r2_2);
          i1_0 = (i2_0 + i2_2);
          r1_16 = (r2_0 - r2_2);
          i1_16 = (i2_0 - i2_2);
          tmpr = ((0.923879532511 * r2_6) + (0.382683432365 * i2_6));
          tmpi = ((0.923879532511 * i2_6) - (0.382683432365 * r2_6));
          r1_2 = (r2_4 + tmpr);
          i1_2 = (i2_4 + tmpi);
          r1_18 = (r2_4 - tmpr);
          i1_18 = (i2_4 - tmpi);
          tmpr = (0.707106781187 * (r2_10 + i2_10));
          tmpi = (0.707106781187 * (i2_10 - r2_10));
          r1_4 = (r2_8 + tmpr);
          i1_4 = (i2_8 + tmpi);
          r1_20 = (r2_8 - tmpr);
          i1_20 = (i2_8 - tmpi);
          tmpr = ((0.382683432365 * r2_14) + (0.923879532511 * i2_14));
          tmpi = ((0.382683432365 * i2_14) - (0.923879532511 * r2_14));
          r1_6 = (r2_12 + tmpr);
          i1_6 = (i2_12 + tmpi);
          r1_22 = (r2_12 - tmpr);
          i1_22 = (i2_12 - tmpi);
          r1_8 = (r2_16 + i2_18);
          i1_8 = (i2_16 - r2_18);
          r1_24 = (r2_16 - i2_18);
          i1_24 = (i2_16 + r2_18);
          tmpr = ((0.923879532511 * i2_22) - (0.382683432365 * r2_22));
          tmpi = ((0.923879532511 * r2_22) + (0.382683432365 * i2_22));
          r1_10 = (r2_20 + tmpr);
          i1_10 = (i2_20 - tmpi);
          r1_26 = (r2_20 - tmpr);
          i1_26 = (i2_20 + tmpi);
          tmpr = (0.707106781187 * (i2_26 - r2_26));
          tmpi = (0.707106781187 * (r2_26 + i2_26));
          r1_12 = (r2_24 + tmpr);
          i1_12 = (i2_24 - tmpi);
          r1_28 = (r2_24 - tmpr);
          i1_28 = (i2_24 + tmpi);
          tmpr = ((0.382683432365 * i2_30) - (0.923879532511 * r2_30));
          tmpi = ((0.382683432365 * r2_30) + (0.923879532511 * i2_30));
          r1_14 = (r2_28 + tmpr);
          i1_14 = (i2_28 - tmpi);
          r1_30 = (r2_28 - tmpr);
          i1_30 = (i2_28 + tmpi);
        }
        {
          REAL r2_1, i2_1;
          REAL r2_3, i2_3;
          REAL r2_5, i2_5;
          REAL r2_7, i2_7;
          REAL r2_9, i2_9;
          REAL r2_11, i2_11;
          REAL r2_13, i2_13;
          REAL r2_15, i2_15;
          REAL r2_17, i2_17;
          REAL r2_19, i2_19;
          REAL r2_21, i2_21;
          REAL r2_23, i2_23;
          REAL r2_25, i2_25;
          REAL r2_27, i2_27;
          REAL r2_29, i2_29;
          REAL r2_31, i2_31;
          {
            REAL r3_1, i3_1;
            REAL r3_5, i3_5;
            REAL r3_9, i3_9;
            REAL r3_13, i3_13;
            REAL r3_17, i3_17;
            REAL r3_21, i3_21;
            REAL r3_25, i3_25;
            REAL r3_29, i3_29;
            {
              REAL r4_1, i4_1;
              REAL r4_9, i4_9;
              REAL r4_17, i4_17;
              REAL r4_25, i4_25;
              {
                REAL r5_1, i5_1;
                REAL r5_17, i5_17;
                drace_read(&c_re(W[1 * l1]), omp_get_thread_num(), 1, 3324);
                wr = c_re(W[1 * l1]);
                drace_read(&c_im(W[1 * l1]), omp_get_thread_num(), 1, 3325);
                wi = c_im(W[1 * l1]);
                drace_read(&c_re(jp[1 * m]), omp_get_thread_num(), 1, 3326);
                tmpr = c_re(jp[1 * m]);
                drace_read(&c_im(jp[1 * m]), omp_get_thread_num(), 1, 3327);
                tmpi = c_im(jp[1 * m]);
                r5_1 = ((wr * tmpr) - (wi * tmpi));
                i5_1 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[17 * l1]), omp_get_thread_num(), 1, 3330);
                wr = c_re(W[17 * l1]);
                drace_read(&c_im(W[17 * l1]), omp_get_thread_num(), 1, 3331);
                wi = c_im(W[17 * l1]);
                drace_read(&c_re(jp[17 * m]), omp_get_thread_num(), 1, 3332);
                tmpr = c_re(jp[17 * m]);
                drace_read(&c_im(jp[17 * m]), omp_get_thread_num(), 1, 3333);
                tmpi = c_im(jp[17 * m]);
                r5_17 = ((wr * tmpr) - (wi * tmpi));
                i5_17 = ((wi * tmpr) + (wr * tmpi));
                r4_1 = (r5_1 + r5_17);
                i4_1 = (i5_1 + i5_17);
                r4_17 = (r5_1 - r5_17);
                i4_17 = (i5_1 - i5_17);
              }
              {
                REAL r5_9, i5_9;
                REAL r5_25, i5_25;
                drace_read(&c_re(W[9 * l1]), omp_get_thread_num(), 1, 3344);
                wr = c_re(W[9 * l1]);
                drace_read(&c_im(W[9 * l1]), omp_get_thread_num(), 1, 3345);
                wi = c_im(W[9 * l1]);
                drace_read(&c_re(jp[9 * m]), omp_get_thread_num(), 1, 3346);
                tmpr = c_re(jp[9 * m]);
                drace_read(&c_im(jp[9 * m]), omp_get_thread_num(), 1, 3347);
                tmpi = c_im(jp[9 * m]);
                r5_9 = ((wr * tmpr) - (wi * tmpi));
                i5_9 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[25 * l1]), omp_get_thread_num(), 1, 3350);
                wr = c_re(W[25 * l1]);
                drace_read(&c_im(W[25 * l1]), omp_get_thread_num(), 1, 3351);
                wi = c_im(W[25 * l1]);
                drace_read(&c_re(jp[25 * m]), omp_get_thread_num(), 1, 3352);
                tmpr = c_re(jp[25 * m]);
                drace_read(&c_im(jp[25 * m]), omp_get_thread_num(), 1, 3353);
                tmpi = c_im(jp[25 * m]);
                r5_25 = ((wr * tmpr) - (wi * tmpi));
                i5_25 = ((wi * tmpr) + (wr * tmpi));
                r4_9 = (r5_9 + r5_25);
                i4_9 = (i5_9 + i5_25);
                r4_25 = (r5_9 - r5_25);
                i4_25 = (i5_9 - i5_25);
              }
              r3_1 = (r4_1 + r4_9);
              i3_1 = (i4_1 + i4_9);
              r3_17 = (r4_1 - r4_9);
              i3_17 = (i4_1 - i4_9);
              r3_9 = (r4_17 + i4_25);
              i3_9 = (i4_17 - r4_25);
              r3_25 = (r4_17 - i4_25);
              i3_25 = (i4_17 + r4_25);
            }
            {
              REAL r4_5, i4_5;
              REAL r4_13, i4_13;
              REAL r4_21, i4_21;
              REAL r4_29, i4_29;
              {
                REAL r5_5, i5_5;
                REAL r5_21, i5_21;
                drace_read(&c_re(W[5 * l1]), omp_get_thread_num(), 1, 3378);
                wr = c_re(W[5 * l1]);
                drace_read(&c_im(W[5 * l1]), omp_get_thread_num(), 1, 3379);
                wi = c_im(W[5 * l1]);
                drace_read(&c_re(jp[5 * m]), omp_get_thread_num(), 1, 3380);
                tmpr = c_re(jp[5 * m]);
                drace_read(&c_im(jp[5 * m]), omp_get_thread_num(), 1, 3381);
                tmpi = c_im(jp[5 * m]);
                r5_5 = ((wr * tmpr) - (wi * tmpi));
                i5_5 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[21 * l1]), omp_get_thread_num(), 1, 3384);
                wr = c_re(W[21 * l1]);
                drace_read(&c_im(W[21 * l1]), omp_get_thread_num(), 1, 3385);
                wi = c_im(W[21 * l1]);
                drace_read(&c_re(jp[21 * m]), omp_get_thread_num(), 1, 3386);
                tmpr = c_re(jp[21 * m]);
                drace_read(&c_im(jp[21 * m]), omp_get_thread_num(), 1, 3387);
                tmpi = c_im(jp[21 * m]);
                r5_21 = ((wr * tmpr) - (wi * tmpi));
                i5_21 = ((wi * tmpr) + (wr * tmpi));
                r4_5 = (r5_5 + r5_21);
                i4_5 = (i5_5 + i5_21);
                r4_21 = (r5_5 - r5_21);
                i4_21 = (i5_5 - i5_21);
              }
              {
                REAL r5_13, i5_13;
                REAL r5_29, i5_29;
                drace_read(&c_re(W[13 * l1]), omp_get_thread_num(), 1, 3398);
                wr = c_re(W[13 * l1]);
                drace_read(&c_im(W[13 * l1]), omp_get_thread_num(), 1, 3399);
                wi = c_im(W[13 * l1]);
                drace_read(&c_re(jp[13 * m]), omp_get_thread_num(), 1, 3400);
                tmpr = c_re(jp[13 * m]);
                drace_read(&c_im(jp[13 * m]), omp_get_thread_num(), 1, 3401);
                tmpi = c_im(jp[13 * m]);
                r5_13 = ((wr * tmpr) - (wi * tmpi));
                i5_13 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[29 * l1]), omp_get_thread_num(), 1, 3404);
                wr = c_re(W[29 * l1]);
                drace_read(&c_im(W[29 * l1]), omp_get_thread_num(), 1, 3405);
                wi = c_im(W[29 * l1]);
                drace_read(&c_re(jp[29 * m]), omp_get_thread_num(), 1, 3406);
                tmpr = c_re(jp[29 * m]);
                drace_read(&c_im(jp[29 * m]), omp_get_thread_num(), 1, 3407);
                tmpi = c_im(jp[29 * m]);
                r5_29 = ((wr * tmpr) - (wi * tmpi));
                i5_29 = ((wi * tmpr) + (wr * tmpi));
                r4_13 = (r5_13 + r5_29);
                i4_13 = (i5_13 + i5_29);
                r4_29 = (r5_13 - r5_29);
                i4_29 = (i5_13 - i5_29);
              }
              r3_5 = (r4_5 + r4_13);
              i3_5 = (i4_5 + i4_13);
              r3_21 = (r4_5 - r4_13);
              i3_21 = (i4_5 - i4_13);
              r3_13 = (r4_21 + i4_29);
              i3_13 = (i4_21 - r4_29);
              r3_29 = (r4_21 - i4_29);
              i3_29 = (i4_21 + r4_29);
            }
            r2_1 = (r3_1 + r3_5);
            i2_1 = (i3_1 + i3_5);
            r2_17 = (r3_1 - r3_5);
            i2_17 = (i3_1 - i3_5);
            tmpr = (0.707106781187 * (r3_13 + i3_13));
            tmpi = (0.707106781187 * (i3_13 - r3_13));
            r2_5 = (r3_9 + tmpr);
            i2_5 = (i3_9 + tmpi);
            r2_21 = (r3_9 - tmpr);
            i2_21 = (i3_9 - tmpi);
            r2_9 = (r3_17 + i3_21);
            i2_9 = (i3_17 - r3_21);
            r2_25 = (r3_17 - i3_21);
            i2_25 = (i3_17 + r3_21);
            tmpr = (0.707106781187 * (i3_29 - r3_29));
            tmpi = (0.707106781187 * (r3_29 + i3_29));
            r2_13 = (r3_25 + tmpr);
            i2_13 = (i3_25 - tmpi);
            r2_29 = (r3_25 - tmpr);
            i2_29 = (i3_25 + tmpi);
          }
          {
            REAL r3_3, i3_3;
            REAL r3_7, i3_7;
            REAL r3_11, i3_11;
            REAL r3_15, i3_15;
            REAL r3_19, i3_19;
            REAL r3_23, i3_23;
            REAL r3_27, i3_27;
            REAL r3_31, i3_31;
            {
              REAL r4_3, i4_3;
              REAL r4_11, i4_11;
              REAL r4_19, i4_19;
              REAL r4_27, i4_27;
              {
                REAL r5_3, i5_3;
                REAL r5_19, i5_19;
                drace_read(&c_re(W[3 * l1]), omp_get_thread_num(), 1, 3462);
                wr = c_re(W[3 * l1]);
                drace_read(&c_im(W[3 * l1]), omp_get_thread_num(), 1, 3463);
                wi = c_im(W[3 * l1]);
                drace_read(&c_re(jp[3 * m]), omp_get_thread_num(), 1, 3464);
                tmpr = c_re(jp[3 * m]);
                drace_read(&c_im(jp[3 * m]), omp_get_thread_num(), 1, 3465);
                tmpi = c_im(jp[3 * m]);
                r5_3 = ((wr * tmpr) - (wi * tmpi));
                i5_3 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[19 * l1]), omp_get_thread_num(), 1, 3468);
                wr = c_re(W[19 * l1]);
                drace_read(&c_im(W[19 * l1]), omp_get_thread_num(), 1, 3469);
                wi = c_im(W[19 * l1]);
                drace_read(&c_re(jp[19 * m]), omp_get_thread_num(), 1, 3470);
                tmpr = c_re(jp[19 * m]);
                drace_read(&c_im(jp[19 * m]), omp_get_thread_num(), 1, 3471);
                tmpi = c_im(jp[19 * m]);
                r5_19 = ((wr * tmpr) - (wi * tmpi));
                i5_19 = ((wi * tmpr) + (wr * tmpi));
                r4_3 = (r5_3 + r5_19);
                i4_3 = (i5_3 + i5_19);
                r4_19 = (r5_3 - r5_19);
                i4_19 = (i5_3 - i5_19);
              }
              {
                REAL r5_11, i5_11;
                REAL r5_27, i5_27;
                drace_read(&c_re(W[11 * l1]), omp_get_thread_num(), 1, 3482);
                wr = c_re(W[11 * l1]);
                drace_read(&c_im(W[11 * l1]), omp_get_thread_num(), 1, 3483);
                wi = c_im(W[11 * l1]);
                drace_read(&c_re(jp[11 * m]), omp_get_thread_num(), 1, 3484);
                tmpr = c_re(jp[11 * m]);
                drace_read(&c_im(jp[11 * m]), omp_get_thread_num(), 1, 3485);
                tmpi = c_im(jp[11 * m]);
                r5_11 = ((wr * tmpr) - (wi * tmpi));
                i5_11 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[27 * l1]), omp_get_thread_num(), 1, 3488);
                wr = c_re(W[27 * l1]);
                drace_read(&c_im(W[27 * l1]), omp_get_thread_num(), 1, 3489);
                wi = c_im(W[27 * l1]);
                drace_read(&c_re(jp[27 * m]), omp_get_thread_num(), 1, 3490);
                tmpr = c_re(jp[27 * m]);
                drace_read(&c_im(jp[27 * m]), omp_get_thread_num(), 1, 3491);
                tmpi = c_im(jp[27 * m]);
                r5_27 = ((wr * tmpr) - (wi * tmpi));
                i5_27 = ((wi * tmpr) + (wr * tmpi));
                r4_11 = (r5_11 + r5_27);
                i4_11 = (i5_11 + i5_27);
                r4_27 = (r5_11 - r5_27);
                i4_27 = (i5_11 - i5_27);
              }
              r3_3 = (r4_3 + r4_11);
              i3_3 = (i4_3 + i4_11);
              r3_19 = (r4_3 - r4_11);
              i3_19 = (i4_3 - i4_11);
              r3_11 = (r4_19 + i4_27);
              i3_11 = (i4_19 - r4_27);
              r3_27 = (r4_19 - i4_27);
              i3_27 = (i4_19 + r4_27);
            }
            {
              REAL r4_7, i4_7;
              REAL r4_15, i4_15;
              REAL r4_23, i4_23;
              REAL r4_31, i4_31;
              {
                REAL r5_7, i5_7;
                REAL r5_23, i5_23;
                drace_read(&c_re(W[7 * l1]), omp_get_thread_num(), 1, 3516);
                wr = c_re(W[7 * l1]);
                drace_read(&c_im(W[7 * l1]), omp_get_thread_num(), 1, 3517);
                wi = c_im(W[7 * l1]);
                drace_read(&c_re(jp[7 * m]), omp_get_thread_num(), 1, 3518);
                tmpr = c_re(jp[7 * m]);
                drace_read(&c_im(jp[7 * m]), omp_get_thread_num(), 1, 3519);
                tmpi = c_im(jp[7 * m]);
                r5_7 = ((wr * tmpr) - (wi * tmpi));
                i5_7 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[23 * l1]), omp_get_thread_num(), 1, 3522);
                wr = c_re(W[23 * l1]);
                drace_read(&c_im(W[23 * l1]), omp_get_thread_num(), 1, 3523);
                wi = c_im(W[23 * l1]);
                drace_read(&c_re(jp[23 * m]), omp_get_thread_num(), 1, 3524);
                tmpr = c_re(jp[23 * m]);
                drace_read(&c_im(jp[23 * m]), omp_get_thread_num(), 1, 3525);
                tmpi = c_im(jp[23 * m]);
                r5_23 = ((wr * tmpr) - (wi * tmpi));
                i5_23 = ((wi * tmpr) + (wr * tmpi));
                r4_7 = (r5_7 + r5_23);
                i4_7 = (i5_7 + i5_23);
                r4_23 = (r5_7 - r5_23);
                i4_23 = (i5_7 - i5_23);
              }
              {
                REAL r5_15, i5_15;
                REAL r5_31, i5_31;
                drace_read(&c_re(W[15 * l1]), omp_get_thread_num(), 1, 3536);
                wr = c_re(W[15 * l1]);
                drace_read(&c_im(W[15 * l1]), omp_get_thread_num(), 1, 3537);
                wi = c_im(W[15 * l1]);
                drace_read(&c_re(jp[15 * m]), omp_get_thread_num(), 1, 3538);
                tmpr = c_re(jp[15 * m]);
                drace_read(&c_im(jp[15 * m]), omp_get_thread_num(), 1, 3539);
                tmpi = c_im(jp[15 * m]);
                r5_15 = ((wr * tmpr) - (wi * tmpi));
                i5_15 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[31 * l1]), omp_get_thread_num(), 1, 3542);
                wr = c_re(W[31 * l1]);
                drace_read(&c_im(W[31 * l1]), omp_get_thread_num(), 1, 3543);
                wi = c_im(W[31 * l1]);
                drace_read(&c_re(jp[31 * m]), omp_get_thread_num(), 1, 3544);
                tmpr = c_re(jp[31 * m]);
                drace_read(&c_im(jp[31 * m]), omp_get_thread_num(), 1, 3545);
                tmpi = c_im(jp[31 * m]);
                r5_31 = ((wr * tmpr) - (wi * tmpi));
                i5_31 = ((wi * tmpr) + (wr * tmpi));
                r4_15 = (r5_15 + r5_31);
                i4_15 = (i5_15 + i5_31);
                r4_31 = (r5_15 - r5_31);
                i4_31 = (i5_15 - i5_31);
              }
              r3_7 = (r4_7 + r4_15);
              i3_7 = (i4_7 + i4_15);
              r3_23 = (r4_7 - r4_15);
              i3_23 = (i4_7 - i4_15);
              r3_15 = (r4_23 + i4_31);
              i3_15 = (i4_23 - r4_31);
              r3_31 = (r4_23 - i4_31);
              i3_31 = (i4_23 + r4_31);
            }
            r2_3 = (r3_3 + r3_7);
            i2_3 = (i3_3 + i3_7);
            r2_19 = (r3_3 - r3_7);
            i2_19 = (i3_3 - i3_7);
            tmpr = (0.707106781187 * (r3_15 + i3_15));
            tmpi = (0.707106781187 * (i3_15 - r3_15));
            r2_7 = (r3_11 + tmpr);
            i2_7 = (i3_11 + tmpi);
            r2_23 = (r3_11 - tmpr);
            i2_23 = (i3_11 - tmpi);
            r2_11 = (r3_19 + i3_23);
            i2_11 = (i3_19 - r3_23);
            r2_27 = (r3_19 - i3_23);
            i2_27 = (i3_19 + r3_23);
            tmpr = (0.707106781187 * (i3_31 - r3_31));
            tmpi = (0.707106781187 * (r3_31 + i3_31));
            r2_15 = (r3_27 + tmpr);
            i2_15 = (i3_27 - tmpi);
            r2_31 = (r3_27 - tmpr);
            i2_31 = (i3_27 + tmpi);
          }
          r1_1 = (r2_1 + r2_3);
          i1_1 = (i2_1 + i2_3);
          r1_17 = (r2_1 - r2_3);
          i1_17 = (i2_1 - i2_3);
          tmpr = ((0.923879532511 * r2_7) + (0.382683432365 * i2_7));
          tmpi = ((0.923879532511 * i2_7) - (0.382683432365 * r2_7));
          r1_3 = (r2_5 + tmpr);
          i1_3 = (i2_5 + tmpi);
          r1_19 = (r2_5 - tmpr);
          i1_19 = (i2_5 - tmpi);
          tmpr = (0.707106781187 * (r2_11 + i2_11));
          tmpi = (0.707106781187 * (i2_11 - r2_11));
          r1_5 = (r2_9 + tmpr);
          i1_5 = (i2_9 + tmpi);
          r1_21 = (r2_9 - tmpr);
          i1_21 = (i2_9 - tmpi);
          tmpr = ((0.382683432365 * r2_15) + (0.923879532511 * i2_15));
          tmpi = ((0.382683432365 * i2_15) - (0.923879532511 * r2_15));
          r1_7 = (r2_13 + tmpr);
          i1_7 = (i2_13 + tmpi);
          r1_23 = (r2_13 - tmpr);
          i1_23 = (i2_13 - tmpi);
          r1_9 = (r2_17 + i2_19);
          i1_9 = (i2_17 - r2_19);
          r1_25 = (r2_17 - i2_19);
          i1_25 = (i2_17 + r2_19);
          tmpr = ((0.923879532511 * i2_23) - (0.382683432365 * r2_23));
          tmpi = ((0.923879532511 * r2_23) + (0.382683432365 * i2_23));
          r1_11 = (r2_21 + tmpr);
          i1_11 = (i2_21 - tmpi);
          r1_27 = (r2_21 - tmpr);
          i1_27 = (i2_21 + tmpi);
          tmpr = (0.707106781187 * (i2_27 - r2_27));
          tmpi = (0.707106781187 * (r2_27 + i2_27));
          r1_13 = (r2_25 + tmpr);
          i1_13 = (i2_25 - tmpi);
          r1_29 = (r2_25 - tmpr);
          i1_29 = (i2_25 + tmpi);
          tmpr = ((0.382683432365 * i2_31) - (0.923879532511 * r2_31));
          tmpi = ((0.382683432365 * r2_31) + (0.923879532511 * i2_31));
          r1_15 = (r2_29 + tmpr);
          i1_15 = (i2_29 - tmpi);
          r1_31 = (r2_29 - tmpr);
          i1_31 = (i2_29 + tmpi);
        }
        drace_write(&c_re(kp[0 * m]), omp_get_thread_num(), 1, 3628);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write(&c_im(kp[0 * m]), omp_get_thread_num(), 1, 3629);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write(&c_re(kp[16 * m]), omp_get_thread_num(), 1, 3630);
        c_re(kp[16 * m]) = (r1_0 - r1_1);
        drace_write(&c_im(kp[16 * m]), omp_get_thread_num(), 1, 3631);
        c_im(kp[16 * m]) = (i1_0 - i1_1);
        tmpr = ((0.980785280403 * r1_3) + (0.195090322016 * i1_3));
        tmpi = ((0.980785280403 * i1_3) - (0.195090322016 * r1_3));
        drace_write(&c_re(kp[1 * m]), omp_get_thread_num(), 1, 3634);
        c_re(kp[1 * m]) = (r1_2 + tmpr);
        drace_write(&c_im(kp[1 * m]), omp_get_thread_num(), 1, 3635);
        c_im(kp[1 * m]) = (i1_2 + tmpi);
        drace_write(&c_re(kp[17 * m]), omp_get_thread_num(), 1, 3636);
        c_re(kp[17 * m]) = (r1_2 - tmpr);
        drace_write(&c_im(kp[17 * m]), omp_get_thread_num(), 1, 3637);
        c_im(kp[17 * m]) = (i1_2 - tmpi);
        tmpr = ((0.923879532511 * r1_5) + (0.382683432365 * i1_5));
        tmpi = ((0.923879532511 * i1_5) - (0.382683432365 * r1_5));
        drace_write(&c_re(kp[2 * m]), omp_get_thread_num(), 1, 3640);
        c_re(kp[2 * m]) = (r1_4 + tmpr);
        drace_write(&c_im(kp[2 * m]), omp_get_thread_num(), 1, 3641);
        c_im(kp[2 * m]) = (i1_4 + tmpi);
        drace_write(&c_re(kp[18 * m]), omp_get_thread_num(), 1, 3642);
        c_re(kp[18 * m]) = (r1_4 - tmpr);
        drace_write(&c_im(kp[18 * m]), omp_get_thread_num(), 1, 3643);
        c_im(kp[18 * m]) = (i1_4 - tmpi);
        tmpr = ((0.831469612303 * r1_7) + (0.55557023302 * i1_7));
        tmpi = ((0.831469612303 * i1_7) - (0.55557023302 * r1_7));
        drace_write(&c_re(kp[3 * m]), omp_get_thread_num(), 1, 3646);
        c_re(kp[3 * m]) = (r1_6 + tmpr);
        drace_write(&c_im(kp[3 * m]), omp_get_thread_num(), 1, 3647);
        c_im(kp[3 * m]) = (i1_6 + tmpi);
        drace_write(&c_re(kp[19 * m]), omp_get_thread_num(), 1, 3648);
        c_re(kp[19 * m]) = (r1_6 - tmpr);
        drace_write(&c_im(kp[19 * m]), omp_get_thread_num(), 1, 3649);
        c_im(kp[19 * m]) = (i1_6 - tmpi);
        tmpr = (0.707106781187 * (r1_9 + i1_9));
        tmpi = (0.707106781187 * (i1_9 - r1_9));
        drace_write(&c_re(kp[4 * m]), omp_get_thread_num(), 1, 3652);
        c_re(kp[4 * m]) = (r1_8 + tmpr);
        drace_write(&c_im(kp[4 * m]), omp_get_thread_num(), 1, 3653);
        c_im(kp[4 * m]) = (i1_8 + tmpi);
        drace_write(&c_re(kp[20 * m]), omp_get_thread_num(), 1, 3654);
        c_re(kp[20 * m]) = (r1_8 - tmpr);
        drace_write(&c_im(kp[20 * m]), omp_get_thread_num(), 1, 3655);
        c_im(kp[20 * m]) = (i1_8 - tmpi);
        tmpr = ((0.55557023302 * r1_11) + (0.831469612303 * i1_11));
        tmpi = ((0.55557023302 * i1_11) - (0.831469612303 * r1_11));
        drace_write(&c_re(kp[5 * m]), omp_get_thread_num(), 1, 3658);
        c_re(kp[5 * m]) = (r1_10 + tmpr);
        drace_write(&c_im(kp[5 * m]), omp_get_thread_num(), 1, 3659);
        c_im(kp[5 * m]) = (i1_10 + tmpi);
        drace_write(&c_re(kp[21 * m]), omp_get_thread_num(), 1, 3660);
        c_re(kp[21 * m]) = (r1_10 - tmpr);
        drace_write(&c_im(kp[21 * m]), omp_get_thread_num(), 1, 3661);
        c_im(kp[21 * m]) = (i1_10 - tmpi);
        tmpr = ((0.382683432365 * r1_13) + (0.923879532511 * i1_13));
        tmpi = ((0.382683432365 * i1_13) - (0.923879532511 * r1_13));
        drace_write(&c_re(kp[6 * m]), omp_get_thread_num(), 1, 3664);
        c_re(kp[6 * m]) = (r1_12 + tmpr);
        drace_write(&c_im(kp[6 * m]), omp_get_thread_num(), 1, 3665);
        c_im(kp[6 * m]) = (i1_12 + tmpi);
        drace_write(&c_re(kp[22 * m]), omp_get_thread_num(), 1, 3666);
        c_re(kp[22 * m]) = (r1_12 - tmpr);
        drace_write(&c_im(kp[22 * m]), omp_get_thread_num(), 1, 3667);
        c_im(kp[22 * m]) = (i1_12 - tmpi);
        tmpr = ((0.195090322016 * r1_15) + (0.980785280403 * i1_15));
        tmpi = ((0.195090322016 * i1_15) - (0.980785280403 * r1_15));
        drace_write(&c_re(kp[7 * m]), omp_get_thread_num(), 1, 3670);
        c_re(kp[7 * m]) = (r1_14 + tmpr);
        drace_write(&c_im(kp[7 * m]), omp_get_thread_num(), 1, 3671);
        c_im(kp[7 * m]) = (i1_14 + tmpi);
        drace_write(&c_re(kp[23 * m]), omp_get_thread_num(), 1, 3672);
        c_re(kp[23 * m]) = (r1_14 - tmpr);
        drace_write(&c_im(kp[23 * m]), omp_get_thread_num(), 1, 3673);
        c_im(kp[23 * m]) = (i1_14 - tmpi);
        drace_write(&c_re(kp[8 * m]), omp_get_thread_num(), 1, 3674);
        c_re(kp[8 * m]) = (r1_16 + i1_17);
        drace_write(&c_im(kp[8 * m]), omp_get_thread_num(), 1, 3675);
        c_im(kp[8 * m]) = (i1_16 - r1_17);
        drace_write(&c_re(kp[24 * m]), omp_get_thread_num(), 1, 3676);
        c_re(kp[24 * m]) = (r1_16 - i1_17);
        drace_write(&c_im(kp[24 * m]), omp_get_thread_num(), 1, 3677);
        c_im(kp[24 * m]) = (i1_16 + r1_17);
        tmpr = ((0.980785280403 * i1_19) - (0.195090322016 * r1_19));
        tmpi = ((0.980785280403 * r1_19) + (0.195090322016 * i1_19));
        drace_write(&c_re(kp[9 * m]), omp_get_thread_num(), 1, 3680);
        c_re(kp[9 * m]) = (r1_18 + tmpr);
        drace_write(&c_im(kp[9 * m]), omp_get_thread_num(), 1, 3681);
        c_im(kp[9 * m]) = (i1_18 - tmpi);
        drace_write(&c_re(kp[25 * m]), omp_get_thread_num(), 1, 3682);
        c_re(kp[25 * m]) = (r1_18 - tmpr);
        drace_write(&c_im(kp[25 * m]), omp_get_thread_num(), 1, 3683);
        c_im(kp[25 * m]) = (i1_18 + tmpi);
        tmpr = ((0.923879532511 * i1_21) - (0.382683432365 * r1_21));
        tmpi = ((0.923879532511 * r1_21) + (0.382683432365 * i1_21));
        drace_write(&c_re(kp[10 * m]), omp_get_thread_num(), 1, 3686);
        c_re(kp[10 * m]) = (r1_20 + tmpr);
        drace_write(&c_im(kp[10 * m]), omp_get_thread_num(), 1, 3687);
        c_im(kp[10 * m]) = (i1_20 - tmpi);
        drace_write(&c_re(kp[26 * m]), omp_get_thread_num(), 1, 3688);
        c_re(kp[26 * m]) = (r1_20 - tmpr);
        drace_write(&c_im(kp[26 * m]), omp_get_thread_num(), 1, 3689);
        c_im(kp[26 * m]) = (i1_20 + tmpi);
        tmpr = ((0.831469612303 * i1_23) - (0.55557023302 * r1_23));
        tmpi = ((0.831469612303 * r1_23) + (0.55557023302 * i1_23));
        drace_write(&c_re(kp[11 * m]), omp_get_thread_num(), 1, 3692);
        c_re(kp[11 * m]) = (r1_22 + tmpr);
        drace_write(&c_im(kp[11 * m]), omp_get_thread_num(), 1, 3693);
        c_im(kp[11 * m]) = (i1_22 - tmpi);
        drace_write(&c_re(kp[27 * m]), omp_get_thread_num(), 1, 3694);
        c_re(kp[27 * m]) = (r1_22 - tmpr);
        drace_write(&c_im(kp[27 * m]), omp_get_thread_num(), 1, 3695);
        c_im(kp[27 * m]) = (i1_22 + tmpi);
        tmpr = (0.707106781187 * (i1_25 - r1_25));
        tmpi = (0.707106781187 * (r1_25 + i1_25));
        drace_write(&c_re(kp[12 * m]), omp_get_thread_num(), 1, 3698);
        c_re(kp[12 * m]) = (r1_24 + tmpr);
        drace_write(&c_im(kp[12 * m]), omp_get_thread_num(), 1, 3699);
        c_im(kp[12 * m]) = (i1_24 - tmpi);
        drace_write(&c_re(kp[28 * m]), omp_get_thread_num(), 1, 3700);
        c_re(kp[28 * m]) = (r1_24 - tmpr);
        drace_write(&c_im(kp[28 * m]), omp_get_thread_num(), 1, 3701);
        c_im(kp[28 * m]) = (i1_24 + tmpi);
        tmpr = ((0.55557023302 * i1_27) - (0.831469612303 * r1_27));
        tmpi = ((0.55557023302 * r1_27) + (0.831469612303 * i1_27));
        drace_write(&c_re(kp[13 * m]), omp_get_thread_num(), 1, 3704);
        c_re(kp[13 * m]) = (r1_26 + tmpr);
        drace_write(&c_im(kp[13 * m]), omp_get_thread_num(), 1, 3705);
        c_im(kp[13 * m]) = (i1_26 - tmpi);
        drace_write(&c_re(kp[29 * m]), omp_get_thread_num(), 1, 3706);
        c_re(kp[29 * m]) = (r1_26 - tmpr);
        drace_write(&c_im(kp[29 * m]), omp_get_thread_num(), 1, 3707);
        c_im(kp[29 * m]) = (i1_26 + tmpi);
        tmpr = ((0.382683432365 * i1_29) - (0.923879532511 * r1_29));
        tmpi = ((0.382683432365 * r1_29) + (0.923879532511 * i1_29));
        drace_write(&c_re(kp[14 * m]), omp_get_thread_num(), 1, 3710);
        c_re(kp[14 * m]) = (r1_28 + tmpr);
        drace_write(&c_im(kp[14 * m]), omp_get_thread_num(), 1, 3711);
        c_im(kp[14 * m]) = (i1_28 - tmpi);
        drace_write(&c_re(kp[30 * m]), omp_get_thread_num(), 1, 3712);
        c_re(kp[30 * m]) = (r1_28 - tmpr);
        drace_write(&c_im(kp[30 * m]), omp_get_thread_num(), 1, 3713);
        c_im(kp[30 * m]) = (i1_28 + tmpi);
        tmpr = ((0.195090322016 * i1_31) - (0.980785280403 * r1_31));
        tmpi = ((0.195090322016 * r1_31) + (0.980785280403 * i1_31));
        drace_write(&c_re(kp[15 * m]), omp_get_thread_num(), 1, 3716);
        c_re(kp[15 * m]) = (r1_30 + tmpr);
        drace_write(&c_im(kp[15 * m]), omp_get_thread_num(), 1, 3717);
        c_im(kp[15 * m]) = (i1_30 - tmpi);
        drace_write(&c_re(kp[31 * m]), omp_get_thread_num(), 1, 3718);
        c_re(kp[31 * m]) = (r1_30 - tmpr);
        drace_write(&c_im(kp[31 * m]), omp_get_thread_num(), 1, 3719);
        c_im(kp[31 * m]) = (i1_30 + tmpi);
      }
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_twiddle_32(a, ab, in, out, W, nW, nWdn, m);
#pragma omp task untied
    fft_twiddle_32(ab, b, in, out, W, nW, nWdn, m);
#pragma omp taskwait
  }
}
void fft_twiddle_32_seq(int a, int b, COMPLEX *in, COMPLEX *out, COMPLEX *W,
                        int nW, int nWdn, int m) {
  int l1, i;
  COMPLEX *jp, *kp;
  REAL tmpr, tmpi, wr, wi;
  if ((b - a) < 128) {
    for (i = a, l1 = nWdn * i, kp = out + i; i < b; i++, l1 += nWdn, kp++) {
      jp = in + i;
      {
        REAL r1_0, i1_0;
        REAL r1_1, i1_1;
        REAL r1_2, i1_2;
        REAL r1_3, i1_3;
        REAL r1_4, i1_4;
        REAL r1_5, i1_5;
        REAL r1_6, i1_6;
        REAL r1_7, i1_7;
        REAL r1_8, i1_8;
        REAL r1_9, i1_9;
        REAL r1_10, i1_10;
        REAL r1_11, i1_11;
        REAL r1_12, i1_12;
        REAL r1_13, i1_13;
        REAL r1_14, i1_14;
        REAL r1_15, i1_15;
        REAL r1_16, i1_16;
        REAL r1_17, i1_17;
        REAL r1_18, i1_18;
        REAL r1_19, i1_19;
        REAL r1_20, i1_20;
        REAL r1_21, i1_21;
        REAL r1_22, i1_22;
        REAL r1_23, i1_23;
        REAL r1_24, i1_24;
        REAL r1_25, i1_25;
        REAL r1_26, i1_26;
        REAL r1_27, i1_27;
        REAL r1_28, i1_28;
        REAL r1_29, i1_29;
        REAL r1_30, i1_30;
        REAL r1_31, i1_31;
        {
          REAL r2_0, i2_0;
          REAL r2_2, i2_2;
          REAL r2_4, i2_4;
          REAL r2_6, i2_6;
          REAL r2_8, i2_8;
          REAL r2_10, i2_10;
          REAL r2_12, i2_12;
          REAL r2_14, i2_14;
          REAL r2_16, i2_16;
          REAL r2_18, i2_18;
          REAL r2_20, i2_20;
          REAL r2_22, i2_22;
          REAL r2_24, i2_24;
          REAL r2_26, i2_26;
          REAL r2_28, i2_28;
          REAL r2_30, i2_30;
          {
            REAL r3_0, i3_0;
            REAL r3_4, i3_4;
            REAL r3_8, i3_8;
            REAL r3_12, i3_12;
            REAL r3_16, i3_16;
            REAL r3_20, i3_20;
            REAL r3_24, i3_24;
            REAL r3_28, i3_28;
            {
              REAL r4_0, i4_0;
              REAL r4_8, i4_8;
              REAL r4_16, i4_16;
              REAL r4_24, i4_24;
              {
                REAL r5_0, i5_0;
                REAL r5_16, i5_16;
                drace_read(&c_re(jp[0 * m]), omp_get_thread_num(), 1, 3806);
                r5_0 = c_re(jp[0 * m]);
                drace_read(&c_im(jp[0 * m]), omp_get_thread_num(), 1, 3807);
                i5_0 = c_im(jp[0 * m]);
                drace_read(&c_re(W[16 * l1]), omp_get_thread_num(), 1, 3808);
                wr = c_re(W[16 * l1]);
                drace_read(&c_im(W[16 * l1]), omp_get_thread_num(), 1, 3809);
                wi = c_im(W[16 * l1]);
                drace_read(&c_re(jp[16 * m]), omp_get_thread_num(), 1, 3810);
                tmpr = c_re(jp[16 * m]);
                drace_read(&c_im(jp[16 * m]), omp_get_thread_num(), 1, 3811);
                tmpi = c_im(jp[16 * m]);
                r5_16 = ((wr * tmpr) - (wi * tmpi));
                i5_16 = ((wi * tmpr) + (wr * tmpi));
                r4_0 = (r5_0 + r5_16);
                i4_0 = (i5_0 + i5_16);
                r4_16 = (r5_0 - r5_16);
                i4_16 = (i5_0 - i5_16);
              }
              {
                REAL r5_8, i5_8;
                REAL r5_24, i5_24;
                drace_read(&c_re(W[8 * l1]), omp_get_thread_num(), 1, 3822);
                wr = c_re(W[8 * l1]);
                drace_read(&c_im(W[8 * l1]), omp_get_thread_num(), 1, 3823);
                wi = c_im(W[8 * l1]);
                drace_read(&c_re(jp[8 * m]), omp_get_thread_num(), 1, 3824);
                tmpr = c_re(jp[8 * m]);
                drace_read(&c_im(jp[8 * m]), omp_get_thread_num(), 1, 3825);
                tmpi = c_im(jp[8 * m]);
                r5_8 = ((wr * tmpr) - (wi * tmpi));
                i5_8 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[24 * l1]), omp_get_thread_num(), 1, 3828);
                wr = c_re(W[24 * l1]);
                drace_read(&c_im(W[24 * l1]), omp_get_thread_num(), 1, 3829);
                wi = c_im(W[24 * l1]);
                drace_read(&c_re(jp[24 * m]), omp_get_thread_num(), 1, 3830);
                tmpr = c_re(jp[24 * m]);
                drace_read(&c_im(jp[24 * m]), omp_get_thread_num(), 1, 3831);
                tmpi = c_im(jp[24 * m]);
                r5_24 = ((wr * tmpr) - (wi * tmpi));
                i5_24 = ((wi * tmpr) + (wr * tmpi));
                r4_8 = (r5_8 + r5_24);
                i4_8 = (i5_8 + i5_24);
                r4_24 = (r5_8 - r5_24);
                i4_24 = (i5_8 - i5_24);
              }
              r3_0 = (r4_0 + r4_8);
              i3_0 = (i4_0 + i4_8);
              r3_16 = (r4_0 - r4_8);
              i3_16 = (i4_0 - i4_8);
              r3_8 = (r4_16 + i4_24);
              i3_8 = (i4_16 - r4_24);
              r3_24 = (r4_16 - i4_24);
              i3_24 = (i4_16 + r4_24);
            }
            {
              REAL r4_4, i4_4;
              REAL r4_12, i4_12;
              REAL r4_20, i4_20;
              REAL r4_28, i4_28;
              {
                REAL r5_4, i5_4;
                REAL r5_20, i5_20;
                drace_read(&c_re(W[4 * l1]), omp_get_thread_num(), 1, 3856);
                wr = c_re(W[4 * l1]);
                drace_read(&c_im(W[4 * l1]), omp_get_thread_num(), 1, 3857);
                wi = c_im(W[4 * l1]);
                drace_read(&c_re(jp[4 * m]), omp_get_thread_num(), 1, 3858);
                tmpr = c_re(jp[4 * m]);
                drace_read(&c_im(jp[4 * m]), omp_get_thread_num(), 1, 3859);
                tmpi = c_im(jp[4 * m]);
                r5_4 = ((wr * tmpr) - (wi * tmpi));
                i5_4 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[20 * l1]), omp_get_thread_num(), 1, 3862);
                wr = c_re(W[20 * l1]);
                drace_read(&c_im(W[20 * l1]), omp_get_thread_num(), 1, 3863);
                wi = c_im(W[20 * l1]);
                drace_read(&c_re(jp[20 * m]), omp_get_thread_num(), 1, 3864);
                tmpr = c_re(jp[20 * m]);
                drace_read(&c_im(jp[20 * m]), omp_get_thread_num(), 1, 3865);
                tmpi = c_im(jp[20 * m]);
                r5_20 = ((wr * tmpr) - (wi * tmpi));
                i5_20 = ((wi * tmpr) + (wr * tmpi));
                r4_4 = (r5_4 + r5_20);
                i4_4 = (i5_4 + i5_20);
                r4_20 = (r5_4 - r5_20);
                i4_20 = (i5_4 - i5_20);
              }
              {
                REAL r5_12, i5_12;
                REAL r5_28, i5_28;
                drace_read(&c_re(W[12 * l1]), omp_get_thread_num(), 1, 3876);
                wr = c_re(W[12 * l1]);
                drace_read(&c_im(W[12 * l1]), omp_get_thread_num(), 1, 3877);
                wi = c_im(W[12 * l1]);
                drace_read(&c_re(jp[12 * m]), omp_get_thread_num(), 1, 3878);
                tmpr = c_re(jp[12 * m]);
                drace_read(&c_im(jp[12 * m]), omp_get_thread_num(), 1, 3879);
                tmpi = c_im(jp[12 * m]);
                r5_12 = ((wr * tmpr) - (wi * tmpi));
                i5_12 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[28 * l1]), omp_get_thread_num(), 1, 3882);
                wr = c_re(W[28 * l1]);
                drace_read(&c_im(W[28 * l1]), omp_get_thread_num(), 1, 3883);
                wi = c_im(W[28 * l1]);
                drace_read(&c_re(jp[28 * m]), omp_get_thread_num(), 1, 3884);
                tmpr = c_re(jp[28 * m]);
                drace_read(&c_im(jp[28 * m]), omp_get_thread_num(), 1, 3885);
                tmpi = c_im(jp[28 * m]);
                r5_28 = ((wr * tmpr) - (wi * tmpi));
                i5_28 = ((wi * tmpr) + (wr * tmpi));
                r4_12 = (r5_12 + r5_28);
                i4_12 = (i5_12 + i5_28);
                r4_28 = (r5_12 - r5_28);
                i4_28 = (i5_12 - i5_28);
              }
              r3_4 = (r4_4 + r4_12);
              i3_4 = (i4_4 + i4_12);
              r3_20 = (r4_4 - r4_12);
              i3_20 = (i4_4 - i4_12);
              r3_12 = (r4_20 + i4_28);
              i3_12 = (i4_20 - r4_28);
              r3_28 = (r4_20 - i4_28);
              i3_28 = (i4_20 + r4_28);
            }
            r2_0 = (r3_0 + r3_4);
            i2_0 = (i3_0 + i3_4);
            r2_16 = (r3_0 - r3_4);
            i2_16 = (i3_0 - i3_4);
            tmpr = (0.707106781187 * (r3_12 + i3_12));
            tmpi = (0.707106781187 * (i3_12 - r3_12));
            r2_4 = (r3_8 + tmpr);
            i2_4 = (i3_8 + tmpi);
            r2_20 = (r3_8 - tmpr);
            i2_20 = (i3_8 - tmpi);
            r2_8 = (r3_16 + i3_20);
            i2_8 = (i3_16 - r3_20);
            r2_24 = (r3_16 - i3_20);
            i2_24 = (i3_16 + r3_20);
            tmpr = (0.707106781187 * (i3_28 - r3_28));
            tmpi = (0.707106781187 * (r3_28 + i3_28));
            r2_12 = (r3_24 + tmpr);
            i2_12 = (i3_24 - tmpi);
            r2_28 = (r3_24 - tmpr);
            i2_28 = (i3_24 + tmpi);
          }
          {
            REAL r3_2, i3_2;
            REAL r3_6, i3_6;
            REAL r3_10, i3_10;
            REAL r3_14, i3_14;
            REAL r3_18, i3_18;
            REAL r3_22, i3_22;
            REAL r3_26, i3_26;
            REAL r3_30, i3_30;
            {
              REAL r4_2, i4_2;
              REAL r4_10, i4_10;
              REAL r4_18, i4_18;
              REAL r4_26, i4_26;
              {
                REAL r5_2, i5_2;
                REAL r5_18, i5_18;
                drace_read(&c_re(W[2 * l1]), omp_get_thread_num(), 1, 3940);
                wr = c_re(W[2 * l1]);
                drace_read(&c_im(W[2 * l1]), omp_get_thread_num(), 1, 3941);
                wi = c_im(W[2 * l1]);
                drace_read(&c_re(jp[2 * m]), omp_get_thread_num(), 1, 3942);
                tmpr = c_re(jp[2 * m]);
                drace_read(&c_im(jp[2 * m]), omp_get_thread_num(), 1, 3943);
                tmpi = c_im(jp[2 * m]);
                r5_2 = ((wr * tmpr) - (wi * tmpi));
                i5_2 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[18 * l1]), omp_get_thread_num(), 1, 3946);
                wr = c_re(W[18 * l1]);
                drace_read(&c_im(W[18 * l1]), omp_get_thread_num(), 1, 3947);
                wi = c_im(W[18 * l1]);
                drace_read(&c_re(jp[18 * m]), omp_get_thread_num(), 1, 3948);
                tmpr = c_re(jp[18 * m]);
                drace_read(&c_im(jp[18 * m]), omp_get_thread_num(), 1, 3949);
                tmpi = c_im(jp[18 * m]);
                r5_18 = ((wr * tmpr) - (wi * tmpi));
                i5_18 = ((wi * tmpr) + (wr * tmpi));
                r4_2 = (r5_2 + r5_18);
                i4_2 = (i5_2 + i5_18);
                r4_18 = (r5_2 - r5_18);
                i4_18 = (i5_2 - i5_18);
              }
              {
                REAL r5_10, i5_10;
                REAL r5_26, i5_26;
                drace_read(&c_re(W[10 * l1]), omp_get_thread_num(), 1, 3960);
                wr = c_re(W[10 * l1]);
                drace_read(&c_im(W[10 * l1]), omp_get_thread_num(), 1, 3961);
                wi = c_im(W[10 * l1]);
                drace_read(&c_re(jp[10 * m]), omp_get_thread_num(), 1, 3962);
                tmpr = c_re(jp[10 * m]);
                drace_read(&c_im(jp[10 * m]), omp_get_thread_num(), 1, 3963);
                tmpi = c_im(jp[10 * m]);
                r5_10 = ((wr * tmpr) - (wi * tmpi));
                i5_10 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[26 * l1]), omp_get_thread_num(), 1, 3966);
                wr = c_re(W[26 * l1]);
                drace_read(&c_im(W[26 * l1]), omp_get_thread_num(), 1, 3967);
                wi = c_im(W[26 * l1]);
                drace_read(&c_re(jp[26 * m]), omp_get_thread_num(), 1, 3968);
                tmpr = c_re(jp[26 * m]);
                drace_read(&c_im(jp[26 * m]), omp_get_thread_num(), 1, 3969);
                tmpi = c_im(jp[26 * m]);
                r5_26 = ((wr * tmpr) - (wi * tmpi));
                i5_26 = ((wi * tmpr) + (wr * tmpi));
                r4_10 = (r5_10 + r5_26);
                i4_10 = (i5_10 + i5_26);
                r4_26 = (r5_10 - r5_26);
                i4_26 = (i5_10 - i5_26);
              }
              r3_2 = (r4_2 + r4_10);
              i3_2 = (i4_2 + i4_10);
              r3_18 = (r4_2 - r4_10);
              i3_18 = (i4_2 - i4_10);
              r3_10 = (r4_18 + i4_26);
              i3_10 = (i4_18 - r4_26);
              r3_26 = (r4_18 - i4_26);
              i3_26 = (i4_18 + r4_26);
            }
            {
              REAL r4_6, i4_6;
              REAL r4_14, i4_14;
              REAL r4_22, i4_22;
              REAL r4_30, i4_30;
              {
                REAL r5_6, i5_6;
                REAL r5_22, i5_22;
                drace_read(&c_re(W[6 * l1]), omp_get_thread_num(), 1, 3994);
                wr = c_re(W[6 * l1]);
                drace_read(&c_im(W[6 * l1]), omp_get_thread_num(), 1, 3995);
                wi = c_im(W[6 * l1]);
                drace_read(&c_re(jp[6 * m]), omp_get_thread_num(), 1, 3996);
                tmpr = c_re(jp[6 * m]);
                drace_read(&c_im(jp[6 * m]), omp_get_thread_num(), 1, 3997);
                tmpi = c_im(jp[6 * m]);
                r5_6 = ((wr * tmpr) - (wi * tmpi));
                i5_6 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[22 * l1]), omp_get_thread_num(), 1, 4000);
                wr = c_re(W[22 * l1]);
                drace_read(&c_im(W[22 * l1]), omp_get_thread_num(), 1, 4001);
                wi = c_im(W[22 * l1]);
                drace_read(&c_re(jp[22 * m]), omp_get_thread_num(), 1, 4002);
                tmpr = c_re(jp[22 * m]);
                drace_read(&c_im(jp[22 * m]), omp_get_thread_num(), 1, 4003);
                tmpi = c_im(jp[22 * m]);
                r5_22 = ((wr * tmpr) - (wi * tmpi));
                i5_22 = ((wi * tmpr) + (wr * tmpi));
                r4_6 = (r5_6 + r5_22);
                i4_6 = (i5_6 + i5_22);
                r4_22 = (r5_6 - r5_22);
                i4_22 = (i5_6 - i5_22);
              }
              {
                REAL r5_14, i5_14;
                REAL r5_30, i5_30;
                drace_read(&c_re(W[14 * l1]), omp_get_thread_num(), 1, 4014);
                wr = c_re(W[14 * l1]);
                drace_read(&c_im(W[14 * l1]), omp_get_thread_num(), 1, 4015);
                wi = c_im(W[14 * l1]);
                drace_read(&c_re(jp[14 * m]), omp_get_thread_num(), 1, 4016);
                tmpr = c_re(jp[14 * m]);
                drace_read(&c_im(jp[14 * m]), omp_get_thread_num(), 1, 4017);
                tmpi = c_im(jp[14 * m]);
                r5_14 = ((wr * tmpr) - (wi * tmpi));
                i5_14 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[30 * l1]), omp_get_thread_num(), 1, 4020);
                wr = c_re(W[30 * l1]);
                drace_read(&c_im(W[30 * l1]), omp_get_thread_num(), 1, 4021);
                wi = c_im(W[30 * l1]);
                drace_read(&c_re(jp[30 * m]), omp_get_thread_num(), 1, 4022);
                tmpr = c_re(jp[30 * m]);
                drace_read(&c_im(jp[30 * m]), omp_get_thread_num(), 1, 4023);
                tmpi = c_im(jp[30 * m]);
                r5_30 = ((wr * tmpr) - (wi * tmpi));
                i5_30 = ((wi * tmpr) + (wr * tmpi));
                r4_14 = (r5_14 + r5_30);
                i4_14 = (i5_14 + i5_30);
                r4_30 = (r5_14 - r5_30);
                i4_30 = (i5_14 - i5_30);
              }
              r3_6 = (r4_6 + r4_14);
              i3_6 = (i4_6 + i4_14);
              r3_22 = (r4_6 - r4_14);
              i3_22 = (i4_6 - i4_14);
              r3_14 = (r4_22 + i4_30);
              i3_14 = (i4_22 - r4_30);
              r3_30 = (r4_22 - i4_30);
              i3_30 = (i4_22 + r4_30);
            }
            r2_2 = (r3_2 + r3_6);
            i2_2 = (i3_2 + i3_6);
            r2_18 = (r3_2 - r3_6);
            i2_18 = (i3_2 - i3_6);
            tmpr = (0.707106781187 * (r3_14 + i3_14));
            tmpi = (0.707106781187 * (i3_14 - r3_14));
            r2_6 = (r3_10 + tmpr);
            i2_6 = (i3_10 + tmpi);
            r2_22 = (r3_10 - tmpr);
            i2_22 = (i3_10 - tmpi);
            r2_10 = (r3_18 + i3_22);
            i2_10 = (i3_18 - r3_22);
            r2_26 = (r3_18 - i3_22);
            i2_26 = (i3_18 + r3_22);
            tmpr = (0.707106781187 * (i3_30 - r3_30));
            tmpi = (0.707106781187 * (r3_30 + i3_30));
            r2_14 = (r3_26 + tmpr);
            i2_14 = (i3_26 - tmpi);
            r2_30 = (r3_26 - tmpr);
            i2_30 = (i3_26 + tmpi);
          }
          r1_0 = (r2_0 + r2_2);
          i1_0 = (i2_0 + i2_2);
          r1_16 = (r2_0 - r2_2);
          i1_16 = (i2_0 - i2_2);
          tmpr = ((0.923879532511 * r2_6) + (0.382683432365 * i2_6));
          tmpi = ((0.923879532511 * i2_6) - (0.382683432365 * r2_6));
          r1_2 = (r2_4 + tmpr);
          i1_2 = (i2_4 + tmpi);
          r1_18 = (r2_4 - tmpr);
          i1_18 = (i2_4 - tmpi);
          tmpr = (0.707106781187 * (r2_10 + i2_10));
          tmpi = (0.707106781187 * (i2_10 - r2_10));
          r1_4 = (r2_8 + tmpr);
          i1_4 = (i2_8 + tmpi);
          r1_20 = (r2_8 - tmpr);
          i1_20 = (i2_8 - tmpi);
          tmpr = ((0.382683432365 * r2_14) + (0.923879532511 * i2_14));
          tmpi = ((0.382683432365 * i2_14) - (0.923879532511 * r2_14));
          r1_6 = (r2_12 + tmpr);
          i1_6 = (i2_12 + tmpi);
          r1_22 = (r2_12 - tmpr);
          i1_22 = (i2_12 - tmpi);
          r1_8 = (r2_16 + i2_18);
          i1_8 = (i2_16 - r2_18);
          r1_24 = (r2_16 - i2_18);
          i1_24 = (i2_16 + r2_18);
          tmpr = ((0.923879532511 * i2_22) - (0.382683432365 * r2_22));
          tmpi = ((0.923879532511 * r2_22) + (0.382683432365 * i2_22));
          r1_10 = (r2_20 + tmpr);
          i1_10 = (i2_20 - tmpi);
          r1_26 = (r2_20 - tmpr);
          i1_26 = (i2_20 + tmpi);
          tmpr = (0.707106781187 * (i2_26 - r2_26));
          tmpi = (0.707106781187 * (r2_26 + i2_26));
          r1_12 = (r2_24 + tmpr);
          i1_12 = (i2_24 - tmpi);
          r1_28 = (r2_24 - tmpr);
          i1_28 = (i2_24 + tmpi);
          tmpr = ((0.382683432365 * i2_30) - (0.923879532511 * r2_30));
          tmpi = ((0.382683432365 * r2_30) + (0.923879532511 * i2_30));
          r1_14 = (r2_28 + tmpr);
          i1_14 = (i2_28 - tmpi);
          r1_30 = (r2_28 - tmpr);
          i1_30 = (i2_28 + tmpi);
        }
        {
          REAL r2_1, i2_1;
          REAL r2_3, i2_3;
          REAL r2_5, i2_5;
          REAL r2_7, i2_7;
          REAL r2_9, i2_9;
          REAL r2_11, i2_11;
          REAL r2_13, i2_13;
          REAL r2_15, i2_15;
          REAL r2_17, i2_17;
          REAL r2_19, i2_19;
          REAL r2_21, i2_21;
          REAL r2_23, i2_23;
          REAL r2_25, i2_25;
          REAL r2_27, i2_27;
          REAL r2_29, i2_29;
          REAL r2_31, i2_31;
          {
            REAL r3_1, i3_1;
            REAL r3_5, i3_5;
            REAL r3_9, i3_9;
            REAL r3_13, i3_13;
            REAL r3_17, i3_17;
            REAL r3_21, i3_21;
            REAL r3_25, i3_25;
            REAL r3_29, i3_29;
            {
              REAL r4_1, i4_1;
              REAL r4_9, i4_9;
              REAL r4_17, i4_17;
              REAL r4_25, i4_25;
              {
                REAL r5_1, i5_1;
                REAL r5_17, i5_17;
                drace_read(&c_re(W[1 * l1]), omp_get_thread_num(), 1, 4140);
                wr = c_re(W[1 * l1]);
                drace_read(&c_im(W[1 * l1]), omp_get_thread_num(), 1, 4141);
                wi = c_im(W[1 * l1]);
                drace_read(&c_re(jp[1 * m]), omp_get_thread_num(), 1, 4142);
                tmpr = c_re(jp[1 * m]);
                drace_read(&c_im(jp[1 * m]), omp_get_thread_num(), 1, 4143);
                tmpi = c_im(jp[1 * m]);
                r5_1 = ((wr * tmpr) - (wi * tmpi));
                i5_1 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[17 * l1]), omp_get_thread_num(), 1, 4146);
                wr = c_re(W[17 * l1]);
                drace_read(&c_im(W[17 * l1]), omp_get_thread_num(), 1, 4147);
                wi = c_im(W[17 * l1]);
                drace_read(&c_re(jp[17 * m]), omp_get_thread_num(), 1, 4148);
                tmpr = c_re(jp[17 * m]);
                drace_read(&c_im(jp[17 * m]), omp_get_thread_num(), 1, 4149);
                tmpi = c_im(jp[17 * m]);
                r5_17 = ((wr * tmpr) - (wi * tmpi));
                i5_17 = ((wi * tmpr) + (wr * tmpi));
                r4_1 = (r5_1 + r5_17);
                i4_1 = (i5_1 + i5_17);
                r4_17 = (r5_1 - r5_17);
                i4_17 = (i5_1 - i5_17);
              }
              {
                REAL r5_9, i5_9;
                REAL r5_25, i5_25;
                drace_read(&c_re(W[9 * l1]), omp_get_thread_num(), 1, 4160);
                wr = c_re(W[9 * l1]);
                drace_read(&c_im(W[9 * l1]), omp_get_thread_num(), 1, 4161);
                wi = c_im(W[9 * l1]);
                drace_read(&c_re(jp[9 * m]), omp_get_thread_num(), 1, 4162);
                tmpr = c_re(jp[9 * m]);
                drace_read(&c_im(jp[9 * m]), omp_get_thread_num(), 1, 4163);
                tmpi = c_im(jp[9 * m]);
                r5_9 = ((wr * tmpr) - (wi * tmpi));
                i5_9 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[25 * l1]), omp_get_thread_num(), 1, 4166);
                wr = c_re(W[25 * l1]);
                drace_read(&c_im(W[25 * l1]), omp_get_thread_num(), 1, 4167);
                wi = c_im(W[25 * l1]);
                drace_read(&c_re(jp[25 * m]), omp_get_thread_num(), 1, 4168);
                tmpr = c_re(jp[25 * m]);
                drace_read(&c_im(jp[25 * m]), omp_get_thread_num(), 1, 4169);
                tmpi = c_im(jp[25 * m]);
                r5_25 = ((wr * tmpr) - (wi * tmpi));
                i5_25 = ((wi * tmpr) + (wr * tmpi));
                r4_9 = (r5_9 + r5_25);
                i4_9 = (i5_9 + i5_25);
                r4_25 = (r5_9 - r5_25);
                i4_25 = (i5_9 - i5_25);
              }
              r3_1 = (r4_1 + r4_9);
              i3_1 = (i4_1 + i4_9);
              r3_17 = (r4_1 - r4_9);
              i3_17 = (i4_1 - i4_9);
              r3_9 = (r4_17 + i4_25);
              i3_9 = (i4_17 - r4_25);
              r3_25 = (r4_17 - i4_25);
              i3_25 = (i4_17 + r4_25);
            }
            {
              REAL r4_5, i4_5;
              REAL r4_13, i4_13;
              REAL r4_21, i4_21;
              REAL r4_29, i4_29;
              {
                REAL r5_5, i5_5;
                REAL r5_21, i5_21;
                drace_read(&c_re(W[5 * l1]), omp_get_thread_num(), 1, 4194);
                wr = c_re(W[5 * l1]);
                drace_read(&c_im(W[5 * l1]), omp_get_thread_num(), 1, 4195);
                wi = c_im(W[5 * l1]);
                drace_read(&c_re(jp[5 * m]), omp_get_thread_num(), 1, 4196);
                tmpr = c_re(jp[5 * m]);
                drace_read(&c_im(jp[5 * m]), omp_get_thread_num(), 1, 4197);
                tmpi = c_im(jp[5 * m]);
                r5_5 = ((wr * tmpr) - (wi * tmpi));
                i5_5 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[21 * l1]), omp_get_thread_num(), 1, 4200);
                wr = c_re(W[21 * l1]);
                drace_read(&c_im(W[21 * l1]), omp_get_thread_num(), 1, 4201);
                wi = c_im(W[21 * l1]);
                drace_read(&c_re(jp[21 * m]), omp_get_thread_num(), 1, 4202);
                tmpr = c_re(jp[21 * m]);
                drace_read(&c_im(jp[21 * m]), omp_get_thread_num(), 1, 4203);
                tmpi = c_im(jp[21 * m]);
                r5_21 = ((wr * tmpr) - (wi * tmpi));
                i5_21 = ((wi * tmpr) + (wr * tmpi));
                r4_5 = (r5_5 + r5_21);
                i4_5 = (i5_5 + i5_21);
                r4_21 = (r5_5 - r5_21);
                i4_21 = (i5_5 - i5_21);
              }
              {
                REAL r5_13, i5_13;
                REAL r5_29, i5_29;
                drace_read(&c_re(W[13 * l1]), omp_get_thread_num(), 1, 4214);
                wr = c_re(W[13 * l1]);
                drace_read(&c_im(W[13 * l1]), omp_get_thread_num(), 1, 4215);
                wi = c_im(W[13 * l1]);
                drace_read(&c_re(jp[13 * m]), omp_get_thread_num(), 1, 4216);
                tmpr = c_re(jp[13 * m]);
                drace_read(&c_im(jp[13 * m]), omp_get_thread_num(), 1, 4217);
                tmpi = c_im(jp[13 * m]);
                r5_13 = ((wr * tmpr) - (wi * tmpi));
                i5_13 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[29 * l1]), omp_get_thread_num(), 1, 4220);
                wr = c_re(W[29 * l1]);
                drace_read(&c_im(W[29 * l1]), omp_get_thread_num(), 1, 4221);
                wi = c_im(W[29 * l1]);
                drace_read(&c_re(jp[29 * m]), omp_get_thread_num(), 1, 4222);
                tmpr = c_re(jp[29 * m]);
                drace_read(&c_im(jp[29 * m]), omp_get_thread_num(), 1, 4223);
                tmpi = c_im(jp[29 * m]);
                r5_29 = ((wr * tmpr) - (wi * tmpi));
                i5_29 = ((wi * tmpr) + (wr * tmpi));
                r4_13 = (r5_13 + r5_29);
                i4_13 = (i5_13 + i5_29);
                r4_29 = (r5_13 - r5_29);
                i4_29 = (i5_13 - i5_29);
              }
              r3_5 = (r4_5 + r4_13);
              i3_5 = (i4_5 + i4_13);
              r3_21 = (r4_5 - r4_13);
              i3_21 = (i4_5 - i4_13);
              r3_13 = (r4_21 + i4_29);
              i3_13 = (i4_21 - r4_29);
              r3_29 = (r4_21 - i4_29);
              i3_29 = (i4_21 + r4_29);
            }
            r2_1 = (r3_1 + r3_5);
            i2_1 = (i3_1 + i3_5);
            r2_17 = (r3_1 - r3_5);
            i2_17 = (i3_1 - i3_5);
            tmpr = (0.707106781187 * (r3_13 + i3_13));
            tmpi = (0.707106781187 * (i3_13 - r3_13));
            r2_5 = (r3_9 + tmpr);
            i2_5 = (i3_9 + tmpi);
            r2_21 = (r3_9 - tmpr);
            i2_21 = (i3_9 - tmpi);
            r2_9 = (r3_17 + i3_21);
            i2_9 = (i3_17 - r3_21);
            r2_25 = (r3_17 - i3_21);
            i2_25 = (i3_17 + r3_21);
            tmpr = (0.707106781187 * (i3_29 - r3_29));
            tmpi = (0.707106781187 * (r3_29 + i3_29));
            r2_13 = (r3_25 + tmpr);
            i2_13 = (i3_25 - tmpi);
            r2_29 = (r3_25 - tmpr);
            i2_29 = (i3_25 + tmpi);
          }
          {
            REAL r3_3, i3_3;
            REAL r3_7, i3_7;
            REAL r3_11, i3_11;
            REAL r3_15, i3_15;
            REAL r3_19, i3_19;
            REAL r3_23, i3_23;
            REAL r3_27, i3_27;
            REAL r3_31, i3_31;
            {
              REAL r4_3, i4_3;
              REAL r4_11, i4_11;
              REAL r4_19, i4_19;
              REAL r4_27, i4_27;
              {
                REAL r5_3, i5_3;
                REAL r5_19, i5_19;
                drace_read(&c_re(W[3 * l1]), omp_get_thread_num(), 1, 4278);
                wr = c_re(W[3 * l1]);
                drace_read(&c_im(W[3 * l1]), omp_get_thread_num(), 1, 4279);
                wi = c_im(W[3 * l1]);
                drace_read(&c_re(jp[3 * m]), omp_get_thread_num(), 1, 4280);
                tmpr = c_re(jp[3 * m]);
                drace_read(&c_im(jp[3 * m]), omp_get_thread_num(), 1, 4281);
                tmpi = c_im(jp[3 * m]);
                r5_3 = ((wr * tmpr) - (wi * tmpi));
                i5_3 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[19 * l1]), omp_get_thread_num(), 1, 4284);
                wr = c_re(W[19 * l1]);
                drace_read(&c_im(W[19 * l1]), omp_get_thread_num(), 1, 4285);
                wi = c_im(W[19 * l1]);
                drace_read(&c_re(jp[19 * m]), omp_get_thread_num(), 1, 4286);
                tmpr = c_re(jp[19 * m]);
                drace_read(&c_im(jp[19 * m]), omp_get_thread_num(), 1, 4287);
                tmpi = c_im(jp[19 * m]);
                r5_19 = ((wr * tmpr) - (wi * tmpi));
                i5_19 = ((wi * tmpr) + (wr * tmpi));
                r4_3 = (r5_3 + r5_19);
                i4_3 = (i5_3 + i5_19);
                r4_19 = (r5_3 - r5_19);
                i4_19 = (i5_3 - i5_19);
              }
              {
                REAL r5_11, i5_11;
                REAL r5_27, i5_27;
                drace_read(&c_re(W[11 * l1]), omp_get_thread_num(), 1, 4298);
                wr = c_re(W[11 * l1]);
                drace_read(&c_im(W[11 * l1]), omp_get_thread_num(), 1, 4299);
                wi = c_im(W[11 * l1]);
                drace_read(&c_re(jp[11 * m]), omp_get_thread_num(), 1, 4300);
                tmpr = c_re(jp[11 * m]);
                drace_read(&c_im(jp[11 * m]), omp_get_thread_num(), 1, 4301);
                tmpi = c_im(jp[11 * m]);
                r5_11 = ((wr * tmpr) - (wi * tmpi));
                i5_11 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[27 * l1]), omp_get_thread_num(), 1, 4304);
                wr = c_re(W[27 * l1]);
                drace_read(&c_im(W[27 * l1]), omp_get_thread_num(), 1, 4305);
                wi = c_im(W[27 * l1]);
                drace_read(&c_re(jp[27 * m]), omp_get_thread_num(), 1, 4306);
                tmpr = c_re(jp[27 * m]);
                drace_read(&c_im(jp[27 * m]), omp_get_thread_num(), 1, 4307);
                tmpi = c_im(jp[27 * m]);
                r5_27 = ((wr * tmpr) - (wi * tmpi));
                i5_27 = ((wi * tmpr) + (wr * tmpi));
                r4_11 = (r5_11 + r5_27);
                i4_11 = (i5_11 + i5_27);
                r4_27 = (r5_11 - r5_27);
                i4_27 = (i5_11 - i5_27);
              }
              r3_3 = (r4_3 + r4_11);
              i3_3 = (i4_3 + i4_11);
              r3_19 = (r4_3 - r4_11);
              i3_19 = (i4_3 - i4_11);
              r3_11 = (r4_19 + i4_27);
              i3_11 = (i4_19 - r4_27);
              r3_27 = (r4_19 - i4_27);
              i3_27 = (i4_19 + r4_27);
            }
            {
              REAL r4_7, i4_7;
              REAL r4_15, i4_15;
              REAL r4_23, i4_23;
              REAL r4_31, i4_31;
              {
                REAL r5_7, i5_7;
                REAL r5_23, i5_23;
                drace_read(&c_re(W[7 * l1]), omp_get_thread_num(), 1, 4332);
                wr = c_re(W[7 * l1]);
                drace_read(&c_im(W[7 * l1]), omp_get_thread_num(), 1, 4333);
                wi = c_im(W[7 * l1]);
                drace_read(&c_re(jp[7 * m]), omp_get_thread_num(), 1, 4334);
                tmpr = c_re(jp[7 * m]);
                drace_read(&c_im(jp[7 * m]), omp_get_thread_num(), 1, 4335);
                tmpi = c_im(jp[7 * m]);
                r5_7 = ((wr * tmpr) - (wi * tmpi));
                i5_7 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[23 * l1]), omp_get_thread_num(), 1, 4338);
                wr = c_re(W[23 * l1]);
                drace_read(&c_im(W[23 * l1]), omp_get_thread_num(), 1, 4339);
                wi = c_im(W[23 * l1]);
                drace_read(&c_re(jp[23 * m]), omp_get_thread_num(), 1, 4340);
                tmpr = c_re(jp[23 * m]);
                drace_read(&c_im(jp[23 * m]), omp_get_thread_num(), 1, 4341);
                tmpi = c_im(jp[23 * m]);
                r5_23 = ((wr * tmpr) - (wi * tmpi));
                i5_23 = ((wi * tmpr) + (wr * tmpi));
                r4_7 = (r5_7 + r5_23);
                i4_7 = (i5_7 + i5_23);
                r4_23 = (r5_7 - r5_23);
                i4_23 = (i5_7 - i5_23);
              }
              {
                REAL r5_15, i5_15;
                REAL r5_31, i5_31;
                drace_read(&c_re(W[15 * l1]), omp_get_thread_num(), 1, 4352);
                wr = c_re(W[15 * l1]);
                drace_read(&c_im(W[15 * l1]), omp_get_thread_num(), 1, 4353);
                wi = c_im(W[15 * l1]);
                drace_read(&c_re(jp[15 * m]), omp_get_thread_num(), 1, 4354);
                tmpr = c_re(jp[15 * m]);
                drace_read(&c_im(jp[15 * m]), omp_get_thread_num(), 1, 4355);
                tmpi = c_im(jp[15 * m]);
                r5_15 = ((wr * tmpr) - (wi * tmpi));
                i5_15 = ((wi * tmpr) + (wr * tmpi));
                drace_read(&c_re(W[31 * l1]), omp_get_thread_num(), 1, 4358);
                wr = c_re(W[31 * l1]);
                drace_read(&c_im(W[31 * l1]), omp_get_thread_num(), 1, 4359);
                wi = c_im(W[31 * l1]);
                drace_read(&c_re(jp[31 * m]), omp_get_thread_num(), 1, 4360);
                tmpr = c_re(jp[31 * m]);
                drace_read(&c_im(jp[31 * m]), omp_get_thread_num(), 1, 4361);
                tmpi = c_im(jp[31 * m]);
                r5_31 = ((wr * tmpr) - (wi * tmpi));
                i5_31 = ((wi * tmpr) + (wr * tmpi));
                r4_15 = (r5_15 + r5_31);
                i4_15 = (i5_15 + i5_31);
                r4_31 = (r5_15 - r5_31);
                i4_31 = (i5_15 - i5_31);
              }
              r3_7 = (r4_7 + r4_15);
              i3_7 = (i4_7 + i4_15);
              r3_23 = (r4_7 - r4_15);
              i3_23 = (i4_7 - i4_15);
              r3_15 = (r4_23 + i4_31);
              i3_15 = (i4_23 - r4_31);
              r3_31 = (r4_23 - i4_31);
              i3_31 = (i4_23 + r4_31);
            }
            r2_3 = (r3_3 + r3_7);
            i2_3 = (i3_3 + i3_7);
            r2_19 = (r3_3 - r3_7);
            i2_19 = (i3_3 - i3_7);
            tmpr = (0.707106781187 * (r3_15 + i3_15));
            tmpi = (0.707106781187 * (i3_15 - r3_15));
            r2_7 = (r3_11 + tmpr);
            i2_7 = (i3_11 + tmpi);
            r2_23 = (r3_11 - tmpr);
            i2_23 = (i3_11 - tmpi);
            r2_11 = (r3_19 + i3_23);
            i2_11 = (i3_19 - r3_23);
            r2_27 = (r3_19 - i3_23);
            i2_27 = (i3_19 + r3_23);
            tmpr = (0.707106781187 * (i3_31 - r3_31));
            tmpi = (0.707106781187 * (r3_31 + i3_31));
            r2_15 = (r3_27 + tmpr);
            i2_15 = (i3_27 - tmpi);
            r2_31 = (r3_27 - tmpr);
            i2_31 = (i3_27 + tmpi);
          }
          r1_1 = (r2_1 + r2_3);
          i1_1 = (i2_1 + i2_3);
          r1_17 = (r2_1 - r2_3);
          i1_17 = (i2_1 - i2_3);
          tmpr = ((0.923879532511 * r2_7) + (0.382683432365 * i2_7));
          tmpi = ((0.923879532511 * i2_7) - (0.382683432365 * r2_7));
          r1_3 = (r2_5 + tmpr);
          i1_3 = (i2_5 + tmpi);
          r1_19 = (r2_5 - tmpr);
          i1_19 = (i2_5 - tmpi);
          tmpr = (0.707106781187 * (r2_11 + i2_11));
          tmpi = (0.707106781187 * (i2_11 - r2_11));
          r1_5 = (r2_9 + tmpr);
          i1_5 = (i2_9 + tmpi);
          r1_21 = (r2_9 - tmpr);
          i1_21 = (i2_9 - tmpi);
          tmpr = ((0.382683432365 * r2_15) + (0.923879532511 * i2_15));
          tmpi = ((0.382683432365 * i2_15) - (0.923879532511 * r2_15));
          r1_7 = (r2_13 + tmpr);
          i1_7 = (i2_13 + tmpi);
          r1_23 = (r2_13 - tmpr);
          i1_23 = (i2_13 - tmpi);
          r1_9 = (r2_17 + i2_19);
          i1_9 = (i2_17 - r2_19);
          r1_25 = (r2_17 - i2_19);
          i1_25 = (i2_17 + r2_19);
          tmpr = ((0.923879532511 * i2_23) - (0.382683432365 * r2_23));
          tmpi = ((0.923879532511 * r2_23) + (0.382683432365 * i2_23));
          r1_11 = (r2_21 + tmpr);
          i1_11 = (i2_21 - tmpi);
          r1_27 = (r2_21 - tmpr);
          i1_27 = (i2_21 + tmpi);
          tmpr = (0.707106781187 * (i2_27 - r2_27));
          tmpi = (0.707106781187 * (r2_27 + i2_27));
          r1_13 = (r2_25 + tmpr);
          i1_13 = (i2_25 - tmpi);
          r1_29 = (r2_25 - tmpr);
          i1_29 = (i2_25 + tmpi);
          tmpr = ((0.382683432365 * i2_31) - (0.923879532511 * r2_31));
          tmpi = ((0.382683432365 * r2_31) + (0.923879532511 * i2_31));
          r1_15 = (r2_29 + tmpr);
          i1_15 = (i2_29 - tmpi);
          r1_31 = (r2_29 - tmpr);
          i1_31 = (i2_29 + tmpi);
        }
        drace_write(&c_re(kp[0 * m]), omp_get_thread_num(), 1, 4444);
        c_re(kp[0 * m]) = (r1_0 + r1_1);
        drace_write(&c_im(kp[0 * m]), omp_get_thread_num(), 1, 4445);
        c_im(kp[0 * m]) = (i1_0 + i1_1);
        drace_write(&c_re(kp[16 * m]), omp_get_thread_num(), 1, 4446);
        c_re(kp[16 * m]) = (r1_0 - r1_1);
        drace_write(&c_im(kp[16 * m]), omp_get_thread_num(), 1, 4447);
        c_im(kp[16 * m]) = (i1_0 - i1_1);
        tmpr = ((0.980785280403 * r1_3) + (0.195090322016 * i1_3));
        tmpi = ((0.980785280403 * i1_3) - (0.195090322016 * r1_3));
        drace_write(&c_re(kp[1 * m]), omp_get_thread_num(), 1, 4450);
        c_re(kp[1 * m]) = (r1_2 + tmpr);
        drace_write(&c_im(kp[1 * m]), omp_get_thread_num(), 1, 4451);
        c_im(kp[1 * m]) = (i1_2 + tmpi);
        drace_write(&c_re(kp[17 * m]), omp_get_thread_num(), 1, 4452);
        c_re(kp[17 * m]) = (r1_2 - tmpr);
        drace_write(&c_im(kp[17 * m]), omp_get_thread_num(), 1, 4453);
        c_im(kp[17 * m]) = (i1_2 - tmpi);
        tmpr = ((0.923879532511 * r1_5) + (0.382683432365 * i1_5));
        tmpi = ((0.923879532511 * i1_5) - (0.382683432365 * r1_5));
        drace_write(&c_re(kp[2 * m]), omp_get_thread_num(), 1, 4456);
        c_re(kp[2 * m]) = (r1_4 + tmpr);
        drace_write(&c_im(kp[2 * m]), omp_get_thread_num(), 1, 4457);
        c_im(kp[2 * m]) = (i1_4 + tmpi);
        drace_write(&c_re(kp[18 * m]), omp_get_thread_num(), 1, 4458);
        c_re(kp[18 * m]) = (r1_4 - tmpr);
        drace_write(&c_im(kp[18 * m]), omp_get_thread_num(), 1, 4459);
        c_im(kp[18 * m]) = (i1_4 - tmpi);
        tmpr = ((0.831469612303 * r1_7) + (0.55557023302 * i1_7));
        tmpi = ((0.831469612303 * i1_7) - (0.55557023302 * r1_7));
        drace_write(&c_re(kp[3 * m]), omp_get_thread_num(), 1, 4462);
        c_re(kp[3 * m]) = (r1_6 + tmpr);
        drace_write(&c_im(kp[3 * m]), omp_get_thread_num(), 1, 4463);
        c_im(kp[3 * m]) = (i1_6 + tmpi);
        drace_write(&c_re(kp[19 * m]), omp_get_thread_num(), 1, 4464);
        c_re(kp[19 * m]) = (r1_6 - tmpr);
        drace_write(&c_im(kp[19 * m]), omp_get_thread_num(), 1, 4465);
        c_im(kp[19 * m]) = (i1_6 - tmpi);
        tmpr = (0.707106781187 * (r1_9 + i1_9));
        tmpi = (0.707106781187 * (i1_9 - r1_9));
        drace_write(&c_re(kp[4 * m]), omp_get_thread_num(), 1, 4468);
        c_re(kp[4 * m]) = (r1_8 + tmpr);
        drace_write(&c_im(kp[4 * m]), omp_get_thread_num(), 1, 4469);
        c_im(kp[4 * m]) = (i1_8 + tmpi);
        drace_write(&c_re(kp[20 * m]), omp_get_thread_num(), 1, 4470);
        c_re(kp[20 * m]) = (r1_8 - tmpr);
        drace_write(&c_im(kp[20 * m]), omp_get_thread_num(), 1, 4471);
        c_im(kp[20 * m]) = (i1_8 - tmpi);
        tmpr = ((0.55557023302 * r1_11) + (0.831469612303 * i1_11));
        tmpi = ((0.55557023302 * i1_11) - (0.831469612303 * r1_11));
        drace_write(&c_re(kp[5 * m]), omp_get_thread_num(), 1, 4474);
        c_re(kp[5 * m]) = (r1_10 + tmpr);
        drace_write(&c_im(kp[5 * m]), omp_get_thread_num(), 1, 4475);
        c_im(kp[5 * m]) = (i1_10 + tmpi);
        drace_write(&c_re(kp[21 * m]), omp_get_thread_num(), 1, 4476);
        c_re(kp[21 * m]) = (r1_10 - tmpr);
        drace_write(&c_im(kp[21 * m]), omp_get_thread_num(), 1, 4477);
        c_im(kp[21 * m]) = (i1_10 - tmpi);
        tmpr = ((0.382683432365 * r1_13) + (0.923879532511 * i1_13));
        tmpi = ((0.382683432365 * i1_13) - (0.923879532511 * r1_13));
        drace_write(&c_re(kp[6 * m]), omp_get_thread_num(), 1, 4480);
        c_re(kp[6 * m]) = (r1_12 + tmpr);
        drace_write(&c_im(kp[6 * m]), omp_get_thread_num(), 1, 4481);
        c_im(kp[6 * m]) = (i1_12 + tmpi);
        drace_write(&c_re(kp[22 * m]), omp_get_thread_num(), 1, 4482);
        c_re(kp[22 * m]) = (r1_12 - tmpr);
        drace_write(&c_im(kp[22 * m]), omp_get_thread_num(), 1, 4483);
        c_im(kp[22 * m]) = (i1_12 - tmpi);
        tmpr = ((0.195090322016 * r1_15) + (0.980785280403 * i1_15));
        tmpi = ((0.195090322016 * i1_15) - (0.980785280403 * r1_15));
        drace_write(&c_re(kp[7 * m]), omp_get_thread_num(), 1, 4486);
        c_re(kp[7 * m]) = (r1_14 + tmpr);
        drace_write(&c_im(kp[7 * m]), omp_get_thread_num(), 1, 4487);
        c_im(kp[7 * m]) = (i1_14 + tmpi);
        drace_write(&c_re(kp[23 * m]), omp_get_thread_num(), 1, 4488);
        c_re(kp[23 * m]) = (r1_14 - tmpr);
        drace_write(&c_im(kp[23 * m]), omp_get_thread_num(), 1, 4489);
        c_im(kp[23 * m]) = (i1_14 - tmpi);
        drace_write(&c_re(kp[8 * m]), omp_get_thread_num(), 1, 4490);
        c_re(kp[8 * m]) = (r1_16 + i1_17);
        drace_write(&c_im(kp[8 * m]), omp_get_thread_num(), 1, 4491);
        c_im(kp[8 * m]) = (i1_16 - r1_17);
        drace_write(&c_re(kp[24 * m]), omp_get_thread_num(), 1, 4492);
        c_re(kp[24 * m]) = (r1_16 - i1_17);
        drace_write(&c_im(kp[24 * m]), omp_get_thread_num(), 1, 4493);
        c_im(kp[24 * m]) = (i1_16 + r1_17);
        tmpr = ((0.980785280403 * i1_19) - (0.195090322016 * r1_19));
        tmpi = ((0.980785280403 * r1_19) + (0.195090322016 * i1_19));
        drace_write(&c_re(kp[9 * m]), omp_get_thread_num(), 1, 4496);
        c_re(kp[9 * m]) = (r1_18 + tmpr);
        drace_write(&c_im(kp[9 * m]), omp_get_thread_num(), 1, 4497);
        c_im(kp[9 * m]) = (i1_18 - tmpi);
        drace_write(&c_re(kp[25 * m]), omp_get_thread_num(), 1, 4498);
        c_re(kp[25 * m]) = (r1_18 - tmpr);
        drace_write(&c_im(kp[25 * m]), omp_get_thread_num(), 1, 4499);
        c_im(kp[25 * m]) = (i1_18 + tmpi);
        tmpr = ((0.923879532511 * i1_21) - (0.382683432365 * r1_21));
        tmpi = ((0.923879532511 * r1_21) + (0.382683432365 * i1_21));
        drace_write(&c_re(kp[10 * m]), omp_get_thread_num(), 1, 4502);
        c_re(kp[10 * m]) = (r1_20 + tmpr);
        drace_write(&c_im(kp[10 * m]), omp_get_thread_num(), 1, 4503);
        c_im(kp[10 * m]) = (i1_20 - tmpi);
        drace_write(&c_re(kp[26 * m]), omp_get_thread_num(), 1, 4504);
        c_re(kp[26 * m]) = (r1_20 - tmpr);
        drace_write(&c_im(kp[26 * m]), omp_get_thread_num(), 1, 4505);
        c_im(kp[26 * m]) = (i1_20 + tmpi);
        tmpr = ((0.831469612303 * i1_23) - (0.55557023302 * r1_23));
        tmpi = ((0.831469612303 * r1_23) + (0.55557023302 * i1_23));
        drace_write(&c_re(kp[11 * m]), omp_get_thread_num(), 1, 4508);
        c_re(kp[11 * m]) = (r1_22 + tmpr);
        drace_write(&c_im(kp[11 * m]), omp_get_thread_num(), 1, 4509);
        c_im(kp[11 * m]) = (i1_22 - tmpi);
        drace_write(&c_re(kp[27 * m]), omp_get_thread_num(), 1, 4510);
        c_re(kp[27 * m]) = (r1_22 - tmpr);
        drace_write(&c_im(kp[27 * m]), omp_get_thread_num(), 1, 4511);
        c_im(kp[27 * m]) = (i1_22 + tmpi);
        tmpr = (0.707106781187 * (i1_25 - r1_25));
        tmpi = (0.707106781187 * (r1_25 + i1_25));
        drace_write(&c_re(kp[12 * m]), omp_get_thread_num(), 1, 4514);
        c_re(kp[12 * m]) = (r1_24 + tmpr);
        drace_write(&c_im(kp[12 * m]), omp_get_thread_num(), 1, 4515);
        c_im(kp[12 * m]) = (i1_24 - tmpi);
        drace_write(&c_re(kp[28 * m]), omp_get_thread_num(), 1, 4516);
        c_re(kp[28 * m]) = (r1_24 - tmpr);
        drace_write(&c_im(kp[28 * m]), omp_get_thread_num(), 1, 4517);
        c_im(kp[28 * m]) = (i1_24 + tmpi);
        tmpr = ((0.55557023302 * i1_27) - (0.831469612303 * r1_27));
        tmpi = ((0.55557023302 * r1_27) + (0.831469612303 * i1_27));
        drace_write(&c_re(kp[13 * m]), omp_get_thread_num(), 1, 4520);
        c_re(kp[13 * m]) = (r1_26 + tmpr);
        drace_write(&c_im(kp[13 * m]), omp_get_thread_num(), 1, 4521);
        c_im(kp[13 * m]) = (i1_26 - tmpi);
        drace_write(&c_re(kp[29 * m]), omp_get_thread_num(), 1, 4522);
        c_re(kp[29 * m]) = (r1_26 - tmpr);
        drace_write(&c_im(kp[29 * m]), omp_get_thread_num(), 1, 4523);
        c_im(kp[29 * m]) = (i1_26 + tmpi);
        tmpr = ((0.382683432365 * i1_29) - (0.923879532511 * r1_29));
        tmpi = ((0.382683432365 * r1_29) + (0.923879532511 * i1_29));
        drace_write(&c_re(kp[14 * m]), omp_get_thread_num(), 1, 4526);
        c_re(kp[14 * m]) = (r1_28 + tmpr);
        drace_write(&c_im(kp[14 * m]), omp_get_thread_num(), 1, 4527);
        c_im(kp[14 * m]) = (i1_28 - tmpi);
        drace_write(&c_re(kp[30 * m]), omp_get_thread_num(), 1, 4528);
        c_re(kp[30 * m]) = (r1_28 - tmpr);
        drace_write(&c_im(kp[30 * m]), omp_get_thread_num(), 1, 4529);
        c_im(kp[30 * m]) = (i1_28 + tmpi);
        tmpr = ((0.195090322016 * i1_31) - (0.980785280403 * r1_31));
        tmpi = ((0.195090322016 * r1_31) + (0.980785280403 * i1_31));
        drace_write(&c_re(kp[15 * m]), omp_get_thread_num(), 1, 4532);
        c_re(kp[15 * m]) = (r1_30 + tmpr);
        drace_write(&c_im(kp[15 * m]), omp_get_thread_num(), 1, 4533);
        c_im(kp[15 * m]) = (i1_30 - tmpi);
        drace_write(&c_re(kp[31 * m]), omp_get_thread_num(), 1, 4534);
        c_re(kp[31 * m]) = (r1_30 - tmpr);
        drace_write(&c_im(kp[31 * m]), omp_get_thread_num(), 1, 4535);
        c_im(kp[31 * m]) = (i1_30 + tmpi);
      }
    }
  } else {
    int ab = (a + b) / 2;
    fft_twiddle_32_seq(a, ab, in, out, W, nW, nWdn, m);
    fft_twiddle_32_seq(ab, b, in, out, W, nW, nWdn, m);
  }
}
void fft_unshuffle_32(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 32;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4552);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4552);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4553);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4553);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4556);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4556);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4557);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4557);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4560);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4560);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4561);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4561);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4564);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4564);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4565);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4565);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4568);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4568);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4569);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4569);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4572);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4572);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4573);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4573);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4576);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4576);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4577);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4577);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4580);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4580);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4581);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4581);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4584);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4584);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4585);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4585);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4588);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4588);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4589);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4589);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4592);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4592);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4593);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4593);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4596);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4596);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4597);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4597);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4600);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4600);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4601);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4601);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4604);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4604);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4605);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4605);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4608);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4608);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4609);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4609);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4612);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4612);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4613);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4613);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
#pragma omp task untied
    fft_unshuffle_32(a, ab, in, out, m);
#pragma omp task untied
    fft_unshuffle_32(ab, b, in, out, m);
#pragma omp taskwait
  }
}
void fft_unshuffle_32_seq(int a, int b, COMPLEX *in, COMPLEX *out, int m) {
  int i;
  const COMPLEX *ip;
  COMPLEX *jp;
  if ((b - a) < 128) {
    ip = in + a * 32;
    for (i = a; i < b; ++i) {
      jp = out + i;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4633);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4633);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4634);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4634);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4637);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4637);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4638);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4638);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4641);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4641);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4642);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4642);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4645);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4645);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4646);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4646);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4649);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4649);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4650);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4650);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4653);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4653);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4654);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4654);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4657);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4657);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4658);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4658);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4661);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4661);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4662);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4662);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4665);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4665);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4666);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4666);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4669);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4669);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4670);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4670);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4673);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4673);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4674);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4674);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4677);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4677);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4678);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4678);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4681);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4681);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4682);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4682);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4685);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4685);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4686);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4686);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4689);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4689);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4690);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4690);
      jp[m] = ip[1];
      ip += 2;
      jp += 2 * m;
      drace_read((void *)&ip[0], omp_get_thread_num(), 1, 4693);
      drace_write(&jp[0], omp_get_thread_num(), 1, 4693);
      jp[0] = ip[0];
      drace_read((void *)&ip[1], omp_get_thread_num(), 1, 4694);
      drace_write(&jp[m], omp_get_thread_num(), 1, 4694);
      jp[m] = ip[1];
      ip += 2;
    }
  } else {
    int ab = (a + b) / 2;
    fft_unshuffle_32_seq(a, ab, in, out, m);
    fft_unshuffle_32_seq(ab, b, in, out, m);
  }
}
void fft_aux(int n, COMPLEX *in, COMPLEX *out, int *factors, COMPLEX *W,
             int nW) {
  int r, m;
  int k;
  if (n == 32) {
    fft_base_32(in, out);
    return;
  }
  if (n == 16) {
    fft_base_16(in, out);
    return;
  }
  if (n == 8) {
    fft_base_8(in, out);
    return;
  }
  if (n == 4) {
    fft_base_4(in, out);
    return;
  }
  if (n == 2) {
    fft_base_2(in, out);
    return;
  }
  drace_read(factors, omp_get_thread_num(), 1, 4727);
  r = *factors;
  m = n / r;
  if (r < n) {
    if (r == 32) {
#pragma omp task untied
      fft_unshuffle_32(0, m, in, out, m);
    } else if (r == 16) {
#pragma omp task untied
      fft_unshuffle_16(0, m, in, out, m);
    } else if (r == 8) {
#pragma omp task untied
      fft_unshuffle_8(0, m, in, out, m);
    } else if (r == 4) {
#pragma omp task untied
      fft_unshuffle_4(0, m, in, out, m);
    } else if (r == 2) {
#pragma omp task untied
      fft_unshuffle_2(0, m, in, out, m);
    } else {
      unshuffle(0, m, in, out, r, m);
    }
#pragma omp taskwait
    for (k = 0; k < n; k += m) {
#pragma omp task untied
      fft_aux(m, out + k, in + k, factors + 1, W, nW);
    }
#pragma omp taskwait
  }
  if (r == 2) {
#pragma omp task untied
    fft_twiddle_2(0, m, in, out, W, nW, nW / n, m);
  } else if (r == 4) {
#pragma omp task untied
    fft_twiddle_4(0, m, in, out, W, nW, nW / n, m);
  } else if (r == 8) {
#pragma omp task untied
    fft_twiddle_8(0, m, in, out, W, nW, nW / n, m);
  } else if (r == 16) {
#pragma omp task untied
    fft_twiddle_16(0, m, in, out, W, nW, nW / n, m);
  } else if (r == 32) {
#pragma omp task untied
    fft_twiddle_32(0, m, in, out, W, nW, nW / n, m);
  } else {
#pragma omp task untied
    fft_twiddle_gen(0, m, in, out, W, nW, nW / n, r, m);
  }
#pragma omp taskwait
  return;
}
void fft_aux_seq(int n, COMPLEX *in, COMPLEX *out, int *factors, COMPLEX *W,
                 int nW) {
  int r, m;
  int k;
  if (n == 32) {
    fft_base_32(in, out);
    return;
  }
  if (n == 16) {
    fft_base_16(in, out);
    return;
  }
  if (n == 8) {
    fft_base_8(in, out);
    return;
  }
  if (n == 4) {
    fft_base_4(in, out);
    return;
  }
  if (n == 2) {
    fft_base_2(in, out);
    return;
  }
  drace_read(factors, omp_get_thread_num(), 1, 4801);
  r = *factors;
  m = n / r;
  if (r < n) {
    if (r == 32) {
      fft_unshuffle_32_seq(0, m, in, out, m);
    } else if (r == 16) {
      fft_unshuffle_16_seq(0, m, in, out, m);
    } else if (r == 8) {
      fft_unshuffle_8_seq(0, m, in, out, m);
    } else if (r == 4) {
      fft_unshuffle_4_seq(0, m, in, out, m);
    } else if (r == 2) {
      fft_unshuffle_2_seq(0, m, in, out, m);
    } else {
      unshuffle_seq(0, m, in, out, r, m);
    }
    for (k = 0; k < n; k += m) {
      fft_aux_seq(m, out + k, in + k, factors + 1, W, nW);
    }
  }
  if (r == 2) {
    fft_twiddle_2_seq(0, m, in, out, W, nW, nW / n, m);
  } else if (r == 4) {
    fft_twiddle_4_seq(0, m, in, out, W, nW, nW / n, m);
  } else if (r == 8) {
    fft_twiddle_8_seq(0, m, in, out, W, nW, nW / n, m);
  } else if (r == 16) {
    fft_twiddle_16_seq(0, m, in, out, W, nW, nW / n, m);
  } else if (r == 32) {
    fft_twiddle_32_seq(0, m, in, out, W, nW, nW / n, m);
  } else {
    fft_twiddle_gen_seq(0, m, in, out, W, nW, nW / n, r, m);
  }
  return;
}
void fft(int n, COMPLEX *in, COMPLEX *out) {
  int factors[40];
  int *p = factors;
  int l = n;
  int r;
  COMPLEX *W;
  bots_message("Computing coefficients ");
  W = (COMPLEX *)malloc((n + 1) * sizeof(COMPLEX));
#pragma omp parallel
#pragma omp single
#pragma omp task untied
  {
    drace_read(&n, omp_get_thread_num(), 1, 4847);
    drace_read(&W, omp_get_thread_num(), 1, 4847);
    compute_w_coefficients(n, 0, n / 2, W); //phase id:1
  }
  bots_message(" completed!\n");
  do {
    r = factor(l);
    *p++ = r;
    l /= r;
  } while (l > 1);
  bots_message("Computing FFT ");
#pragma omp parallel
#pragma omp single
#pragma omp task untied
  {
    drace_read(&n, omp_get_thread_num(), 3, 4858);
    drace_read(&in, omp_get_thread_num(), 3, 4858);
    drace_read(&out, omp_get_thread_num(), 3, 4858);
    drace_read(&W, omp_get_thread_num(), 3, 4858);
    fft_aux(n, in, out, factors, W, n); //phase id:3
  }
  bots_message(" completed!\n");
  free(W);
  return;
}
void fft_seq(int n, COMPLEX *in, COMPLEX *out) {
  int factors[40];
  int *p = factors;
  int l = n;
  int r;
  COMPLEX *W;
  W = (COMPLEX *)malloc((n + 1) * sizeof(COMPLEX));
  compute_w_coefficients_seq(n, 0, n / 2, W);
  do {
    r = factor(l);
    *p++ = r;
    l /= r;
  } while (l > 1);
  fft_aux_seq(n, in, out, factors, W, n);
  free(W);
  return;
}
int test_correctness(int n, COMPLEX *out1, COMPLEX *out2) {
  int i;
  double a, d, error = 0.0;
  for (i = 0; i < n; ++i) {
    a = sqrt((c_re(out1[i]) - c_re(out2[i])) * (c_re(out1[i]) - c_re(out2[i])) +
             (c_im(out1[i]) - c_im(out2[i])) * (c_im(out1[i]) - c_im(out2[i])));
    d = sqrt(c_re(out2[i]) * c_re(out2[i]) + c_im(out2[i]) * c_im(out2[i]));
    if (d < -1.0e-10 || d > 1.0e-10) {
      a /= d;
    }
    if (a > error) {
      error = a;
    }
  }
  bots_message("relative error=%e\n", error);
  if (error > 1e-3) {
    return BOTS_RESULT_UNSUCCESSFUL;
  } else {
    return BOTS_RESULT_SUCCESSFUL;
  }
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stddef.h>
#include <memory.h>
#include <sys/time.h>
#include <libgen.h>
#ifndef _COMMON_H
#define _COMMON_H
#ifndef CC
#define CC ""
#endif
#ifndef CFLAGS
#define CFLAGS ""
#endif
#ifndef LD
#define LD ""
#endif
#ifndef LDFLAGS
#define LDFLAGS ""
#endif
#ifndef CDATE
#define CDATE ""
#endif
#ifndef CMESSAGE
#define CMESSAGE ""
#endif
#define BOTS_ERROR 0
#define BOTS_ERROR_NOT_ENOUGH_MEMORY 1
#define BOTS_ERROR_UNRECOGNIZED_PARAMETER 2
#define BOTS_WARNING 0
void bots_get_date(char *str);
void bots_get_architecture(char *str);
void bots_get_load_average(char *str);
void bots_print_results(void);
#define BOTS_TMP_STR_SZ 256
#endif
#define BOTS_PARAM_TYPE_NONE 0
#define BOTS_PARAM_TYPE_INT 1
#define BOTS_PARAM_TYPE_BOOL 2
#define BOTS_PARAM_TYPE_STR 3
#ifdef _OPENMP
#include <omp.h>
#else
#define omp_get_max_threads() 1
#define omp_get_thread_num() 0
#define omp_set_num_threads(x)
#endif
void bots_print_usage(void);
void bots_print_usage_option(char opt, int type, char *description, char *val,
                             int subc, char **subv);
void bots_initialize();
void bots_finalize();
void bots_sequential_ini();
long bots_sequential();
void bots_sequential_fini();
int bots_check_result();
void bots_print_usage_specific();
void bots_get_params_specific(int argc, char **argv);
void bots_set_info();
void bots_get_params_common(int argc, char **argv);
void bots_get_params(int argc, char **argv);
int bots_sequential_flag = FALSE;
int bots_check_flag = FALSE;
bots_verbose_mode_t bots_verbose_mode = BOTS_VERBOSE_DEFAULT;
int bots_result = BOTS_RESULT_NOT_REQUESTED;
int bots_output_format = 1;
int bots_print_header = FALSE;
char bots_name[BOTS_TMP_STR_SZ];
char bots_execname[BOTS_TMP_STR_SZ];
char bots_parameters[BOTS_TMP_STR_SZ];
char bots_model[BOTS_TMP_STR_SZ];
char bots_resources[BOTS_TMP_STR_SZ];
char bots_exec_date[BOTS_TMP_STR_SZ];
char bots_exec_message[BOTS_TMP_STR_SZ];
char bots_comp_date[BOTS_TMP_STR_SZ];
char bots_comp_message[BOTS_TMP_STR_SZ];
char bots_cc[BOTS_TMP_STR_SZ];
char bots_cflags[BOTS_TMP_STR_SZ];
char bots_ld[BOTS_TMP_STR_SZ];
char bots_ldflags[BOTS_TMP_STR_SZ];
char bots_cutoff[BOTS_TMP_STR_SZ];
double bots_time_program = 0.0;
double bots_time_sequential = 0.0;
unsigned long long bots_number_of_tasks = 0;
#ifndef BOTS_APP_NAME
#error "Application name must be defined (#define BOTS_APP_NAME)"
#endif
#ifndef BOTS_APP_PARAMETERS_DESC
#define BOTS_APP_PARAMETERS_DESC ""
#endif
#ifndef BOTS_APP_PARAMETERS_LIST
#define BOTS_APP_PARAMETERS_LIST
#endif
#ifndef BOTS_APP_INIT
#define BOTS_APP_INIT
#endif
#ifndef BOTS_APP_FINI
#define BOTS_APP_FINI
#endif
#ifndef KERNEL_CALL
#error "Initial kernell call must be specified (#define KERNEL_CALL)"
#endif
#ifndef KERNEL_INIT
#define KERNEL_INIT
#endif
#ifndef KERNEL_FINI
#define KERNEL_FINI
#endif
#ifndef KERNEL_SEQ_INIT
#define KERNEL_SEQ_INIT
#endif
#ifndef KERNEL_SEQ_FINI
#define KERNEL_SEQ_FINI
#endif
#ifndef BOTS_MODEL_DESC
#define BOTS_MODEL_DESC "Unknown"
#endif
#ifdef BOTS_APP_USES_ARG_SIZE
#ifndef BOTS_APP_DEF_ARG_SIZE
#error                                                                         \
    "Default vaule for argument size must be specified (#define BOTS_APP_DEF_ARG_SIZE)"
#endif
#ifndef BOTS_APP_DESC_ARG_SIZE
#error                                                                         \
    "Help description for argument size must be specified (#define BOTS_APP_DESC_ARG_SIZE)"
#endif
int bots_arg_size = BOTS_APP_DEF_ARG_SIZE;
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_1
#ifndef BOTS_APP_DEF_ARG_SIZE_1
#error                                                                         \
    "Default vaule for argument size must be specified (#define BOTS_APP_DEF_ARG_SIZE_1)"
#endif
#ifndef BOTS_APP_DESC_ARG_SIZE_1
#error                                                                         \
    "Help description for argument size must be specified (#define BOTS_APP_DESC_ARG_SIZE_1)"
#endif
int bots_arg_size_1 = BOTS_APP_DEF_ARG_SIZE_1;
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_2
#ifndef BOTS_APP_DEF_ARG_SIZE_2
#error                                                                         \
    "Default vaule for argument size must be specified (#define BOTS_APP_DEF_ARG_SIZE_2)"
#endif
#ifndef BOTS_APP_DESC_ARG_SIZE_2
#error                                                                         \
    "Help description for argument size must be specified (#define BOTS_APP_DESC_ARG_SIZE_2)"
#endif
int bots_arg_size_2 = BOTS_APP_DEF_ARG_SIZE_2;
#endif
#ifdef BOTS_APP_USES_ARG_REPETITIONS
#ifndef BOTS_APP_DEF_ARG_REPETITIONS
#error                                                                         \
    "Default vaule for argument repetitions must be specified (#define BOTS_APP_DEF_ARG_REPETITIONS)"
#endif
#ifndef BOTS_APP_DESC_ARG_REPETITIONS
#error                                                                         \
    "Help description for argument repetitions must be specified (#define BOTS_APP_DESC_ARG_REPETITIONS)"
#endif
int bots_arg_repetitions = BOTS_APP_DEF_ARG_REPETITIONS;
#endif
#ifdef BOTS_APP_USES_ARG_FILE
#ifndef BOTS_APP_DESC_ARG_FILE
#error                                                                         \
    "Help description for argument file must be specified (#define BOTS_APP_DESC_ARG_FILE)"
#endif
char bots_arg_file[255] = "";
#endif
#ifdef BOTS_APP_USES_ARG_BLOCK
#ifndef BOTS_APP_DEF_ARG_BLOCK
#error                                                                         \
    "Default value for argument block must be specified (#define BOTS_APP_DEF_ARG_BLOCK)"
#endif
#ifndef BOTS_APP_DESC_ARG_BLOCK
#error                                                                         \
    "Help description for argument block must be specified (#define BOTS_APP_DESC_ARG_BLOCK)"
#endif
int bots_arg_block = BOTS_APP_DEF_ARG_BLOCK;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF
#ifndef BOTS_APP_DEF_ARG_CUTOFF
#error                                                                         \
    "Default value for argument cutoff  must be specified (#define BOTS_APP_DEF_ARG_CUTOFF)"
#endif
#ifndef BOTS_APP_DESC_ARG_CUTOFF
#error                                                                         \
    "Help description for argument cutoff must be specified (#define BOTS_APP_DESC_ARG_CUTOFF)"
#endif
int bots_app_cutoff_value = BOTS_APP_DEF_ARG_CUTOFF;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_1
#ifndef BOTS_APP_DEF_ARG_CUTOFF_1
#error                                                                         \
    "Default value for argument cutoff  must be specified (#define BOTS_APP_DEF_ARG_CUTOFF_1)"
#endif
#ifndef BOTS_APP_DESC_ARG_CUTOFF_1
#error                                                                         \
    "Help description for argument cutoff must be specified (#define BOTS_APP_DESC_ARG_CUTOFF_1)"
#endif
int bots_app_cutoff_value_1 = BOTS_APP_DEF_ARG_CUTOFF_1;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_2
#ifndef BOTS_APP_DEF_ARG_CUTOFF_2
#error                                                                         \
    "Default value for argument cutoff  must be specified (#define BOTS_APP_DEF_ARG_CUTOFF_2)"
#endif
#ifndef BOTS_APP_DESC_ARG_CUTOFF_2
#error                                                                         \
    "Help description for argument cutoff must be specified (#define BOTS_APP_DESC_ARG_CUTOFF_2)"
#endif
int bots_app_cutoff_value_2 = BOTS_APP_DEF_ARG_CUTOFF_2;
#endif
#if defined(MANUAL_CUTOFF) || defined(IF_CUTOFF) || defined(FINAL_CUTOFF)
int bots_cutoff_value = BOTS_CUTOFF_DEF_VALUE;
#endif
void bots_print_usage() {
  fprintf(stderr, "\n");
  fprintf(stderr, "Usage: %s -[options]\n", bots_execname);
  fprintf(stderr, "\n");
  fprintf(stderr, "Where options are:\n");
#ifdef BOTS_APP_USES_REPETITIONS
  fprintf(stderr,
          "  -r <value> : Set the number of repetitions (default = 1).\n");
#endif
#ifdef BOTS_APP_USES_ARG_SIZE
  fprintf(stderr, "  -n <size>  : " BOTS_APP_DESC_ARG_SIZE "\n");
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_1
  fprintf(stderr, "  -m <size>  : " BOTS_APP_DESC_ARG_SIZE_1 "\n");
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_2
  fprintf(stderr, "  -l <size>  : " BOTS_APP_DESC_ARG_SIZE_2 "\n");
#endif
#ifdef BOTS_APP_USES_ARG_FILE
  fprintf(stderr, "  -f <file>  : " BOTS_APP_DESC_ARG_FILE "\n");
#endif
#if defined(MANUAL_CUTOFF) || defined(IF_CUTOFF) || defined(FINAL_CUTOFF)
  fprintf(stderr, "  -x <value> : OpenMP tasks cut-off value (default=%d)\n",
          BOTS_CUTOFF_DEF_VALUE);
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF
  fprintf(stderr, "  -y <value> : " BOTS_APP_DESC_ARG_CUTOFF "(default=%d)\n",
          BOTS_APP_DEF_ARG_CUTOFF);
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_1
  fprintf(stderr, "  -a <value> : " BOTS_APP_DESC_ARG_CUTOFF_1 "(default=%d)\n",
          BOTS_APP_DEF_ARG_CUTOFF_1);
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_2
  fprintf(stderr, "  -b <value> : " BOTS_APP_DESC_ARG_CUTOFF_2 "(default=%d)\n",
          BOTS_APP_DEF_ARG_CUTOFF_2);
#endif
  fprintf(stderr, "\n");
  fprintf(stderr, "  -e <str>   : Include 'str' execution message.\n");
  fprintf(stderr, "  -v <level> : Set verbose level (default = 1).\n");
  fprintf(stderr, "               0 - none.\n");
  fprintf(stderr, "               1 - default.\n");
  fprintf(stderr, "               2 - debug.\n");
  fprintf(stderr, "  -o <value> : Set output format mode (default = 1).\n");
  fprintf(stderr, "               0 - no benchmark output.\n");
  fprintf(stderr, "               1 - detailed list format.\n");
  fprintf(stderr, "               2 - detailed row format.\n");
  fprintf(stderr, "               3 - abridged list format.\n");
  fprintf(stderr, "               4 - abridged row format.\n");
  fprintf(
      stderr,
      "  -z         : Print row header (if output format is a row variant).\n");
  fprintf(stderr, "\n");
#ifdef KERNEL_SEQ_CALL
  fprintf(stderr, "  -s         : Run sequential version.\n");
#endif
#ifdef BOTS_APP_CHECK_USES_SEQ_RESULT
  fprintf(
      stderr,
      "  -c         : Check mode ON (implies running sequential version).\n");
#else
  fprintf(stderr, "  -c         : Check mode ON.\n");
#endif
  fprintf(stderr, "\n");
  fprintf(stderr, "  -h         : Print program's usage (this help).\n");
  fprintf(stderr, "\n");
}
void bots_get_params_common(int argc, char **argv) {
  int i;
  strcpy(bots_execname, basename(argv[0]));
  bots_get_date(bots_exec_date);
  strcpy(bots_exec_message, "");
  for (i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      switch (argv[i][1]) {
#ifdef BOTS_APP_USES_ARG_CUTOFF_1
      case 'a':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_app_cutoff_value_1 = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF_2
      case 'b':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_app_cutoff_value_2 = atoi(argv[i]);
        break;
#endif
      case 'c':
        argv[i][1] = '*';
        bots_check_flag = TRUE;
        break;
      case 'e':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        strcpy(bots_exec_message, argv[i]);
        break;
#ifdef BOTS_APP_USES_ARG_FILE
      case 'f':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        strcpy(bots_arg_file, argv[i]);
        break;
#endif
      case 'h':
        argv[i][1] = '*';
        bots_print_usage();
        exit(100);
#ifdef BOTS_APP_USES_ARG_SIZE_2
      case 'l':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_arg_size_2 = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_SIZE_1
      case 'm':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_arg_size_1 = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_SIZE
      case 'n':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_arg_size = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_BLOCK
#endif
      case 'o':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_output_format = atoi(argv[i]);
        break;
#ifdef BOTS_APP_USES_REPETITIONS
      case 'r':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_arg_repetition = atoi(argv[i]);
        break;
#endif
#ifdef KERNEL_SEQ_CALL
      case 's':
        argv[i][1] = '*';
        bots_sequential_flag = TRUE;
        break;
#endif
      case 'v':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_verbose_mode = (bots_verbose_mode_t)atoi(argv[i]);
#ifndef BOTS_DEBUG
        if (bots_verbose_mode > 1) {
          fprintf(stderr, "Error: Configure the suite using '--debug' option "
                          "in order to use a verbose level greather than 1.\n");
          exit(100);
        }
#endif
        break;
#if defined(MANUAL_CUTOFF) || defined(IF_CUTOFF) || defined(FINAL_CUTOFF)
      case 'x':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_cutoff_value = atoi(argv[i]);
        break;
#endif
#ifdef BOTS_APP_USES_ARG_CUTOFF
      case 'y':
        argv[i][1] = '*';
        i++;
        if (argc == i) {
          bots_print_usage();
          exit(100);
        }
        bots_app_cutoff_value = atoi(argv[i]);
        break;
#endif
      case 'z':
        argv[i][1] = '*';
        bots_print_header = TRUE;
        break;
      default:
        fprintf(stderr, "Error: Unrecognized parameter.\n");
        bots_print_usage();
        exit(100);
      }
    } else {
      fprintf(stderr, "Error: Unrecognized parameter.\n");
      bots_print_usage();
      exit(100);
    }
  }
}
void bots_get_params(int argc, char **argv) {
  bots_get_params_common(argc, argv);
}
void bots_set_info() {
  snprintf(bots_name, BOTS_TMP_STR_SZ, BOTS_APP_NAME);
  snprintf(bots_parameters, BOTS_TMP_STR_SZ,
           BOTS_APP_PARAMETERS_DESC BOTS_APP_PARAMETERS_LIST);
  snprintf(bots_model, BOTS_TMP_STR_SZ, BOTS_MODEL_DESC);
  snprintf(bots_resources, BOTS_TMP_STR_SZ, "%d", omp_get_max_threads());
  snprintf(bots_comp_date, BOTS_TMP_STR_SZ, CDATE);
  snprintf(bots_comp_message, BOTS_TMP_STR_SZ, CMESSAGE);
  snprintf(bots_cc, BOTS_TMP_STR_SZ, CC);
  snprintf(bots_cflags, BOTS_TMP_STR_SZ, CFLAGS);
  snprintf(bots_ld, BOTS_TMP_STR_SZ, LD);
  snprintf(bots_ldflags, BOTS_TMP_STR_SZ, LDFLAGS);
#if defined(MANUAL_CUTOFF)
  snprintf(bots_cutoff, BOTS_TMP_STR_SZ, "manual (%d)", bots_cutoff_value);
#elif defined(IF_CUTOFF)
  snprintf(bots_cutoff, BOTS_TMP_STR_SZ, "pragma-if (%d)", bots_cutoff_value);
#elif defined(FINAL_CUTOFF)
  snprintf(bots_cutoff, BOTS_TMP_STR_SZ, "final (%d)", bots_cutoff_value);
#else
  strcpy(bots_cutoff, "none");
#endif
}
int main(int argc, char *argv[]) {
#ifndef BOTS_APP_SELF_TIMING
  long bots_t_start;
  long bots_t_end;
#endif
  bots_get_params(argc, argv);
  BOTS_APP_INIT;
  bots_set_info();
#ifdef KERNEL_SEQ_CALL
#ifdef BOTS_APP_CHECK_USES_SEQ_RESULT
  if (bots_sequential_flag || bots_check_flag)
#else
  if (bots_sequential_flag)
#endif
  {
    bots_sequential_flag = 1;
    KERNEL_SEQ_INIT;
#ifdef BOTS_APP_SELF_TIMING
    bots_time_sequential = KERNEL_SEQ_CALL;
#else
    bots_t_start = bots_usecs();
    KERNEL_SEQ_CALL;
    bots_t_end = bots_usecs();
    bots_time_sequential = ((double)(bots_t_end - bots_t_start)) / 1000000;
#endif
    KERNEL_SEQ_FINI;
  }
#endif
  KERNEL_INIT;
#ifdef BOTS_APP_SELF_TIMING
  bots_time_program = KERNEL_CALL;
#else
  bots_t_start = bots_usecs();
  KERNEL_CALL;
  bots_t_end = bots_usecs();
  bots_time_program = ((double)(bots_t_end - bots_t_start)) / 1000000;
#endif
  KERNEL_FINI;
#ifdef KERNEL_CHECK
  if (bots_check_flag) {
    bots_result = KERNEL_CHECK;
  }
#endif
  BOTS_APP_FINI;
  bots_print_results();
  return (0);
}
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/utsname.h>
#include <sys/resource.h>
void bots_error(int error, char *message) {
  if (message == NULL) {
    switch (error) {
    case BOTS_ERROR:
      fprintf(stderr, "Error (%d): %s\n", error, "Unspecified error.");
      break;
    case BOTS_ERROR_NOT_ENOUGH_MEMORY:
      fprintf(stderr, "Error (%d): %s\n", error, "Not enough memory.");
      break;
    case BOTS_ERROR_UNRECOGNIZED_PARAMETER:
      fprintf(stderr, "Error (%d): %s\n", error, "Unrecognized parameter.");
      bots_print_usage();
      break;
    default:
      fprintf(stderr, "Error (%d): %s\n", error, "Invalid error code.");
      break;
    }
  } else {
    fprintf(stderr, "Error (%d): %s\n", error, message);
  }
  exit(100 + error);
}
void bots_warning(int warning, char *message) {
  if (message == NULL) {
    switch (warning) {
    case BOTS_WARNING:
      fprintf(stderr, "Warning (%d): %s\n", warning, "Unspecified warning.");
      break;
    default:
      fprintf(stderr, "Warning (%d): %s\n", warning, "Invalid warning code.");
      break;
    }
  } else {
    fprintf(stderr, "Warning (%d): %s\n", warning, message);
  }
}
long bots_usecs(void) {
  struct timeval t;
  gettimeofday(&t, NULL);
  return t.tv_sec * 1000000 + t.tv_usec;
}
void bots_get_date(char *str) {
  time_t now;
  time(&now);
  strftime(str, 32, "%Y/%m/%d;%H:%M", gmtime(&now));
}
void bots_get_architecture(char *str) {
  int ncpus = sysconf(_SC_NPROCESSORS_CONF);
  struct utsname architecture;
  uname(&architecture);
  snprintf(str, BOTS_TMP_STR_SZ, "%s-%s;%d", architecture.sysname,
           architecture.machine, ncpus);
}
#if defined(__linux)
void bots_get_load_average(char *str) {
  double loadavg[3];
  getloadavg(loadavg, 3);
  snprintf(str, BOTS_TMP_STR_SZ, "%.2f;%.2f;%.2f", loadavg[0], loadavg[1],
           loadavg[2]);
}
#else
void bots_get_load_average(char *str) { sprintf(str, ";;"); }
#endif
void bots_print_results() {
  char str_name[BOTS_TMP_STR_SZ];
  char str_parameters[BOTS_TMP_STR_SZ];
  char str_model[BOTS_TMP_STR_SZ];
  char str_resources[BOTS_TMP_STR_SZ];
  char str_result[15];
  char str_time_program[15];
  char str_time_sequential[15];
  char str_speed_up[15];
  char str_number_of_tasks[15];
  char str_number_of_tasks_per_second[15];
  char str_exec_date[BOTS_TMP_STR_SZ];
  char str_exec_message[BOTS_TMP_STR_SZ];
  char str_architecture[BOTS_TMP_STR_SZ];
  char str_load_avg[BOTS_TMP_STR_SZ];
  char str_comp_date[BOTS_TMP_STR_SZ];
  char str_comp_message[BOTS_TMP_STR_SZ];
  char str_cc[BOTS_TMP_STR_SZ];
  char str_cflags[BOTS_TMP_STR_SZ];
  char str_ld[BOTS_TMP_STR_SZ];
  char str_ldflags[BOTS_TMP_STR_SZ];
  char str_cutoff[BOTS_TMP_STR_SZ];
  sprintf(str_name, "%s", bots_name);
  sprintf(str_parameters, "%s", bots_parameters);
  sprintf(str_model, "%s", bots_model);
  sprintf(str_cutoff, "%s", bots_cutoff);
  sprintf(str_resources, "%s", bots_resources);
  switch (bots_result) {
  case BOTS_RESULT_NA:
    sprintf(str_result, "n/a");
    break;
  case BOTS_RESULT_SUCCESSFUL:
    sprintf(str_result, "successful");
    break;
  case BOTS_RESULT_UNSUCCESSFUL:
    sprintf(str_result, "UNSUCCESSFUL");
    break;
  case BOTS_RESULT_NOT_REQUESTED:
    sprintf(str_result, "Not requested");
    break;
  default:
    sprintf(str_result, "error");
    break;
  }
  sprintf(str_time_program, "%f", bots_time_program);
  if (bots_sequential_flag) {
    sprintf(str_time_sequential, "%f", bots_time_sequential);
  } else {
    sprintf(str_time_sequential, "n/a");
  }
  if (bots_sequential_flag) {
    sprintf(str_speed_up, "%3.2f", bots_time_sequential / bots_time_program);
  } else {
    sprintf(str_speed_up, "n/a");
  }
  sprintf(str_number_of_tasks, "%3.2f", (float)bots_number_of_tasks);
  sprintf(str_number_of_tasks_per_second, "%3.2f",
          (float)bots_number_of_tasks / bots_time_program);
  sprintf(str_exec_date, "%s", bots_exec_date);
  sprintf(str_exec_message, "%s", bots_exec_message);
  bots_get_architecture(str_architecture);
  bots_get_load_average(str_load_avg);
  sprintf(str_comp_date, "%s", bots_comp_date);
  sprintf(str_comp_message, "%s", bots_comp_message);
  sprintf(str_cc, "%s", bots_cc);
  sprintf(str_cflags, "%s", bots_cflags);
  sprintf(str_ld, "%s", bots_ld);
  sprintf(str_ldflags, "%s", bots_ldflags);
  if (bots_print_header) {
    switch (bots_output_format) {
    case 0:
      break;
    case 1:
      break;
    case 2:
      fprintf(stdout, "Benchmark;Parameters;Model;Cutoff;Resources;Result;\
Time;Sequential;Speed-up;\
Nodes;Nodes/Sec;\
Exec Date;Exec Time;Exec Message;\
Architecture;Processors;Load Avg-1;Load Avg-5;Load Avg-15;\
Comp Date;Comp Time;Comp Message;CC;CFLAGS;LD;LDFLAGS\n");
      break;
    case 3:
      break;
    case 4:
      fprintf(stdout, "Benchmark;Parameters;Model;Cutoff;Resources;Result;\
Time;Sequential;Speed-up;\
Nodes;Nodes/Sec;\n");
      break;
    default:
      break;
    }
  }
  switch (bots_output_format) {
  case 0:
    break;
  case 1:
    fprintf(stdout, "\n");
    fprintf(stdout, "Program             = %s\n", str_name);
    fprintf(stdout, "Parameters          = %s\n", str_parameters);
    fprintf(stdout, "Model               = %s\n", str_model);
    fprintf(stdout, "Embedded cut-off    = %s\n", str_cutoff);
    fprintf(stdout, "# of Threads        = %s\n", str_resources);
    fprintf(stdout, "Verification        = %s\n", str_result);
    fprintf(stdout, "Time Program        = %s seconds\n", str_time_program);
    if (bots_sequential_flag) {
      fprintf(stdout, "Time Sequential     = %s seconds\n",
              str_time_sequential);
      fprintf(stdout, "Speed-up            = %s\n", str_speed_up);
    }
    if (bots_number_of_tasks > 0) {
      fprintf(stdout, "Nodes               = %s\n", str_number_of_tasks);
      fprintf(stdout, "Nodes/Sec           = %s\n",
              str_number_of_tasks_per_second);
    }
    fprintf(stdout, "Execution Date      = %s\n", str_exec_date);
    fprintf(stdout, "Execution Message   = %s\n", str_exec_message);
    fprintf(stdout, "Architecture        = %s\n", str_architecture);
    fprintf(stdout, "Load Avg [1:5:15]   = %s\n", str_load_avg);
    fprintf(stdout, "Compilation Date    = %s\n", str_comp_date);
    fprintf(stdout, "Compilation Message = %s\n", str_comp_message);
    fprintf(stdout, "Compiler            = %s\n", str_cc);
    fprintf(stdout, "Compiler Flags      = %s\n", str_cflags);
    fprintf(stdout, "Linker              = %s\n", str_ld);
    fprintf(stdout, "Linker Flags        = %s\n", str_ldflags);
    fflush(stdout);
    break;
  case 2:
    fprintf(stdout, "%s;%s;%s;%s;%s;%s;", str_name, str_parameters, str_model,
            str_cutoff, str_resources, str_result);
    fprintf(stdout, "%s;%s;%s;", str_time_program, str_time_sequential,
            str_speed_up);
    fprintf(stdout, "%s;%s;", str_number_of_tasks,
            str_number_of_tasks_per_second);
    fprintf(stdout, "%s;%s;", str_exec_date, str_exec_message);
    fprintf(stdout, "%s;%s;", str_architecture, str_load_avg);
    fprintf(stdout, "%s;%s;", str_comp_date, str_comp_message);
    fprintf(stdout, "%s;%s;%s;%s;", str_cc, str_cflags, str_ld, str_ldflags);
    fprintf(stdout, "\n");
    break;
  case 3:
    fprintf(stdout, "\n");
    fprintf(stdout, "Program             = %s\n", str_name);
    fprintf(stdout, "Parameters          = %s\n", str_parameters);
    fprintf(stdout, "Model               = %s\n", str_model);
    fprintf(stdout, "Embedded cut-off    = %s\n", str_cutoff);
    fprintf(stdout, "# of Threads        = %s\n", str_resources);
    fprintf(stdout, "Verification        = %s\n", str_result);
    fprintf(stdout, "Time Program        = %s seconds\n", str_time_program);
    if (bots_sequential_flag) {
      fprintf(stdout, "Time Sequential     = %s seconds\n",
              str_time_sequential);
      fprintf(stdout, "Speed-up            = %s\n", str_speed_up);
    }
    if (bots_number_of_tasks > 0) {
      fprintf(stdout, "Nodes               = %s\n", str_number_of_tasks);
      fprintf(stdout, "Nodes/Sec           = %s\n",
              str_number_of_tasks_per_second);
    }
    break;
  case 4:
    fprintf(stdout, "%s;%s;%s;%s;%s;%s;", str_name, str_parameters, str_model,
            str_cutoff, str_resources, str_result);
    fprintf(stdout, "%s;%s;%s;", str_time_program, str_time_sequential,
            str_speed_up);
    fprintf(stdout, "%s;%s;", str_number_of_tasks,
            str_number_of_tasks_per_second);
    fprintf(stdout, "\n");
    break;
  default:
    bots_error(BOTS_ERROR, "No valid output format\n");
    break;
  }
}
