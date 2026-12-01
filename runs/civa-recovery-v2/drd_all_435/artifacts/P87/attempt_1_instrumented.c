#include "drace_c.h"
#define OPEN
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#ifndef _BACKPROP_H_
#define _BACKPROP_H_
#define BIGRND 0x7fffffff
#define ETA 0.3
#define MOMENTUM 0.3
#define NUM_THREAD 8
typedef struct {
  int input_n;
  int hidden_n;
  int output_n;
  float *input_units;
  float *hidden_units;
  float *output_units;
  float *hidden_delta;
  float *output_delta;
  float *target;
  float **input_weights;
  float **hidden_weights;
  float **input_prev_weights;
  float **hidden_prev_weights;
} BPNN;
float drnd(void);
float dpn1(void);
float squash(float x);
float *alloc_1d_dbl(int n);
float **alloc_2d_dbl(int m, int n);
void bpnn_randomize_weights(float **w, int m, int n);
void bpnn_randomize_row(float *w, int m);
void bpnn_zero_weights(float **w, int m, int n);
void bpnn_initialize(int seed);
void bpnn_layerforward(float *l1, float *l2, float **conn, int n1, int n2);
void bpnn_output_error(float *delta, float *target, float *output, int nj,
                       float *err);
void bpnn_hidden_error(float *delta_h, int nh, float *delta_o, int no,
                       float **who, float *hidden, float *err);
void bpnn_adjust_weights(float *delta, int ndelta, float *ly, int nly,
                         float **w, float **oldw);
BPNN *bpnn_create(int n_in, int n_hidden, int n_out);
void bpnn_free(BPNN *net);
void bpnn_train(BPNN *net, float *eo, float *eh);
void bpnn_feedforward(BPNN *net);
void bpnn_save(BPNN *net, const char *filename);
BPNN *bpnn_read(const char *filename);
void bpnn_train_kernel(BPNN *net, float *eo, float *eh);
void load(BPNN *net);
int setup(int argc, char **argv);
#endif
extern void bpnn_layerforward(float *l1, float *l2, float **conn, int n1,
                              int n2);
extern void bpnn_output_error(float *delta, float *target, float *output,
                              int nj, float *err);
extern void bpnn_hidden_error(float *delta_h, int nh, float *delta_o, int no,
                              float **who, float *hidden, float *err);
extern void bpnn_adjust_weights(float *delta, int ndelta, float *ly, int nly,
                                float **w, float **oldw);
extern int setup(int argc, char **argv);
extern float **alloc_2d_dbl(int m, int n);
extern float squash(float x);
double gettime() {
  struct timeval t;
  gettimeofday(&t, NULL);
  return t.tv_sec + t.tv_usec * 1e-6;
}
int main(int argc, char **argv) { return setup(argc, argv); }
void bpnn_train_kernel(BPNN *net, float *eo, float *eh) {
  int in, hid, out;
  float out_err, hid_err;
  in = net->input_n;
  hid = net->hidden_n;
  out = net->output_n;
  printf("Performing CPU computation\n");
  bpnn_layerforward(net->input_units, net->hidden_units, net->input_weights, in,
                    hid);
  bpnn_layerforward(net->hidden_units, net->output_units, net->hidden_weights,
                    hid, out);
  bpnn_output_error(net->output_delta, net->target, net->output_units, out,
                    &out_err);
  bpnn_hidden_error(net->hidden_delta, hid, net->output_delta, out,
                    net->hidden_weights, net->hidden_units, &hid_err);
  if (eo) {
    *eo = out_err;
  }
  if (eh) {
    *eh = hid_err;
  }
  bpnn_adjust_weights(net->output_delta, out, net->hidden_units, hid,
                      net->hidden_weights, net->hidden_prev_weights);
  bpnn_adjust_weights(net->hidden_delta, hid, net->input_units, in,
                      net->input_weights, net->input_prev_weights);
}
#include <fcntl.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#define OPEN
#define ABS(x) (((x) > 0.0) ? (x) : (-(x)))
#define fastcopy(to, from, len)                                                \
  {                                                                            \
    char *_to, *_from;                                                         \
    int _i, _l;                                                                \
    _to = (char *)(to);                                                        \
    _from = (char *)(from);                                                    \
    _l = (len);                                                                \
    for (_i = 0; _i < _l; _i++)                                                \
      *_to++ = *_from++;                                                       \
  }
