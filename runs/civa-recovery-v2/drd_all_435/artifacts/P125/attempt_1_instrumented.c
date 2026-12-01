#include "drace_c.h"
#include <float.h>
#include <limits.h>
#include <math.h>
#include <omp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#define PI 3.1415926535897932
#define LCG_M INT_MAX
#define LCG_A 1103515245
#define LCG_C 12345
long long get_time() {
  struct timeval tv;
  gettimeofday(&tv, NULL);
  return (tv.tv_sec * 1000000) + tv.tv_usec;
}
float elapsed_time(long long start_time, long long end_time) {
  return (float)(end_time - start_time) / (1000 * 1000);
}
static int checked_mul_size(size_t a, size_t b, size_t *result) {
  if (a != 0 && b > SIZE_MAX / a) {
    return -1;
  }
  *result = a * b;
  return 0;
}
static void *checked_malloc_array(size_t count, size_t elem_size) {
  size_t bytes;
  if (checked_mul_size(count, elem_size, &bytes) != 0) {
    return NULL;
  }
  return malloc(bytes);
}
double roundDouble(double value) { return round(value); }
void setIf(int testValue, int newValue, int *array3D, int *dimX, int *dimY,
           int *dimZ) {
  int x, y, z;
  for (x = 0; x < *dimX; x++) {
    for (y = 0; y < *dimY; y++) {
      for (z = 0; z < *dimZ; z++) {
        if (array3D[x * *dimY * *dimZ + y * *dimZ + z] == testValue) {
          array3D[x * *dimY * *dimZ + y * *dimZ + z] = newValue;
        }
      }
    }
  }
}
double randu(int *seed, int index) {
  uint32_t wrapped = (uint32_t)LCG_A * (uint32_t)seed[index] + (uint32_t)LCG_C;
  int64_t signed_wrapped = wrapped <= (uint32_t)INT32_MAX
                               ? (int64_t)wrapped
                               : -((int64_t)(UINT32_MAX - wrapped) + 1);
  seed[index] = (int)(signed_wrapped % LCG_M);
  double value = fabs(seed[index] / ((double)LCG_M));
  return value == 0.0 ? 1.0 / (double)LCG_M : value;
}
double randn(int *seed, int index) {
  double u = randu(seed, index);
  double v = randu(seed, index);
  double cosine = cos(2 * PI * v);
  double rt = -2 * log(u);
  return sqrt(rt) * cosine;
}
void addNoise(int *array3D, int *dimX, int *dimY, int *dimZ, int *seed) {
  int x, y, z;
  for (x = 0; x < *dimX; x++) {
    for (y = 0; y < *dimY; y++) {
      for (z = 0; z < *dimZ; z++) {
        array3D[x * *dimY * *dimZ + y * *dimZ + z] =
            array3D[x * *dimY * *dimZ + y * *dimZ + z] +
            (int)(5 * randn(seed, 0));
      }
    }
  }
}
void strelDisk(int *disk, int radius) {
  int diameter = radius * 2 - 1;
  int x, y;
  for (x = 0; x < diameter; x++) {
    for (y = 0; y < diameter; y++) {
      double distance = sqrt(pow((double)(x - radius + 1), 2) +
                             pow((double)(y - radius + 1), 2));
      disk[x * diameter + y] = (distance < radius) ? 1 : 0;
    }
  }
}
void dilate_matrix(int *matrix, int posX, int posY, int posZ, int dimX,
                   int dimY, int dimZ, int error) {
  int startX = posX - error;
  while (startX < 0) {
    startX++;
  }
  int startY = posY - error;
  while (startY < 0) {
    startY++;
  }
  int endX = posX + error;
  while (endX > dimX) {
    endX--;
  }
  int endY = posY + error;
  while (endY > dimY) {
    endY--;
  }
  int x, y;
  for (x = startX; x < endX; x++) {
    for (y = startY; y < endY; y++) {
      double distance =
          sqrt(pow((double)(x - posX), 2) + pow((double)(y - posY), 2));
      if (distance < error) {
        matrix[x * dimY * dimZ + y * dimZ + posZ] = 1;
      }
    }
  }
}
void imdilate_disk(int *matrix, int dimX, int dimY, int dimZ, int error,
                   int *newMatrix) {
  int x, y, z;
  for (z = 0; z < dimZ; z++) {
    for (x = 0; x < dimX; x++) {
      for (y = 0; y < dimY; y++) {
        if (matrix[x * dimY * dimZ + y * dimZ + z] == 1) {
          dilate_matrix(newMatrix, x, y, z, dimX, dimY, dimZ, error);
        }
      }
    }
  }
}
void getneighbors(int *se, int numOnes, double *neighbors, int radius) {
  int x, y;
  int neighY = 0;
  int center = radius - 1;
  int diameter = radius * 2 - 1;
  for (x = 0; x < diameter; x++) {
    for (y = 0; y < diameter; y++) {
      if (se[x * diameter + y]) {
        neighbors[neighY * 2] = (int)(y - center);
        neighbors[neighY * 2 + 1] = (int)(x - center);
        neighY++;
      }
    }
  }
}
void videoSequence(int *I, int IszX, int IszY, int Nfr, int *seed) {
  int k;
  size_t total_size = (size_t)IszX * (size_t)IszY * (size_t)Nfr;
  if (total_size > INT_MAX) {
    fprintf(stderr, "Video sequence is too large for int indexing\n");
    exit(EXIT_FAILURE);
  }
  int max_size = (int)total_size;
  memset(I, 0, sizeof(int) * total_size);
  int x0 = (int)roundDouble(IszY / 2.0);
  int y0 = (int)roundDouble(IszX / 2.0);
  I[x0 * IszY * Nfr + y0 * Nfr + 0] = 1;
  int xk, yk, pos;
  for (k = 1; k < Nfr; k++) {
    xk = abs(x0 + (k - 1));
    yk = abs(y0 - 2 * (k - 1));
    pos = yk * IszY * Nfr + xk * Nfr + k;
    if (pos >= max_size) {
      pos = 0;
    }
    I[pos] = 1;
  }
  int *newMatrix = (int *)calloc(total_size, sizeof(int));
  imdilate_disk(I, IszX, IszY, Nfr, 5, newMatrix);
  int x, y;
  for (x = 0; x < IszX; x++) {
    for (y = 0; y < IszY; y++) {
      for (k = 0; k < Nfr; k++) {
        I[x * IszY * Nfr + y * Nfr + k] =
            newMatrix[x * IszY * Nfr + y * Nfr + k];
      }
    }
  }
  free(newMatrix);
  setIf(0, 100, I, &IszX, &IszY, &Nfr);
  setIf(1, 228, I, &IszX, &IszY, &Nfr);
  addNoise(I, &IszX, &IszY, &Nfr, seed);
}
double calcLikelihoodSum(int *I, int *ind, int numOnes) {
  double likelihoodSum = 0.0;
  int y;
  for (y = 0; y < numOnes; y++) {
    likelihoodSum +=
        (pow((I[ind[y]] - 100), 2) - pow((I[ind[y]] - 228), 2)) / 50.0;
  }
  return likelihoodSum;
}
int findIndex(double *CDF, int lengthCDF, double value) { //phase id:9
  int index = -1; //phase id:9
  int x; //phase id:9
  for (x = 0; x < lengthCDF; x++) { //phase id:9
    drace_read(&CDF[x], omp_get_thread_num(), 9, 198);
    if (CDF[x] >= value) { //phase id:9
      index = x; //phase id:9
      break; //phase id:9
    } //phase id:9
  } //phase id:9
  if (index == -1) { //phase id:9
    return lengthCDF - 1; //phase id:9
  } //phase id:9
  return index; //phase id:9
} //phase id:9
int findIndexBin(double *CDF, int beginIndex, int endIndex, double value) {
  if (endIndex < beginIndex) {
    return -1;
  }
  int middleIndex = beginIndex + ((endIndex - beginIndex) / 2);
  if (CDF[middleIndex] >= value) {
    if (middleIndex == 0) {
      return middleIndex;
    } else if (CDF[middleIndex - 1] < value) {
      return middleIndex;
    } else if (CDF[middleIndex - 1] == value) {
      while (middleIndex > 0 && CDF[middleIndex - 1] == value) {
        middleIndex--;
      }
      return middleIndex;
    }
  }
  if (CDF[middleIndex] > value) {
    return findIndexBin(CDF, beginIndex, middleIndex + 1, value);
  }
  return findIndexBin(CDF, middleIndex - 1, endIndex, value);
}
void particleFilter(int *I, int IszX, int IszY, int Nfr, int *seed,
                    int Nparticles) {
  size_t frame_size;
  size_t total_size;
  if (checked_mul_size((size_t)IszX, (size_t)IszY, &frame_size) != 0 ||
      checked_mul_size(frame_size, (size_t)Nfr, &total_size) != 0 ||
      total_size > INT_MAX) {
    fprintf(stderr, "Video sequence is too large for int indexing\n");
    exit(EXIT_FAILURE);
  }
  int max_size = (int)total_size;
  long long start = get_time();
  double xe = roundDouble(IszY / 2.0);
  double ye = roundDouble(IszX / 2.0);
  int radius = 5;
  int diameter = radius * 2 - 1;
  size_t disk_size;
  if (checked_mul_size((size_t)diameter, (size_t)diameter, &disk_size) != 0) {
    fprintf(stderr, "Error: Structuring element is too large\n");
    exit(EXIT_FAILURE);
  }
  int *disk = (int *)checked_malloc_array(disk_size, sizeof(int));
  if (disk == NULL) {
    fprintf(stderr,
            "Error: Memory allocation failed for structuring element\n");
    exit(EXIT_FAILURE);
  }
  strelDisk(disk, radius);
  int countOnes = 0;
  int x, y;
  for (x = 0; x < diameter; x++) {
    for (y = 0; y < diameter; y++) {
      if (disk[x * diameter + y] == 1) {
        countOnes++;
      }
    }
  }
  size_t objxy_size;
  if (checked_mul_size((size_t)countOnes, 2, &objxy_size) != 0) {
    fprintf(stderr, "Error: Object neighborhood is too large\n");
    free(disk);
    exit(EXIT_FAILURE);
  }
  double *objxy = (double *)checked_malloc_array(objxy_size, sizeof(double));
  if (objxy == NULL) {
    fprintf(stderr,
            "Error: Memory allocation failed for object neighborhood\n");
    free(disk);
    exit(EXIT_FAILURE);
  }
  getneighbors(disk, countOnes, objxy, radius);
  long long get_neighbors = get_time();
  printf("TIME TO GET NEIGHBORS TOOK: %f\n",
         elapsed_time(start, get_neighbors));
  size_t particle_count = (size_t)Nparticles;
  double *weights =
      (double *)checked_malloc_array(particle_count, sizeof(double));
  double *likelihood =
      (double *)checked_malloc_array(particle_count, sizeof(double));
  double *arrayX =
      (double *)checked_malloc_array(particle_count, sizeof(double));
  double *arrayY =
      (double *)checked_malloc_array(particle_count, sizeof(double));
  double *xj = (double *)checked_malloc_array(particle_count, sizeof(double));
  double *yj = (double *)checked_malloc_array(particle_count, sizeof(double));
  double *CDF = (double *)checked_malloc_array(particle_count, sizeof(double));
  double *u = (double *)checked_malloc_array(particle_count, sizeof(double));
  size_t ind_size;
  if (checked_mul_size((size_t)countOnes, particle_count, &ind_size) != 0) {
    fprintf(stderr, "Error: Particle index array is too large\n");
    free(disk);
    free(objxy);
    free(weights);
    free(likelihood);
    free(arrayX);
    free(arrayY);
    free(xj);
    free(yj);
    free(CDF);
    free(u);
    exit(EXIT_FAILURE);
  }
  int *ind = (int *)checked_malloc_array(ind_size, sizeof(int));
  if (!weights || !likelihood || !arrayX || !arrayY || !xj || !yj || !CDF ||
      !u || !ind) {
    fprintf(stderr, "Error: Memory allocation failed in particleFilter\n");
    free(disk);
    free(objxy);
    free(weights);
    free(likelihood);
    free(arrayX);
    free(arrayY);
    free(xj);
    free(yj);
    free(CDF);
    free(u);
    free(ind);
    exit(EXIT_FAILURE);
  }
#pragma omp parallel for shared(weights, Nparticles) private(x)
  for (x = 0; x < Nparticles; x++) { //phase id:0
    drace_read(&Nparticles, omp_get_thread_num(), 0, 331);
    drace_write(&weights[x], omp_get_thread_num(), 0, 331);
    weights[x] = 1 / ((double)(Nparticles)); //phase id:0
  } //phase id:0
  long long get_weights = get_time();
  printf("TIME TO GET WEIGHTSTOOK: %f\n",
         elapsed_time(get_neighbors, get_weights));
#pragma omp parallel for shared(arrayX, arrayY, xe, ye) private(x)
  for (x = 0; x < Nparticles; x++) { //phase id:1
    drace_read(&xe, omp_get_thread_num(), 1, 338);
    drace_write(&arrayX[x], omp_get_thread_num(), 1, 338);
    arrayX[x] = xe; //phase id:1
    drace_read(&ye, omp_get_thread_num(), 1, 339);
    drace_write(&arrayY[x], omp_get_thread_num(), 1, 339);
    arrayY[x] = ye; //phase id:1
  } //phase id:1
  int k;
  printf("TIME TO SET ARRAYS TOOK: %f\n",
         elapsed_time(get_weights, get_time()));
  int indX, indY;
  for (k = 1; k < Nfr; k++) {
    long long set_arrays = get_time();
#pragma omp parallel for shared(arrayX, arrayY, Nparticles, seed) private(x)
    for (x = 0; x < Nparticles; x++) { //phase id:2
      drace_read(&arrayX[x], omp_get_thread_num(), 2, 349);
      drace_write(&arrayX[x], omp_get_thread_num(), 2, 349);
      arrayX[x] += 1 + 5 * randn(seed, x); //phase id:2
      drace_read(&arrayY[x], omp_get_thread_num(), 2, 350);
      drace_write(&arrayY[x], omp_get_thread_num(), 2, 350);
      arrayY[x] += -2 + 2 * randn(seed, x); //phase id:2
    } //phase id:2
    long long error = get_time();
    printf("TIME TO SET ERROR TOOK: %f\n", elapsed_time(set_arrays, error));
#pragma omp parallel for shared(likelihood, I, arrayX, arrayY, objxy,          \
                                    ind) private(x, y, indX, indY)
    for (x = 0; x < Nparticles; x++) { //phase id:3
      for (y = 0; y < countOnes; y++) { //phase id:3
        drace_read(&arrayX[x], omp_get_thread_num(), 3, 358);
        drace_read(&objxy[y * 2 + 1], omp_get_thread_num(), 3, 358);
        indX = roundDouble(arrayX[x]) + objxy[y * 2 + 1]; //phase id:3
        drace_read(&arrayY[x], omp_get_thread_num(), 3, 359);
        drace_read(&objxy[y * 2], omp_get_thread_num(), 3, 359);
        indY = roundDouble(arrayY[x]) + objxy[y * 2]; //phase id:3
        drace_read(&k, omp_get_thread_num(), 3, 360);
        drace_read(&countOnes, omp_get_thread_num(), 3, 360);
        drace_write(&ind[x * countOnes + y], omp_get_thread_num(), 3, 360);
        ind[x * countOnes + y] = abs(indX * IszY * Nfr + indY * Nfr + k); //phase id:3
        drace_read(&ind[x * countOnes + y], omp_get_thread_num(), 3, 361);
        if (ind[x * countOnes + y] >= max_size) { //phase id:3
          drace_read(&countOnes, omp_get_thread_num(), 3, 362);
          drace_write(&ind[x * countOnes + y], omp_get_thread_num(), 3, 362);
          ind[x * countOnes + y] = 0; //phase id:3
        } //phase id:3
      } //phase id:3
      drace_write(&likelihood[x], omp_get_thread_num(), 3, 365);
      likelihood[x] = 0; //phase id:3
      for (y = 0; y < countOnes; y++) { //phase id:3
        drace_read(&ind[x * countOnes + y], omp_get_thread_num(), 3, 367);
        drace_read(&I[ind[x * countOnes + y]], omp_get_thread_num(), 3, 367);
        drace_read(&likelihood[x], omp_get_thread_num(), 3, 367);
        drace_write(&likelihood[x], omp_get_thread_num(), 3, 367);
        likelihood[x] += (pow((I[ind[x * countOnes + y]] - 100), 2) - //phase id:3
                          pow((I[ind[x * countOnes + y]] - 228), 2)) / //phase id:3
                         50.0; //phase id:3
      } //phase id:3
      drace_read(&likelihood[x], omp_get_thread_num(), 3, 371);
      drace_read(&countOnes, omp_get_thread_num(), 3, 371);
      drace_write(&likelihood[x], omp_get_thread_num(), 3, 371);
      likelihood[x] = likelihood[x] / ((double)countOnes); //phase id:3
    } //phase id:3
    long long likelihood_time = get_time();
    printf("TIME TO GET LIKELIHOODS TOOK: %f\n",
           elapsed_time(error, likelihood_time));
#pragma omp parallel for shared(Nparticles, weights, likelihood) private(x)
    for (x = 0; x < Nparticles; x++) { //phase id:4
      drace_read(&weights[x], omp_get_thread_num(), 4, 378);
      drace_read(&likelihood[x], omp_get_thread_num(), 4, 378);
      drace_write(&weights[x], omp_get_thread_num(), 4, 378);
      weights[x] = weights[x] * exp(likelihood[x]); //phase id:4
    } //phase id:4
    long long exponential = get_time();
    printf("TIME TO GET EXP TOOK: %f\n",
           elapsed_time(likelihood_time, exponential));
    double sumWeights = 0;
#pragma omp parallel for private(x)
    for (x = 0; x < Nparticles; x++) { //phase id:5
      drace_read(&weights[x], omp_get_thread_num(), 5, 386);
      drace_read(&sumWeights, omp_get_thread_num(), 5, 386);
      drace_write(&sumWeights, omp_get_thread_num(), 5, 386);
      sumWeights += weights[x]; //phase id:5
    } //phase id:5
    long long sum_time = get_time();
    printf("TIME TO SUM WEIGHTS TOOK: %f\n",
           elapsed_time(exponential, sum_time));
    int bad_sum =
        (sumWeights <= 0.0) || !isfinite(sumWeights) || (sumWeights > DBL_MAX);
#pragma omp parallel for shared(sumWeights, weights) private(x)
    for (x = 0; x < Nparticles; x++) { //phase id:6
      drace_read(&Nparticles, omp_get_thread_num(), 6, 395);
      drace_read(&weights[x], omp_get_thread_num(), 6, 395);
      drace_read(&sumWeights, omp_get_thread_num(), 6, 395);
      drace_write(&weights[x], omp_get_thread_num(), 6, 395);
      weights[x] = bad_sum ? 1 / ((double)Nparticles) : weights[x] / sumWeights; //phase id:6
    } //phase id:6
    long long normalize = get_time();
    printf("TIME TO NORMALIZE WEIGHTS TOOK: %f\n",
           elapsed_time(sum_time, normalize));
    xe = 0;
    ye = 0;
#pragma omp parallel for private(x) reduction(+ : xe, ye)
    for (x = 0; x < Nparticles; x++) { //phase id:7
      drace_read(&arrayX[x], omp_get_thread_num(), 7, 404);
      drace_read(&weights[x], omp_get_thread_num(), 7, 404);
      xe += arrayX[x] * weights[x]; //phase id:7
      drace_read(&arrayY[x], omp_get_thread_num(), 7, 405);
      drace_read(&weights[x], omp_get_thread_num(), 7, 405);
      ye += arrayY[x] * weights[x]; //phase id:7
    } //phase id:7
    long long move_time = get_time();
    printf("TIME TO MOVE OBJECT TOOK: %f\n",
           elapsed_time(normalize, move_time));
    printf("XE: %lf\n", xe);
    printf("YE: %lf\n", ye);
    double distance = sqrt(pow((double)(xe - (int)roundDouble(IszY / 2.0)), 2) +
                           pow((double)(ye - (int)roundDouble(IszX / 2.0)), 2));
    printf("%lf\n", distance);
    CDF[0] = weights[0];
    for (x = 1; x < Nparticles; x++) {
      CDF[x] = weights[x] + CDF[x - 1];
    }
    long long cum_sum = get_time();
    printf("TIME TO CALC CUM SUM TOOK: %f\n", elapsed_time(move_time, cum_sum));
    double u1 = (1 / ((double)(Nparticles))) * randu(seed, 0);
#pragma omp parallel for shared(u, u1, Nparticles) private(x)
    for (x = 0; x < Nparticles; x++) { //phase id:8
      drace_read(&u1, omp_get_thread_num(), 8, 424);
      drace_read(&Nparticles, omp_get_thread_num(), 8, 424);
      drace_write(&u[x], omp_get_thread_num(), 8, 424);
      u[x] = u1 + x / ((double)(Nparticles)); //phase id:8
    } //phase id:8
    long long u_time = get_time();
    printf("TIME TO CALC U TOOK: %f\n", elapsed_time(cum_sum, u_time));
    int j, i;
#pragma omp parallel for shared(CDF, Nparticles, xj, yj, u, arrayX,            \
                                    arrayY) private(i, j)
    for (j = 0; j < Nparticles; j++) { //phase id:9
      drace_read(&Nparticles, omp_get_thread_num(), 9, 432);
      drace_read(&u[j], omp_get_thread_num(), 9, 432);
      i = findIndex(CDF, Nparticles, u[j]); //phase id:9
      if (i == -1) { //phase id:9
        drace_read(&Nparticles, omp_get_thread_num(), 9, 434);
        i = Nparticles - 1; //phase id:9
      } //phase id:9
      drace_read(&arrayX[i], omp_get_thread_num(), 9, 436);
      drace_write(&xj[j], omp_get_thread_num(), 9, 436);
      xj[j] = arrayX[i]; //phase id:9
      drace_read(&arrayY[i], omp_get_thread_num(), 9, 437);
      drace_write(&yj[j], omp_get_thread_num(), 9, 437);
      yj[j] = arrayY[i]; //phase id:9
    } //phase id:9
    long long xyj_time = get_time();
    printf("TIME TO CALC NEW ARRAY X AND Y TOOK: %f\n",
           elapsed_time(u_time, xyj_time));
    for (x = 0; x < Nparticles; x++) {
      arrayX[x] = xj[x];
      arrayY[x] = yj[x];
      weights[x] = 1 / ((double)(Nparticles));
    }
    long long reset = get_time();
    printf("TIME TO RESET WEIGHTS TOOK: %f\n", elapsed_time(xyj_time, reset));
  }
  free(disk);
  free(objxy);
  free(weights);
  free(likelihood);
  free(xj);
  free(yj);
  free(arrayX);
  free(arrayY);
  free(CDF);
  free(u);
  free(ind);
}
int main(int argc, char *argv[]) {
  char *usage = "openmp.out -x <dimX> -y <dimY> -z <Nfr> -np <Nparticles>";
  if (argc != 9) {
    printf("%s\n", usage);
    return 0;
  }
  if (strcmp(argv[1], "-x") || strcmp(argv[3], "-y") || strcmp(argv[5], "-z") ||
      strcmp(argv[7], "-np")) {
    printf("%s\n", usage);
    return 0;
  }
  int IszX, IszY, Nfr, Nparticles;
  if (sscanf(argv[2], "%d", &IszX) == EOF) {
    printf("ERROR: dimX input is incorrect");
    return 0;
  }
  if (IszX <= 0) {
    printf("dimX must be > 0\n");
    return 0;
  }
  if (sscanf(argv[4], "%d", &IszY) == EOF) {
    printf("ERROR: dimY input is incorrect");
    return 0;
  }
  if (IszY <= 0) {
    printf("dimY must be > 0\n");
    return 0;
  }
  if (sscanf(argv[6], "%d", &Nfr) == EOF) {
    printf("ERROR: Number of frames input is incorrect");
    return 0;
  }
  if (Nfr <= 0) {
    printf("number of frames must be > 0\n");
    return 0;
  }
  if (sscanf(argv[8], "%d", &Nparticles) == EOF) {
    printf("ERROR: Number of particles input is incorrect");
    return 0;
  }
  if (Nparticles <= 0) {
    printf("Number of particles must be > 0\n");
    return 0;
  }
  size_t particle_count = (size_t)Nparticles;
  if (particle_count > SIZE_MAX / sizeof(int)) {
    fprintf(stderr, "Error: Number of particles is too large\n");
    return 1;
  }
  int *seed = (int *)malloc(sizeof(int) * particle_count);
  if (seed == NULL) {
    fprintf(stderr, "Error: Memory allocation failed for particle seeds\n");
    return 1;
  }
  int i;
  for (i = 0; i < Nparticles; i++) {
    seed[i] = i + 1;
  }
  size_t total_size = (size_t)IszX;
  if ((size_t)IszY > SIZE_MAX / total_size) {
    fprintf(stderr, "Error: Video sequence is too large\n");
    free(seed);
    return 1;
  }
  total_size *= (size_t)IszY;
  if ((size_t)Nfr > SIZE_MAX / total_size) {
    fprintf(stderr, "Error: Video sequence is too large\n");
    free(seed);
    return 1;
  }
  total_size *= (size_t)Nfr;
  if (total_size > (size_t)INT_MAX || total_size > SIZE_MAX / sizeof(int)) {
    fprintf(stderr, "Error: Video sequence is too large\n");
    free(seed);
    return 1;
  }
  int *I = (int *)calloc(total_size, sizeof(int));
  if (I == NULL) {
    fprintf(stderr, "Error: Memory allocation failed for video matrix\n");
    free(seed);
    return 1;
  }
  long long start = get_time();
  videoSequence(I, IszX, IszY, Nfr, seed);
  long long endVideoSequence = get_time();
  printf("VIDEO SEQUENCE TOOK %f\n", elapsed_time(start, endVideoSequence));
  particleFilter(I, IszX, IszY, Nfr, seed, Nparticles);
  long long endParticleFilter = get_time();
  printf("PARTICLE FILTER TOOK %f\n",
         elapsed_time(endVideoSequence, endParticleFilter));
  printf("ENTIRE PROGRAM TOOK %f\n", elapsed_time(start, endParticleFilter));
  free(seed);
  free(I);
  return 0;
}
