#include "drace_c.h"
#ifndef __XSBENCH_HEADER_H__
#define __XSBENCH_HEADER_H__
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include <stdint.h>
#ifdef _MSC_VER
#define strncasecmp _strnicmp
#define strcasecmp _stricmp
#else
#include <unistd.h>
#include <sys/time.h>
#endif
#ifdef OPENMP
#include <omp.h>
#endif
#ifdef PAPI
#include "papi.h"
#endif
#ifdef AML
#include <aml.h>
#include <aml/higher/replicaset.h>
#include <aml/higher/replicaset/hwloc.h>
#endif
#define UNIONIZED 0
#define NUCLIDE 1
#define HASH 2
#define HISTORY_BASED 1
#define EVENT_BASED 2
#define NONE 0
#define READ 1
#define WRITE 2
#define STARTING_SEED 1070
typedef struct {
  double energy;
  double total_xs;
  double elastic_xs;
  double absorbtion_xs;
  double fission_xs;
  double nu_fission_xs;
} NuclideGridPoint;
typedef struct {
  int nthreads;
  long n_isotopes;
  long n_gridpoints;
  int lookups;
  char *HM;
  int grid_type;
  int hash_bins;
  int particles;
  int simulation_method;
  int binary_mode;
  int kernel_id;
} Inputs;
typedef struct {
  int *num_nucs;
  double *concs;
  int *mats;
  double *unionized_energy_array;
  int *index_grid;
  NuclideGridPoint *nuclide_grid;
#ifdef AML
  struct aml_replicaset *num_nucs_replica;
  struct aml_replicaset *concs_replica;
  struct aml_replicaset *unionized_energy_array_replica;
  struct aml_replicaset *index_grid_replica;
  struct aml_replicaset *nuclide_grid_replica;
#endif
  int length_num_nucs;
  int length_concs;
  int length_mats;
  int length_unionized_energy_array;
  long length_index_grid;
  int length_nuclide_grid;
  int max_num_nucs;
  double *p_energy_samples;
  int length_p_energy_samples;
  int *mat_samples;
  int length_mat_samples;
} SimulationData;
void logo(int version);
void center_print(const char *s, int width);
void border_print(void);
void fancy_int(long a);
Inputs read_CLI(int argc, char *argv[]);
void print_CLI_error(void);
void print_inputs(Inputs in, int nprocs, int version);
int print_results(Inputs in, int mype, double runtime, int nprocs,
                  unsigned long long vhash);
void binary_write(Inputs in, SimulationData SD);
SimulationData binary_read(Inputs in);
unsigned long long run_event_based_simulation(Inputs in, SimulationData SD,
                                              int mype);
unsigned long long run_history_based_simulation(Inputs in, SimulationData SD,
                                                int mype);
void calculate_micro_xs(double p_energy, int nuc, long n_isotopes,
                        long n_gridpoints, double *restrict egrid,
                        int *restrict index_data,
                        NuclideGridPoint *restrict nuclide_grids, long idx,
                        double *restrict xs_vector, int grid_type,
                        int hash_bins);
void calculate_macro_xs(double p_energy, int mat, long n_isotopes,
                        long n_gridpoints, int *restrict num_nucs,
                        double *restrict concs, double *restrict egrid,
                        int *restrict index_data,
                        NuclideGridPoint *restrict nuclide_grids,
                        int *restrict mats, double *restrict macro_xs_vector,
                        int grid_type, int hash_bins, int max_num_nucs);
long grid_search(long n, double quarry, double *restrict A);
long grid_search_nuclide(long n, double quarry, NuclideGridPoint *A, long low,
                         long high);
int pick_mat(uint64_t *seed);
double LCG_random_double(uint64_t *seed);
uint64_t fast_forward_LCG(uint64_t seed, uint64_t n);
unsigned long long run_event_based_simulation_optimization_1(Inputs in,
                                                             SimulationData SD,
                                                             int mype);