static int read_full(int fd, void *buf, size_t len) {
  size_t total = 0;
  char *ptr = (char *)buf;
  while (total < len) {
    ssize_t n = read(fd, ptr + total, len - total);
    if (n <= 0) {
      return -1;
    }
    total += (size_t)n;
  }
  return 0;
}
float drnd() { return ((float)rand() / (float)BIGRND); }
float dpn1() { return ((drnd() * 2.0) - 1.0); }
float squash(float x) {
  float m;
  return (1.0 / (1.0 + exp(-x)));
}
float *alloc_1d_dbl(int n) {
  float *new;
  new = (float *)malloc((unsigned)(n * sizeof(float)));
  if (new == NULL) {
    printf("ALLOC_1D_DBL: Couldn't allocate array of floats\n");
    return (NULL);
  }
  return (new);
}
float **alloc_2d_dbl(int m, int n) {
  int i;
  float **new;
  new = (float **)malloc((unsigned)(m * sizeof(float *)));
  if (new == NULL) {
    printf("ALLOC_2D_DBL: Couldn't allocate array of dbl ptrs\n");
    return (NULL);
  }
  for (i = 0; i < m; i++) {
    new[i] = alloc_1d_dbl(n);
  }
  return (new);
}
void bpnn_randomize_weights(float **w, int m, int n) {
  int i, j;
  for (i = 0; i <= m; i++) {
    for (j = 0; j <= n; j++) {
      w[i][j] = (float)((double)rand() / (double)RAND_MAX);
    }
  }
}
void bpnn_randomize_row(float *w, int m) {
  int i;
  for (i = 0; i <= m; i++) {
    w[i] = 0.1;
  }
}
void bpnn_zero_weights(float **w, int m, int n) {
  int i, j;
  for (i = 0; i <= m; i++) {
    for (j = 0; j <= n; j++) {
      w[i][j] = 0.0;
    }
  }
}
void bpnn_initialize(int seed) {
  printf("Random number generator seed: %d\n", seed);
  srand(seed);
}
BPNN *bpnn_internal_create(int n_in, int n_hidden, int n_out) {
  BPNN *newnet;
  newnet = (BPNN *)malloc(sizeof(BPNN));
  if (newnet == NULL) {
    printf("BPNN_CREATE: Couldn't allocate neural network\n");
    return (NULL);
  }
  newnet->input_n = n_in;
  newnet->hidden_n = n_hidden;
  newnet->output_n = n_out;
  newnet->input_units = alloc_1d_dbl(n_in + 1);
  newnet->hidden_units = alloc_1d_dbl(n_hidden + 1);
  newnet->output_units = alloc_1d_dbl(n_out + 1);
  newnet->hidden_delta = alloc_1d_dbl(n_hidden + 1);
  newnet->output_delta = alloc_1d_dbl(n_out + 1);
  newnet->target = alloc_1d_dbl(n_out + 1);
  newnet->input_weights = alloc_2d_dbl(n_in + 1, n_hidden + 1);
  newnet->hidden_weights = alloc_2d_dbl(n_hidden + 1, n_out + 1);
  newnet->input_prev_weights = alloc_2d_dbl(n_in + 1, n_hidden + 1);
  newnet->hidden_prev_weights = alloc_2d_dbl(n_hidden + 1, n_out + 1);
  return (newnet);
}
void bpnn_free(BPNN *net) {
  int n1, n2, i;
  n1 = net->input_n;
  n2 = net->hidden_n;
  free((char *)net->input_units);
  free((char *)net->hidden_units);
  free((char *)net->output_units);
  free((char *)net->hidden_delta);
  free((char *)net->output_delta);
  free((char *)net->target);
  for (i = 0; i <= n1; i++) {
    free((char *)net->input_weights[i]);
    free((char *)net->input_prev_weights[i]);
  }
  free((char *)net->input_weights);
  free((char *)net->input_prev_weights);
  for (i = 0; i <= n2; i++) {
    free((char *)net->hidden_weights[i]);
    free((char *)net->hidden_prev_weights[i]);
  }
  free((char *)net->hidden_weights);
  free((char *)net->hidden_prev_weights);
  free((char *)net);
}
BPNN *bpnn_create(int n_in, int n_hidden, int n_out) {
  BPNN *newnet;
  newnet = bpnn_internal_create(n_in, n_hidden, n_out);
#ifdef INITZERO
  bpnn_zero_weights(newnet->input_weights, n_in, n_hidden);
#else
  bpnn_randomize_weights(newnet->input_weights, n_in, n_hidden);
#endif
  bpnn_randomize_weights(newnet->hidden_weights, n_hidden, n_out);
  bpnn_zero_weights(newnet->input_prev_weights, n_in, n_hidden);
  bpnn_zero_weights(newnet->hidden_prev_weights, n_hidden, n_out);
  bpnn_randomize_row(newnet->target, n_out);
  return (newnet);
}
void bpnn_layerforward(float *l1, float *l2, float **conn, int n1, int n2) {
  float sum;
  int j, k;
  l1[0] = 1.0;
#ifdef OPEN
  omp_set_num_threads(NUM_THREAD);
#pragma omp parallel for shared(conn, n1, n2, l1) private(k, j)                \
    reduction(+ : sum) schedule(static)
#endif
  for (j = 1; j <= n2; j++) { //phase id:0
    sum = 0.0; //phase id:0
    for (k = 0; k <= n1; k++) { //phase id:0
      drace_read(&conn[k][j], omp_get_thread_num(), 0, 253);
      drace_read(&l1[k], omp_get_thread_num(), 0, 253);
      sum += conn[k][j] * l1[k]; //phase id:0
    } //phase id:0
    drace_write(&l2[j], omp_get_thread_num(), 0, 255);
    l2[j] = squash(sum); //phase id:0
  } //phase id:0
}
void bpnn_output_error(float *delta, float *target, float *output, int nj,
                       float *err) {
  int j;
  float o, t, errsum;
  errsum = 0.0;
  for (j = 1; j <= nj; j++) {
    o = output[j];
    t = target[j];
    delta[j] = o * (1.0 - o) * (t - o);
    errsum += ABS(delta[j]);
  }
  *err = errsum;
}
void bpnn_hidden_error(float *delta_h, int nh, float *delta_o, int no,
                       float **who, float *hidden, float *err) {
  int j, k;
  float h, sum, errsum;
  errsum = 0.0;
  for (j = 1; j <= nh; j++) {
    h = hidden[j];
    sum = 0.0;
    for (k = 1; k <= no; k++) {
      sum += delta_o[k] * who[j][k];
    }
    delta_h[j] = h * (1.0 - h) * sum;
    errsum += ABS(delta_h[j]);
  }
  *err = errsum;
}
void bpnn_adjust_weights(float *delta, int ndelta, float *ly, int nly,
                         float **w, float **oldw) {
  float new_dw;
  int k, j;
  ly[0] = 1.0;
#ifdef OPEN
  omp_set_num_threads(NUM_THREAD);
#pragma omp parallel for shared(oldw, w, delta) private(j, k)                  \
    firstprivate(ndelta, nly)
#endif
  for (j = 1; j <= ndelta; j++) { //phase id:1
    for (k = 0; k <= nly; k++) { //phase id:1
      drace_read(&delta[j], omp_get_thread_num(), 1, 299);
      drace_read(&ly[k], omp_get_thread_num(), 1, 299);
      drace_read(&oldw[k][j], omp_get_thread_num(), 1, 299);
      drace_write(&new_dw, omp_get_thread_num(), 1, 299);
      new_dw = ((ETA * delta[j] * ly[k]) + (MOMENTUM * oldw[k][j])); //phase id:1
      drace_read(&new_dw, omp_get_thread_num(), 1, 300);
      drace_read(&w[k][j], omp_get_thread_num(), 1, 300);
      drace_write(&w[k][j], omp_get_thread_num(), 1, 300);
      w[k][j] += new_dw; //phase id:1
      drace_read(&new_dw, omp_get_thread_num(), 1, 301);
      drace_write(&oldw[k][j], omp_get_thread_num(), 1, 301);
      oldw[k][j] = new_dw; //phase id:1
    } //phase id:1
  } //phase id:1
}
void bpnn_feedforward(BPNN *net) {
  int in, hid, out;
  in = net->input_n;
  hid = net->hidden_n;
  out = net->output_n;
  bpnn_layerforward(net->input_units, net->hidden_units, net->input_weights, in,
                    hid);
  bpnn_layerforward(net->hidden_units, net->output_units, net->hidden_weights,
                    hid, out);
}
void bpnn_train(BPNN *net, float *eo, float *eh) {
  int in, hid, out;
  float out_err, hid_err;
  in = net->input_n;
  hid = net->hidden_n;
  out = net->output_n;
  bpnn_layerforward(net->input_units, net->hidden_units, net->input_weights, in,
                    hid);
  bpnn_layerforward(net->hidden_units, net->output_units, net->hidden_weights,
                    hid, out);
  bpnn_output_error(net->output_delta, net->target, net->output_units, out,
                    &out_err);
  bpnn_hidden_error(net->hidden_delta, hid, net->output_delta, out,
                    net->hidden_weights, net->hidden_units, &hid_err);
  *eo = out_err;
  *eh = hid_err;
  bpnn_adjust_weights(net->output_delta, out, net->hidden_units, hid,
                      net->hidden_weights, net->hidden_prev_weights);
  bpnn_adjust_weights(net->hidden_delta, hid, net->input_units, in,
                      net->input_weights, net->input_prev_weights);
}
void bpnn_save(BPNN *net, const char *filename) {
  int n1, n2, n3, i, j, memcnt;
  float dvalue, **w;
  char *mem;
  FILE *pFile;
  pFile = fopen(filename, "w+");
  n1 = net->input_n;
  n2 = net->hidden_n;
  n3 = net->output_n;
  printf("Saving %dx%dx%d network to '%s'\n", n1, n2, n3, filename);
  fwrite((char *)&n1, sizeof(char), sizeof(char), pFile);
  fwrite((char *)&n2, sizeof(char), sizeof(char), pFile);
  fwrite((char *)&n3, sizeof(char), sizeof(char), pFile);
  memcnt = 0;
  w = net->input_weights;
  mem = (char *)malloc((unsigned)((n1 + 1) * (n2 + 1) * sizeof(float)));
  for (i = 0; i <= n1; i++) {
    for (j = 0; j <= n2; j++) {
      dvalue = w[i][j];
      fastcopy(&mem[memcnt], &dvalue, sizeof(float));
      memcnt += sizeof(float);
    }
  }
  fwrite(mem, (unsigned)(sizeof(float)),
         (unsigned)((n1 + 1) * (n2 + 1) * sizeof(float)), pFile);
  free(mem);
  memcnt = 0;
  w = net->hidden_weights;
  mem = (char *)malloc((unsigned)((n2 + 1) * (n3 + 1) * sizeof(float)));
  for (i = 0; i <= n2; i++) {
    for (j = 0; j <= n3; j++) {
      dvalue = w[i][j];
      fastcopy(&mem[memcnt], &dvalue, sizeof(float));
      memcnt += sizeof(float);
    }
  }
  fwrite(mem, sizeof(float), (unsigned)((n2 + 1) * (n3 + 1) * sizeof(float)),
         pFile);
  free(mem);
  fclose(pFile);
  return;
}
BPNN *bpnn_read(const char *filename) {
  char *mem;
  BPNN *new;
  int fd, n1, n2, n3, i, j, memcnt;
  if ((fd = open(filename, O_RDONLY)) == -1) {
    return (NULL);
  }
  printf("Reading '%s'\n", filename);
  if (read_full(fd, (char *)&n1, sizeof(int)) != 0 ||
      read_full(fd, (char *)&n2, sizeof(int)) != 0 ||
      read_full(fd, (char *)&n3, sizeof(int)) != 0) {
    close(fd);
    return (NULL);
  }
  new = bpnn_internal_create(n1, n2, n3);
  if (new == NULL) {
    close(fd);
    return (NULL);
  }
  printf("'%s' contains a %dx%dx%d network\n", filename, n1, n2, n3);
  printf("Reading input weights...");
  memcnt = 0;
  mem = (char *)malloc((unsigned)((n1 + 1) * (n2 + 1) * sizeof(float)));
  if (mem == NULL) {
    bpnn_free(new);
    close(fd);
    return (NULL);
  }
  if (read_full(fd, mem, (n1 + 1) * (n2 + 1) * sizeof(float)) != 0) {
    free(mem);
    bpnn_free(new);
    close(fd);
    return (NULL);
  }
  for (i = 0; i <= n1; i++) {
    for (j = 0; j <= n2; j++) {
      fastcopy(&(new->input_weights[i][j]), &mem[memcnt], sizeof(float));
      memcnt += sizeof(float);
    }
  }
  free(mem);
  printf("Done\nReading hidden weights...");
  memcnt = 0;
  mem = (char *)malloc((unsigned)((n2 + 1) * (n3 + 1) * sizeof(float)));
  if (mem == NULL) {
    bpnn_free(new);
    close(fd);
    return (NULL);
  }
  if (read_full(fd, mem, (n2 + 1) * (n3 + 1) * sizeof(float)) != 0) {
    free(mem);
    bpnn_free(new);
    close(fd);
    return (NULL);
  }
  for (i = 0; i <= n2; i++) {
    for (j = 0; j <= n3; j++) {
      fastcopy(&(new->hidden_weights[i][j]), &mem[memcnt], sizeof(float));
      memcnt += sizeof(float);
    }
  }
  free(mem);
  close(fd);
  printf("Done\n");
  bpnn_zero_weights(new->input_prev_weights, n1, n2);
  bpnn_zero_weights(new->hidden_prev_weights, n2, n3);
  return (new);
}
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "omp.h"
int layer_size = 0;
static void backprop_face(void) {
  BPNN *net;
  float out_err, hid_err;
  net = bpnn_create(layer_size, 16, 1);
  printf("Input layer size : %d\n", layer_size);
  load(net);
  printf("Starting training kernel\n");
  bpnn_train_kernel(net, &out_err, &hid_err);
  printf("Output error: %.8f\n", out_err);
  printf("Hidden error: %.8f\n", hid_err);
  bpnn_free(net);
  printf("Training done\n");
}
int setup(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "usage: backprop <num of input elements>\n");
    return 1;
  }
  layer_size = atoi(argv[1]);
  int seed = 7;
  bpnn_initialize(seed);
  backprop_face();
  return 0;
}
#include <stdio.h>
#include <stdlib.h>
extern int layer_size;
void load(BPNN *net) {
  float *units = net->input_units;
  int nr = layer_size;
  for (int i = 0, k = 1; i < nr; i++, k++) {
    units[k] = (float)((double)rand() / (double)RAND_MAX);
  }
}
