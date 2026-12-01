#include "drace_c.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#include <float.h>
#include <omp.h>
#define OPENMP
#define PI 3.14159265359
typedef enum __hm { SMALL, LARGE, XL, XXL } HM_size;
#define HISTORY_BASED 1
#define EVENT_BASED 2
#define STARTING_SEED 1070
#define INITIALIZATION_SEED 42
typedef struct {
  double r;
  double i;
} RSComplex;
typedef struct {
  int nthreads;
  int n_nuclides;
  int lookups;
  HM_size HM;
  int avg_n_poles;
  int avg_n_windows;
  int numL;
  int doppler;
  int particles;
  int simulation_method;
  int kernel_id;
} Input;
typedef struct {
  RSComplex MP_EA;
  RSComplex MP_RT;
  RSComplex MP_RA;
  RSComplex MP_RF;
  short int l_value;
} Pole;
typedef struct {
  double T;
  double A;
  double F;
  int start;
  int end;
} Window;
typedef struct {
  int *n_poles;
  unsigned long length_n_poles;
  int *n_windows;
  unsigned long length_n_windows;
  Pole *poles;
  unsigned long length_poles;
  Window *windows;
  unsigned long length_windows;
  double *pseudo_K0RS;
  unsigned long length_pseudo_K0RS;
  int *num_nucs;
  unsigned long length_num_nucs;
  int *mats;
  unsigned long length_mats;
  double *concs;
  unsigned long length_concs;
  int max_num_nucs;
  int max_num_poles;
  int max_num_windows;
  double *p_energy_samples;
  unsigned long length_p_energy_samples;
  int *mat_samples;
  unsigned long length_mat_samples;
} SimulationData;
void logo(int version);
void center_print(const char *s, int width);
void border_print(void);
void fancy_int(int a);
Input read_CLI(int argc, char *argv[]);
void print_CLI_error(void);
void print_input_summary(Input input);
int validate_and_print_results(Input input, double runtime,
                               unsigned long vhash);
SimulationData initialize_simulation(Input input);
int *generate_n_poles(Input input, uint64_t *seed);
int *generate_n_windows(Input input, uint64_t *seed);
Pole *generate_poles(Input input, int *n_poles, uint64_t *seed,
                     int *max_num_poles);
Window *generate_window_params(Input input, int *n_windows, int *n_poles,
                               uint64_t *seed, int *max_num_windows);
double *generate_pseudo_K0RS(Input input, uint64_t *seed);
int *load_num_nucs(Input input);
int *load_mats(Input input, int *num_nucs, int *max_num_nucs,
               unsigned long *length_mats);
double *load_concs(int *num_nucs, uint64_t *seed, int max_num_nucs);
int pick_mat(uint64_t *seed);
SimulationData get_materials(Input input, uint64_t *seed);
size_t get_mem_estimate(Input input);
RSComplex fast_cexp(RSComplex z);
double get_time(void);
RSComplex fast_nuclear_W(RSComplex Z);
void calculate_macro_xs(double *macro_xs, int mat, double E, Input input,
                        SimulationData data);
void calculate_micro_xs(double *micro_xs, int nuc, double E, Input input,
                        SimulationData data);
void calculate_micro_xs_doppler(double *micro_xs, int nuc, double E,
                                Input input, SimulationData data);
void calculate_sig_T(int nuc, double E, Input input, SimulationData data,
                     RSComplex *sigTfactors);
void run_event_based_simulation(Input input, SimulationData data,
                                unsigned long *vhash_result);
void run_history_based_simulation(Input input, SimulationData data,
                                  unsigned long *vhash_result);
double LCG_random_double(uint64_t *seed);
uint64_t LCG_random_int(uint64_t *seed);
uint64_t fast_forward_LCG(uint64_t seed, uint64_t n);
void run_event_based_simulation_optimization_1(Input in, SimulationData SD,
                                               unsigned long *vhash_result);