SimulationData grid_init_do_not_profile(Inputs in, int mype);
int NGP_compare(const void *a, const void *b);
int double_compare(const void *a, const void *b);
size_t estimate_mem_usage(Inputs in);
double get_time(void);
int *load_num_nucs(long n_isotopes);
int *load_mats(int *num_nucs, long n_isotopes, int *max_num_nucs);
double *load_concs(int *num_nucs, int max_num_nucs);
#endif
#ifdef MPI
#include <mpi.h>
#endif
int main(int argc, char *argv[]) {
  int version = 20;
  int mype = 0;
  double omp_start, omp_end;
  int nprocs = 1;
  unsigned long long verification;
#ifdef MPI
  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
  MPI_Comm_rank(MPI_COMM_WORLD, &mype);
#endif
#ifdef AML
  aml_init(&argc, &argv);
#endif
  Inputs in = read_CLI(argc, argv);
#ifdef OPENMP
  omp_set_num_threads(in.nthreads);
#endif
  if (mype == 0) {
    print_inputs(in, nprocs, version);
  }
  SimulationData SD;
  if (in.binary_mode == READ) {
    SD = binary_read(in);
  } else {
    SD = grid_init_do_not_profile(in, mype);
  }
  if (in.binary_mode == WRITE && mype == 0) {
    binary_write(in, SD);
  }
  if (mype == 0) {
    printf("\n");
    border_print();
    center_print("SIMULATION", 79);
    border_print();
  }
  omp_start = get_time();
  if (in.simulation_method == EVENT_BASED) {
    if (in.kernel_id == 0) {
      verification = run_event_based_simulation(in, SD, mype);
    } else if (in.kernel_id == 1) {
      verification = run_event_based_simulation_optimization_1(in, SD, mype);
    } else {
      printf("Error: No kernel ID %d found!\n", in.kernel_id);
      exit(1);
    }
  } else {
    verification = run_history_based_simulation(in, SD, mype);
  }
  if (mype == 0) {
    printf("\n");
    printf("Simulation complete.\n");
  }
  omp_end = get_time();
  verification = verification % 999983;
  int is_invalid_result =
      print_results(in, mype, omp_end - omp_start, nprocs, verification);
#ifdef MPI
  MPI_Finalize();
#endif
#ifdef AML
  aml_finalize();
#endif
  return is_invalid_result;
}
SimulationData grid_init_do_not_profile(Inputs in, int mype) {
  SimulationData SD;
  size_t nbytes = 0;
  uint64_t seed = 42;
  long e = 0;
  if (mype == 0) {
    printf("Intializing nuclide grids...\n");
  }
  SD.length_nuclide_grid = in.n_isotopes * in.n_gridpoints;
  SD.nuclide_grid = (NuclideGridPoint *)malloc(SD.length_nuclide_grid *
                                               sizeof(NuclideGridPoint));
  assert(SD.nuclide_grid != NULL);
  nbytes += SD.length_nuclide_grid * sizeof(NuclideGridPoint);
  for (int i = 0; i < SD.length_nuclide_grid; i++) {
    SD.nuclide_grid[i].energy = LCG_random_double(&seed);
    SD.nuclide_grid[i].total_xs = LCG_random_double(&seed);
    SD.nuclide_grid[i].elastic_xs = LCG_random_double(&seed);
    SD.nuclide_grid[i].absorbtion_xs = LCG_random_double(&seed);
    SD.nuclide_grid[i].fission_xs = LCG_random_double(&seed);
    SD.nuclide_grid[i].nu_fission_xs = LCG_random_double(&seed);
  }
  for (int i = 0; i < in.n_isotopes; i++) {
    qsort(&SD.nuclide_grid[i * in.n_gridpoints], in.n_gridpoints,
          sizeof(NuclideGridPoint), NGP_compare);
  }
  if (in.grid_type == NUCLIDE) {
    SD.length_unionized_energy_array = 0;
    SD.length_index_grid = 0;
  }
  if (in.grid_type == UNIONIZED) {
    if (mype == 0) {
      printf("Intializing unionized grid...\n");
    }
    SD.length_unionized_energy_array = in.n_isotopes * in.n_gridpoints;
    SD.unionized_energy_array =
        (double *)malloc(SD.length_unionized_energy_array * sizeof(double));
    assert(SD.unionized_energy_array != NULL);
    nbytes += SD.length_unionized_energy_array * sizeof(double);
    for (int i = 0; i < SD.length_unionized_energy_array; i++) {
      SD.unionized_energy_array[i] = SD.nuclide_grid[i].energy;
    }
    qsort(SD.unionized_energy_array, SD.length_unionized_energy_array,
          sizeof(double), double_compare);
    SD.length_index_grid = SD.length_unionized_energy_array * in.n_isotopes;
    SD.index_grid = (int *)malloc(SD.length_index_grid * sizeof(int));
    assert(SD.index_grid != NULL);
    nbytes += SD.length_index_grid * sizeof(int);
    int *idx_low = (int *)calloc(in.n_isotopes, sizeof(int));
    assert(idx_low != NULL);
    double *energy_high = (double *)malloc(in.n_isotopes * sizeof(double));
    assert(energy_high != NULL);
    for (int i = 0; i < in.n_isotopes; i++) {
      energy_high[i] = SD.nuclide_grid[i * in.n_gridpoints + 1].energy;
    }
    for (long e = 0; e < SD.length_unionized_energy_array; e++) {
      double unionized_energy = SD.unionized_energy_array[e];
      for (long i = 0; i < in.n_isotopes; i++) {
        if (unionized_energy < energy_high[i]) {
          SD.index_grid[e * in.n_isotopes + i] = idx_low[i];
        } else if (idx_low[i] == in.n_gridpoints - 2) {
          SD.index_grid[e * in.n_isotopes + i] = idx_low[i];
        } else {
          idx_low[i]++;
          SD.index_grid[e * in.n_isotopes + i] = idx_low[i];
          energy_high[i] =
              SD.nuclide_grid[i * in.n_gridpoints + idx_low[i] + 1].energy;
        }
      }
    }
    free(idx_low);
    free(energy_high);
  }
  if (in.grid_type == HASH) {
    if (mype == 0) {
      printf("Intializing hash grid...\n");
    }
    SD.length_unionized_energy_array = 0;
    SD.length_index_grid = in.hash_bins * in.n_isotopes;
    SD.index_grid = (int *)malloc(SD.length_index_grid * sizeof(int));
    assert(SD.index_grid != NULL);
    nbytes += SD.length_index_grid * sizeof(int);
    double du = 1.0 / in.hash_bins;
#pragma omp parallel for
    for (e = 0; e < in.hash_bins; e++) {
      drace_read(&in.hash_bins, omp_get_thread_num(), 1, 281);
      drace_read(&du, omp_get_thread_num(), 1, 282);
      double energy = e * du;
      drace_read(&in.n_isotopes, omp_get_thread_num(), 1, 283);
      for (long i = 0; i < in.n_isotopes; i++) {
        drace_read(&in.n_isotopes, omp_get_thread_num(), 1, 284);
        drace_read(&SD.index_grid, omp_get_thread_num(), 1, 284);
        drace_read(&in.n_gridpoints, omp_get_thread_num(), 1, 285);
        drace_read(&SD.nuclide_grid, omp_get_thread_num(), 1, 285);
        drace_read(&in.n_gridpoints, omp_get_thread_num(), 1, 286);
        drace_write(&SD.index_grid[e * in.n_isotopes + i], omp_get_thread_num(), 1, 284);
        SD.index_grid[e * in.n_isotopes + i] = grid_search_nuclide(
            in.n_gridpoints, energy, SD.nuclide_grid + i * in.n_gridpoints, 0,
            in.n_gridpoints - 1);
      }
    }
  }
  if (mype == 0) {
    printf("Intializing material data...\n");
  }
  SD.num_nucs = load_num_nucs(in.n_isotopes);
  SD.length_num_nucs = 12;
  SD.mats = load_mats(SD.num_nucs, in.n_isotopes, &SD.max_num_nucs);
  SD.length_mats = SD.length_num_nucs * SD.max_num_nucs;
  SD.concs = load_concs(SD.num_nucs, SD.max_num_nucs);
  SD.length_concs = SD.length_mats;
#ifdef AML
  aml_replicaset_hwloc_create(
      &(SD.num_nucs_replica), SD.length_num_nucs * sizeof(*(SD.num_nucs)),
      HWLOC_OBJ_CORE,
      HWLOC_DISTANCES_KIND_FROM_OS | HWLOC_DISTANCES_KIND_MEANS_LATENCY);
  nbytes += (SD.num_nucs_replica)->n * (SD.num_nucs_replica)->size;
  aml_replicaset_init(SD.num_nucs_replica, SD.num_nucs);
  aml_replicaset_hwloc_create(
      &(SD.concs_replica), SD.length_concs * sizeof(*(SD.concs)),
      HWLOC_OBJ_CORE,
      HWLOC_DISTANCES_KIND_FROM_OS | HWLOC_DISTANCES_KIND_MEANS_LATENCY);
  nbytes += (SD.concs_replica)->n * (SD.concs_replica)->size;
  aml_replicaset_init(SD.concs_replica, SD.concs);
  if (in.grid_type == UNIONIZED) {
    aml_replicaset_hwloc_create(
        &(SD.unionized_energy_array_replica),
        SD.length_unionized_energy_array * sizeof(*(SD.unionized_energy_array)),
        HWLOC_OBJ_CORE,
        HWLOC_DISTANCES_KIND_FROM_OS | HWLOC_DISTANCES_KIND_MEANS_LATENCY);
    nbytes += (SD.unionized_energy_array_replica)->n *
              (SD.unionized_energy_array_replica)->size;
    aml_replicaset_init(SD.unionized_energy_array_replica,
                        SD.unionized_energy_array);
  }
  if (in.grid_type == UNIONIZED || in.grid_type == HASH) {
    aml_replicaset_hwloc_create(
        &(SD.index_grid_replica),
        SD.length_index_grid * sizeof(*(SD.index_grid)), HWLOC_OBJ_CORE,
        HWLOC_DISTANCES_KIND_FROM_OS | HWLOC_DISTANCES_KIND_MEANS_LATENCY);
    nbytes += (SD.index_grid_replica)->n * (SD.index_grid_replica)->size;
    aml_replicaset_init(SD.index_grid_replica, SD.index_grid);
  }
  aml_replicaset_hwloc_create(
      &(SD.nuclide_grid_replica),
      SD.length_nuclide_grid * sizeof(*(SD.nuclide_grid)), HWLOC_OBJ_CORE,
      HWLOC_DISTANCES_KIND_FROM_OS | HWLOC_DISTANCES_KIND_MEANS_LATENCY);
  nbytes += (SD.nuclide_grid_replica)->n * (SD.nuclide_grid_replica)->size;
  aml_replicaset_init(SD.nuclide_grid_replica, SD.nuclide_grid);
#endif
  if (mype == 0) {
    printf("Intialization complete. Allocated %.0lf MB of data.\n",
           nbytes / 1024.0 / 1024.0);
  }
  return SD;
}
int *load_num_nucs(long n_isotopes) {
  int *num_nucs = (int *)malloc(12 * sizeof(int));
  if (n_isotopes == 68) {
    num_nucs[0] = 34;
  } else {
    num_nucs[0] = 321;
  }
  num_nucs[1] = 5;
  num_nucs[2] = 4;
  num_nucs[3] = 4;
  num_nucs[4] = 27;
  num_nucs[5] = 21;
  num_nucs[6] = 21;
  num_nucs[7] = 21;
  num_nucs[8] = 21;
  num_nucs[9] = 21;
  num_nucs[10] = 9;
  num_nucs[11] = 9;
  return num_nucs;
}
int *load_mats(int *num_nucs, long n_isotopes, int *max_num_nucs) {
  *max_num_nucs = 0;
  int num_mats = 12;
  for (int m = 0; m < num_mats; m++) {
    if (num_nucs[m] > *max_num_nucs) {
      *max_num_nucs = num_nucs[m];
    }
  }
  int *mats = (int *)malloc(num_mats * (*max_num_nucs) * sizeof(int));
  int mats0_Sml[] = {58, 59, 60, 61, 40, 42, 43, 44, 45, 46, 1,  2,
                     3,  7,  8,  9,  10, 29, 57, 47, 48, 0,  62, 15,
                     33, 34, 52, 53, 54, 55, 56, 18, 23, 41};
  int mats0_Lrg[321] = {58, 59, 60, 61, 40, 42, 43, 44, 45, 46, 1,  2,
                        3,  7,  8,  9,  10, 29, 57, 47, 48, 0,  62, 15,
                        33, 34, 52, 53, 54, 55, 56, 18, 23, 41};
  for (int i = 0; i < 321 - 34; i++) {
    mats0_Lrg[34 + i] = 68 + i;
  }
  int mats1[] = {63, 64, 65, 66, 67};
  int mats2[] = {24, 41, 4, 5};
  int mats3[] = {24, 41, 4, 5};
  int mats4[] = {19, 20, 21, 22, 35, 36, 37, 38, 39, 25, 27, 28, 29, 30,
                 31, 32, 26, 49, 50, 51, 11, 12, 13, 14, 6,  16, 17};
  int mats5[] = {24, 41, 4,  5,  19, 20, 21, 22, 35, 36, 37,
                 38, 39, 25, 49, 50, 51, 11, 12, 13, 14};
  int mats6[] = {24, 41, 4,  5,  19, 20, 21, 22, 35, 36, 37,
                 38, 39, 25, 49, 50, 51, 11, 12, 13, 14};
  int mats7[] = {24, 41, 4,  5,  19, 20, 21, 22, 35, 36, 37,
                 38, 39, 25, 49, 50, 51, 11, 12, 13, 14};
  int mats8[] = {24, 41, 4,  5,  19, 20, 21, 22, 35, 36, 37,
                 38, 39, 25, 49, 50, 51, 11, 12, 13, 14};
  int mats9[] = {24, 41, 4,  5,  19, 20, 21, 22, 35, 36, 37,
                 38, 39, 25, 49, 50, 51, 11, 12, 13, 14};
  int mats10[] = {24, 41, 4, 5, 63, 64, 65, 66, 67};
  int mats11[] = {24, 41, 4, 5, 63, 64, 65, 66, 67};
  if (n_isotopes == 68) {
    memcpy(mats, mats0_Sml, num_nucs[0] * sizeof(int));
  } else {
    memcpy(mats, mats0_Lrg, num_nucs[0] * sizeof(int));
  }
  memcpy(mats + *max_num_nucs * 1, mats1, num_nucs[1] * sizeof(int));
  memcpy(mats + *max_num_nucs * 2, mats2, num_nucs[2] * sizeof(int));
  memcpy(mats + *max_num_nucs * 3, mats3, num_nucs[3] * sizeof(int));
  memcpy(mats + *max_num_nucs * 4, mats4, num_nucs[4] * sizeof(int));
  memcpy(mats + *max_num_nucs * 5, mats5, num_nucs[5] * sizeof(int));
  memcpy(mats + *max_num_nucs * 6, mats6, num_nucs[6] * sizeof(int));
  memcpy(mats + *max_num_nucs * 7, mats7, num_nucs[7] * sizeof(int));
  memcpy(mats + *max_num_nucs * 8, mats8, num_nucs[8] * sizeof(int));
  memcpy(mats + *max_num_nucs * 9, mats9, num_nucs[9] * sizeof(int));
  memcpy(mats + *max_num_nucs * 10, mats10, num_nucs[10] * sizeof(int));
  memcpy(mats + *max_num_nucs * 11, mats11, num_nucs[11] * sizeof(int));
  return mats;
}
double *load_concs(int *num_nucs, int max_num_nucs) {
  uint64_t seed = STARTING_SEED * STARTING_SEED;
  double *concs = (double *)malloc(12 * max_num_nucs * sizeof(double));
  for (int i = 0; i < 12; i++) {
    for (int j = 0; j < num_nucs[i]; j++) {
      concs[i * max_num_nucs + j] = LCG_random_double(&seed);
    }
  }
  return concs;
}
unsigned long long run_event_based_simulation(Inputs in, SimulationData SD,
                                              int mype) {
  if (mype == 0) {
    printf("Beginning event based simulation...\n");
  }
  unsigned long long verification = 0;
  int i = 0;
#pragma omp parallel for schedule(dynamic, 100)
  for (i = 0; i < in.lookups; i++) {
    drace_read(&in.lookups, omp_get_thread_num(), 1, 435);
#ifdef AML
    drace_read(&SD.num_nucs_replica, omp_get_thread_num(), 1, 437);
    int *num_nucs = aml_replicaset_hwloc_local_replica(SD.num_nucs_replica);
    drace_read(&SD.concs_replica, omp_get_thread_num(), 1, 438);
    double *concs = aml_replicaset_hwloc_local_replica(SD.concs_replica);
    drace_read(&SD.unionized_energy_array_replica, omp_get_thread_num(), 1, 440);
    double *unionized_energy_array =
        aml_replicaset_hwloc_local_replica(SD.unionized_energy_array_replica);
    drace_read(&SD.index_grid_replica, omp_get_thread_num(), 1, 441);
    int *index_grid = aml_replicaset_hwloc_local_replica(SD.index_grid_replica);
    drace_read(&SD.nuclide_grid_replica, omp_get_thread_num(), 1, 443);
    NuclideGridPoint *nuclide_grid =
        aml_replicaset_hwloc_local_replica(SD.nuclide_grid_replica);
#else
    drace_read(&SD.num_nucs, omp_get_thread_num(), 1, 445);
    int *num_nucs = SD.num_nucs;
    drace_read(&SD.concs, omp_get_thread_num(), 1, 446);
    double *concs = SD.concs;
    drace_read(&SD.unionized_energy_array, omp_get_thread_num(), 1, 447);
    double *unionized_energy_array = SD.unionized_energy_array;
    drace_read(&SD.index_grid, omp_get_thread_num(), 1, 448);
    int *index_grid = SD.index_grid;
    drace_read(&SD.nuclide_grid, omp_get_thread_num(), 1, 449);
    NuclideGridPoint *nuclide_grid = SD.nuclide_grid;
#endif
    uint64_t seed = STARTING_SEED;
    seed = fast_forward_LCG(seed, 2 * i);
    double p_energy = LCG_random_double(&seed);
    int mat = pick_mat(&seed);
    double macro_xs_vector[5] = {0};
    drace_read(&in.n_isotopes, omp_get_thread_num(), 1, 456);
    drace_read(&in.n_gridpoints, omp_get_thread_num(), 1, 456);
    drace_read(&SD.mats, omp_get_thread_num(), 1, 458);
    drace_read(&in.grid_type, omp_get_thread_num(), 1, 458);
    drace_read(&in.hash_bins, omp_get_thread_num(), 1, 458);
    drace_read(&SD.max_num_nucs, omp_get_thread_num(), 1, 459);
    calculate_macro_xs(p_energy, mat, in.n_isotopes, in.n_gridpoints, num_nucs,
                       concs, unionized_energy_array, index_grid, nuclide_grid,
                       SD.mats, macro_xs_vector, in.grid_type, in.hash_bins,
                       SD.max_num_nucs);
    double max = -1.0;
    int max_idx = 0;
    for (int j = 0; j < 5; j++) {
      if (macro_xs_vector[j] > max) {
        max = macro_xs_vector[j];
        max_idx = j;
      }
    }
    drace_read(&verification, omp_get_thread_num(), 1, 468);
    drace_write(&verification, omp_get_thread_num(), 1, 468);
    verification += max_idx + 1;
  }
  return verification;
}
unsigned long long run_history_based_simulation(Inputs in, SimulationData SD,
                                                int mype) {
  if (mype == 0) {
    printf("Beginning history based simulation...\n");
  }
  unsigned long long verification = 0;
  int p = 0;
#pragma omp parallel for schedule(dynamic, 100) reduction(+ : verification)
  for (p = 0; p < in.particles; p++) { //phase id:0
    drace_read(&in.particles, omp_get_thread_num(), 0, 480);
#ifdef AML
    drace_read(&SD.num_nucs_replica, omp_get_thread_num(), 0, 482);
    int *num_nucs = aml_replicaset_hwloc_local_replica(SD.num_nucs_replica); //phase id:0
    drace_read(&SD.concs_replica, omp_get_thread_num(), 0, 483);
    double *concs = aml_replicaset_hwloc_local_replica(SD.concs_replica); //phase id:0
    drace_read(&SD.unionized_energy_array_replica, omp_get_thread_num(), 0, 485);
    double *unionized_energy_array = //phase id:0
        aml_replicaset_hwloc_local_replica(SD.unionized_energy_array_replica); //phase id:0
    drace_read(&SD.index_grid_replica, omp_get_thread_num(), 0, 486);
    int *index_grid = aml_replicaset_hwloc_local_replica(SD.index_grid_replica); //phase id:0
    drace_read(&SD.nuclide_grid_replica, omp_get_thread_num(), 0, 488);
    NuclideGridPoint *nuclide_grid = //phase id:0
        aml_replicaset_hwloc_local_replica(SD.nuclide_grid_replica); //phase id:0
#else
    drace_read(&SD.num_nucs, omp_get_thread_num(), 0, 490);
    int *num_nucs = SD.num_nucs; //phase id:0
    drace_read(&SD.concs, omp_get_thread_num(), 0, 491);
    double *concs = SD.concs; //phase id:0
    drace_read(&SD.unionized_energy_array, omp_get_thread_num(), 0, 492);
    double *unionized_energy_array = SD.unionized_energy_array; //phase id:0
    drace_read(&SD.index_grid, omp_get_thread_num(), 0, 493);
    int *index_grid = SD.index_grid; //phase id:0
    drace_read(&SD.nuclide_grid, omp_get_thread_num(), 0, 494);
    NuclideGridPoint *nuclide_grid = SD.nuclide_grid; //phase id:0
#endif
    uint64_t seed = STARTING_SEED; //phase id:0
    drace_read(&in.lookups, omp_get_thread_num(), 0, 497);
    seed = fast_forward_LCG(seed, p * in.lookups * 2 * 5); //phase id:0
    double p_energy = LCG_random_double(&seed); //phase id:0
    int mat = pick_mat(&seed); //phase id:0
    drace_read(&in.lookups, omp_get_thread_num(), 0, 500);
    for (int i = 0; i < in.lookups; i++) { //phase id:0
      double macro_xs_vector[5] = {0}; //phase id:0
      drace_read(&in.n_isotopes, omp_get_thread_num(), 0, 502);
      drace_read(&in.n_gridpoints, omp_get_thread_num(), 0, 502);
      drace_read(&SD.mats, omp_get_thread_num(), 0, 504);
      drace_read(&in.grid_type, omp_get_thread_num(), 0, 504);
      drace_read(&in.hash_bins, omp_get_thread_num(), 0, 505);
      drace_read(&SD.max_num_nucs, omp_get_thread_num(), 0, 505);
      calculate_macro_xs(p_energy, mat, in.n_isotopes, in.n_gridpoints, //phase id:0
                         num_nucs, concs, unionized_energy_array, index_grid, //phase id:0
                         nuclide_grid, SD.mats, macro_xs_vector, in.grid_type, //phase id:0
                         in.hash_bins, SD.max_num_nucs); //phase id:0
      double max = -1.0; //phase id:0
      int max_idx = 0; //phase id:0
      for (int j = 0; j < 5; j++) { //phase id:0
        if (macro_xs_vector[j] > max) { //phase id:0
          max = macro_xs_vector[j]; //phase id:0
          max_idx = j; //phase id:0
        } //phase id:0
      } //phase id:0
      verification += max_idx + 1; //phase id:0
      uint64_t n_forward = 0; //phase id:0
      for (int j = 0; j < 5; j++) { //phase id:0
        if (macro_xs_vector[j] > 1.0) { //phase id:0
          n_forward++; //phase id:0
        } //phase id:0
      } //phase id:0
      if (n_forward > 0) { //phase id:0
        seed = fast_forward_LCG(seed, n_forward); //phase id:0
      } //phase id:0
      p_energy = LCG_random_double(&seed); //phase id:0
      mat = pick_mat(&seed); //phase id:0
    } //phase id:0
  } //phase id:0
  return verification;
}
void calculate_micro_xs(double p_energy, int nuc, long n_isotopes,
                        long n_gridpoints, double *restrict egrid,
                        int *restrict index_data,
                        NuclideGridPoint *restrict nuclide_grids, long idx,
                        double *restrict xs_vector, int grid_type,
                        int hash_bins) {
  double f;
  NuclideGridPoint *low, *high;
  if (grid_type == NUCLIDE) {
    idx = grid_search_nuclide(n_gridpoints, p_energy,
                              &nuclide_grids[nuc * n_gridpoints], 0,
                              n_gridpoints - 1);
    if (idx == n_gridpoints - 1) {
      low = &nuclide_grids[nuc * n_gridpoints + idx - 1];
    } else {
      low = &nuclide_grids[nuc * n_gridpoints + idx];
    }
  } else if (grid_type == UNIONIZED) {
    if (index_data[idx * n_isotopes + nuc] == n_gridpoints - 1) {
      low = &nuclide_grids[nuc * n_gridpoints +
                           index_data[idx * n_isotopes + nuc] - 1];
    } else {
      low = &nuclide_grids[nuc * n_gridpoints +
                           index_data[idx * n_isotopes + nuc]];
    }
  } else {
    int u_low = index_data[idx * n_isotopes + nuc];
    int u_high;
    if (idx == hash_bins - 1) {
      u_high = n_gridpoints - 1;
    } else {
      u_high = index_data[(idx + 1) * n_isotopes + nuc] + 1;
    }
    double e_low = nuclide_grids[nuc * n_gridpoints + u_low].energy;
    double e_high = nuclide_grids[nuc * n_gridpoints + u_high].energy;
    int lower;
    if (p_energy <= e_low) {
      lower = 0;
    } else if (p_energy >= e_high) {
      lower = n_gridpoints - 1;
    } else {
      lower = grid_search_nuclide(n_gridpoints, p_energy,
                                  &nuclide_grids[nuc * n_gridpoints], u_low,
                                  u_high);
    }
    if (lower == n_gridpoints - 1) {
      low = &nuclide_grids[nuc * n_gridpoints + lower - 1];
    } else {
      low = &nuclide_grids[nuc * n_gridpoints + lower];
    }
  }
  high = low + 1;
  f = (high->energy - p_energy) / (high->energy - low->energy);
  xs_vector[0] = high->total_xs - f * (high->total_xs - low->total_xs);
  xs_vector[1] = high->elastic_xs - f * (high->elastic_xs - low->elastic_xs);
  xs_vector[2] =
      high->absorbtion_xs - f * (high->absorbtion_xs - low->absorbtion_xs);
  xs_vector[3] = high->fission_xs - f * (high->fission_xs - low->fission_xs);
  xs_vector[4] =
      high->nu_fission_xs - f * (high->nu_fission_xs - low->nu_fission_xs);
}
void calculate_macro_xs(double p_energy, int mat, long n_isotopes,
                        long n_gridpoints, int *restrict num_nucs,
                        double *restrict concs, double *restrict egrid,
                        int *restrict index_data,
                        NuclideGridPoint *restrict nuclide_grids,
                        int *restrict mats, double *restrict macro_xs_vector,
                        int grid_type, int hash_bins, int max_num_nucs) {
  int p_nuc;
  long idx = -1;
  double conc;
  for (int k = 0; k < 5; k++) {
    macro_xs_vector[k] = 0;
  }
  if (grid_type == UNIONIZED) {
    idx = grid_search(n_isotopes * n_gridpoints, p_energy, egrid);
  } else if (grid_type == HASH) {
    double du = 1.0 / hash_bins;
    idx = p_energy / du;
  }
  for (int j = 0; j < num_nucs[mat]; j++) {
    double xs_vector[5];
    p_nuc = mats[mat * max_num_nucs + j];
    conc = concs[mat * max_num_nucs + j];
    calculate_micro_xs(p_energy, p_nuc, n_isotopes, n_gridpoints, egrid,
                       index_data, nuclide_grids, idx, xs_vector, grid_type,
                       hash_bins);
    for (int k = 0; k < 5; k++) {
      macro_xs_vector[k] += xs_vector[k] * conc;
    }
  }
}
long grid_search(long n, double quarry, double *restrict A) {
  long lowerLimit = 0;
  long upperLimit = n - 1;
  long examinationPoint;
  long length = upperLimit - lowerLimit;
  while (length > 1) {
    examinationPoint = lowerLimit + (length / 2);
    if (A[examinationPoint] > quarry) {
      upperLimit = examinationPoint;
    } else {
      lowerLimit = examinationPoint;
    }
    length = upperLimit - lowerLimit;
  }
  return lowerLimit;
}
long grid_search_nuclide(long n, double quarry, NuclideGridPoint *A, long low,
                         long high) {
  long lowerLimit = low;
  long upperLimit = high;
  long examinationPoint;
  long length = upperLimit - lowerLimit;
  while (length > 1) {
    examinationPoint = lowerLimit + (length / 2);
    if (A[examinationPoint].energy > quarry) {
      upperLimit = examinationPoint;
    } else {
      lowerLimit = examinationPoint;
    }
    length = upperLimit - lowerLimit;
  }
  return lowerLimit;
}
int pick_mat(uint64_t *seed) {
  double dist[12];
  dist[0] = 0.140;
  dist[1] = 0.052;
  dist[2] = 0.275;
  dist[3] = 0.134;
  dist[4] = 0.154;
  dist[5] = 0.064;
  dist[6] = 0.066;
  dist[7] = 0.055;
  dist[8] = 0.008;
  dist[9] = 0.015;
  dist[10] = 0.025;
  dist[11] = 0.013;
  double roll = LCG_random_double(seed);
  for (int i = 0; i < 12; i++) {
    double running = 0;
    for (int j = i; j > 0; j--) {
      running += dist[j];
    }
    if (roll < running) {
      return i;
    }
  }
  return 0;
}
double LCG_random_double(uint64_t *seed) {
  const uint64_t m = 9223372036854775808ULL;
  const uint64_t a = 2806196910506780709ULL;
  const uint64_t c = 1ULL;
  *seed = (a * (*seed) + c) % m;
  return (double)(*seed) / (double)m;
}
uint64_t fast_forward_LCG(uint64_t seed, uint64_t n) {
  const uint64_t m = 9223372036854775808ULL;
  uint64_t a = 2806196910506780709ULL;
  uint64_t c = 1ULL;
  n = n % m;
  uint64_t a_new = 1;
  uint64_t c_new = 0;
  while (n > 0) {
    if (n & 1) {
      a_new *= a;
      c_new = c_new * a + c;
    }
    c *= (a + 1);
    a *= a;
    n >>= 1;
  }
  return (a_new * seed + c_new) % m;
}
void quickSort_parallel_internal_i_d(int *key, double *value, int left,
                                     int right, int cutoff) {
  int i = left, j = right;
  int tmp;
  drace_read(&key[(left + right) / 2], omp_get_thread_num(), 1, 710);
  int pivot = key[(left + right) / 2];
  {
    while (i <= j) {
      drace_read(&key[i], omp_get_thread_num(), 1, 713);
      while (key[i] < pivot) {
        i++;
      }
      drace_read(&key[j], omp_get_thread_num(), 1, 716);
      while (key[j] > pivot) {
        j--;
      }
      if (i <= j) {
        drace_read(&key[i], omp_get_thread_num(), 1, 720);
        tmp = key[i];
        drace_read(&key[j], omp_get_thread_num(), 1, 721);
        drace_write(&key[i], omp_get_thread_num(), 1, 721);
        key[i] = key[j];
        drace_write(&key[j], omp_get_thread_num(), 1, 722);
        key[j] = tmp;
        drace_read(&value[i], omp_get_thread_num(), 1, 723);
        double tmp_v = value[i];
        drace_read(&value[j], omp_get_thread_num(), 1, 724);
        drace_write(&value[i], omp_get_thread_num(), 1, 724);
        value[i] = value[j];
        drace_write(&value[j], omp_get_thread_num(), 1, 725);
        value[j] = tmp_v;
        i++;
        j--;
      }
    }
  }
  if (((right - left) < cutoff)) {
    if (left < j) {
      quickSort_parallel_internal_i_d(key, value, left, j, cutoff);
    }
    if (i < right) {
      quickSort_parallel_internal_i_d(key, value, i, right, cutoff);
    }
  } else {
#pragma omp task
    {
      quickSort_parallel_internal_i_d(key, value, left, j, cutoff);
    }
#pragma omp task
    {
      quickSort_parallel_internal_i_d(key, value, i, right, cutoff);
    }
  }
}
void quickSort_parallel_i_d(int *key, double *value, int lenArray,
                            int numThreads) {
  int cutoff = 10000;
  if (numThreads > 16) {
    numThreads = 16;
  }
#pragma omp parallel num_threads(numThreads)
  {
#pragma omp single nowait
    {
      quickSort_parallel_internal_i_d(key, value, 0, lenArray - 1, cutoff);
    }
  }
}
void quickSort_parallel_internal_d_i(double *key, int *value, int left,
                                     int right, int cutoff) {
  int i = left, j = right;
  double tmp;
  drace_read(&key[(left + right) / 2], omp_get_thread_num(), 1, 767);
  double pivot = key[(left + right) / 2];
  {
    while (i <= j) {
      drace_read(&key[i], omp_get_thread_num(), 1, 770);
      while (key[i] < pivot) {
        i++;
      }
      drace_read(&key[j], omp_get_thread_num(), 1, 773);
      while (key[j] > pivot) {
        j--;
      }
      if (i <= j) {
        drace_read(&key[i], omp_get_thread_num(), 1, 777);
        tmp = key[i];
        drace_read(&key[j], omp_get_thread_num(), 1, 778);
        drace_write(&key[i], omp_get_thread_num(), 1, 778);
        key[i] = key[j];
        drace_write(&key[j], omp_get_thread_num(), 1, 779);
        key[j] = tmp;
        drace_read(&value[i], omp_get_thread_num(), 1, 780);
        int tmp_v = value[i];
        drace_read(&value[j], omp_get_thread_num(), 1, 781);
        drace_write(&value[i], omp_get_thread_num(), 1, 781);
        value[i] = value[j];
        drace_write(&value[j], omp_get_thread_num(), 1, 782);
        value[j] = tmp_v;
        i++;
        j--;
      }
    }
  }
  if (((right - left) < cutoff)) {
    if (left < j) {
      quickSort_parallel_internal_d_i(key, value, left, j, cutoff);
    }
    if (i < right) {
      quickSort_parallel_internal_d_i(key, value, i, right, cutoff);
    }
  } else {
#pragma omp task
    {
      quickSort_parallel_internal_d_i(key, value, left, j, cutoff);
    }
#pragma omp task
    {
      quickSort_parallel_internal_d_i(key, value, i, right, cutoff);
    }
  }
}
void quickSort_parallel_d_i(double *key, int *value, int lenArray,
                            int numThreads) {
  int cutoff = 10000;
  if (numThreads > 16) {
    numThreads = 16;
  }
#pragma omp parallel num_threads(numThreads)
  {
#pragma omp single nowait
    {
      quickSort_parallel_internal_d_i(key, value, 0, lenArray - 1, cutoff);
    }
  }
}
unsigned long long run_event_based_simulation_optimization_1(Inputs in,
                                                             SimulationData SD,
                                                             int mype) {
  char *optimization_name =
      "Optimization 1 - Kernel splitting + full material & energy sort";
  if (mype == 0) {
    printf("Simulation Kernel:\"%s\"\n", optimization_name);
  }
  if (mype == 0) {
    printf("Allocating additional data required by optimized kernel...\n");
  }
  size_t sz;
  size_t total_sz = 0;
  double start, stop;
  int i = 0;
  int m = 0;
  sz = in.lookups * sizeof(double);
  SD.p_energy_samples = (double *)malloc(sz);
  total_sz += sz;
  SD.length_p_energy_samples = in.lookups;
  sz = in.lookups * sizeof(int);
  SD.mat_samples = (int *)malloc(sz);
  total_sz += sz;
  SD.length_mat_samples = in.lookups;
  if (mype == 0) {
    printf("Allocated an additional %.0lf MB of data on GPU.\n",
           total_sz / 1024.0 / 1024.0);
  }
#pragma omp parallel for schedule(dynamic, 100)
  for (i = 0; i < in.lookups; i++) {
    uint64_t seed = STARTING_SEED;
    seed = fast_forward_LCG(seed, 2 * i);
    double p_energy = LCG_random_double(&seed);
    int mat = pick_mat(&seed);
    drace_write(&SD.p_energy_samples[i], omp_get_thread_num(), 1, 854);
    SD.p_energy_samples[i] = p_energy;
    drace_write(&SD.mat_samples[i], omp_get_thread_num(), 1, 855);
    SD.mat_samples[i] = mat;
  }
  if (mype == 0) {
    printf("finished sampling...\n");
  }
  start = get_time();
  quickSort_parallel_i_d(SD.mat_samples, SD.p_energy_samples, in.lookups,
                         in.nthreads);
  stop = get_time();
  if (mype == 0) {
    printf("Material sort took %.3lf seconds\n", stop - start);
  }
  start = get_time();
  int num_samples_per_mat[12] = {0};
  for (int l = 0; l < in.lookups; l++) {
    num_samples_per_mat[SD.mat_samples[l]]++;
  }
  int offsets[12] = {0};
  for (int m = 1; m < 12; m++) {
    offsets[m] = offsets[m - 1] + num_samples_per_mat[m - 1];
  }
  stop = get_time();
  if (mype == 0) {
    printf("Counting samples and offsets took %.3lf seconds\n", stop - start);
  }
  start = stop;
  int offset = 0;
  for (int m = 0; m < 12; m++) {
    quickSort_parallel_d_i(SD.p_energy_samples + offsets[m],
                           SD.mat_samples + offsets[m], num_samples_per_mat[m],
                           in.nthreads);
  }
  stop = get_time();
  if (mype == 0) {
    printf("Energy Sorts took %.3lf seconds\n", stop - start);
  }
  start = get_time();
  unsigned long long verification = 0;
  offset = 0;
  for (m = 0; m < 12; m++) {
#pragma omp parallel for schedule(dynamic, 100) reduction(+ : verification)
    for (i = offset; i < offset + num_samples_per_mat[m]; i++) {
#ifdef AML
      drace_read(&SD.num_nucs_replica, omp_get_thread_num(), 1, 898);
      int *num_nucs = aml_replicaset_hwloc_local_replica(SD.num_nucs_replica);
      drace_read(&SD.concs_replica, omp_get_thread_num(), 1, 899);
      double *concs = aml_replicaset_hwloc_local_replica(SD.concs_replica);
      drace_read(&SD.unionized_energy_array_replica, omp_get_thread_num(), 1, 901);
      double *unionized_energy_array =
          aml_replicaset_hwloc_local_replica(SD.unionized_energy_array_replica);
      drace_read(&SD.index_grid_replica, omp_get_thread_num(), 1, 903);
      int *index_grid =
          aml_replicaset_hwloc_local_replica(SD.index_grid_replica);
      drace_read(&SD.nuclide_grid_replica, omp_get_thread_num(), 1, 905);
      NuclideGridPoint *nuclide_grid =
          aml_replicaset_hwloc_local_replica(SD.nuclide_grid_replica);
#else
      drace_read(&SD.num_nucs, omp_get_thread_num(), 1, 907);
      int *num_nucs = SD.num_nucs;
      drace_read(&SD.concs, omp_get_thread_num(), 1, 908);
      double *concs = SD.concs;
      drace_read(&SD.unionized_energy_array, omp_get_thread_num(), 1, 909);
      double *unionized_energy_array = SD.unionized_energy_array;
      drace_read(&SD.index_grid, omp_get_thread_num(), 1, 910);
      int *index_grid = SD.index_grid;
      drace_read(&SD.nuclide_grid, omp_get_thread_num(), 1, 911);
      NuclideGridPoint *nuclide_grid = SD.nuclide_grid;
#endif
      drace_read(&SD.p_energy_samples, omp_get_thread_num(), 1, 913);
      drace_read(&SD.p_energy_samples[i], omp_get_thread_num(), 1, 913);
      double p_energy = SD.p_energy_samples[i];
      drace_read(&SD.mat_samples, omp_get_thread_num(), 1, 914);
      drace_read(&SD.mat_samples[i], omp_get_thread_num(), 1, 914);
      int mat = SD.mat_samples[i];
      double macro_xs_vector[5] = {0};
      drace_read(&in.n_isotopes, omp_get_thread_num(), 1, 916);
      drace_read(&in.n_gridpoints, omp_get_thread_num(), 1, 916);
      drace_read(&SD.mats, omp_get_thread_num(), 1, 918);
      drace_read(&in.grid_type, omp_get_thread_num(), 1, 918);
      drace_read(&in.hash_bins, omp_get_thread_num(), 1, 919);
      drace_read(&SD.max_num_nucs, omp_get_thread_num(), 1, 919);
      calculate_macro_xs(p_energy, mat, in.n_isotopes, in.n_gridpoints,
                         num_nucs, concs, unionized_energy_array, index_grid,
                         nuclide_grid, SD.mats, macro_xs_vector, in.grid_type,
                         in.hash_bins, SD.max_num_nucs);
      double max = -1.0;
      int max_idx = 0;
      for (int j = 0; j < 5; j++) {
        if (macro_xs_vector[j] > max) {
          max = macro_xs_vector[j];
          max_idx = j;
        }
      }
      verification += max_idx + 1;
    }
    offset += num_samples_per_mat[m];
  }
  stop = get_time();
  if (mype == 0) {
    printf("XS Lookups took %.3lf seconds\n", stop - start);
  }
  return verification;
}
int double_compare(const void *a, const void *b) {
  double A = *((double *)a);
  double B = *((double *)b);
  if (A > B) {
    return 1;
  } else if (A < B) {
    return -1;
  } else {
    return 0;
  }
}
int NGP_compare(const void *a, const void *b) {
  NuclideGridPoint A = *((NuclideGridPoint *)a);
  NuclideGridPoint B = *((NuclideGridPoint *)b);
  if (A.energy > B.energy) {
    return 1;
  } else if (A.energy < B.energy) {
    return -1;
  } else {
    return 0;
  }
}
size_t estimate_mem_usage(Inputs in) {
  size_t single_nuclide_grid = in.n_gridpoints * sizeof(NuclideGridPoint);
  size_t all_nuclide_grids = in.n_isotopes * single_nuclide_grid;
  size_t size_UEG =
      in.n_isotopes * in.n_gridpoints * sizeof(double) +
      in.n_isotopes * in.n_gridpoints * in.n_isotopes * sizeof(int);
  size_t size_hash_grid = in.hash_bins * in.n_isotopes * sizeof(int);
  size_t memtotal;
  if (in.grid_type == UNIONIZED) {
    memtotal = all_nuclide_grids + size_UEG;
  } else if (in.grid_type == NUCLIDE) {
    memtotal = all_nuclide_grids;
  } else {
    memtotal = all_nuclide_grids + size_hash_grid;
  }
  memtotal = ceil(memtotal / (1024.0 * 1024.0));
  return memtotal;
}
double get_time(void) {
#ifdef OPENMP
  return omp_get_wtime();
#endif
  struct timeval timecheck;
  gettimeofday(&timecheck, NULL);
  long ms = (long)timecheck.tv_sec * 1000 + (long)timecheck.tv_usec / 1000;
  double time = (double)ms / 1000.0;
  return time;
}
#ifdef MPI
#include <mpi.h>
#endif
void logo(int version) {
  border_print();
  printf("                   __   __ ___________                 _             "
         "           \n"
         "                   \\ \\ / //  ___| ___ \\               | |         "
         "              \n"
         "                    \\ V / \\ `--.| |_/ / ___ _ __   ___| |__        "
         "             \n"
         "                    /   \\  `--. \\ ___ \\/ _ \\ '_ \\ / __| '_ \\   "
         "                 \n"
         "                   / /^\\ \\/\\__/ / |_/ /  __/ | | | (__| | | |     "
         "              \n"
         "                   \\/   \\/\\____/\\____/ \\___|_| |_|\\___|_| |_|  "
         "                 \n\n");
  border_print();
  center_print("Developed at Argonne National Laboratory", 79);
  char v[100];
  sprintf(v, "Version: %d", version);
  center_print(v, 79);
  border_print();
}
void center_print(const char *s, int width) {
  int length = strlen(s);
  int i;
  for (i = 0; i <= (width - length) / 2; i++) {
    fputs(" ", stdout);
  }
  fputs(s, stdout);
  fputs("\n", stdout);
}
int print_results(Inputs in, int mype, double runtime, int nprocs,
                  unsigned long long vhash) {
  int lookups = 0;
  if (in.simulation_method == HISTORY_BASED) {
    lookups = in.lookups * in.particles;
  } else if (in.simulation_method == EVENT_BASED) {
    lookups = in.lookups;
  }
  int lookups_per_sec = (int)((double)lookups / runtime);
#ifdef MPI
  int total_lookups = 0;
  MPI_Barrier(MPI_COMM_WORLD);
  MPI_Reduce(&lookups_per_sec, &total_lookups, 1, MPI_INT, MPI_SUM, 0,
             MPI_COMM_WORLD);
#endif
  int is_invalid_result = 1;
  if (mype == 0) {
    border_print();
    center_print("RESULTS", 79);
    border_print();
    printf("Threads:     %d\n", in.nthreads);
#ifdef MPI
    printf("MPI ranks:   %d\n", nprocs);
#endif
#ifdef MPI
    printf("Total Lookups/s:            ");
    fancy_int(total_lookups);
    printf("Avg Lookups/s per MPI rank: ");
    fancy_int(total_lookups / nprocs);
#else
    printf("Runtime:     %.3lf seconds\n", runtime);
    printf("Lookups:     ");
    fancy_int(lookups);
    printf("Lookups/s:   ");
    fancy_int(lookups_per_sec);
#endif
  }
  unsigned long long large = 0;
  unsigned long long small = 0;
  if (in.simulation_method == EVENT_BASED) {
    small = 945990;
    large = 952131;
  } else if (in.simulation_method == HISTORY_BASED) {
    small = 941535;
    large = 954318;
  }
  if (strcmp(in.HM, "large") == 0) {
    if (vhash == large) {
      is_invalid_result = 0;
    }
  } else if (strcmp(in.HM, "small") == 0) {
    if (vhash == small) {
      is_invalid_result = 0;
    }
  }
  if (mype == 0) {
    if (is_invalid_result) {
      printf("Verification checksum: %llu (WARNING - INVALID CHECKSUM!)\n",
             vhash);
    } else {
      printf("Verification checksum: %llu (Valid)\n", vhash);
    }
    border_print();
  }
  return is_invalid_result;
}
void print_inputs(Inputs in, int nprocs, int version) {
  int mem_tot = estimate_mem_usage(in);
  logo(version);
  center_print("INPUT SUMMARY", 79);
  border_print();
  if (in.simulation_method == EVENT_BASED) {
    printf("Simulation Method:            Event Based\n");
  } else {
    printf("Simulation Method:            History Based\n");
  }
  if (in.grid_type == NUCLIDE) {
    printf("Grid Type:                    Nuclide Grid\n");
  } else if (in.grid_type == UNIONIZED) {
    printf("Grid Type:                    Unionized Grid\n");
  } else {
    printf("Grid Type:                    Hash\n");
  }
  printf("Materials:                    %d\n", 12);
  printf("H-M Benchmark Size:           %s\n", in.HM);
  printf("Total Nuclides:               %ld\n", in.n_isotopes);
  printf("Gridpoints (per Nuclide):     ");
  fancy_int(in.n_gridpoints);
  if (in.grid_type == HASH) {
    printf("Hash Bins:                    ");
    fancy_int(in.hash_bins);
  }
  if (in.grid_type == UNIONIZED) {
    printf("Unionized Energy Gridpoints:  ");
    fancy_int(in.n_isotopes * in.n_gridpoints);
  }
  if (in.simulation_method == HISTORY_BASED) {
    printf("Particle Histories:           ");
    fancy_int(in.particles);
    printf("XS Lookups per Particle:      ");
    fancy_int(in.lookups);
  }
  printf("Total XS Lookups:             ");
  fancy_int(in.lookups);
#ifdef MPI
  printf("MPI Ranks:                    %d\n", nprocs);
  printf("OMP Threads per MPI Rank:     %d\n", in.nthreads);
  printf("Mem Usage per MPI Rank (MB):  ");
  fancy_int(mem_tot);
#else
  printf("Threads:                      %d\n", in.nthreads);
  printf("Est. Memory Usage (MB):       ");
  fancy_int(mem_tot);
#endif
  printf("Binary File Mode:             ");
  if (in.binary_mode == NONE) {
    printf("Off\n");
  } else if (in.binary_mode == READ) {
    printf("Read\n");
  } else {
    printf("Write\n");
  }
  border_print();
  center_print("INITIALIZATION - DO NOT PROFILE", 79);
  border_print();
}
void border_print(void) {
  printf("==================================================================="
         "=============\n");
}
void fancy_int(long a) {
  if (a < 1000) {
    printf("%ld\n", a);
  }
  else if (a >= 1000 && a < 1000000) {
    printf("%ld,%03ld\n", a / 1000, a % 1000);
  }
  else if (a >= 1000000 && a < 1000000000) {
    printf("%ld,%03ld,%03ld\n", a / 1000000, (a % 1000000) / 1000, a % 1000);
  }
  else if (a >= 1000000000) {
    printf("%ld,%03ld,%03ld,%03ld\n", a / 1000000000,
           (a % 1000000000) / 1000000, (a % 1000000) / 1000, a % 1000);
  } else {
    printf("%ld\n", a);
  }
}
void print_CLI_error(void) {
  printf("Usage: ./XSBench <options>\n");
  printf("Options include:\n");
  printf("  -m <simulation method>   Simulation method (history, event)\n");
  printf("  -t <threads>             Number of OpenMP threads to run\n");
  printf("  -s <size>                Size of H-M Benchmark to run (small, "
         "large, XL, XXL)\n");
  printf("  -g <gridpoints>          Number of gridpoints per nuclide "
         "(overrides -s defaults)\n");
  printf("  -G <grid type>           Grid search type (unionized, nuclide, "
         "hash). Defaults to unionized.\n");
  printf("  -p <particles>           Number of particle histories\n");
  printf(
      "  -l <lookups>             History Based: Number of Cross-section (XS) "
      "lookups per particle. Event Based: Total number of XS lookups.\n");
  printf("  -h <hash bins>           Number of hash bins (only relevant when "
         "used with \"-G hash\")\n");
  printf(
      "  -b <binary mode>         Read or write all data structures to file. "
      "If reading, this will skip initialization phase. (read, write)\n");
  printf("  -k <kernel ID>           Specifies which kernel to run. 0 is "
         "baseline, 1, 2, etc are optimized variants. (0 is default.)\n");
  printf("Default is equivalent to: -m history -s large -l 34 -p 500000 -G "
         "unionized\n");
  printf("See readme for full description of default run values\n");
  exit(4);
}
Inputs read_CLI(int argc, char *argv[]) {
  Inputs input;
  input.simulation_method = HISTORY_BASED;
#ifdef OPENMP
  input.nthreads = omp_get_num_procs();
#else
  input.nthreads = 1;
#endif
  input.n_isotopes = 355;
  input.n_gridpoints = 11303;
  input.particles = 500000;
  input.lookups = 34;
  input.grid_type = UNIONIZED;
  input.hash_bins = 10000;
  input.binary_mode = NONE;
  input.kernel_id = 0;
  input.HM = (char *)malloc(6 * sizeof(char));
  input.HM[0] = 'l';
  input.HM[1] = 'a';
  input.HM[2] = 'r';
  input.HM[3] = 'g';
  input.HM[4] = 'e';
  input.HM[5] = '\0';
  int user_g = 0;
  int default_lookups = 1;
  int default_particles = 1;
  for (int i = 1; i < argc; i++) {
    char *arg = argv[i];
    if (strcmp(arg, "-t") == 0) {
      if (++i < argc) {
        input.nthreads = atoi(argv[i]);
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-g") == 0) {
      if (++i < argc) {
        user_g = 1;
        input.n_gridpoints = atol(argv[i]);
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-m") == 0) {
      char *sim_type;
      if (++i < argc) {
        sim_type = argv[i];
      } else {
        print_CLI_error();
      }
      if (strcmp(sim_type, "history") == 0) {
        input.simulation_method = HISTORY_BASED;
      } else if (strcmp(sim_type, "event") == 0) {
        input.simulation_method = EVENT_BASED;
        if (default_lookups && default_particles) {
          input.lookups = input.lookups * input.particles;
          input.particles = 0;
        }
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-l") == 0) {
      if (++i < argc) {
        input.lookups = atoi(argv[i]);
        default_lookups = 0;
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-h") == 0) {
      if (++i < argc) {
        input.hash_bins = atoi(argv[i]);
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-p") == 0) {
      if (++i < argc) {
        input.particles = atoi(argv[i]);
        default_particles = 0;
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-s") == 0) {
      if (++i < argc) {
        input.HM = argv[i];
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-G") == 0) {
      char *grid_type;
      if (++i < argc) {
        grid_type = argv[i];
      } else {
        print_CLI_error();
      }
      if (strcmp(grid_type, "unionized") == 0) {
        input.grid_type = UNIONIZED;
      } else if (strcmp(grid_type, "nuclide") == 0) {
        input.grid_type = NUCLIDE;
      } else if (strcmp(grid_type, "hash") == 0) {
        input.grid_type = HASH;
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-b") == 0) {
      char *binary_mode;
      if (++i < argc) {
        binary_mode = argv[i];
      } else {
        print_CLI_error();
      }
      if (strcmp(binary_mode, "read") == 0) {
        input.binary_mode = READ;
      } else if (strcmp(binary_mode, "write") == 0) {
        input.binary_mode = WRITE;
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-k") == 0) {
      if (++i < argc) {
        input.kernel_id = atoi(argv[i]);
      } else {
        print_CLI_error();
      }
    } else {
      print_CLI_error();
    }
  }
  if (input.nthreads < 1) {
    print_CLI_error();
  }
  if (input.n_isotopes < 1) {
    print_CLI_error();
  }
  if (input.n_gridpoints < 1) {
    print_CLI_error();
  }
  if (input.lookups < 1) {
    print_CLI_error();
  }
  if (input.hash_bins < 1) {
    print_CLI_error();
  }
  if (strcasecmp(input.HM, "small") != 0 &&
      strcasecmp(input.HM, "large") != 0 && strcasecmp(input.HM, "XL") != 0 &&
      strcasecmp(input.HM, "XXL") != 0) {
    print_CLI_error();
  }
  if (strcasecmp(input.HM, "small") == 0) {
    input.n_isotopes = 68;
  } else if (strcasecmp(input.HM, "XL") == 0 && user_g == 0) {
    input.n_gridpoints = 238847;
  } else if (strcasecmp(input.HM, "XXL") == 0 && user_g == 0) {
    input.n_gridpoints = 238847 * 2.1;
  }
  return input;
}
void binary_write(Inputs in, SimulationData SD) {
  char *fname = "XS_data.dat";
  printf("Writing all data structures to binary file %s...\n", fname);
  FILE *fp = fopen(fname, "w");
  fwrite(&SD, sizeof(SimulationData), 1, fp);
  fwrite(SD.num_nucs, sizeof(int), SD.length_num_nucs, fp);
  fwrite(SD.concs, sizeof(double), SD.length_concs, fp);
  fwrite(SD.mats, sizeof(int), SD.length_mats, fp);
  fwrite(SD.nuclide_grid, sizeof(NuclideGridPoint), SD.length_nuclide_grid, fp);
  fwrite(SD.index_grid, sizeof(int), SD.length_index_grid, fp);
  fwrite(SD.unionized_energy_array, sizeof(double),
         SD.length_unionized_energy_array, fp);
  fclose(fp);
}
SimulationData binary_read(Inputs in) {
  SimulationData SD;
  char *fname = "XS_data.dat";
  printf("Reading all data structures from binary file %s...\n", fname);
  FILE *fp = fopen(fname, "r");
  assert(fp != NULL);
  fread(&SD, sizeof(SimulationData), 1, fp);
  SD.num_nucs = (int *)malloc(SD.length_num_nucs * sizeof(int));
  SD.concs = (double *)malloc(SD.length_concs * sizeof(double));
  SD.mats = (int *)malloc(SD.length_mats * sizeof(int));
  SD.nuclide_grid = (NuclideGridPoint *)malloc(SD.length_nuclide_grid *
                                               sizeof(NuclideGridPoint));
  SD.index_grid = (int *)malloc(SD.length_index_grid * sizeof(int));
  SD.unionized_energy_array =
      (double *)malloc(SD.length_unionized_energy_array * sizeof(double));
  fread(SD.num_nucs, sizeof(int), SD.length_num_nucs, fp);
  fread(SD.concs, sizeof(double), SD.length_concs, fp);
  fread(SD.mats, sizeof(int), SD.length_mats, fp);
  fread(SD.nuclide_grid, sizeof(NuclideGridPoint), SD.length_nuclide_grid, fp);
  fread(SD.index_grid, sizeof(int), SD.length_index_grid, fp);
  fread(SD.unionized_energy_array, sizeof(double),
        SD.length_unionized_energy_array, fp);
  fclose(fp);
  return SD;
}