RSComplex c_add(RSComplex A, RSComplex B);
RSComplex c_sub(RSComplex A, RSComplex B);
RSComplex c_mul(RSComplex A, RSComplex B);
RSComplex c_div(RSComplex A, RSComplex B);
double c_abs(RSComplex A);
void counter_init(int *eventset, int *num_papi_events);
void counter_stop(int *eventset, int num_papi_events);
int main(int argc, char *argv[]) {
  int version = 13;
  double start, stop;
  Input input = read_CLI(argc, argv);
  omp_set_num_threads(input.nthreads);
  logo(version);
  center_print("INPUT SUMMARY", 79);
  border_print();
  print_input_summary(input);
  border_print();
  center_print("INITIALIZATION", 79);
  border_print();
  start = get_time();
  SimulationData SD = initialize_simulation(input);
  stop = get_time();
  printf("Initialization Complete. (%.2lf seconds)\n", stop - start);
  border_print();
  center_print("SIMULATION", 79);
  border_print();
  unsigned long vhash = 0;
  start = get_time();
  if (input.simulation_method == EVENT_BASED) {
    if (input.kernel_id == 0) {
      run_event_based_simulation(input, SD, &vhash);
    } else if (input.kernel_id == 1) {
      run_event_based_simulation_optimization_1(input, SD, &vhash);
    } else {
      printf("Error: No kernel ID %d found!\n", input.kernel_id);
      exit(1);
    }
  } else if (input.simulation_method == HISTORY_BASED) {
    run_history_based_simulation(input, SD, &vhash);
  }
  stop = get_time();
  vhash = vhash % 999983;
  printf("Simulation Complete.\n");
  border_print();
  center_print("RESULTS", 79);
  border_print();
  int is_invalid = validate_and_print_results(input, stop - start, vhash);
  border_print();
  return is_invalid;
}
SimulationData initialize_simulation(Input input) {
  uint64_t seed = INITIALIZATION_SEED;
  printf("Loading Hoogenboom-Martin material data...\n");
  SimulationData SD = get_materials(input, &seed);
  printf("Generating resonance distributions...\n");
  SD.n_poles = generate_n_poles(input, &seed);
  SD.length_n_poles = input.n_nuclides;
  printf("Generating window distributions...\n");
  SD.n_windows = generate_n_windows(input, &seed);
  SD.length_n_windows = input.n_nuclides;
  printf("Generating resonance parameter grid...\n");
  SD.poles = generate_poles(input, SD.n_poles, &seed, &SD.max_num_poles);
  SD.length_poles = input.n_nuclides * SD.max_num_poles;
  printf("Generating window parameter grid...\n");
  SD.windows = generate_window_params(input, SD.n_windows, SD.n_poles, &seed,
                                      &SD.max_num_windows);
  SD.length_windows = input.n_nuclides * SD.max_num_windows;
  printf("Generating 0K l_value data...\n");
  SD.pseudo_K0RS = generate_pseudo_K0RS(input, &seed);
  SD.length_pseudo_K0RS = input.n_nuclides * input.numL;
  return SD;
}
int *generate_n_poles(Input input, uint64_t *seed) {
  int total_resonances = input.avg_n_poles * input.n_nuclides;
  int *R = (int *)malloc(input.n_nuclides * sizeof(int));
  for (int i = 0; i < input.n_nuclides; i++) {
    R[i] = 1;
  }
  for (int i = 0; i < total_resonances - input.n_nuclides; i++) {
    R[LCG_random_int(seed) % input.n_nuclides]++;
  }
  return R;
}
int *generate_n_windows(Input input, uint64_t *seed) {
  int total_resonances = input.avg_n_windows * input.n_nuclides;
  int *R = (int *)malloc(input.n_nuclides * sizeof(int));
  for (int i = 0; i < input.n_nuclides; i++) {
    R[i] = 1;
  }
  for (int i = 0; i < total_resonances - input.n_nuclides; i++) {
    R[LCG_random_int(seed) % input.n_nuclides]++;
  }
  return R;
}
Pole *generate_poles(Input input, int *n_poles, uint64_t *seed,
                     int *max_num_poles) {
  double f = 152.5;
  RSComplex f_c = {f, 0};
  int max_poles = -1;
  for (int i = 0; i < input.n_nuclides; i++) {
    if (n_poles[i] > max_poles) {
      max_poles = n_poles[i];
    }
  }
  *max_num_poles = max_poles;
  Pole *R = (Pole *)malloc(input.n_nuclides * max_poles * sizeof(Pole));
  for (int i = 0; i < input.n_nuclides; i++) {
    for (int j = 0; j < n_poles[i]; j++) {
      double r = LCG_random_double(seed);
      double im = LCG_random_double(seed);
      RSComplex t1 = {r, im};
      R[i * max_poles + j].MP_EA = c_mul(f_c, t1);
      r = LCG_random_double(seed);
      im = LCG_random_double(seed);
      RSComplex t2 = {f * r, im};
      R[i * max_poles + j].MP_RT = t2;
      r = LCG_random_double(seed);
      im = LCG_random_double(seed);
      RSComplex t3 = {f * r, im};
      R[i * max_poles + j].MP_RA = t3;
      r = LCG_random_double(seed);
      im = LCG_random_double(seed);
      RSComplex t4 = {f * r, im};
      R[i * max_poles + j].MP_RF = t4;
      R[i * max_poles + j].l_value = LCG_random_int(seed) % input.numL;
    }
  }
  return R;
}
Window *generate_window_params(Input input, int *n_windows, int *n_poles,
                               uint64_t *seed, int *max_num_windows) {
  int max_windows = -1;
  for (int i = 0; i < input.n_nuclides; i++) {
    if (n_windows[i] > max_windows) {
      max_windows = n_windows[i];
    }
  }
  *max_num_windows = max_windows;
  Window *R = (Window *)malloc(input.n_nuclides * max_windows * sizeof(Window));
  for (int i = 0; i < input.n_nuclides; i++) {
    int space = n_poles[i] / n_windows[i];
    int remainder = n_poles[i] - space * n_windows[i];
    int ctr = 0;
    for (int j = 0; j < n_windows[i]; j++) {
      R[i * max_windows + j].T = LCG_random_double(seed);
      R[i * max_windows + j].A = LCG_random_double(seed);
      R[i * max_windows + j].F = LCG_random_double(seed);
      R[i * max_windows + j].start = ctr;
      R[i * max_windows + j].end = ctr + space - 1;
      ctr += space;
      if (j < remainder) {
        ctr++;
        R[i * max_windows + j].end++;
      }
    }
  }
  return R;
}
double *generate_pseudo_K0RS(Input input, uint64_t *seed) {
  double *R = (double *)malloc(input.n_nuclides * input.numL * sizeof(double));
  for (int i = 0; i < input.n_nuclides; i++) {
    for (int j = 0; j < input.numL; j++) {
      R[i * input.numL + j] = LCG_random_double(seed);
    }
  }
  return R;
}
void logo(int version) {
  border_print();
  printf(
      "                    _____   _____ ____                  _     \n"
      "                   |  __ \\ / ____|  _ \\                | |    \n"
      "                   | |__) | (___ | |_) | ___ _ __   ___| |__  \n"
      "                   |  _  / \\___ \\|  _ < / _ \\ '_ \\ / __| '_ \\ \n"
      "                   | | \\ \\ ____) | |_) |  __/ | | | (__| | | |\n"
      "                   |_|  \\_\\_____/|____/ \\___|_| |_|\\___|_| |_|\n\n");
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
void border_print(void) {
  printf("==================================================================="
         "=============\n");
}
void fancy_int(int a) {
  if (a < 1000) {
    printf("%d\n", a);
  }
  else if (a >= 1000 && a < 1000000) {
    printf("%d,%03d\n", a / 1000, a % 1000);
  }
  else if (a >= 1000000 && a < 1000000000) {
    printf("%d,%03d,%03d\n", a / 1000000, (a % 1000000) / 1000, a % 1000);
  }
  else if (a >= 1000000000) {
    printf("%d,%03d,%03d,%03d\n", a / 1000000000, (a % 1000000000) / 1000000,
           (a % 1000000) / 1000, a % 1000);
  } else {
    printf("%d\n", a);
  }
}
Input read_CLI(int argc, char *argv[]) {
  Input input;
  input.simulation_method = HISTORY_BASED;
  input.nthreads = omp_get_num_procs();
  input.n_nuclides = 355;
  input.particles = 300000;
  input.lookups = 34;
  input.HM = LARGE;
  input.avg_n_poles = 1000;
  input.avg_n_windows = 100;
  input.numL = 4;
  input.doppler = 1;
  input.kernel_id = 0;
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
    else if (strcmp(arg, "-p") == 0) {
      if (++i < argc) {
        input.particles = atoi(argv[i]);
        default_particles = 0;
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-n") == 0) {
      if (++i < argc) {
        input.n_nuclides = atoi(argv[i]);
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-s") == 0) {
      if (++i < argc) {
        if (strcmp(argv[i], "small") == 0) {
          input.HM = SMALL;
        } else if (strcmp(argv[i], "large") == 0) {
          input.HM = LARGE;
        } else {
          print_CLI_error();
        }
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-d") == 0) {
      input.doppler = 0;
    }
    else if (strcmp(arg, "-W") == 0) {
      if (++i < argc) {
        input.avg_n_windows = atoi(argv[i]);
      } else {
        print_CLI_error();
      }
    }
    else if (strcmp(arg, "-P") == 0) {
      if (++i < argc) {
        input.avg_n_poles = atoi(argv[i]);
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
  if (input.n_nuclides < 1) {
    print_CLI_error();
  }
  if (input.lookups < 1) {
    print_CLI_error();
  }
  if (input.avg_n_poles < 1) {
    print_CLI_error();
  }
  if (input.avg_n_windows < 1) {
    print_CLI_error();
  }
  if (input.HM == SMALL) {
    input.n_nuclides = 68;
  }
  return input;
}
void print_CLI_error(void) {
  printf("Usage: ./multibench <options>\n");
  printf("Options include:\n");
  printf("  -t <threads>            Number of OpenMP threads to run\n");
  printf("  -m <simulation method>  Simulation method (history, event)\n");
  printf("  -s <size>               Size of H-M Benchmark to run (small, "
         "large)\n");
  printf("  -l <lookups>            Number of Cross-section (XS) lookups per "
         "particle history\n");
  printf("  -p <particles>          Number of particle histories\n");
  printf("  -P <poles>              Average Number of Poles per Nuclide\n");
  printf("  -W <poles>              Average Number of Windows per Nuclide\n");
  printf("  -d                      Disables Temperature Dependence (Doppler "
         "Broadening)\n");
  printf("Default is equivalent to: -s large -m history -l 34 -p 300000 -P "
         "1000 -W 100\n");
  printf("See readme for full description of default run values\n");
  exit(4);
}
void print_input_summary(Input input) {
  size_t mem = get_mem_estimate(input);
  if (input.simulation_method == EVENT_BASED) {
    printf("Simulation Method:           Event Based\n");
  } else {
    printf("Simulation Method:           History Based\n");
  }
  printf("Materials:                   12\n");
  printf("H-M Benchmark Size:          ");
  if (input.HM == 0) {
    printf("Small\n");
  } else {
    printf("Large\n");
  }
  if (input.doppler == 1) {
    printf("Temperature Dependence:      ON\n");
  } else {
    printf("Temperature Dependence:      OFF\n");
  }
  printf("Total Nuclides:              %d\n", input.n_nuclides);
  printf("Avg Poles per Nuclide:       ");
  fancy_int(input.avg_n_poles);
  printf("Avg Windows per Nuclide:     ");
  fancy_int(input.avg_n_windows);
  int lookups = input.lookups;
  if (input.simulation_method == HISTORY_BASED) {
    printf("Particles:                   ");
    fancy_int(input.particles);
    printf("XS Lookups per Particle:     ");
    fancy_int(input.lookups);
    lookups *= input.particles;
  }
  printf("Total XS Lookups:            ");
  fancy_int(lookups);
  printf("Threads:                     %d\n", input.nthreads);
  printf("Est. Memory Usage (MB):      %.1lf\n", mem / 1024.0 / 1024.0);
}
int validate_and_print_results(Input input, double runtime,
                               unsigned long vhash) {
  printf("Threads:               %d\n", input.nthreads);
  printf("Runtime:               %.3lf seconds\n", runtime);
  int lookups = 0;
  if (input.simulation_method == HISTORY_BASED) {
    lookups = input.lookups * input.particles;
  } else {
    lookups = input.lookups;
  }
  printf("Lookups:               ");
  fancy_int(lookups);
  printf("Lookups/s:             ");
  fancy_int((double)lookups / (runtime));
  int is_invalid = 1;
  unsigned long long large = 0;
  unsigned long long small = 0;
  if (input.simulation_method == HISTORY_BASED) {
    large = 351485;
    small = 879693;
  } else if (input.simulation_method == EVENT_BASED) {
    large = 358389;
    small = 880018;
  }
  if (input.HM == LARGE) {
    if (vhash == large) {
      printf("Verification checksum: %lu (Valid)\n", vhash);
      is_invalid = 0;
    } else {
      printf("Verification checksum: %lu (WARNING - INAVALID CHECKSUM!)\n",
             vhash);
    }
  } else if (input.HM == SMALL) {
    if (vhash == small) {
      printf("Verification checksum: %lu (Valid)\n", vhash);
      is_invalid = 0;
    } else {
      printf("Verification checksum: %lu (WARNING - INAVALID CHECKSUM!)\n",
             vhash);
    }
  }
  return is_invalid;
}
SimulationData get_materials(Input input, uint64_t *seed) {
  SimulationData SD;
  SD.num_nucs = load_num_nucs(input);
  SD.length_num_nucs = 12;
  SD.mats = load_mats(input, SD.num_nucs, &SD.max_num_nucs, &SD.length_mats);
  SD.concs = load_concs(SD.num_nucs, seed, SD.max_num_nucs);
  SD.length_concs = 12 * SD.max_num_nucs;
  return SD;
}
int *load_num_nucs(Input input) {
  int *num_nucs = (int *)malloc(12 * sizeof(int));
  if (input.n_nuclides == 68) {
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
int *load_mats(Input input, int *num_nucs, int *max_num_nucs,
               unsigned long *length_mats) {
  *max_num_nucs = 0;
  int num_mats = 12;
  for (int m = 0; m < num_mats; m++) {
    if (num_nucs[m] > *max_num_nucs) {
      *max_num_nucs = num_nucs[m];
    }
  }
  int *mats = (int *)malloc(num_mats * (*max_num_nucs) * sizeof(int));
  *length_mats = num_mats * (*max_num_nucs);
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
  if (input.n_nuclides == 68) {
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
double *load_concs(int *num_nucs, uint64_t *seed, int max_num_nucs) {
  double *concs = (double *)malloc(12 * max_num_nucs * sizeof(double));
  for (int i = 0; i < 12; i++) {
    for (int j = 0; j < num_nucs[i]; j++) {
      concs[i * max_num_nucs + j] = LCG_random_double(seed);
    }
  }
  return concs;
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
void run_event_based_simulation(Input input, SimulationData data,
                                unsigned long *vhash_result) {
  int i = 0;
  printf("Beginning baseline event based simulation...\n");
  unsigned long verification = 0;
#pragma omp parallel for schedule(dynamic, 1000) default(none)                 \
    shared(input, data, verification)
  for (i = 0; i < input.lookups; i++) {
    uint64_t seed = STARTING_SEED;
    seed = fast_forward_LCG(seed, 2 * i);
    double E = LCG_random_double(&seed);
    int mat = pick_mat(&seed);
    double macro_xs[4] = {0};
    drace_read(&input, omp_get_thread_num(), 1, 686);
    drace_read(&data, omp_get_thread_num(), 1, 686);
    calculate_macro_xs(macro_xs, mat, E, input, data);
    double max = -DBL_MAX;
    int max_idx = 0;
    for (int x = 0; x < 4; x++) {
      if (macro_xs[x] > max) {
        max = macro_xs[x];
        max_idx = x;
      }
    }
    drace_read(&verification, omp_get_thread_num(), 1, 695);
    drace_write(&verification, omp_get_thread_num(), 1, 695);
    verification += max_idx + 1;
  }
  *vhash_result = verification;
}
void run_history_based_simulation(Input input, SimulationData data,
                                  unsigned long *vhash_result) {
  int p = 0;
  printf("Beginning history based simulation...\n");
  unsigned long verification = 0;
#pragma omp parallel for schedule(dynamic, 1000) default(none)                 \
    shared(input, data) reduction(+ : verification)
  for (p = 0; p < input.particles; p++) {
    uint64_t seed = STARTING_SEED;
    drace_read(&input.lookups, omp_get_thread_num(), 1, 708);
    seed = fast_forward_LCG(seed, p * input.lookups * 2 * 4);
    double E = LCG_random_double(&seed);
    int mat = pick_mat(&seed);
    drace_read(&input.lookups, omp_get_thread_num(), 1, 711);
    for (int i = 0; i < input.lookups; i++) {
      double macro_xs[4] = {0};
      drace_read(&input, omp_get_thread_num(), 1, 713);
      drace_read(&data, omp_get_thread_num(), 1, 713);
      calculate_macro_xs(macro_xs, mat, E, input, data);
      double max = -DBL_MAX;
      int max_idx = 0;
      for (int x = 0; x < 4; x++) {
        if (macro_xs[x] > max) {
          max = macro_xs[x];
          max_idx = x;
        }
      }
      verification += max_idx + 1;
      uint64_t n_forward = 0;
      for (int x = 0; x < 4; x++) {
        if (macro_xs[x] > 1.0) {
          n_forward++;
        }
      }
      if (n_forward > 0) {
        seed = fast_forward_LCG(seed, n_forward);
      }
      E = LCG_random_double(&seed);
      mat = pick_mat(&seed);
    }
  }
  *vhash_result = verification;
}
void calculate_macro_xs(double *macro_xs, int mat, double E, Input input,
                        SimulationData data) {
  for (int i = 0; i < 4; i++) {
    macro_xs[i] = 0;
  }
  drace_read(&data.num_nucs[mat], omp_get_thread_num(), 1, 743);
  for (int i = 0; i < data.num_nucs[mat]; i++) {
    double micro_xs[4];
    drace_read(&data.mats[mat * data.max_num_nucs + i], omp_get_thread_num(), 1, 745);
    int nuc = data.mats[mat * data.max_num_nucs + i];
    if (input.doppler == 1) {
      calculate_micro_xs_doppler(micro_xs, nuc, E, input, data);
    } else {
      calculate_micro_xs(micro_xs, nuc, E, input, data);
    }
    for (int j = 0; j < 4; j++) {
      drace_read(&data.concs[mat * data.max_num_nucs + i], omp_get_thread_num(), 1, 752);
      macro_xs[j] += micro_xs[j] * data.concs[mat * data.max_num_nucs + i];
    }
  }
}
void calculate_micro_xs(double *micro_xs, int nuc, double E, Input input,
                        SimulationData data) {
  double sigT;
  double sigA;
  double sigF;
  double sigE;
  drace_read(&data.n_windows[nuc], omp_get_thread_num(), 1, 762);
  double spacing = 1.0 / data.n_windows[nuc];
  int window = (int)(E / spacing);
  drace_read(&data.n_windows[nuc], omp_get_thread_num(), 1, 764);
  if (window == data.n_windows[nuc]) {
    window--;
  }
  RSComplex sigTfactors[4];
  calculate_sig_T(nuc, E, input, data, sigTfactors);
  drace_read(&data.windows[nuc * data.max_num_windows + window], omp_get_thread_num(), 1, 769);
  Window w = data.windows[nuc * data.max_num_windows + window];
  sigT = E * w.T;
  sigA = E * w.A;
  sigF = E * w.F;
  for (int i = w.start; i < w.end; i++) {
    RSComplex PSIIKI;
    RSComplex CDUM;
    drace_read(&data.poles[nuc * data.max_num_poles + i], omp_get_thread_num(), 1, 776);
    Pole pole = data.poles[nuc * data.max_num_poles + i];
    RSComplex t1 = {0, 1};
    RSComplex t2 = {sqrt(E), 0};
    PSIIKI = c_div(t1, c_sub(pole.MP_EA, t2));
    RSComplex E_c = {E, 0};
    CDUM = c_div(PSIIKI, E_c);
    sigT += (c_mul(pole.MP_RT, c_mul(CDUM, sigTfactors[pole.l_value]))).r;
    sigA += (c_mul(pole.MP_RA, CDUM)).r;
    sigF += (c_mul(pole.MP_RF, CDUM)).r;
  }
  sigE = sigT - sigA;
  micro_xs[0] = sigT;
  micro_xs[1] = sigA;
  micro_xs[2] = sigF;
  micro_xs[3] = sigE;
}
void calculate_micro_xs_doppler(double *micro_xs, int nuc, double E,
                                Input input, SimulationData data) {
  double sigT;
  double sigA;
  double sigF;
  double sigE;
  drace_read(&data.n_windows[nuc], omp_get_thread_num(), 1, 798);
  double spacing = 1.0 / data.n_windows[nuc];
  int window = (int)(E / spacing);
  drace_read(&data.n_windows[nuc], omp_get_thread_num(), 1, 800);
  if (window == data.n_windows[nuc]) {
    window--;
  }
  RSComplex sigTfactors[4];
  calculate_sig_T(nuc, E, input, data, sigTfactors);
  drace_read(&data.windows[nuc * data.max_num_windows + window], omp_get_thread_num(), 1, 805);
  Window w = data.windows[nuc * data.max_num_windows + window];
  sigT = E * w.T;
  sigA = E * w.A;
  sigF = E * w.F;
  double dopp = 0.5;
  for (int i = w.start; i < w.end; i++) {
    drace_read(&data.poles[nuc * data.max_num_poles + i], omp_get_thread_num(), 1, 811);
    Pole pole = data.poles[nuc * data.max_num_poles + i];
    RSComplex E_c = {E, 0};
    RSComplex dopp_c = {dopp, 0};
    RSComplex Z = c_mul(c_sub(E_c, pole.MP_EA), dopp_c);
    RSComplex faddeeva = fast_nuclear_W(Z);
    sigT += (c_mul(pole.MP_RT, c_mul(faddeeva, sigTfactors[pole.l_value]))).r;
    sigA += (c_mul(pole.MP_RA, faddeeva)).r;
    sigF += (c_mul(pole.MP_RF, faddeeva)).r;
  }
  sigE = sigT - sigA;
  micro_xs[0] = sigT;
  micro_xs[1] = sigA;
  micro_xs[2] = sigF;
  micro_xs[3] = sigE;
}
void calculate_sig_T(int nuc, double E, Input input, SimulationData data,
                     RSComplex *sigTfactors) {
  double phi;
  for (int i = 0; i < 4; i++) {
    drace_read(&data.pseudo_K0RS[nuc * input.numL + i], omp_get_thread_num(), 1, 830);
    phi = data.pseudo_K0RS[nuc * input.numL + i] * sqrt(E);
    if (i == 1) {
      phi -= -atan(phi);
    } else if (i == 2) {
      phi -= atan(3.0 * phi / (3.0 - phi * phi));
    } else if (i == 3) {
      phi -= atan(phi * (15.0 - phi * phi) / (15.0 - 6.0 * phi * phi));
    }
    phi *= 2.0;
    sigTfactors[i].r = cos(phi);
    sigTfactors[i].i = -sin(phi);
  }
}
RSComplex fast_nuclear_W(RSComplex Z) {
  if (c_abs(Z) < 6.0) {
    RSComplex prefactor = {0, 8.124330e+01};
    double an[10] = {2.758402e-01, 2.245740e-01, 1.594149e-01, 9.866577e-02,
                     5.324414e-02, 2.505215e-02, 1.027747e-02, 3.676164e-03,
                     1.146494e-03, 3.117570e-04};
    double neg_1n[10] = {-1.0, 1.0, -1.0, 1.0, -1.0, 1.0, -1.0, 1.0, -1.0, 1.0};
    double denominator_left[10] = {
        9.869604e+00, 3.947842e+01, 8.882644e+01, 1.579137e+02, 2.467401e+02,
        3.553058e+02, 4.836106e+02, 6.316547e+02, 7.994380e+02, 9.869604e+02};
    RSComplex t1 = {0, 12};
    RSComplex t2 = {12, 0};
    RSComplex i = {0, 1};
    RSComplex one = {1, 0};
    RSComplex W =
        c_div(c_mul(i, (c_sub(one, fast_cexp(c_mul(t1, Z))))), c_mul(t2, Z));
    RSComplex sum = {0, 0};
    for (int n = 0; n < 10; n++) {
      RSComplex t3 = {neg_1n[n], 0};
      RSComplex top = c_sub(c_mul(t3, fast_cexp(c_mul(t1, Z))), one);
      RSComplex t4 = {denominator_left[n], 0};
      RSComplex t5 = {144, 0};
      RSComplex bot = c_sub(t4, c_mul(t5, c_mul(Z, Z)));
      RSComplex t6 = {an[n], 0};
      sum = c_add(sum, c_mul(t6, c_div(top, bot)));
    }
    W = c_add(W, c_mul(prefactor, c_mul(Z, sum)));
    return W;
  } else {
    RSComplex a = {
        0.512424224754768462984202823134979415014943561548661637413182, 0};
    RSComplex b = {
        0.275255128608410950901357962647054304017026259671664935783653, 0};
    RSComplex c = {
        0.051765358792987823963876628425793170829107067780337219430904, 0};
    RSComplex d = {
        2.724744871391589049098642037352945695982973740328335064216346, 0};
    RSComplex i = {0, 1};
    RSComplex Z2 = c_mul(Z, Z);
    RSComplex W =
        c_mul(c_mul(Z, i),
              (c_add(c_div(a, (c_sub(Z2, b))), c_div(c, (c_sub(Z2, d))))));
    return W;
  }
}
double LCG_random_double(uint64_t *seed) {
  const uint64_t m = 9223372036854775808ULL;
  const uint64_t a = 2806196910506780709ULL;
  const uint64_t c = 1ULL;
  *seed = (a * (*seed) + c) % m;
  return (double)(*seed) / (double)m;
}
uint64_t LCG_random_int(uint64_t *seed) {
  const uint64_t m = 9223372036854775808ULL;
  const uint64_t a = 2806196910506780709ULL;
  const uint64_t c = 1ULL;
  *seed = (a * (*seed) + c) % m;
  return *seed;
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
RSComplex c_add(RSComplex A, RSComplex B) {
  RSComplex C;
  C.r = A.r + B.r;
  C.i = A.i + B.i;
  return C;
}
RSComplex c_sub(RSComplex A, RSComplex B) {
  RSComplex C;
  C.r = A.r - B.r;
  C.i = A.i - B.i;
  return C;
}
RSComplex c_mul(RSComplex A, RSComplex B) {
  double a = A.r;
  double b = A.i;
  double c = B.r;
  double d = B.i;
  RSComplex C;
  C.r = (a * c) - (b * d);
  C.i = (a * d) + (b * c);
  return C;
}
RSComplex c_div(RSComplex A, RSComplex B) {
  double a = A.r;
  double b = A.i;
  double c = B.r;
  double d = B.i;
  RSComplex C;
  double denom = c * c + d * d;
  C.r = ((a * c) + (b * d)) / denom;
  C.i = ((b * c) - (a * d)) / denom;
  return C;
}
double c_abs(RSComplex A) { return sqrt(A.r * A.r + A.i * A.i); }
double fast_exp(double x) {
  x = 1.0 + x * 0.000244140625;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  x *= x;
  return x;
}
RSComplex fast_cexp(RSComplex z) {
  double x = z.r;
  double y = z.i;
  double t1 = fast_exp(x);
  double t2 = cos(y);
  double t3 = sin(y);
  RSComplex t4 = {t2, t3};
  RSComplex t5 = {t1, 0};
  RSComplex result = c_mul(t5, (t4));
  return result;
}
void quickSort_parallel_internal_i_d(int *key, double *value, int left,
                                     int right, int cutoff) {
  int i = left, j = right;
  int tmp;
  drace_read(&key[(left + right) / 2], omp_get_thread_num(), 1, 985);
  int pivot = key[(left + right) / 2];
  {
    while (i <= j) {
      drace_read(&key[i], omp_get_thread_num(), 1, 988);
      while (key[i] < pivot) {
        i++;
        drace_read(&key[i], omp_get_thread_num(), 1, 988);
      }
      drace_read(&key[j], omp_get_thread_num(), 1, 991);
      while (key[j] > pivot) {
        j--;
        drace_read(&key[j], omp_get_thread_num(), 1, 991);
      }
      if (i <= j) {
        drace_read(&key[i], omp_get_thread_num(), 1, 995);
        tmp = key[i];
        drace_read(&key[j], omp_get_thread_num(), 1, 996);
        drace_write(&key[i], omp_get_thread_num(), 1, 996);
        key[i] = key[j];
        drace_write(&key[j], omp_get_thread_num(), 1, 997);
        key[j] = tmp;
        drace_read(&value[i], omp_get_thread_num(), 1, 998);
        double tmp_v = value[i];
        drace_read(&value[j], omp_get_thread_num(), 1, 999);
        drace_write(&value[i], omp_get_thread_num(), 1, 999);
        value[i] = value[j];
        drace_write(&value[j], omp_get_thread_num(), 1, 1000);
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
      drace_read(&cutoff, omp_get_thread_num(), 1, 1016);
      quickSort_parallel_internal_i_d(key, value, left, j, cutoff);
    }
#pragma omp task
    {
      drace_read(&cutoff, omp_get_thread_num(), 1, 1020);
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
      drace_read(&key, omp_get_thread_num(), 1, 1034);
      drace_read(&value, omp_get_thread_num(), 1, 1034);
      drace_read(&lenArray, omp_get_thread_num(), 1, 1034);
      drace_read(&cutoff, omp_get_thread_num(), 1, 1034);
      quickSort_parallel_internal_i_d(key, value, 0, lenArray - 1, cutoff);
    }
  }
}
void quickSort_parallel_internal_d_i(double *key, int *value, int left,
                                     int right, int cutoff) {
  int i = left, j = right;
  double tmp;
  drace_read(&key[(left + right) / 2], omp_get_thread_num(), 1, 1042);
  double pivot = key[(left + right) / 2];
  {
    while (i <= j) {
      drace_read(&key[i], omp_get_thread_num(), 1, 1045);
      while (key[i] < pivot) {
        i++;
        drace_read(&key[i], omp_get_thread_num(), 1, 1045);
      }
      drace_read(&key[j], omp_get_thread_num(), 1, 1048);
      while (key[j] > pivot) {
        j--;
        drace_read(&key[j], omp_get_thread_num(), 1, 1048);
      }
      if (i <= j) {
        drace_read(&key[i], omp_get_thread_num(), 1, 1052);
        tmp = key[i];
        drace_read(&key[j], omp_get_thread_num(), 1, 1053);
        drace_write(&key[i], omp_get_thread_num(), 1, 1053);
        key[i] = key[j];
        drace_write(&key[j], omp_get_thread_num(), 1, 1054);
        key[j] = tmp;
        drace_read(&value[i], omp_get_thread_num(), 1, 1055);
        int tmp_v = value[i];
        drace_read(&value[j], omp_get_thread_num(), 1, 1056);
        drace_write(&value[i], omp_get_thread_num(), 1, 1056);
        value[i] = value[j];
        drace_write(&value[j], omp_get_thread_num(), 1, 1057);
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
      drace_read(&cutoff, omp_get_thread_num(), 1, 1073);
      quickSort_parallel_internal_d_i(key, value, left, j, cutoff);
    }
#pragma omp task
    {
      drace_read(&cutoff, omp_get_thread_num(), 1, 1077);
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
      drace_read(&key, omp_get_thread_num(), 1, 1091);
      drace_read(&value, omp_get_thread_num(), 1, 1091);
      drace_read(&lenArray, omp_get_thread_num(), 1, 1091);
      drace_read(&cutoff, omp_get_thread_num(), 1, 1091);
      quickSort_parallel_internal_d_i(key, value, 0, lenArray - 1, cutoff);
    }
  }
}
void run_event_based_simulation_optimization_1(Input in, SimulationData SD,
                                               unsigned long *vhash_result) {
  char *optimization_name =
      "Optimization 1 - Kernel splitting + full material & energy sort";
  printf("Simulation Kernel:\"%s\"\n", optimization_name);
  printf("Allocating additional data required by optimized kernel...\n");
  size_t sz;
  size_t total_sz = 0;
  double start, stop;
  int i, m;
  sz = in.lookups * sizeof(double);
  SD.p_energy_samples = (double *)malloc(sz);
  total_sz += sz;
  SD.length_p_energy_samples = in.lookups;
  sz = in.lookups * sizeof(int);
  SD.mat_samples = (int *)malloc(sz);
  total_sz += sz;
  SD.length_mat_samples = in.lookups;
  printf("Allocated an additional %.0lf MB of data on CPU.\n",
         total_sz / 1024.0 / 1024.0);
  printf("Sampling event data...\n");
#pragma omp parallel for schedule(dynamic, 1000)
  for (i = 0; i < in.lookups; i++) {
    uint64_t seed = STARTING_SEED;
    seed = fast_forward_LCG(seed, 2 * i);
    double p_energy = LCG_random_double(&seed);
    int mat = pick_mat(&seed);
    drace_read(&SD.p_energy_samples, omp_get_thread_num(), 1, 1122);
    drace_write(&SD.p_energy_samples[i], omp_get_thread_num(), 1, 1122);
    SD.p_energy_samples[i] = p_energy;
    drace_read(&SD.mat_samples, omp_get_thread_num(), 1, 1123);
    drace_write(&SD.mat_samples[i], omp_get_thread_num(), 1, 1123);
    SD.mat_samples[i] = mat;
  }
  printf("Finished sampling.\n");
  start = get_time();
  quickSort_parallel_i_d(SD.mat_samples, SD.p_energy_samples, in.lookups,
                         in.nthreads);
  stop = get_time();
  printf("Material sort took %.3lf seconds\n", stop - start);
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
  printf("Counting samples and offsets took %.3lf seconds\n", stop - start);
  start = stop;
  int offset = 0;
  for (int m = 0; m < 12; m++) {
    quickSort_parallel_d_i(SD.p_energy_samples + offsets[m],
                           SD.mat_samples + offsets[m], num_samples_per_mat[m],
                           in.nthreads);
  }
  stop = get_time();
  printf("Energy Sorts took %.3lf seconds\n", stop - start);
  start = get_time();
  unsigned long long verification = 0;
  offset = 0;
  for (m = 0; m < 12; m++) {
#pragma omp parallel for schedule(dynamic, 100) reduction(+ : verification)
    for (i = offset; i < offset + num_samples_per_mat[m]; i++) {
      drace_read(&SD.p_energy_samples, omp_get_thread_num(), 1, 1157);
      drace_read(&SD.p_energy_samples[i], omp_get_thread_num(), 1, 1157);
      double E = SD.p_energy_samples[i];
      drace_read(&SD.mat_samples, omp_get_thread_num(), 1, 1158);
      drace_read(&SD.mat_samples[i], omp_get_thread_num(), 1, 1158);
      int mat = SD.mat_samples[i];
      double macro_xs_vector[4] = {0};
      drace_read(&in, omp_get_thread_num(), 1, 1160);
      drace_read(&SD, omp_get_thread_num(), 1, 1160);
      calculate_macro_xs(macro_xs_vector, mat, E, in, SD);
      double max = -DBL_MAX;
      int max_idx = 0;
      for (int j = 0; j < 4; j++) {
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
  printf("XS Lookups took %.3lf seconds\n", stop - start);
  *vhash_result = verification;
}
size_t get_mem_estimate(Input input) {
  size_t poles = input.n_nuclides * input.avg_n_poles * sizeof(Pole) +
                 input.n_nuclides * sizeof(Pole *);
  size_t windows = input.n_nuclides * input.avg_n_windows * sizeof(Window) +
                   input.n_nuclides * sizeof(Window *);
  size_t pseudo_K0RS = input.n_nuclides * input.numL * sizeof(double) +
                       input.n_nuclides * sizeof(double);
  size_t other = input.n_nuclides * 2 * sizeof(int);
  size_t total = poles + windows + pseudo_K0RS + other;
  return total;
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
