#define DOUBLE
#include "drace_c.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#ifndef __COMDTYPES_H_
#define __COMDTYPES_H_
#include <stdio.h>
#ifndef __MYTYPE_H_
#define __MYTYPE_H_
#ifdef SINGLE
typedef float real_t;
#define FMT1 "%g"
#define EMT1 "%e"
#else
typedef double real_t;
#define FMT1 "%lg"
#define EMT1 "%le"
#endif
typedef real_t real3[3];
static void zeroReal3(real3 a) {
  a[0] = 0.0;
  a[1] = 0.0;
  a[2] = 0.0;
}
#define screenOut stdout
#endif
#ifndef __HALO_EXCHANGE_
#define __HALO_EXCHANGE_
struct AtomsSt;
struct LinkCellSt;
struct DomainSt;
typedef struct HaloExchangeSt {
  int nbrRank[6];
  int bufCapacity;
  int (*loadBuffer)(void *parms, void *data, int face, char *buf);
  void (*unloadBuffer)(void *parms, void *data, int face, int bufSize,
                       char *buf);
  void (*destroy)(void *parms);
  void *parms;
} HaloExchange;
HaloExchange *initAtomHaloExchange(struct DomainSt *domain,
                                   struct LinkCellSt *boxes);
HaloExchange *initForceHaloExchange(struct DomainSt *domain,
                                    struct LinkCellSt *boxes);
void destroyHaloExchange(HaloExchange **haloExchange);
void haloExchange(HaloExchange *haloExchange, void *data);
void sortAtomsInCell(struct AtomsSt *atoms, struct LinkCellSt *boxes, int iBox);
#endif
#ifndef __LINK_CELLS_H_
#define __LINK_CELLS_H_
#define MAXATOMS 64
struct DomainSt;
struct AtomsSt;
typedef struct LinkCellSt {
  int gridSize[3];
  int nLocalBoxes;
  int nHaloBoxes;
  int nTotalBoxes;
  real3 localMin;
  real3 localMax;
  real3 boxSize;
  real3 invBoxSize;
  int *nAtoms;
  int **nbrBoxes;
} LinkCell;
LinkCell *initLinkCells(const struct DomainSt *domain, real_t cutoff);
void destroyLinkCells(LinkCell **boxes);
int getNeighborBoxes(LinkCell *boxes, int iBox, int *nbrBoxes);
void putAtomInBox(LinkCell *boxes, struct AtomsSt *atoms, const int gid,
                  const int iType, const real_t x, const real_t y,
                  const real_t z, const real_t px, const real_t py,
                  const real_t pz);
int getBoxFromTuple(LinkCell *boxes, int x, int y, int z);
void moveAtom(LinkCell *boxes, struct AtomsSt *atoms, int iId, int iBox,
              int jBox);
void updateLinkCells(LinkCell *boxes, struct AtomsSt *atoms);
int maxOccupancy(LinkCell *boxes);
#endif
#ifndef _GEOMETRY_H_
#define _GEOMETRY_H_
typedef struct DomainSt {
  int procGrid[3];
  int procCoord[3];
  real3 globalMin;
  real3 globalMax;
  real3 globalExtent;
  real3 localMin;
  real3 localMax;
  real3 localExtent;
} Domain;
struct DomainSt *initDecomposition(int xproc, int yproc, int zproc,
                                   real3 globalExtent);
int processorNum(Domain *domain, int dix, int diy, int dik);
#endif
#ifndef __INIT_ATOMS_H
#define __INIT_ATOMS_H
struct SimFlatSt;
struct LinkCellSt;
typedef struct AtomsSt {
  int nLocal;
  int nGlobal;
  int *gid;
  int *iSpecies;
  real3 *r;
  real3 *p;
  real3 *f;
  real_t *U;
} Atoms;
Atoms *initAtoms(struct LinkCellSt *boxes);
void destroyAtoms(struct AtomsSt *atoms);
void createFccLattice(int nx, int ny, int nz, real_t lat, struct SimFlatSt *s);
void setVcm(struct SimFlatSt *s, real_t vcm[3]);
void setTemperature(struct SimFlatSt *s, real_t temperature);
void randomDisplacements(struct SimFlatSt *s, real_t delta);
#endif
struct SimFlatSt;
typedef struct BasePotentialSt {
  real_t cutoff;
  real_t mass;
  real_t lat;
  char latticeType[8];
  char name[3];
  int atomicNo;
  int (*force)(struct SimFlatSt *s);
  void (*print)(FILE *file, struct BasePotentialSt *pot);
  void (*destroy)(struct BasePotentialSt **pot);
} BasePotential;
typedef struct SpeciesDataSt {
  char name[3];
  int atomicNo;
  real_t mass;
} SpeciesData;
typedef struct ValidateSt {
  double eTot0;
  int nAtoms0;
} Validate;
typedef struct SimFlatSt {
  int nSteps;
  int printRate;
  double dt;
  Domain *domain;
  LinkCell *boxes;
  Atoms *atoms;
  SpeciesData *species;
  real_t ePotential;
  real_t eKinetic;
  BasePotential *pot;
  HaloExchange *atomExchange;
} SimFlat;
#endif
#ifndef __EAM_H
#define __EAM_H
struct BasePotentialSt;
struct LinkCellSt;
typedef struct ForceExchangeDataSt {
  real_t *dfEmbed;
  struct LinkCellSt *boxes;
} ForceExchangeData;
struct BasePotentialSt *initEamPot(const char *dir, const char *file,
                                   const char *type);
#endif
#ifndef _LJTYPES_H_
#define _LJTYPES_H_
struct BasePotentialSt;
struct BasePotentialSt *initLjPot(void);
#endif
#ifndef _MEMUTILS_H_
#define _MEMUTILS_H_
#include <stdlib.h>
#define freeMe(s, element)                                                     \
  {                                                                            \
    if (s->element)                                                            \
      comdFree(s->element);                                                    \
    s->element = NULL;                                                         \
  }
static void *comdMalloc(size_t iSize) { return malloc(iSize); }
static void *comdCalloc(size_t num, size_t iSize) { return calloc(num, iSize); }
static void *comdRealloc(void *ptr, size_t iSize) {
  return realloc(ptr, iSize);
}
static void comdFree(void *ptr) { free(ptr); }
#endif
#ifndef __YAML_OUTPUT_H
#define __YAML_OUTPUT_H
#include <stdio.h>
extern FILE *yamlFile;
void yamlBegin(void);
void yamlEnd(void);
void yamlAppInfo(FILE *file);
void printSeparator(FILE *file);
#endif
#ifndef _PARALLEL_H_
#define _PARALLEL_H_
typedef struct RankReduceDataSt {
  double val;
  int rank;
} RankReduceData;
int getNRanks(void);
int getMyRank(void);
int printRank(void);
void timestampBarrier(const char *msg);
void initParallel(int *argc, char ***argv);
void destroyParallel(void);
void barrierParallel(void);
int sendReceiveParallel(void *sendBuf, int sendLen, int dest, void *recvBuf,
                        int recvLen, int source);
void addIntParallel(int *sendBuf, int *recvBuf, int count);
void addRealParallel(real_t *sendBuf, real_t *recvBuf, int count);
void addDoubleParallel(double *sendBuf, double *recvBuf, int count);
void maxIntParallel(int *sendBuf, int *recvBuf, int count);
void minRankDoubleParallel(RankReduceData *sendBuf, RankReduceData *recvBuf,
                           int count);
void maxRankDoubleParallel(RankReduceData *sendBuf, RankReduceData *recvBuf,
                           int count);
void bcastParallel(void *buf, int len, int root);
int builtWithMpi(void);
#endif
#ifndef __PERFORMANCE_TIMERS_H_
#define __PERFORMANCE_TIMERS_H_
#include <stdio.h>
enum TimerHandle {
  totalTimer,
  loopTimer,
  timestepTimer,
  positionTimer,
  velocityTimer,
  redistributeTimer,
  atomHaloTimer,
  computeForceTimer,
  eamHaloTimer,
  commHaloTimer,
  commReduceTimer,
  numberOfTimers
};
#ifndef NTIMING
#define startTimer(handle)                                                     \
  do {                                                                         \
    profileStart(handle);                                                      \
  } while (0)
#define stopTimer(handle)                                                      \
  do {                                                                         \
    profileStop(handle);                                                       \
  } while (0)
#else
#define startTimer(handle)
#define stopTimer(handle)
#endif
void profileStart(const enum TimerHandle handle);
void profileStop(const enum TimerHandle handle);
double getElapsedTime(const enum TimerHandle handle);
void printPerformanceResults(int nGlobalAtoms, int printRate);
void printPerformanceResultsYaml(FILE *file);
#endif
#ifndef MYCOMMAND_H
#define MYCOMMAND_H
#include <stdio.h>
typedef struct CommandSt {
  char potDir[1024];
  char potName[1024];
  char potType[1024];
  int doeam;
  int nx;
  int ny;
  int nz;
  int xproc;
  int yproc;
  int zproc;
  int nSteps;
  int printRate;
  double dt;
  double lat;
  double temperature;
  double initialDelta;
} Command;
Command parseCommandLine(int argc, char **argv);
void printCmdYaml(FILE *file, Command *cmd);
#endif
#ifndef __LEAPFROG_H
#define __LEAPFROG_H
double timestep(SimFlat *s, int n, real_t dt);
void computeForce(SimFlat *s);
void kineticEnergy(SimFlat *s);
void redistributeAtoms(struct SimFlatSt *sim);
#endif
#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_
#define amuInKilograms 1.660538921e-27
#define fsInSeconds 1.0e-15
#define AngsInMeters 1.0e-10
#define eVInJoules 1.602176565e-19
static const double amuToInternalMass =
    amuInKilograms * AngsInMeters * AngsInMeters /
    (fsInSeconds * fsInSeconds * eVInJoules);
static const double kB_eV = 8.6173324e-5;
static const double hartreeToEv = 27.21138505;
static const double bohrToAngs = 0.52917721092;
#endif
#define REDIRECT_OUTPUT 0
#define MIN(A, B) ((A) < (B) ? (A) : (B))
static SimFlat *initSimulation(Command cmd);
static void destroySimulation(SimFlat **ps);
static void initSubsystems(void);
static void finalizeSubsystems(void);
static BasePotential *initPotential(int doeam, const char *potDir,
                                    const char *potName, const char *potType);
static SpeciesData *initSpecies(BasePotential *pot);
static Validate *initValidate(SimFlat *s);
static void validateResult(const Validate *val, SimFlat *sim);
static void sumAtoms(SimFlat *s);
static void printThings(SimFlat *s, int iStep, double elapsedTime);
static void printSimulationDataYaml(FILE *file, SimFlat *s);
static void sanityChecks(Command cmd, double cutoff, double latticeConst,
                         char latticeType[8]);
int main(int argc, char **argv) {
  initParallel(&argc, &argv);
  profileStart(totalTimer);
  initSubsystems();
  timestampBarrier("Starting Initialization\n");
  yamlAppInfo(yamlFile);
  yamlAppInfo(screenOut);
  Command cmd = parseCommandLine(argc, argv);
  printCmdYaml(yamlFile, &cmd);
  printCmdYaml(screenOut, &cmd);
  SimFlat *sim = initSimulation(cmd);
  printSimulationDataYaml(yamlFile, sim);
  printSimulationDataYaml(screenOut, sim);
  Validate *validate = initValidate(sim);
  timestampBarrier("Initialization Finished\n");
  timestampBarrier("Starting simulation\n");
  const int nSteps = sim->nSteps;
  const int printRate = sim->printRate;
  int iStep = 0;
  profileStart(loopTimer);
  for (; iStep < nSteps;) {
    startTimer(commReduceTimer);
    sumAtoms(sim);
    stopTimer(commReduceTimer);
    printThings(sim, iStep, getElapsedTime(timestepTimer));
    startTimer(timestepTimer);
    timestep(sim, printRate, sim->dt);
    stopTimer(timestepTimer);
    iStep += printRate;
  }
  profileStop(loopTimer);
  sumAtoms(sim);
  printThings(sim, iStep, getElapsedTime(timestepTimer));
  timestampBarrier("Ending simulation\n");
  validateResult(validate, sim);
  profileStop(totalTimer);
  printPerformanceResults(sim->atoms->nGlobal, sim->printRate);
  printPerformanceResultsYaml(yamlFile);
  destroySimulation(&sim);
  comdFree(validate);
  finalizeSubsystems();
  timestampBarrier("CoMD Ending\n");
  destroyParallel();
  return 0;
}
SimFlat *initSimulation(Command cmd) {
  SimFlat *sim = comdMalloc(sizeof(SimFlat));
  sim->nSteps = cmd.nSteps;
  sim->printRate = cmd.printRate;
  sim->dt = cmd.dt;
  sim->domain = NULL;
  sim->boxes = NULL;
  sim->atoms = NULL;
  sim->ePotential = 0.0;
  sim->eKinetic = 0.0;
  sim->atomExchange = NULL;
  sim->pot = initPotential(cmd.doeam, cmd.potDir, cmd.potName, cmd.potType);
  real_t latticeConstant = cmd.lat;
  if (cmd.lat < 0.0) {
    latticeConstant = sim->pot->lat;
  }
  sanityChecks(cmd, sim->pot->cutoff, latticeConstant, sim->pot->latticeType);
  sim->species = initSpecies(sim->pot);
  real3 globalExtent;
  globalExtent[0] = cmd.nx * latticeConstant;
  globalExtent[1] = cmd.ny * latticeConstant;
  globalExtent[2] = cmd.nz * latticeConstant;
  sim->domain =
      initDecomposition(cmd.xproc, cmd.yproc, cmd.zproc, globalExtent);
  sim->boxes = initLinkCells(sim->domain, sim->pot->cutoff);
  sim->atoms = initAtoms(sim->boxes);
  createFccLattice(cmd.nx, cmd.ny, cmd.nz, latticeConstant, sim);
  setTemperature(sim, cmd.temperature);
  randomDisplacements(sim, cmd.initialDelta);
  sim->atomExchange = initAtomHaloExchange(sim->domain, sim->boxes);
  startTimer(redistributeTimer);
  redistributeAtoms(sim);
  stopTimer(redistributeTimer);
  startTimer(computeForceTimer);
  computeForce(sim);
  stopTimer(computeForceTimer);
  kineticEnergy(sim);
  return sim;
}
void destroySimulation(SimFlat **ps) {
  if (!ps) {
    return;
  }
  SimFlat *s = *ps;
  if (!s) {
    return;
  }
  BasePotential *pot = s->pot;
  if (pot) {
    pot->destroy(&pot);
  }
  destroyLinkCells(&(s->boxes));
  destroyAtoms(s->atoms);
  destroyHaloExchange(&(s->atomExchange));
  comdFree(s->species);
  comdFree(s->domain);
  comdFree(s);
  *ps = NULL;
  return;
}
void initSubsystems(void) {
#if REDIRECT_OUTPUT
  freopen("testOut.txt", "w", screenOut);
#endif
  yamlBegin();
}
void finalizeSubsystems(void) {
#if REDIRECT_OUTPUT
  fclose(screenOut);
#endif
  yamlEnd();
}
BasePotential *initPotential(int doeam, const char *potDir, const char *potName,
                             const char *potType) {
  BasePotential *pot = NULL;
  if (doeam) {
    pot = initEamPot(potDir, potName, potType);
  } else {
    pot = initLjPot();
  }
  assert(pot);
  return pot;
}
SpeciesData *initSpecies(BasePotential *pot) {
  SpeciesData *species = comdMalloc(sizeof(SpeciesData));
  strcpy(species->name, pot->name);
  species->atomicNo = pot->atomicNo;
  species->mass = pot->mass;
  return species;
}
Validate *initValidate(SimFlat *sim) {
  sumAtoms(sim);
  Validate *val = comdMalloc(sizeof(Validate));
  val->eTot0 = (sim->ePotential + sim->eKinetic) / sim->atoms->nGlobal;
  val->nAtoms0 = sim->atoms->nGlobal;
  if (printRank()) {
    fprintf(screenOut, "\n");
    printSeparator(screenOut);
    fprintf(screenOut, "Initial energy : %14.12f, atom count : %d \n",
            val->eTot0, val->nAtoms0);
    fprintf(screenOut, "\n");
  }
  return val;
}
void validateResult(const Validate *val, SimFlat *sim) {
  if (printRank()) {
    real_t eFinal = (sim->ePotential + sim->eKinetic) / sim->atoms->nGlobal;
    int nAtomsDelta = (sim->atoms->nGlobal - val->nAtoms0);
    fprintf(screenOut, "\n");
    fprintf(screenOut, "\n");
    fprintf(screenOut, "Simulation Validation:\n");
    fprintf(screenOut, "  Initial energy  : %14.12f\n", val->eTot0);
    fprintf(screenOut, "  Final energy    : %14.12f\n", eFinal);
    fprintf(screenOut, "  eFinal/eInitial : %f\n", eFinal / val->eTot0);
    if (nAtomsDelta == 0) {
      fprintf(screenOut, "  Final atom count : %d, no atoms lost\n",
              sim->atoms->nGlobal);
    } else {
      fprintf(screenOut, "#############################\n");
      fprintf(screenOut, "# WARNING: %6d atoms lost #\n", nAtomsDelta);
      fprintf(screenOut, "#############################\n");
    }
  }
}
void sumAtoms(SimFlat *s) {
  s->atoms->nLocal = 0;
  for (int i = 0; i < s->boxes->nLocalBoxes; i++) {
    s->atoms->nLocal += s->boxes->nAtoms[i];
  }
  startTimer(commReduceTimer);
  addIntParallel(&s->atoms->nLocal, &s->atoms->nGlobal, 1);
  stopTimer(commReduceTimer);
}
void printThings(SimFlat *s, int iStep, double elapsedTime) {
  static int iStepPrev = -1;
  static int firstCall = 1;
  int nEval = iStep - iStepPrev;
  iStepPrev = iStep;
  if (!printRank()) {
    return;
  }
  if (firstCall) {
    firstCall = 0;
    fprintf(screenOut,
            "#                                                                 "
            "                        Performance\n"
            "#  Loop   Time(fs)       Total Energy   Potential Energy     "
            "Kinetic Energy  Temperature   (us/atom)     # Atoms\n");
    fflush(screenOut);
  }
  real_t time = iStep * s->dt;
  real_t eTotal = (s->ePotential + s->eKinetic) / s->atoms->nGlobal;
  real_t eK = s->eKinetic / s->atoms->nGlobal;
  real_t eU = s->ePotential / s->atoms->nGlobal;
  real_t Temp = (s->eKinetic / s->atoms->nGlobal) / (kB_eV * 1.5);
  double timePerAtom = 1.0e6 * elapsedTime / (double)(nEval * s->atoms->nLocal);
  fprintf(screenOut, " %6d %10.2f %18.12f %18.12f %18.12f %12.4f %10.4f %12d\n",
          iStep, time, eTotal, eU, eK, Temp, timePerAtom, s->atoms->nGlobal);
}
void printSimulationDataYaml(FILE *file, SimFlat *s) {
  int maxOcc = maxOccupancy(s->boxes);
  if (!printRank()) {
    return;
  }
  fprintf(file, "Simulation data: \n");
  fprintf(file, "  Total atoms        : %d\n", s->atoms->nGlobal);
  fprintf(file, "  Min global bounds  : [ %14.10f, %14.10f, %14.10f ]\n",
          s->domain->globalMin[0], s->domain->globalMin[1],
          s->domain->globalMin[2]);
  fprintf(file, "  Max global bounds  : [ %14.10f, %14.10f, %14.10f ]\n",
          s->domain->globalMax[0], s->domain->globalMax[1],
          s->domain->globalMax[2]);
  printSeparator(file);
  fprintf(file, "Decomposition data: \n");
  fprintf(file, "  Processors         : %6d,%6d,%6d\n", s->domain->procGrid[0],
          s->domain->procGrid[1], s->domain->procGrid[2]);
  fprintf(file, "  Local boxes        : %6d,%6d,%6d = %8d\n",
          s->boxes->gridSize[0], s->boxes->gridSize[1], s->boxes->gridSize[2],
          s->boxes->gridSize[0] * s->boxes->gridSize[1] *
              s->boxes->gridSize[2]);
  fprintf(file, "  Box size           : [ %14.10f, %14.10f, %14.10f ]\n",
          s->boxes->boxSize[0], s->boxes->boxSize[1], s->boxes->boxSize[2]);
  fprintf(file, "  Box factor         : [ %14.10f, %14.10f, %14.10f ] \n",
          s->boxes->boxSize[0] / s->pot->cutoff,
          s->boxes->boxSize[1] / s->pot->cutoff,
          s->boxes->boxSize[2] / s->pot->cutoff);
  fprintf(file, "  Max Link Cell Occupancy: %d of %d\n", maxOcc, MAXATOMS);
  printSeparator(file);
  fprintf(file, "Potential data: \n");
  s->pot->print(file, s->pot);
  fflush(file);
}
void sanityChecks(Command cmd, double cutoff, double latticeConst,
                  char latticeType[8]) {
  int failCode = 0;
  int nProcs = cmd.xproc * cmd.yproc * cmd.zproc;
  if (nProcs != getNRanks()) {
    failCode |= 1;
    if (printRank()) {
      fprintf(screenOut,
              "\nNumber of MPI ranks must match xproc * yproc * zproc\n");
    }
  }
  double minx = 2 * cutoff * cmd.xproc;
  double miny = 2 * cutoff * cmd.yproc;
  double minz = 2 * cutoff * cmd.zproc;
  double sizex = cmd.nx * latticeConst;
  double sizey = cmd.ny * latticeConst;
  double sizez = cmd.nz * latticeConst;
  if (sizex < minx || sizey < miny || sizez < minz) {
    failCode |= 2;
    if (printRank()) {
      fprintf(screenOut,
              "\nSimulation too small.\n"
              "  Increase the number of unit cells to make the simulation\n"
              "  at least (%3.2f, %3.2f. %3.2f) Ansgstroms in size\n",
              minx, miny, minz);
    }
  }
  if (strcasecmp(latticeType, "FCC") != 0) {
    failCode |= 4;
    if (printRank()) {
      fprintf(screenOut,
              "\nOnly FCC Lattice type supported, not %s. Fatal Error.\n",
              latticeType);
    }
  }
  int checkCode = failCode;
  bcastParallel(&checkCode, sizeof(int), 0);
  assert(checkCode == failCode);
  if (failCode != 0) {
    exit(failCode);
  }
}
#ifndef CMDLINEPARSER_H_
#define CMDLINEPARSER_H_
int addArg(const char *longOption, const char shortOption, int has_arg,
           const char type, void *dataPtr, int dataSize, const char *help);
void processArgs(int argc, char **argv);
void printArgs(void);
void freeArgs(void);
#endif
#include <getopt.h>
#include <stdio.h>
#include <string.h>
#define nextOption(o) ((MyOption *)o->next)
typedef struct MyOptionSt {
  char *help;
  char *longArg;
  unsigned char shortArg[2];
  int argFlag;
  char type;
  int sz;
  void *ptr;
  void *next;
} MyOption;
static int longest = 1;
static MyOption *myargs = NULL;
static char *dupString(const char *s) {
  char *d;
  if (!s) {
    s = "";
  }
  d = (char *)comdCalloc((strlen(s) + 1), sizeof(char));
  strcpy(d, s);
  return d;
}
static MyOption *myOptionAlloc(const char *longOption, const char shortOption,
                               int has_arg, const char type, void *dataPtr,
                               int dataSize, const char *help) {
  static int iBase = 129;
  MyOption *o = (MyOption *)comdCalloc(1, sizeof(MyOption));
  o->help = dupString(help);
  o->longArg = dupString(longOption);
  if (shortOption) {
    o->shortArg[0] = (unsigned char)shortOption;
  } else {
    o->shortArg[0] = iBase;
    iBase++;
  }
  o->argFlag = has_arg;
  o->type = type;
  o->ptr = dataPtr;
  o->sz = dataSize;
  if (longOption) {
    longest = (longest > strlen(longOption) ? longest : strlen(longOption));
  }
  return o;
}
static MyOption *myOptionFree(MyOption *o) {
  MyOption *r;
  if (!o) {
    return NULL;
  }
  r = nextOption(o);
  if (o->longArg) {
    free(o->longArg);
  }
  if (o->help) {
    free(o->help);
  }
  free(o);
  return r;
}
static MyOption *lastOption(MyOption *o) {
  if (!o) {
    return o;
  }
  while (nextOption(o)) {
    o = nextOption(o);
  }
  return o;
}
static MyOption *findOption(MyOption *o, unsigned char shortArg) {
  while (o) {
    if (o->shortArg[0] == shortArg) {
      return o;
    }
    o = nextOption(o);
  }
  return o;
}
int addArg(const char *longOption, const char shortOption, int has_arg,
           const char type, void *dataPtr, int dataSize, const char *help) {
  MyOption *o;
  MyOption *p;
  o = myOptionAlloc(longOption, shortOption, has_arg, type, dataPtr, dataSize,
                    help);
  if (!o) {
    return 1;
  }
  if (!myargs) {
    myargs = o;
  } else {
    p = lastOption(myargs);
    p->next = (void *)o;
  }
  return 0;
}
void freeArgs() {
  while (myargs) {
    myargs = myOptionFree(myargs);
  }
  return;
}
void printArgs() {
  MyOption *o = myargs;
  char s[4096];
  unsigned char *shortArg;
  fprintf(screenOut, "\n"
                     "  Arguments are: \n");
  sprintf(s, "   --%%-%ds", longest);
  while (o) {
    if (o->shortArg[0] < 0xFF) {
      shortArg = o->shortArg;
    } else {
      shortArg = (unsigned char *)"---";
    }
    fprintf(screenOut, s, o->longArg);
    fprintf(screenOut, " -%c  arg=%1d type=%c  %s\n", shortArg[0], o->argFlag,
            o->type, o->help);
    o = nextOption(o);
  }
  fprintf(screenOut, "\n\n");
  return;
}
void processArgs(int argc, char **argv) {
  MyOption *o;
  int n = 0;
  int i;
  struct option *opts;
  char *sArgs;
  int c;
  if (!myargs) {
    return;
  }
  o = myargs;
  while (o) {
    n++, o = nextOption(o);
  }
  o = myargs;
  sArgs = (char *)comdCalloc(2 * (n + 2), sizeof(char));
  opts = (struct option *)comdCalloc(n, sizeof(struct option));
  for (i = 0; i < n; i++) {
    opts[i].name = o->longArg;
    opts[i].has_arg = o->argFlag;
    opts[i].flag = 0;
    opts[i].val = o->shortArg[0];
    strcat(sArgs, (char *)o->shortArg);
    if (o->argFlag) {
      strcat(sArgs, ":");
    }
    o = nextOption(o);
  }
  while (1) {
    int option_index = 0;
    c = getopt_long(argc, argv, sArgs, opts, &option_index);
    if (c == -1) {
      break;
    }
    o = findOption(myargs, c);
    if (!o) {
      fprintf(screenOut,
              "\n\n"
              "    invalid switch : -%c in getopt()\n"
              "\n\n",
              c);
      break;
    }
    if (!o->argFlag) {
      int *i = (int *)o->ptr;
      *i = 1;
    } else {
      switch (o->type) {
      case 'i':
        sscanf(optarg, "%d", (int *)o->ptr);
        break;
      case 'f':
        sscanf(optarg, "%f", (float *)o->ptr);
        break;
      case 'd':
        sscanf(optarg, "%lf", (double *)o->ptr);
        break;
      case 's':
        strncpy((char *)o->ptr, (char *)optarg, o->sz);
        ((char *)o->ptr)[o->sz - 1] = '\0';
        break;
      case 'c':
        sscanf(optarg, "%c", (char *)o->ptr);
        break;
      default:
        fprintf(screenOut,
                "\n\n"
                "    invalid type : %c in getopt()\n"
                "    valid values are 'e', 'z'. 'i','d','f','s', and 'c'\n"
                "\n\n",
                c);
      }
    }
  }
  free(opts);
  free(sArgs);
  return;
}
#include <assert.h>
Domain *initDecomposition(int xproc, int yproc, int zproc, real3 globalExtent) {
  assert(xproc * yproc * zproc == getNRanks());
  Domain *dd = comdMalloc(sizeof(Domain));
  dd->procGrid[0] = xproc;
  dd->procGrid[1] = yproc;
  dd->procGrid[2] = zproc;
  int myRank = getMyRank();
  dd->procCoord[0] = myRank % dd->procGrid[0];
  myRank /= dd->procGrid[0];
  dd->procCoord[1] = myRank % dd->procGrid[1];
  dd->procCoord[2] = myRank / dd->procGrid[1];
  for (int i = 0; i < 3; i++) {
    dd->globalMin[i] = 0;
    dd->globalMax[i] = globalExtent[i];
    dd->globalExtent[i] = dd->globalMax[i] - dd->globalMin[i];
  }
  for (int i = 0; i < 3; i++) {
    dd->localExtent[i] = dd->globalExtent[i] / dd->procGrid[i];
    dd->localMin[i] = dd->globalMin[i] + dd->procCoord[i] * dd->localExtent[i];
    dd->localMax[i] =
        dd->globalMin[i] + (dd->procCoord[i] + 1) * dd->localExtent[i];
  }
  return dd;
}
int processorNum(Domain *domain, int dix, int diy, int diz) {
  const int *procCoord = domain->procCoord;
  const int *procGrid = domain->procGrid;
  int ix = (procCoord[0] + dix + procGrid[0]) % procGrid[0];
  int iy = (procCoord[1] + diy + procGrid[1]) % procGrid[1];
  int iz = (procCoord[2] + diz + procGrid[2]) % procGrid[2];
  return ix + procGrid[0] * (iy + procGrid[1] * iz);
}
#include <assert.h>
#include <math.h>
#include <omp.h>
#include <stdlib.h>
#include <string.h>
#define MAX(A, B) ((A) > (B) ? (A) : (B))
typedef struct InterpolationObjectSt {
  int n;
  real_t x0;
  real_t invDx;
  real_t *values;
} InterpolationObject;
typedef struct EamPotentialSt {
  real_t cutoff;
  real_t mass;
  real_t lat;
  char latticeType[8];
  char name[3];
  int atomicNo;
  int (*force)(SimFlat *s);
  void (*print)(FILE *file, BasePotential *pot);
  void (*destroy)(BasePotential **pot);
  InterpolationObject *phi;
  InterpolationObject *rho;
  InterpolationObject *f;
  real_t *rhobar;
  real_t *dfEmbed;
  HaloExchange *forceExchange;
  ForceExchangeData *forceExchangeData;
} EamPotential;
static int eamForce(SimFlat *s);
static void eamPrint(FILE *file, BasePotential *pot);
static void eamDestroy(BasePotential **pot);
static void eamBcastPotential(EamPotential *pot);
static InterpolationObject *initInterpolationObject(int n, real_t x0, real_t dx,
                                                    real_t *data);
static void destroyInterpolationObject(InterpolationObject **table);
static void interpolate(InterpolationObject *table, real_t r, real_t *f,
                        real_t *df);
static void bcastInterpolationObject(InterpolationObject **table);
static void printTableData(InterpolationObject *table, const char *fileName);
static void eamReadSetfl(EamPotential *pot, const char *dir,
                         const char *potName);
static void eamReadFuncfl(EamPotential *pot, const char *dir,
                          const char *potName);
static void fileNotFound(const char *callSite, const char *filename);
static void notAlloyReady(const char *callSite);
static void typeNotSupported(const char *callSite, const char *type);
BasePotential *initEamPot(const char *dir, const char *file, const char *type) {
  EamPotential *pot = comdMalloc(sizeof(EamPotential));
  assert(pot);
  pot->force = eamForce;
  pot->print = eamPrint;
  pot->destroy = eamDestroy;
  pot->phi = NULL;
  pot->rho = NULL;
  pot->f = NULL;
  pot->dfEmbed = NULL;
  pot->rhobar = NULL;
  pot->forceExchange = NULL;
  if (getMyRank() == 0) {
    if (strcmp(type, "setfl") == 0) {
      eamReadSetfl(pot, dir, file);
    } else if (strcmp(type, "funcfl") == 0) {
      eamReadFuncfl(pot, dir, file);
    } else {
      typeNotSupported("initEamPot", type);
    }
  }
  eamBcastPotential(pot);
  return (BasePotential *)pot;
}
int eamForce(SimFlat *s) {
  EamPotential *pot = (EamPotential *)s->pot;
  assert(pot);
  if (pot->forceExchange == NULL) {
    int maxTotalAtoms = MAXATOMS * s->boxes->nTotalBoxes;
    pot->dfEmbed = comdMalloc(maxTotalAtoms * sizeof(real_t));
    pot->rhobar = comdMalloc(maxTotalAtoms * sizeof(real_t));
    pot->forceExchange = initForceHaloExchange(s->domain, s->boxes);
    pot->forceExchangeData = comdMalloc(sizeof(ForceExchangeData));
    pot->forceExchangeData->dfEmbed = pot->dfEmbed;
    pot->forceExchangeData->boxes = s->boxes;
  }
  real_t rCut2 = pot->cutoff * pot->cutoff;
  real_t etot = 0.;
  int fsize = s->boxes->nTotalBoxes * MAXATOMS;
#pragma omp parallel for
  for (int ii = 0; ii < fsize; ii++) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 928);
    drace_write(&s->atoms->f[ii][0], _tid, 1, 928);
    drace_write(&s->atoms->f[ii][1], _tid, 1, 928);
    drace_write(&s->atoms->f[ii][2], _tid, 1, 928);
    zeroReal3(s->atoms->f[ii]);
    drace_read(&s, _tid, 1, 929);
    drace_write(&s->atoms->U[ii], _tid, 1, 929);
    s->atoms->U[ii] = 0.;
    drace_write(&pot->dfEmbed[ii], _tid, 1, 930);
    pot->dfEmbed[ii] = 0.;
    drace_write(&pot->rhobar[ii], _tid, 1, 931);
    pot->rhobar[ii] = 0.;
  }
  int nNbrBoxes = 27;
#pragma omp parallel for reduction(+ : etot)
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; iBox++) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 936);
    drace_read(&s->boxes->nAtoms[iBox], _tid, 1, 936);
    int nIBox = s->boxes->nAtoms[iBox];
    for (int jTmp = 0; jTmp < nNbrBoxes; jTmp++) {
      drace_read(&s, _tid, 1, 938);
      drace_read(&s->boxes->nbrBoxes[iBox][jTmp], _tid, 1, 938);
      int jBox = s->boxes->nbrBoxes[iBox][jTmp];
      drace_read(&s, _tid, 1, 939);
      drace_read(&s->boxes->nAtoms[jBox], _tid, 1, 939);
      int nJBox = s->boxes->nAtoms[jBox];
      for (int iOff = MAXATOMS * iBox; iOff < (iBox * MAXATOMS + nIBox);
           iOff++) {
        for (int jOff = MAXATOMS * jBox; jOff < (jBox * MAXATOMS + nJBox);
             jOff++) {
          real3 dr;
          real_t r2 = 0.0;
          for (int k = 0; k < 3; k++) {
            drace_read(&s, _tid, 1, 947);
            drace_read(&s->atoms->r[iOff][k], _tid, 1, 947);
            drace_read(&s->atoms->r[jOff][k], _tid, 1, 947);
            dr[k] = s->atoms->r[iOff][k] - s->atoms->r[jOff][k];
            r2 += dr[k] * dr[k];
          }
          if (r2 <= rCut2 && r2 > 0.0) {
            real_t r = sqrt(r2);
            real_t phiTmp, dPhi, rhoTmp, dRho;
            interpolate(pot->phi, r, &phiTmp, &dPhi);
            interpolate(pot->rho, r, &rhoTmp, &dRho);
            for (int k = 0; k < 3; k++) {
              drace_read(&s, _tid, 1, 956);
              drace_read(&s->atoms->f[iOff][k], _tid, 1, 956);
              drace_write(&s->atoms->f[iOff][k], _tid, 1, 956);
              s->atoms->f[iOff][k] -= dPhi * dr[k] / r;
            }
            drace_read(&s, _tid, 1, 958);
            drace_read(&s->atoms->U[iOff], _tid, 1, 958);
            drace_write(&s->atoms->U[iOff], _tid, 1, 958);
            s->atoms->U[iOff] += 0.5 * phiTmp;
            etot += 0.5 * phiTmp;
            drace_read(&pot->rhobar[iOff], _tid, 1, 960);
            drace_write(&pot->rhobar[iOff], _tid, 1, 960);
            pot->rhobar[iOff] += rhoTmp;
          }
        }
      }
    }
  }
#pragma omp parallel for reduction(+ : etot)
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; iBox++) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 968);
    drace_read(&s->boxes->nAtoms[iBox], _tid, 1, 968);
    int nIBox = s->boxes->nAtoms[iBox];
    for (int iOff = MAXATOMS * iBox; iOff < (MAXATOMS * iBox + nIBox); iOff++) {
      real_t fEmbed, dfEmbed;
      drace_read(&pot->rhobar[iOff], _tid, 1, 971);
      interpolate(pot->f, pot->rhobar[iOff], &fEmbed, &dfEmbed);
      drace_write(&pot->dfEmbed[iOff], _tid, 1, 972);
      pot->dfEmbed[iOff] = dfEmbed;
      drace_read(&s, _tid, 1, 973);
      drace_read(&s->atoms->U[iOff], _tid, 1, 973);
      drace_write(&s->atoms->U[iOff], _tid, 1, 973);
      s->atoms->U[iOff] += fEmbed;
      etot += fEmbed;
    }
  }
  startTimer(eamHaloTimer);
  haloExchange(pot->forceExchange, pot->forceExchangeData);
  stopTimer(eamHaloTimer);
#pragma omp parallel for
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; iBox++) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 982);
    drace_read(&s->boxes->nAtoms[iBox], _tid, 1, 982);
    int nIBox = s->boxes->nAtoms[iBox];
    for (int jTmp = 0; jTmp < nNbrBoxes; jTmp++) {
      drace_read(&s, _tid, 1, 984);
      drace_read(&s->boxes->nbrBoxes[iBox][jTmp], _tid, 1, 984);
      int jBox = s->boxes->nbrBoxes[iBox][jTmp];
      drace_read(&s, _tid, 1, 985);
      drace_read(&s->boxes->nAtoms[jBox], _tid, 1, 985);
      int nJBox = s->boxes->nAtoms[jBox];
      for (int iOff = MAXATOMS * iBox; iOff < (MAXATOMS * iBox + nIBox);
           iOff++) {
        for (int jOff = MAXATOMS * jBox; jOff < (MAXATOMS * jBox + nJBox);
             jOff++) {
          real_t r2 = 0.0;
          real3 dr;
          for (int k = 0; k < 3; k++) {
            drace_read(&s, _tid, 1, 993);
            drace_read(&s->atoms->r[iOff][k], _tid, 1, 993);
            drace_read(&s->atoms->r[jOff][k], _tid, 1, 993);
            dr[k] = s->atoms->r[iOff][k] - s->atoms->r[jOff][k];
            r2 += dr[k] * dr[k];
          }
          if (r2 <= rCut2 && r2 > 0.0) {
            real_t r = sqrt(r2);
            real_t rhoTmp, dRho;
            interpolate(pot->rho, r, &rhoTmp, &dRho);
            for (int k = 0; k < 3; k++) {
              drace_read(&pot->dfEmbed[iOff], _tid, 1, 1002);
              drace_read(&pot->dfEmbed[jOff], _tid, 1, 1002);
              drace_read(&s->atoms->f[iOff][k], _tid, 1, 1001);
              drace_write(&s->atoms->f[iOff][k], _tid, 1, 1001);
              s->atoms->f[iOff][k] -=
                  (pot->dfEmbed[iOff] + pot->dfEmbed[jOff]) * dRho * dr[k] / r;
            }
          }
        }
      }
    }
  }
  s->ePotential = (real_t)etot;
  return 0;
}
void eamPrint(FILE *file, BasePotential *pot) {
  EamPotential *eamPot = (EamPotential *)pot;
  fprintf(file, "  Potential type  : EAM\n");
  fprintf(file, "  Species name    : %s\n", eamPot->name);
  fprintf(file, "  Atomic number   : %d\n", eamPot->atomicNo);
  fprintf(file, "  Mass            : " FMT1 " amu\n",
          eamPot->mass / amuToInternalMass);
  fprintf(file, "  Lattice type    : %s\n", eamPot->latticeType);
  fprintf(file, "  Lattice spacing : " FMT1 " Angstroms\n", eamPot->lat);
  fprintf(file, "  Cutoff          : " FMT1 " Angstroms\n", eamPot->cutoff);
}
void eamDestroy(BasePotential **pPot) {
  if (!pPot) {
    return;
  }
  EamPotential *pot = *(EamPotential **)pPot;
  if (!pot) {
    return;
  }
  destroyInterpolationObject(&(pot->phi));
  destroyInterpolationObject(&(pot->rho));
  destroyInterpolationObject(&(pot->f));
  destroyHaloExchange(&(pot->forceExchange));
  comdFree(pot);
  *pPot = NULL;
  return;
}
void eamBcastPotential(EamPotential *pot) {
  assert(pot);
  struct {
    real_t cutoff, mass, lat;
    char latticeType[8];
    char name[3];
    int atomicNo;
  } buf;
  if (getMyRank() == 0) {
    buf.cutoff = pot->cutoff;
    buf.mass = pot->mass;
    buf.lat = pot->lat;
    buf.atomicNo = pot->atomicNo;
    strcpy(buf.latticeType, pot->latticeType);
    strcpy(buf.name, pot->name);
  }
  bcastParallel(&buf, sizeof(buf), 0);
  pot->cutoff = buf.cutoff;
  pot->mass = buf.mass;
  pot->lat = buf.lat;
  pot->atomicNo = buf.atomicNo;
  strcpy(pot->latticeType, buf.latticeType);
  strcpy(pot->name, buf.name);
  bcastInterpolationObject(&pot->phi);
  bcastInterpolationObject(&pot->rho);
  bcastInterpolationObject(&pot->f);
}
InterpolationObject *initInterpolationObject(int n, real_t x0, real_t dx,
                                             real_t *data) {
  InterpolationObject *table =
      (InterpolationObject *)comdMalloc(sizeof(InterpolationObject));
  assert(table);
  table->values = (real_t *)comdCalloc(1, (n + 3) * sizeof(real_t));
  assert(table->values);
  table->values++;
  table->n = n;
  table->invDx = 1.0 / dx;
  table->x0 = x0;
  for (int ii = 0; ii < n; ++ii) {
    table->values[ii] = data[ii];
  }
  table->values[-1] = table->values[0];
  table->values[n + 1] = table->values[n] = table->values[n - 1];
  return table;
}
void destroyInterpolationObject(InterpolationObject **a) {
  if (!a) {
    return;
  }
  if (!*a) {
    return;
  }
  if ((*a)->values) {
    (*a)->values--;
    comdFree((*a)->values);
  }
  comdFree(*a);
  *a = NULL;
  return;
}
void interpolate(InterpolationObject *table, real_t r, real_t *f, real_t *df) {
  const real_t *tt = table->values;
  if (r < table->x0) {
    r = table->x0;
  }
  r = (r - table->x0) * (table->invDx);
  int ii = (int)floor(r);
  if (ii > table->n) {
    ii = table->n;
    r = table->n / table->invDx;
  }
  r = r - floor(r);
  real_t g1 = tt[ii + 1] - tt[ii - 1];
  real_t g2 = tt[ii + 2] - tt[ii];
  *f = tt[ii] + 0.5 * r * (g1 + r * (tt[ii + 1] + tt[ii - 1] - 2.0 * tt[ii]));
  *df = 0.5 * (g1 + r * (g2 - g1)) * table->invDx;
}
void bcastInterpolationObject(InterpolationObject **table) {
  struct {
    int n;
    real_t x0, invDx;
  } buf;
  if (getMyRank() == 0) {
    buf.n = (*table)->n;
    buf.x0 = (*table)->x0;
    buf.invDx = (*table)->invDx;
  }
  bcastParallel(&buf, sizeof(buf), 0);
  if (getMyRank() != 0) {
    assert(*table == NULL);
    *table = comdMalloc(sizeof(InterpolationObject));
    (*table)->n = buf.n;
    (*table)->x0 = buf.x0;
    (*table)->invDx = buf.invDx;
    (*table)->values = comdMalloc(sizeof(real_t) * (buf.n + 3));
    (*table)->values++;
  }
  int valuesSize = sizeof(real_t) * ((*table)->n + 3);
  bcastParallel((*table)->values - 1, valuesSize, 0);
}
void printTableData(InterpolationObject *table, const char *fileName) {
  if (!printRank()) {
    return;
  }
  FILE *potData;
  potData = fopen(fileName, "w");
  real_t dR = 1.0 / table->invDx;
  for (int i = 0; i < table->n; i++) {
    real_t r = table->x0 + i * dR;
    fprintf(potData, "%d %e %e\n", i, r, table->values[i]);
  }
  fclose(potData);
}
void eamReadSetfl(EamPotential *pot, const char *dir, const char *potName) {
  char tmp[4096];
  sprintf(tmp, "%s/%s", dir, potName);
  FILE *potFile = fopen(tmp, "r");
  if (potFile == NULL) {
    fileNotFound("eamReadSetfl", tmp);
  }
  fgets(tmp, sizeof(tmp), potFile);
  fgets(tmp, sizeof(tmp), potFile);
  fgets(tmp, sizeof(tmp), potFile);
  fgets(tmp, sizeof(tmp), potFile);
  int nElems;
  sscanf(tmp, "%d", &nElems);
  if (nElems != 1) {
    notAlloyReady("eamReadSetfl");
  }
  int nRho, nR;
  double dRho, dR, cutoff;
  fgets(tmp, sizeof(tmp), potFile);
  sscanf(tmp, "%d %le %d %le %le", &nRho, &dRho, &nR, &dR, &cutoff);
  pot->cutoff = cutoff;
  fgets(tmp, sizeof(tmp), potFile);
  int nAtomic;
  double mass, lat;
  char latticeType[8];
  sscanf(tmp, "%d %le %le %s", &nAtomic, &mass, &lat, latticeType);
  pot->atomicNo = nAtomic;
  pot->lat = lat;
  pot->mass = mass * amuToInternalMass;
  strcpy(pot->latticeType, latticeType);
  int bufSize = MAX(nRho, nR);
  real_t *buf = comdMalloc(bufSize * sizeof(real_t));
  real_t x0 = 0.0;
  for (int ii = 0; ii < nRho; ++ii) {
    fscanf(potFile, FMT1, buf + ii);
  }
  pot->f = initInterpolationObject(nRho, x0, dRho, buf);
  for (int ii = 0; ii < nR; ++ii) {
    fscanf(potFile, FMT1, buf + ii);
  }
  pot->rho = initInterpolationObject(nR, x0, dR, buf);
  for (int ii = 0; ii < nR; ++ii) {
    fscanf(potFile, FMT1, buf + ii);
  }
  for (int ii = 1; ii < nR; ++ii) {
    real_t r = x0 + ii * dR;
    buf[ii] /= r;
  }
  buf[0] = buf[1] + (buf[1] - buf[2]);
  pot->phi = initInterpolationObject(nR, x0, dR, buf);
  comdFree(buf);
}
void eamReadFuncfl(EamPotential *pot, const char *dir, const char *potName) {
  char tmp[4096];
  sprintf(tmp, "%s/%s", dir, potName);
  FILE *potFile = fopen(tmp, "r");
  if (potFile == NULL) {
    fileNotFound("eamReadFuncfl", tmp);
  }
  fgets(tmp, sizeof(tmp), potFile);
  char name[3];
  sscanf(tmp, "%s", name);
  strcpy(pot->name, name);
  int nAtomic;
  double mass, lat;
  char latticeType[8];
  fgets(tmp, sizeof(tmp), potFile);
  sscanf(tmp, "%d %le %le %s", &nAtomic, &mass, &lat, latticeType);
  pot->atomicNo = nAtomic;
  pot->lat = lat;
  pot->mass = mass * amuToInternalMass;
  strcpy(pot->latticeType, latticeType);
  int nRho, nR;
  double dRho, dR, cutoff;
  fgets(tmp, sizeof(tmp), potFile);
  sscanf(tmp, "%d %le %d %le %le", &nRho, &dRho, &nR, &dR, &cutoff);
  pot->cutoff = cutoff;
  real_t x0 = 0.0;
  int bufSize = MAX(nRho, nR);
  real_t *buf = comdMalloc(bufSize * sizeof(real_t));
  for (int ii = 0; ii < nRho; ++ii) {
    fscanf(potFile, FMT1, buf + ii);
  }
  pot->f = initInterpolationObject(nRho, x0, dRho, buf);
  for (int ii = 0; ii < nR; ++ii) {
    fscanf(potFile, FMT1, buf + ii);
  }
  for (int ii = 1; ii < nR; ++ii) {
    real_t r = x0 + ii * dR;
    buf[ii] *= buf[ii] / r;
    buf[ii] *= hartreeToEv * bohrToAngs;
  }
  buf[0] = buf[1] + (buf[1] - buf[2]);
  pot->phi = initInterpolationObject(nR, x0, dR, buf);
  for (int ii = 0; ii < nR; ++ii) {
    fscanf(potFile, FMT1, buf + ii);
  }
  pot->rho = initInterpolationObject(nR, x0, dR, buf);
  comdFree(buf);
}
void fileNotFound(const char *callSite, const char *filename) {
  fprintf(screenOut, "%s: Can't open file %s.  Fatal Error.\n", callSite,
          filename);
  exit(-1);
}
void notAlloyReady(const char *callSite) {
  fprintf(screenOut,
          "%s: CoMD 1.1 does not support alloys and cannot\n"
          "   read setfl files with multiple species.  Fatal Error.\n",
          callSite);
  exit(-1);
}
void typeNotSupported(const char *callSite, const char *type) {
  fprintf(screenOut, "%s: Potential type %s not supported. Fatal Error.\n",
          callSite, type);
  exit(-1);
}
#include <assert.h>
#define MAX(A, B) ((A) > (B) ? (A) : (B))
enum HaloFaceOrder {
  HALO_X_MINUS,
  HALO_X_PLUS,
  HALO_Y_MINUS,
  HALO_Y_PLUS,
  HALO_Z_MINUS,
  HALO_Z_PLUS
};
enum HaloAxisOrder { HALO_X_AXIS, HALO_Y_AXIS, HALO_Z_AXIS };
typedef struct AtomExchangeParmsSt {
  int nCells[6];
  int *cellList[6];
  real_t *pbcFactor[6];
} AtomExchangeParms;
typedef struct ForceExchangeParmsSt {
  int nCells[6];
  int *sendCells[6];
  int *recvCells[6];
} ForceExchangeParms;
typedef struct AtomMsgSt {
  int gid;
  int type;
  real_t rx, ry, rz;
  real_t px, py, pz;
} AtomMsg;
typedef struct ForceMsgSt {
  real_t dfEmbed;
} ForceMsg;
static HaloExchange *initHaloExchange(Domain *domain);
static void exchangeData(HaloExchange *haloExchange, void *data, int iAxis);
static int *mkAtomCellList(LinkCell *boxes, enum HaloFaceOrder iFace,
                           const int nCells);
static int loadAtomsBuffer(void *vparms, void *data, int face, char *charBuf);
static void unloadAtomsBuffer(void *vparms, void *data, int face, int bufSize,
                              char *charBuf);
static void destroyAtomsExchange(void *vparms);
static int *mkForceSendCellList(LinkCell *boxes, int face, int nCells);
static int *mkForceRecvCellList(LinkCell *boxes, int face, int nCells);
static int loadForceBuffer(void *vparms, void *data, int face, char *charBuf);
static void unloadForceBuffer(void *vparms, void *data, int face, int bufSize,
                              char *charBuf);
static void destroyForceExchange(void *vparms);
static int sortAtomsById(const void *a, const void *b);
HaloExchange *initAtomHaloExchange(Domain *domain, LinkCell *boxes) {
  HaloExchange *hh = initHaloExchange(domain);
  int size0 = (boxes->gridSize[1] + 2) * (boxes->gridSize[2] + 2);
  int size1 = (boxes->gridSize[0] + 2) * (boxes->gridSize[2] + 2);
  int size2 = (boxes->gridSize[0] + 2) * (boxes->gridSize[1] + 2);
  int maxSize = MAX(size0, size1);
  maxSize = MAX(size1, size2);
  hh->bufCapacity = maxSize * 2 * MAXATOMS * sizeof(AtomMsg);
  hh->loadBuffer = loadAtomsBuffer;
  hh->unloadBuffer = unloadAtomsBuffer;
  hh->destroy = destroyAtomsExchange;
  AtomExchangeParms *parms = comdMalloc(sizeof(AtomExchangeParms));
  parms->nCells[HALO_X_MINUS] =
      2 * (boxes->gridSize[1] + 2) * (boxes->gridSize[2] + 2);
  parms->nCells[HALO_Y_MINUS] =
      2 * (boxes->gridSize[0] + 2) * (boxes->gridSize[2] + 2);
  parms->nCells[HALO_Z_MINUS] =
      2 * (boxes->gridSize[0] + 2) * (boxes->gridSize[1] + 2);
  parms->nCells[HALO_X_PLUS] = parms->nCells[HALO_X_MINUS];
  parms->nCells[HALO_Y_PLUS] = parms->nCells[HALO_Y_MINUS];
  parms->nCells[HALO_Z_PLUS] = parms->nCells[HALO_Z_MINUS];
  for (int ii = 0; ii < 6; ++ii) {
    parms->cellList[ii] = mkAtomCellList(boxes, ii, parms->nCells[ii]);
  }
  for (int ii = 0; ii < 6; ++ii) {
    parms->pbcFactor[ii] = comdMalloc(3 * sizeof(real_t));
    for (int jj = 0; jj < 3; ++jj) {
      parms->pbcFactor[ii][jj] = 0.0;
    }
  }
  int *procCoord = domain->procCoord;
  int *procGrid = domain->procGrid;
  if (procCoord[HALO_X_AXIS] == 0) {
    parms->pbcFactor[HALO_X_MINUS][HALO_X_AXIS] = +1.0;
  }
  if (procCoord[HALO_X_AXIS] == procGrid[HALO_X_AXIS] - 1) {
    parms->pbcFactor[HALO_X_PLUS][HALO_X_AXIS] = -1.0;
  }
  if (procCoord[HALO_Y_AXIS] == 0) {
    parms->pbcFactor[HALO_Y_MINUS][HALO_Y_AXIS] = +1.0;
  }
  if (procCoord[HALO_Y_AXIS] == procGrid[HALO_Y_AXIS] - 1) {
    parms->pbcFactor[HALO_Y_PLUS][HALO_Y_AXIS] = -1.0;
  }
  if (procCoord[HALO_Z_AXIS] == 0) {
    parms->pbcFactor[HALO_Z_MINUS][HALO_Z_AXIS] = +1.0;
  }
  if (procCoord[HALO_Z_AXIS] == procGrid[HALO_Z_AXIS] - 1) {
    parms->pbcFactor[HALO_Z_PLUS][HALO_Z_AXIS] = -1.0;
  }
  hh->parms = parms;
  return hh;
}
HaloExchange *initForceHaloExchange(Domain *domain, LinkCell *boxes) {
  HaloExchange *hh = initHaloExchange(domain);
  hh->loadBuffer = loadForceBuffer;
  hh->unloadBuffer = unloadForceBuffer;
  hh->destroy = destroyForceExchange;
  int size0 = (boxes->gridSize[1]) * (boxes->gridSize[2]);
  int size1 = (boxes->gridSize[0] + 2) * (boxes->gridSize[2]);
  int size2 = (boxes->gridSize[0] + 2) * (boxes->gridSize[1] + 2);
  int maxSize = MAX(size0, size1);
  maxSize = MAX(size1, size2);
  hh->bufCapacity = (maxSize)*MAXATOMS * sizeof(ForceMsg);
  ForceExchangeParms *parms = comdMalloc(sizeof(ForceExchangeParms));
  parms->nCells[HALO_X_MINUS] = (boxes->gridSize[1]) * (boxes->gridSize[2]);
  parms->nCells[HALO_Y_MINUS] = (boxes->gridSize[0] + 2) * (boxes->gridSize[2]);
  parms->nCells[HALO_Z_MINUS] =
      (boxes->gridSize[0] + 2) * (boxes->gridSize[1] + 2);
  parms->nCells[HALO_X_PLUS] = parms->nCells[HALO_X_MINUS];
  parms->nCells[HALO_Y_PLUS] = parms->nCells[HALO_Y_MINUS];
  parms->nCells[HALO_Z_PLUS] = parms->nCells[HALO_Z_MINUS];
  for (int ii = 0; ii < 6; ++ii) {
    parms->sendCells[ii] = mkForceSendCellList(boxes, ii, parms->nCells[ii]);
    parms->recvCells[ii] = mkForceRecvCellList(boxes, ii, parms->nCells[ii]);
  }
  hh->parms = parms;
  return hh;
}
void destroyHaloExchange(HaloExchange **haloExchange) {
  (*haloExchange)->destroy((*haloExchange)->parms);
  comdFree((*haloExchange)->parms);
  comdFree(*haloExchange);
  *haloExchange = NULL;
}
void haloExchange(HaloExchange *haloExchange, void *data) {
  for (int iAxis = 0; iAxis < 3; ++iAxis) {
    exchangeData(haloExchange, data, iAxis);
  }
}
HaloExchange *initHaloExchange(Domain *domain) {
  HaloExchange *hh = comdMalloc(sizeof(HaloExchange));
  hh->nbrRank[HALO_X_MINUS] = processorNum(domain, -1, 0, 0);
  hh->nbrRank[HALO_X_PLUS] = processorNum(domain, +1, 0, 0);
  hh->nbrRank[HALO_Y_MINUS] = processorNum(domain, 0, -1, 0);
  hh->nbrRank[HALO_Y_PLUS] = processorNum(domain, 0, +1, 0);
  hh->nbrRank[HALO_Z_MINUS] = processorNum(domain, 0, 0, -1);
  hh->nbrRank[HALO_Z_PLUS] = processorNum(domain, 0, 0, +1);
  hh->bufCapacity = 0;
  return hh;
}
void exchangeData(HaloExchange *haloExchange, void *data, int iAxis) {
  enum HaloFaceOrder faceM = 2 * iAxis;
  enum HaloFaceOrder faceP = faceM + 1;
  char *sendBufM = comdMalloc(haloExchange->bufCapacity);
  char *sendBufP = comdMalloc(haloExchange->bufCapacity);
  char *recvBufM = comdMalloc(haloExchange->bufCapacity);
  char *recvBufP = comdMalloc(haloExchange->bufCapacity);
  int nSendM =
      haloExchange->loadBuffer(haloExchange->parms, data, faceM, sendBufM);
  int nSendP =
      haloExchange->loadBuffer(haloExchange->parms, data, faceP, sendBufP);
  int nbrRankM = haloExchange->nbrRank[faceM];
  int nbrRankP = haloExchange->nbrRank[faceP];
  int nRecvM, nRecvP;
  startTimer(commHaloTimer);
  nRecvP = sendReceiveParallel(sendBufM, nSendM, nbrRankM, recvBufP,
                               haloExchange->bufCapacity, nbrRankP);
  nRecvM = sendReceiveParallel(sendBufP, nSendP, nbrRankP, recvBufM,
                               haloExchange->bufCapacity, nbrRankM);
  stopTimer(commHaloTimer);
  haloExchange->unloadBuffer(haloExchange->parms, data, faceM, nRecvM,
                             recvBufM);
  haloExchange->unloadBuffer(haloExchange->parms, data, faceP, nRecvP,
                             recvBufP);
  comdFree(recvBufP);
  comdFree(recvBufM);
  comdFree(sendBufP);
  comdFree(sendBufM);
}
int *mkAtomCellList(LinkCell *boxes, enum HaloFaceOrder iFace,
                    const int nCells) {
  int *list = comdMalloc(nCells * sizeof(int));
  int xBegin = -1;
  int xEnd = boxes->gridSize[0] + 1;
  int yBegin = -1;
  int yEnd = boxes->gridSize[1] + 1;
  int zBegin = -1;
  int zEnd = boxes->gridSize[2] + 1;
  if (iFace == HALO_X_MINUS) {
    xEnd = xBegin + 2;
  }
  if (iFace == HALO_X_PLUS) {
    xBegin = xEnd - 2;
  }
  if (iFace == HALO_Y_MINUS) {
    yEnd = yBegin + 2;
  }
  if (iFace == HALO_Y_PLUS) {
    yBegin = yEnd - 2;
  }
  if (iFace == HALO_Z_MINUS) {
    zEnd = zBegin + 2;
  }
  if (iFace == HALO_Z_PLUS) {
    zBegin = zEnd - 2;
  }
  int count = 0;
  for (int ix = xBegin; ix < xEnd; ++ix) {
    for (int iy = yBegin; iy < yEnd; ++iy) {
      for (int iz = zBegin; iz < zEnd; ++iz) {
        list[count++] = getBoxFromTuple(boxes, ix, iy, iz);
      }
    }
  }
  assert(count == nCells);
  return list;
}
int loadAtomsBuffer(void *vparms, void *data, int face, char *charBuf) {
  AtomExchangeParms *parms = (AtomExchangeParms *)vparms;
  SimFlat *s = (SimFlat *)data;
  AtomMsg *buf = (AtomMsg *)charBuf;
  real_t *pbcFactor = parms->pbcFactor[face];
  real3 shift;
  shift[0] = pbcFactor[0] * s->domain->globalExtent[0];
  shift[1] = pbcFactor[1] * s->domain->globalExtent[1];
  shift[2] = pbcFactor[2] * s->domain->globalExtent[2];
  int nCells = parms->nCells[face];
  int *cellList = parms->cellList[face];
  int nBuf = 0;
  for (int iCell = 0; iCell < nCells; ++iCell) {
    int iBox = cellList[iCell];
    int iOff = iBox * MAXATOMS;
    for (int ii = iOff; ii < iOff + s->boxes->nAtoms[iBox]; ++ii) {
      buf[nBuf].gid = s->atoms->gid[ii];
      buf[nBuf].type = s->atoms->iSpecies[ii];
      buf[nBuf].rx = s->atoms->r[ii][0] + shift[0];
      buf[nBuf].ry = s->atoms->r[ii][1] + shift[1];
      buf[nBuf].rz = s->atoms->r[ii][2] + shift[2];
      buf[nBuf].px = s->atoms->p[ii][0];
      buf[nBuf].py = s->atoms->p[ii][1];
      buf[nBuf].pz = s->atoms->p[ii][2];
      ++nBuf;
    }
  }
  return nBuf * sizeof(AtomMsg);
}
void unloadAtomsBuffer(void *vparms, void *data, int face, int bufSize,
                       char *charBuf) {
  AtomExchangeParms *parms = (AtomExchangeParms *)vparms;
  SimFlat *s = (SimFlat *)data;
  AtomMsg *buf = (AtomMsg *)charBuf;
  int nBuf = bufSize / sizeof(AtomMsg);
  assert(bufSize % sizeof(AtomMsg) == 0);
  for (int ii = 0; ii < nBuf; ++ii) {
    int gid = buf[ii].gid;
    int type = buf[ii].type;
    real_t rx = buf[ii].rx;
    real_t ry = buf[ii].ry;
    real_t rz = buf[ii].rz;
    real_t px = buf[ii].px;
    real_t py = buf[ii].py;
    real_t pz = buf[ii].pz;
    putAtomInBox(s->boxes, s->atoms, gid, type, rx, ry, rz, px, py, pz);
  }
}
void destroyAtomsExchange(void *vparms) {
  AtomExchangeParms *parms = (AtomExchangeParms *)vparms;
  for (int ii = 0; ii < 6; ++ii) {
    comdFree(parms->pbcFactor[ii]);
    comdFree(parms->cellList[ii]);
  }
}
int *mkForceSendCellList(LinkCell *boxes, int face, int nCells) {
  int *list = comdMalloc(nCells * sizeof(int));
  int xBegin, xEnd, yBegin, yEnd, zBegin, zEnd;
  int nx = boxes->gridSize[0];
  int ny = boxes->gridSize[1];
  int nz = boxes->gridSize[2];
  switch (face) {
  case HALO_X_MINUS:
    xBegin = 0;
    xEnd = 1;
    yBegin = 0;
    yEnd = ny;
    zBegin = 0;
    zEnd = nz;
    break;
  case HALO_X_PLUS:
    xBegin = nx - 1;
    xEnd = nx;
    yBegin = 0;
    yEnd = ny;
    zBegin = 0;
    zEnd = nz;
    break;
  case HALO_Y_MINUS:
    xBegin = -1;
    xEnd = nx + 1;
    yBegin = 0;
    yEnd = 1;
    zBegin = 0;
    zEnd = nz;
    break;
  case HALO_Y_PLUS:
    xBegin = -1;
    xEnd = nx + 1;
    yBegin = ny - 1;
    yEnd = ny;
    zBegin = 0;
    zEnd = nz;
    break;
  case HALO_Z_MINUS:
    xBegin = -1;
    xEnd = nx + 1;
    yBegin = -1;
    yEnd = ny + 1;
    zBegin = 0;
    zEnd = 1;
    break;
  case HALO_Z_PLUS:
    xBegin = -1;
    xEnd = nx + 1;
    yBegin = -1;
    yEnd = ny + 1;
    zBegin = nz - 1;
    zEnd = nz;
    break;
  default:
    assert(1 == 0);
  }
  int count = 0;
  for (int ix = xBegin; ix < xEnd; ++ix) {
    for (int iy = yBegin; iy < yEnd; ++iy) {
      for (int iz = zBegin; iz < zEnd; ++iz) {
        list[count++] = getBoxFromTuple(boxes, ix, iy, iz);
      }
    }
  }
  assert(count == nCells);
  return list;
}
int *mkForceRecvCellList(LinkCell *boxes, int face, int nCells) {
  int *list = comdMalloc(nCells * sizeof(int));
  int xBegin, xEnd, yBegin, yEnd, zBegin, zEnd;
  int nx = boxes->gridSize[0];
  int ny = boxes->gridSize[1];
  int nz = boxes->gridSize[2];
  switch (face) {
  case HALO_X_MINUS:
    xBegin = -1;
    xEnd = 0;
    yBegin = 0;
    yEnd = ny;
    zBegin = 0;
    zEnd = nz;
    break;
  case HALO_X_PLUS:
    xBegin = nx;
    xEnd = nx + 1;
    yBegin = 0;
    yEnd = ny;
    zBegin = 0;
    zEnd = nz;
    break;
  case HALO_Y_MINUS:
    xBegin = -1;
    xEnd = nx + 1;
    yBegin = -1;
    yEnd = 0;
    zBegin = 0;
    zEnd = nz;
    break;
  case HALO_Y_PLUS:
    xBegin = -1;
    xEnd = nx + 1;
    yBegin = ny;
    yEnd = ny + 1;
    zBegin = 0;
    zEnd = nz;
    break;
  case HALO_Z_MINUS:
    xBegin = -1;
    xEnd = nx + 1;
    yBegin = -1;
    yEnd = ny + 1;
    zBegin = -1;
    zEnd = 0;
    break;
  case HALO_Z_PLUS:
    xBegin = -1;
    xEnd = nx + 1;
    yBegin = -1;
    yEnd = ny + 1;
    zBegin = nz;
    zEnd = nz + 1;
    break;
  default:
    assert(1 == 0);
  }
  int count = 0;
  for (int ix = xBegin; ix < xEnd; ++ix) {
    for (int iy = yBegin; iy < yEnd; ++iy) {
      for (int iz = zBegin; iz < zEnd; ++iz) {
        list[count++] = getBoxFromTuple(boxes, ix, iy, iz);
      }
    }
  }
  assert(count == nCells);
  return list;
}
int loadForceBuffer(void *vparms, void *vdata, int face, char *charBuf) {
  ForceExchangeParms *parms = (ForceExchangeParms *)vparms;
  ForceExchangeData *data = (ForceExchangeData *)vdata;
  ForceMsg *buf = (ForceMsg *)charBuf;
  int nCells = parms->nCells[face];
  int *cellList = parms->sendCells[face];
  int nBuf = 0;
  for (int iCell = 0; iCell < nCells; ++iCell) {
    int iBox = cellList[iCell];
    int iOff = iBox * MAXATOMS;
    for (int ii = iOff; ii < iOff + data->boxes->nAtoms[iBox]; ++ii) {
      buf[nBuf].dfEmbed = data->dfEmbed[ii];
      ++nBuf;
    }
  }
  return nBuf * sizeof(ForceMsg);
}
void unloadForceBuffer(void *vparms, void *vdata, int face, int bufSize,
                       char *charBuf) {
  ForceExchangeParms *parms = (ForceExchangeParms *)vparms;
  ForceExchangeData *data = (ForceExchangeData *)vdata;
  ForceMsg *buf = (ForceMsg *)charBuf;
  assert(bufSize % sizeof(ForceMsg) == 0);
  int nCells = parms->nCells[face];
  int *cellList = parms->recvCells[face];
  int iBuf = 0;
  for (int iCell = 0; iCell < nCells; ++iCell) {
    int iBox = cellList[iCell];
    int iOff = iBox * MAXATOMS;
    for (int ii = iOff; ii < iOff + data->boxes->nAtoms[iBox]; ++ii) {
      data->dfEmbed[ii] = buf[iBuf].dfEmbed;
      ++iBuf;
    }
  }
  assert(iBuf == bufSize / sizeof(ForceMsg));
}
void destroyForceExchange(void *vparms) {
  ForceExchangeParms *parms = (ForceExchangeParms *)vparms;
  for (int ii = 0; ii < 6; ++ii) {
    comdFree(parms->sendCells[ii]);
    comdFree(parms->recvCells[ii]);
  }
}
void sortAtomsInCell(Atoms *atoms, LinkCell *boxes, int iBox) {
  int nAtoms = boxes->nAtoms[iBox];
  AtomMsg tmp[nAtoms];
  int begin = iBox * MAXATOMS;
  int end = begin + nAtoms;
  for (int ii = begin, iTmp = 0; ii < end; ++ii, ++iTmp) {
    tmp[iTmp].gid = atoms->gid[ii];
    tmp[iTmp].type = atoms->iSpecies[ii];
    tmp[iTmp].rx = atoms->r[ii][0];
    tmp[iTmp].ry = atoms->r[ii][1];
    tmp[iTmp].rz = atoms->r[ii][2];
    tmp[iTmp].px = atoms->p[ii][0];
    tmp[iTmp].py = atoms->p[ii][1];
    tmp[iTmp].pz = atoms->p[ii][2];
  }
  qsort(&tmp, nAtoms, sizeof(AtomMsg), sortAtomsById);
  for (int ii = begin, iTmp = 0; ii < end; ++ii, ++iTmp) {
    atoms->gid[ii] = tmp[iTmp].gid;
    atoms->iSpecies[ii] = tmp[iTmp].type;
    atoms->r[ii][0] = tmp[iTmp].rx;
    atoms->r[ii][1] = tmp[iTmp].ry;
    atoms->r[ii][2] = tmp[iTmp].rz;
    atoms->p[ii][0] = tmp[iTmp].px;
    atoms->p[ii][1] = tmp[iTmp].py;
    atoms->p[ii][2] = tmp[iTmp].pz;
  }
}
int sortAtomsById(const void *a, const void *b) {
  int aId = ((AtomMsg *)a)->gid;
  int bId = ((AtomMsg *)b)->gid;
  assert(aId != bId);
  if (aId < bId) {
    return -1;
  }
  return 1;
}
#include <assert.h>
#include <math.h>
#ifndef __RANDOM_H
#define __RANDOM_H
#include <stdint.h>
real_t gasdev(uint64_t *seed);
double lcg61(uint64_t *seed);
uint64_t mkSeed(uint32_t id, uint32_t callSite);
#endif
static void computeVcm(SimFlat *s, real_t vcm[3]);
Atoms *initAtoms(LinkCell *boxes) {
  Atoms *atoms = comdMalloc(sizeof(Atoms));
  int maxTotalAtoms = MAXATOMS * boxes->nTotalBoxes;
  atoms->gid = (int *)comdMalloc(maxTotalAtoms * sizeof(int));
  atoms->iSpecies = (int *)comdMalloc(maxTotalAtoms * sizeof(int));
  atoms->r = (real3 *)comdMalloc(maxTotalAtoms * sizeof(real3));
  atoms->p = (real3 *)comdMalloc(maxTotalAtoms * sizeof(real3));
  atoms->f = (real3 *)comdMalloc(maxTotalAtoms * sizeof(real3));
  atoms->U = (real_t *)comdMalloc(maxTotalAtoms * sizeof(real_t));
  atoms->nLocal = 0;
  atoms->nGlobal = 0;
  for (int iOff = 0; iOff < maxTotalAtoms; iOff++) {
    atoms->gid[iOff] = 0;
    atoms->iSpecies[iOff] = 0;
    zeroReal3(atoms->r[iOff]);
    zeroReal3(atoms->p[iOff]);
    zeroReal3(atoms->f[iOff]);
    atoms->U[iOff] = 0.;
  }
  return atoms;
}
void destroyAtoms(Atoms *atoms) {
  freeMe(atoms, gid);
  freeMe(atoms, iSpecies);
  freeMe(atoms, r);
  freeMe(atoms, p);
  freeMe(atoms, f);
  freeMe(atoms, U);
  comdFree(atoms);
}
void createFccLattice(int nx, int ny, int nz, real_t lat, SimFlat *s) {
  const real_t *localMin = s->domain->localMin;
  const real_t *localMax = s->domain->localMax;
  int nb = 4;
  real3 basis[4] = {{0.25, 0.25, 0.25},
                    {0.25, 0.75, 0.75},
                    {0.75, 0.25, 0.75},
                    {0.75, 0.75, 0.25}};
  int begin[3];
  int end[3];
  for (int ii = 0; ii < 3; ++ii) {
    begin[ii] = floor(localMin[ii] / lat);
    end[ii] = ceil(localMax[ii] / lat);
  }
  real_t px, py, pz;
  px = py = pz = 0.0;
  for (int ix = begin[0]; ix < end[0]; ++ix) {
    for (int iy = begin[1]; iy < end[1]; ++iy) {
      for (int iz = begin[2]; iz < end[2]; ++iz) {
        for (int ib = 0; ib < nb; ++ib) {
          real_t rx = (ix + basis[ib][0]) * lat;
          real_t ry = (iy + basis[ib][1]) * lat;
          real_t rz = (iz + basis[ib][2]) * lat;
          if (rx < localMin[0] || rx >= localMax[0]) {
            continue;
          }
          if (ry < localMin[1] || ry >= localMax[1]) {
            continue;
          }
          if (rz < localMin[2] || rz >= localMax[2]) {
            continue;
          }
          int id = ib + nb * (iz + nz * (iy + ny * (ix)));
          putAtomInBox(s->boxes, s->atoms, id, 0, rx, ry, rz, px, py, pz);
        }
      }
    }
  }
  startTimer(commReduceTimer);
  addIntParallel(&s->atoms->nLocal, &s->atoms->nGlobal, 1);
  stopTimer(commReduceTimer);
  assert(s->atoms->nGlobal == nb * nx * ny * nz);
}
void setVcm(SimFlat *s, real_t newVcm[3]) {
  real_t oldVcm[3];
  computeVcm(s, oldVcm);
  real_t vShift[3];
  vShift[0] = (newVcm[0] - oldVcm[0]);
  vShift[1] = (newVcm[1] - oldVcm[1]);
  vShift[2] = (newVcm[2] - oldVcm[2]);
#pragma omp parallel for
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; ++iBox) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 1848);
    for (int iOff = MAXATOMS * iBox, ii = 0; ii < s->boxes->nAtoms[iBox];
         ++ii, ++iOff) {
      drace_read(&s->atoms->iSpecies[iOff], _tid, 1, 1848);
      int iSpecies = s->atoms->iSpecies[iOff];
      drace_read(&s, _tid, 1, 1849);
      drace_read(&s->species[iSpecies].mass, _tid, 1, 1849);
      real_t mass = s->species[iSpecies].mass;
      drace_read(&s, _tid, 1, 1850);
      drace_read(&s->atoms->p[iOff][0], _tid, 1, 1850);
      drace_write(&s->atoms->p[iOff][0], _tid, 1, 1850);
      s->atoms->p[iOff][0] += mass * vShift[0];
      drace_read(&s, _tid, 1, 1851);
      drace_read(&s->atoms->p[iOff][1], _tid, 1, 1851);
      drace_write(&s->atoms->p[iOff][1], _tid, 1, 1851);
      s->atoms->p[iOff][1] += mass * vShift[1];
      drace_read(&s, _tid, 1, 1852);
      drace_read(&s->atoms->p[iOff][2], _tid, 1, 1852);
      drace_write(&s->atoms->p[iOff][2], _tid, 1, 1852);
      s->atoms->p[iOff][2] += mass * vShift[2];
    }
  }
}
void setTemperature(SimFlat *s, real_t temperature) {
#pragma omp parallel for
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; ++iBox) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 1861);
    for (int iOff = MAXATOMS * iBox, ii = 0; ii < s->boxes->nAtoms[iBox];
         ++ii, ++iOff) {
      drace_read(&s->atoms->iSpecies[iOff], _tid, 1, 1861);
      int iType = s->atoms->iSpecies[iOff];
      drace_read(&s, _tid, 1, 1862);
      drace_read(&s->species[iType].mass, _tid, 1, 1862);
      real_t mass = s->species[iType].mass;
      drace_read(&temperature, _tid, 1, 1863);
      real_t sigma = sqrt(kB_eV * temperature / mass);
      drace_read(&s, _tid, 1, 1864);
      drace_read(&s->atoms->gid[iOff], _tid, 1, 1864);
      uint64_t seed = mkSeed(s->atoms->gid[iOff], 123);
      drace_read(&s, _tid, 1, 1865);
      drace_write(&s->atoms->p[iOff][0], _tid, 1, 1865);
      s->atoms->p[iOff][0] = mass * sigma * gasdev(&seed);
      drace_read(&s, _tid, 1, 1866);
      drace_write(&s->atoms->p[iOff][1], _tid, 1, 1866);
      s->atoms->p[iOff][1] = mass * sigma * gasdev(&seed);
      drace_read(&s, _tid, 1, 1867);
      drace_write(&s->atoms->p[iOff][2], _tid, 1, 1867);
      s->atoms->p[iOff][2] = mass * sigma * gasdev(&seed);
    }
  }
  if (temperature == 0.0) {
    return;
  }
  real_t vZero[3] = {0., 0., 0.};
  setVcm(s, vZero);
  kineticEnergy(s);
  real_t temp = (s->eKinetic / s->atoms->nGlobal) / kB_eV / 1.5;
  real_t scaleFactor = sqrt(temperature / temp);
#pragma omp parallel for
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; ++iBox) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 1882);
    for (int iOff = MAXATOMS * iBox, ii = 0; ii < s->boxes->nAtoms[iBox];
         ++ii, ++iOff) {
      drace_read(&s->atoms->p[iOff][0], _tid, 1, 1882);
      drace_write(&s->atoms->p[iOff][0], _tid, 1, 1882);
      s->atoms->p[iOff][0] *= scaleFactor;
      drace_read(&s, _tid, 1, 1883);
      drace_read(&s->atoms->p[iOff][1], _tid, 1, 1883);
      drace_write(&s->atoms->p[iOff][1], _tid, 1, 1883);
      s->atoms->p[iOff][1] *= scaleFactor;
      drace_read(&s, _tid, 1, 1884);
      drace_read(&s->atoms->p[iOff][2], _tid, 1, 1884);
      drace_write(&s->atoms->p[iOff][2], _tid, 1, 1884);
      s->atoms->p[iOff][2] *= scaleFactor;
    }
  }
  kineticEnergy(s);
  temp = s->eKinetic / s->atoms->nGlobal / kB_eV / 1.5;
}
void randomDisplacements(SimFlat *s, real_t delta) {
#pragma omp parallel for
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; ++iBox) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 1895);
    for (int iOff = MAXATOMS * iBox, ii = 0; ii < s->boxes->nAtoms[iBox];
         ++ii, ++iOff) {
      drace_read(&s->atoms->gid[iOff], _tid, 1, 1895);
      uint64_t seed = mkSeed(s->atoms->gid[iOff], 457);
      drace_read(&s, _tid, 1, 1896);
      drace_read(&s->atoms->r[iOff][0], _tid, 1, 1896);
      drace_write(&s->atoms->r[iOff][0], _tid, 1, 1896);
      s->atoms->r[iOff][0] += (2.0 * lcg61(&seed) - 1.0) * delta;
      drace_read(&s, _tid, 1, 1897);
      drace_read(&s->atoms->r[iOff][1], _tid, 1, 1897);
      drace_write(&s->atoms->r[iOff][1], _tid, 1, 1897);
      s->atoms->r[iOff][1] += (2.0 * lcg61(&seed) - 1.0) * delta;
      drace_read(&s, _tid, 1, 1898);
      drace_read(&s->atoms->r[iOff][2], _tid, 1, 1898);
      drace_write(&s->atoms->r[iOff][2], _tid, 1, 1898);
      s->atoms->r[iOff][2] += (2.0 * lcg61(&seed) - 1.0) * delta;
    }
  }
}
void computeVcm(SimFlat *s, real_t vcm[3]) {
  real_t vcmLocal[4] = {0., 0., 0., 0.};
  real_t vcmSum[4] = {0., 0., 0., 0.};
  real_t v0 = 0.0;
  real_t v1 = 0.0;
  real_t v2 = 0.0;
  real_t v3 = 0.0;
#pragma omp parallel for reduction(+ : v0) reduction(+ : v1) reduction(+ : v2) \
    reduction(+ : v3)
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; ++iBox) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 1914);
    for (int iOff = MAXATOMS * iBox, ii = 0; ii < s->boxes->nAtoms[iBox];
         ++ii, ++iOff) {
      drace_read(&s->atoms->p[iOff][0], _tid, 1, 1914);
      v0 += s->atoms->p[iOff][0];
      drace_read(&s, _tid, 1, 1915);
      drace_read(&s->atoms->p[iOff][1], _tid, 1, 1915);
      v1 += s->atoms->p[iOff][1];
      drace_read(&s, _tid, 1, 1916);
      drace_read(&s->atoms->p[iOff][2], _tid, 1, 1916);
      v2 += s->atoms->p[iOff][2];
      drace_read(&s, _tid, 1, 1917);
      drace_read(&s->atoms->iSpecies[iOff], _tid, 1, 1917);
      int iSpecies = s->atoms->iSpecies[iOff];
      drace_read(&s, _tid, 1, 1918);
      drace_read(&s->species[iSpecies].mass, _tid, 1, 1918);
      v3 += s->species[iSpecies].mass;
    }
  }
  vcmLocal[0] = v0;
  vcmLocal[1] = v1;
  vcmLocal[2] = v2;
  vcmLocal[3] = v3;
  startTimer(commReduceTimer);
  addRealParallel(vcmLocal, vcmSum, 4);
  stopTimer(commReduceTimer);
  real_t totalMass = vcmSum[3];
  vcm[0] = vcmSum[0] / totalMass;
  vcm[1] = vcmSum[1] / totalMass;
  vcm[2] = vcmSum[2] / totalMass;
}
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define MIN(A, B) ((A) < (B) ? (A) : (B))
#define MAX(A, B) ((A) > (B) ? (A) : (B))
static void copyAtom(LinkCell *boxes, Atoms *atoms, int iAtom, int iBox,
                     int jAtom, int jBox);
static int getBoxFromCoord(LinkCell *boxes, real_t rr[3]);
static void emptyHaloCells(LinkCell *boxes);
static void getTuple(LinkCell *boxes, int iBox, int *ixp, int *iyp, int *izp);
LinkCell *initLinkCells(const Domain *domain, real_t cutoff) {
  assert(domain);
  LinkCell *ll = comdMalloc(sizeof(LinkCell));
  for (int i = 0; i < 3; i++) {
    ll->localMin[i] = domain->localMin[i];
    ll->localMax[i] = domain->localMax[i];
    ll->gridSize[i] = domain->localExtent[i] / cutoff;
    ll->boxSize[i] = domain->localExtent[i] / ((real_t)ll->gridSize[i]);
    ll->invBoxSize[i] = 1.0 / ll->boxSize[i];
  }
  ll->nLocalBoxes = ll->gridSize[0] * ll->gridSize[1] * ll->gridSize[2];
  ll->nHaloBoxes =
      2 * ((ll->gridSize[0] + 2) * (ll->gridSize[1] + ll->gridSize[2] + 2) +
           (ll->gridSize[1] * ll->gridSize[2]));
  ll->nTotalBoxes = ll->nLocalBoxes + ll->nHaloBoxes;
  ll->nAtoms = comdMalloc(ll->nTotalBoxes * sizeof(int));
  for (int iBox = 0; iBox < ll->nTotalBoxes; ++iBox) {
    ll->nAtoms[iBox] = 0;
  }
  assert((ll->gridSize[0] >= 2) && (ll->gridSize[1] >= 2) &&
         (ll->gridSize[2] >= 2));
  ll->nbrBoxes = comdMalloc(ll->nTotalBoxes * sizeof(int *));
  for (int iBox = 0; iBox < ll->nTotalBoxes; ++iBox) {
    ll->nbrBoxes[iBox] = comdMalloc(27 * sizeof(int));
  }
  for (int iBox = 0; iBox < ll->nLocalBoxes; ++iBox) {
    int nNbrBoxes = getNeighborBoxes(ll, iBox, ll->nbrBoxes[iBox]);
  }
  return ll;
}
void destroyLinkCells(LinkCell **boxes) {
  if (!boxes) {
    return;
  }
  if (!*boxes) {
    return;
  }
  comdFree((*boxes)->nAtoms);
  comdFree(*boxes);
  *boxes = NULL;
  return;
}
int getNeighborBoxes(LinkCell *boxes, int iBox, int *nbrBoxes) {
  int ix, iy, iz;
  getTuple(boxes, iBox, &ix, &iy, &iz);
  int count = 0;
  for (int i = ix - 1; i <= ix + 1; i++) {
    for (int j = iy - 1; j <= iy + 1; j++) {
      for (int k = iz - 1; k <= iz + 1; k++) {
        nbrBoxes[count++] = getBoxFromTuple(boxes, i, j, k);
      }
    }
  }
  return count;
}
void putAtomInBox(LinkCell *boxes, Atoms *atoms, const int gid, const int iType,
                  const real_t x, const real_t y, const real_t z,
                  const real_t px, const real_t py, const real_t pz) {
  real_t xyz[3] = {x, y, z};
  int iBox = getBoxFromCoord(boxes, xyz);
  int iOff = iBox * MAXATOMS;
  iOff += boxes->nAtoms[iBox];
  if (iBox < boxes->nLocalBoxes) {
    atoms->nLocal++;
  }
  boxes->nAtoms[iBox]++;
  atoms->gid[iOff] = gid;
  atoms->iSpecies[iOff] = iType;
  atoms->r[iOff][0] = x;
  atoms->r[iOff][1] = y;
  atoms->r[iOff][2] = z;
  atoms->p[iOff][0] = px;
  atoms->p[iOff][1] = py;
  atoms->p[iOff][2] = pz;
}
int getBoxFromTuple(LinkCell *boxes, int ix, int iy, int iz) {
  int iBox = 0;
  const int *gridSize = boxes->gridSize;
  if (iz == gridSize[2]) {
    iBox = boxes->nLocalBoxes + 2 * gridSize[2] * gridSize[1] +
           2 * gridSize[2] * (gridSize[0] + 2) +
           (gridSize[0] + 2) * (gridSize[1] + 2) +
           (gridSize[0] + 2) * (iy + 1) + (ix + 1);
  }
  else if (iz == -1) {
    iBox = boxes->nLocalBoxes + 2 * gridSize[2] * gridSize[1] +
           2 * gridSize[2] * (gridSize[0] + 2) + (gridSize[0] + 2) * (iy + 1) +
           (ix + 1);
  }
  else if (iy == gridSize[1]) {
    iBox = boxes->nLocalBoxes + 2 * gridSize[2] * gridSize[1] +
           gridSize[2] * (gridSize[0] + 2) + (gridSize[0] + 2) * iz + (ix + 1);
  }
  else if (iy == -1) {
    iBox = boxes->nLocalBoxes + 2 * gridSize[2] * gridSize[1] +
           iz * (gridSize[0] + 2) + (ix + 1);
  }
  else if (ix == gridSize[0]) {
    iBox =
        boxes->nLocalBoxes + gridSize[1] * gridSize[2] + iz * gridSize[1] + iy;
  }
  else if (ix == -1) {
    iBox = boxes->nLocalBoxes + iz * gridSize[1] + iy;
  }
  else {
    iBox = ix + gridSize[0] * iy + gridSize[0] * gridSize[1] * iz;
  }
  assert(iBox >= 0);
  assert(iBox < boxes->nTotalBoxes);
  return iBox;
}
void moveAtom(LinkCell *boxes, Atoms *atoms, int iId, int iBox, int jBox) {
  int nj = boxes->nAtoms[jBox];
  copyAtom(boxes, atoms, iId, iBox, nj, jBox);
  boxes->nAtoms[jBox]++;
  assert(boxes->nAtoms[jBox] < MAXATOMS);
  boxes->nAtoms[iBox]--;
  int ni = boxes->nAtoms[iBox];
  if (ni) {
    copyAtom(boxes, atoms, ni, iBox, iId, iBox);
  }
  if (jBox > boxes->nLocalBoxes) {
    --atoms->nLocal;
  }
  return;
}
void updateLinkCells(LinkCell *boxes, Atoms *atoms) {
  emptyHaloCells(boxes);
  for (int iBox = 0; iBox < boxes->nLocalBoxes; ++iBox) {
    int iOff = iBox * MAXATOMS;
    int ii = 0;
    while (ii < boxes->nAtoms[iBox]) {
      int jBox = getBoxFromCoord(boxes, atoms->r[iOff + ii]);
      if (jBox != iBox) {
        moveAtom(boxes, atoms, ii, iBox, jBox);
      } else {
        ++ii;
      }
    }
  }
}
int maxOccupancy(LinkCell *boxes) {
  int localMax = 0;
  for (int ii = 0; ii < boxes->nLocalBoxes; ++ii) {
    localMax = MAX(localMax, boxes->nAtoms[ii]);
  }
  int globalMax;
  startTimer(commReduceTimer);
  maxIntParallel(&localMax, &globalMax, 1);
  stopTimer(commReduceTimer);
  return globalMax;
}
void copyAtom(LinkCell *boxes, Atoms *atoms, int iAtom, int iBox, int jAtom,
              int jBox) {
  const int iOff = MAXATOMS * iBox + iAtom;
  const int jOff = MAXATOMS * jBox + jAtom;
  atoms->gid[jOff] = atoms->gid[iOff];
  atoms->iSpecies[jOff] = atoms->iSpecies[iOff];
  memcpy(atoms->r[jOff], atoms->r[iOff], sizeof(real3));
  memcpy(atoms->p[jOff], atoms->p[iOff], sizeof(real3));
  memcpy(atoms->f[jOff], atoms->f[iOff], sizeof(real3));
  memcpy(atoms->U + jOff, atoms->U + iOff, sizeof(real_t));
}
int getBoxFromCoord(LinkCell *boxes, real_t rr[3]) {
  const real_t *localMin = boxes->localMin;
  const real_t *localMax = boxes->localMax;
  const int *gridSize = boxes->gridSize;
  int ix = (int)(floor((rr[0] - localMin[0]) * boxes->invBoxSize[0]));
  int iy = (int)(floor((rr[1] - localMin[1]) * boxes->invBoxSize[1]));
  int iz = (int)(floor((rr[2] - localMin[2]) * boxes->invBoxSize[2]));
  if (rr[0] < localMax[0]) {
    if (ix == gridSize[0]) {
      ix = gridSize[0] - 1;
    }
  } else {
    ix = gridSize[0];
  }
  if (rr[1] < localMax[1]) {
    if (iy == gridSize[1]) {
      iy = gridSize[1] - 1;
    }
  } else {
    iy = gridSize[1];
  }
  if (rr[2] < localMax[2]) {
    if (iz == gridSize[2]) {
      iz = gridSize[2] - 1;
    }
  } else {
    iz = gridSize[2];
  }
  return getBoxFromTuple(boxes, ix, iy, iz);
}
void emptyHaloCells(LinkCell *boxes) {
  for (int ii = boxes->nLocalBoxes; ii < boxes->nTotalBoxes; ++ii) {
    boxes->nAtoms[ii] = 0;
  }
}
void getTuple(LinkCell *boxes, int iBox, int *ixp, int *iyp, int *izp) {
  int ix, iy, iz;
  const int *gridSize = boxes->gridSize;
  if (iBox < boxes->nLocalBoxes) {
    ix = iBox % gridSize[0];
    iBox /= gridSize[0];
    iy = iBox % gridSize[1];
    iz = iBox / gridSize[1];
  }
  else {
    int ink;
    ink = iBox - boxes->nLocalBoxes;
    if (ink < 2 * gridSize[1] * gridSize[2]) {
      if (ink < gridSize[1] * gridSize[2]) {
        ix = 0;
      } else {
        ink -= gridSize[1] * gridSize[2];
        ix = gridSize[0] + 1;
      }
      iy = 1 + ink % gridSize[1];
      iz = 1 + ink / gridSize[1];
    } else if (ink < (2 * gridSize[2] * (gridSize[1] + gridSize[0] + 2))) {
      ink -= 2 * gridSize[2] * gridSize[1];
      if (ink < ((gridSize[0] + 2) * gridSize[2])) {
        iy = 0;
      } else {
        ink -= (gridSize[0] + 2) * gridSize[2];
        iy = gridSize[1] + 1;
      }
      ix = ink % (gridSize[0] + 2);
      iz = 1 + ink / (gridSize[0] + 2);
    } else {
      ink -= 2 * gridSize[2] * (gridSize[1] + gridSize[0] + 2);
      if (ink < ((gridSize[0] + 2) * (gridSize[1] + 2))) {
        iz = 0;
      } else {
        ink -= (gridSize[0] + 2) * (gridSize[1] + 2);
        iz = gridSize[2] + 1;
      }
      ix = ink % (gridSize[0] + 2);
      iy = ink / (gridSize[0] + 2);
    }
    ix--;
    iy--;
    iz--;
  }
  *ixp = ix;
  *iyp = iy;
  *izp = iz;
}
#include <assert.h>
#include <omp.h>
#include <stdlib.h>
#include <string.h>
#define POT_SHIFT 1.0
typedef struct LjPotentialSt {
  real_t cutoff;
  real_t mass;
  real_t lat;
  char latticeType[8];
  char name[3];
  int atomicNo;
  int (*force)(SimFlat *s);
  void (*print)(FILE *file, BasePotential *pot);
  void (*destroy)(BasePotential **pot);
  real_t sigma;
  real_t epsilon;
} LjPotential;
static int ljForce(SimFlat *s);
static void ljPrint(FILE *file, BasePotential *pot);
void ljDestroy(BasePotential **inppot) {
  if (!inppot) {
    return;
  }
  LjPotential *pot = (LjPotential *)(*inppot);
  if (!pot) {
    return;
  }
  comdFree(pot);
  *inppot = NULL;
  return;
}
BasePotential *initLjPot(void) {
  LjPotential *pot = (LjPotential *)comdMalloc(sizeof(LjPotential));
  pot->force = ljForce;
  pot->print = ljPrint;
  pot->destroy = ljDestroy;
  pot->sigma = 2.315;
  pot->epsilon = 0.167;
  pot->mass = 63.55 * amuToInternalMass;
  pot->lat = 3.615;
  strcpy(pot->latticeType, "FCC");
  pot->cutoff = 2.5 * pot->sigma;
  strcpy(pot->name, "Cu");
  pot->atomicNo = 29;
  return (BasePotential *)pot;
}
void ljPrint(FILE *file, BasePotential *pot) {
  LjPotential *ljPot = (LjPotential *)pot;
  fprintf(file, "  Potential type   : Lennard-Jones\n");
  fprintf(file, "  Species name     : %s\n", ljPot->name);
  fprintf(file, "  Atomic number    : %d\n", ljPot->atomicNo);
  fprintf(file, "  Mass             : " FMT1 " amu\n",
          ljPot->mass / amuToInternalMass);
  fprintf(file, "  Lattice Type     : %s\n", ljPot->latticeType);
  fprintf(file, "  Lattice spacing  : " FMT1 " Angstroms\n", ljPot->lat);
  fprintf(file, "  Cutoff           : " FMT1 " Angstroms\n", ljPot->cutoff);
  fprintf(file, "  Epsilon          : " FMT1 " eV\n", ljPot->epsilon);
  fprintf(file, "  Sigma            : " FMT1 " Angstroms\n", ljPot->sigma);
}
int ljForce(SimFlat *s) {
  LjPotential *pot = (LjPotential *)s->pot;
  real_t sigma = pot->sigma;
  real_t epsilon = pot->epsilon;
  real_t rCut = pot->cutoff;
  real_t rCut2 = rCut * rCut;
  real_t ePot = 0.0;
  s->ePotential = 0.0;
  int fSize = s->boxes->nTotalBoxes * MAXATOMS;
#pragma omp parallel for
  for (int ii = 0; ii < fSize; ++ii) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 2263);
    drace_write(&s->atoms->f[ii][0], _tid, 1, 2263);
    drace_write(&s->atoms->f[ii][1], _tid, 1, 2263);
    drace_write(&s->atoms->f[ii][2], _tid, 1, 2263);
    zeroReal3(s->atoms->f[ii]);
    drace_read(&s, _tid, 1, 2264);
    drace_write(&s->atoms->U[ii], _tid, 1, 2264);
    s->atoms->U[ii] = 0.;
  }
  real_t s6 = sigma * sigma * sigma * sigma * sigma * sigma;
  real_t rCut6 = s6 / (rCut2 * rCut2 * rCut2);
  real_t eShift = POT_SHIFT * rCut6 * (rCut6 - 1.0);
  int nNbrBoxes = 27;
#pragma omp parallel for
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; iBox++) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 2272);
    drace_read(&s->boxes->nAtoms[iBox], _tid, 1, 2272);
    int nIBox = s->boxes->nAtoms[iBox];
    for (int jTmp = 0; jTmp < nNbrBoxes; jTmp++) {
      drace_read(&s, _tid, 1, 2274);
      drace_read(&s->boxes->nbrBoxes[iBox][jTmp], _tid, 1, 2274);
      int jBox = s->boxes->nbrBoxes[iBox][jTmp];
      assert(jBox >= 0);
      drace_read(&s, _tid, 1, 2276);
      drace_read(&s->boxes->nAtoms[jBox], _tid, 1, 2276);
      int nJBox = s->boxes->nAtoms[jBox];
      for (int iOff = MAXATOMS * iBox; iOff < (iBox * MAXATOMS + nIBox);
           iOff++) {
        for (int jOff = jBox * MAXATOMS; jOff < (jBox * MAXATOMS + nJBox);
             jOff++) {
          real3 dr;
          real_t r2 = 0.0;
          for (int m = 0; m < 3; m++) {
            drace_read(&s, _tid, 1, 2284);
            drace_read(&s->atoms->r[iOff][m], _tid, 1, 2284);
            drace_read(&s->atoms->r[jOff][m], _tid, 1, 2284);
            dr[m] = s->atoms->r[iOff][m] - s->atoms->r[jOff][m];
            r2 += dr[m] * dr[m];
          }
          if (r2 <= rCut2 && r2 > 0.0) {
            r2 = 1.0 / r2;
            real_t r6 = s6 * (r2 * r2 * r2);
            real_t eLocal = r6 * (r6 - 1.0) - eShift;
            drace_read(&s, _tid, 1, 2291);
            drace_read(&s->atoms->U[iOff], _tid, 1, 2291);
            drace_write(&s->atoms->U[iOff], _tid, 1, 2291);
            s->atoms->U[iOff] += 0.5 * eLocal;
            drace_read(&ePot, _tid, 1, 2292);
            drace_write(&ePot, _tid, 1, 2292);
            ePot += 0.5 * eLocal;
            real_t fr = -4.0 * epsilon * r6 * r2 * (12.0 * r6 - 6.0);
            for (int m = 0; m < 3; m++) {
              drace_read(&s, _tid, 1, 2295);
              drace_read(&s->atoms->f[iOff][m], _tid, 1, 2295);
              drace_write(&s->atoms->f[iOff][m], _tid, 1, 2295);
              s->atoms->f[iOff][m] -= dr[m] * fr;
            }
          }
        }
      }
    }
  }
  ePot = ePot * 4.0 * epsilon;
  s->ePotential = ePot;
  return 0;
}
#include <stdlib.h>
#include <string.h>
Command parseCommandLine(int argc, char **argv) {
  Command cmd;
  memset(cmd.potDir, 0, 1024);
  memset(cmd.potName, 0, 1024);
  memset(cmd.potType, 0, 1024);
  strcpy(cmd.potDir, "pots");
  strcpy(cmd.potName, "\0");
  strcpy(cmd.potType, "funcfl");
  cmd.doeam = 0;
  cmd.nx = 20;
  cmd.ny = 20;
  cmd.nz = 20;
  cmd.xproc = 1;
  cmd.yproc = 1;
  cmd.zproc = 1;
  cmd.nSteps = 100;
  cmd.printRate = 10;
  cmd.dt = 1.0;
  cmd.lat = -1.0;
  cmd.temperature = 600.0;
  cmd.initialDelta = 0.0;
  int help = 0;
  addArg("help", 'h', 0, 'i', &(help), 0, "print this message");
  addArg("potDir", 'd', 1, 's', cmd.potDir, sizeof(cmd.potDir),
         "potential directory");
  addArg("potName", 'p', 1, 's', cmd.potName, sizeof(cmd.potName),
         "potential name");
  addArg("potType", 't', 1, 's', cmd.potType, sizeof(cmd.potType),
         "potential type (funcfl or setfl)");
  addArg("doeam", 'e', 0, 'i', &(cmd.doeam), 0, "compute eam potentials");
  addArg("nx", 'x', 1, 'i', &(cmd.nx), 0, "number of unit cells in x");
  addArg("ny", 'y', 1, 'i', &(cmd.ny), 0, "number of unit cells in y");
  addArg("nz", 'z', 1, 'i', &(cmd.nz), 0, "number of unit cells in z");
  addArg("xproc", 'i', 1, 'i', &(cmd.xproc), 0, "processors in x direction");
  addArg("yproc", 'j', 1, 'i', &(cmd.yproc), 0, "processors in y direction");
  addArg("zproc", 'k', 1, 'i', &(cmd.zproc), 0, "processors in z direction");
  addArg("nSteps", 'N', 1, 'i', &(cmd.nSteps), 0, "number of time steps");
  addArg("printRate", 'n', 1, 'i', &(cmd.printRate), 0,
         "number of steps between output");
  addArg("dt", 'D', 1, 'd', &(cmd.dt), 0, "time step (in fs)");
  addArg("lat", 'l', 1, 'd', &(cmd.lat), 0, "lattice parameter (Angstroms)");
  addArg("temp", 'T', 1, 'd', &(cmd.temperature), 0, "initial temperature (K)");
  addArg("delta", 'r', 1, 'd', &(cmd.initialDelta), 0,
         "initial delta (Angstroms)");
  processArgs(argc, argv);
  if (strlen(cmd.potName) == 0) {
    if (strcmp(cmd.potType, "setfl") == 0) {
      strcpy(cmd.potName, "Cu01.eam.alloy");
    }
    if (strcmp(cmd.potType, "funcfl") == 0) {
      strcpy(cmd.potName, "Cu_u6.eam");
    }
  }
  if (help) {
    printArgs();
    freeArgs();
    exit(2);
  }
  freeArgs();
  return cmd;
}
void printCmdYaml(FILE *file, Command *cmd) {
  if (!printRank()) {
    return;
  }
  fprintf(file,
          "Command Line Parameters:\n"
          "  doeam: %d\n"
          "  potDir: %s\n"
          "  potName: %s\n"
          "  potType: %s\n"
          "  nx: %d\n"
          "  ny: %d\n"
          "  nz: %d\n"
          "  xproc: %d\n"
          "  yproc: %d\n"
          "  zproc: %d\n"
          "  Lattice constant: %g Angstroms\n"
          "  nSteps: %d\n"
          "  printRate: %d\n"
          "  Time step: %g fs\n"
          "  Initial Temperature: %g K\n"
          "  Initial Delta: %g Angstroms\n"
          "\n",
          cmd->doeam, cmd->potDir, cmd->potName, cmd->potType, cmd->nx, cmd->ny,
          cmd->nz, cmd->xproc, cmd->yproc, cmd->zproc, cmd->lat, cmd->nSteps,
          cmd->printRate, cmd->dt, cmd->temperature, cmd->initialDelta);
  fflush(file);
}
#ifdef DO_MPI
#include <mpi.h>
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
static int myRank = 0;
static int nRanks = 1;
#ifdef DO_MPI
#ifdef SINGLE
#define REAL_MPI_TYPE MPI_FLOAT
#else
#define REAL_MPI_TYPE MPI_DOUBLE
#endif
#endif
int getNRanks() { return nRanks; }
int getMyRank() { return myRank; }
int printRank() {
  if (myRank == 0) {
    return 1;
  }
  return 0;
}
void timestampBarrier(const char *msg) {
  barrierParallel();
  if (!printRank()) {
    return;
  }
  time_t t = time(NULL);
  char *timeString = ctime(&t);
  timeString[24] = '\0';
  fprintf(screenOut, "%s: %s\n", timeString, msg);
  fflush(screenOut);
}
void initParallel(int *argc, char ***argv) {
#ifdef DO_MPI
  MPI_Init(argc, argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
  MPI_Comm_size(MPI_COMM_WORLD, &nRanks);
#endif
}
void destroyParallel() {
#ifdef DO_MPI
  MPI_Finalize();
#endif
}
void barrierParallel() {
#ifdef DO_MPI
  MPI_Barrier(MPI_COMM_WORLD);
#endif
}
int sendReceiveParallel(void *sendBuf, int sendLen, int dest, void *recvBuf,
                        int recvLen, int source) {
#ifdef DO_MPI
  int bytesReceived;
  MPI_Status status;
  MPI_Sendrecv(sendBuf, sendLen, MPI_BYTE, dest, 0, recvBuf, recvLen, MPI_BYTE,
               source, 0, MPI_COMM_WORLD, &status);
  MPI_Get_count(&status, MPI_BYTE, &bytesReceived);
  return bytesReceived;
#else
  assert(source == dest);
  memcpy(recvBuf, sendBuf, sendLen);
  return sendLen;

#endif
}
void addIntParallel(int *sendBuf, int *recvBuf, int count) {
#ifdef DO_MPI
  MPI_Allreduce(sendBuf, recvBuf, count, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
#else
  for (int ii = 0; ii < count; ++ii) {
    recvBuf[ii] = sendBuf[ii];
  }
#endif
}
void addRealParallel(real_t *sendBuf, real_t *recvBuf, int count) {
#ifdef DO_MPI
  MPI_Allreduce(sendBuf, recvBuf, count, REAL_MPI_TYPE, MPI_SUM,
                MPI_COMM_WORLD);
#else
  for (int ii = 0; ii < count; ++ii) {
    recvBuf[ii] = sendBuf[ii];
  }
#endif
}
void addDoubleParallel(double *sendBuf, double *recvBuf, int count) {
#ifdef DO_MPI
  MPI_Allreduce(sendBuf, recvBuf, count, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
#else
  for (int ii = 0; ii < count; ++ii) {
    recvBuf[ii] = sendBuf[ii];
  }
#endif
}
void maxIntParallel(int *sendBuf, int *recvBuf, int count) {
#ifdef DO_MPI
  MPI_Allreduce(sendBuf, recvBuf, count, MPI_INT, MPI_MAX, MPI_COMM_WORLD);
#else
  for (int ii = 0; ii < count; ++ii) {
    recvBuf[ii] = sendBuf[ii];
  }
#endif
}
void minRankDoubleParallel(RankReduceData *sendBuf, RankReduceData *recvBuf,
                           int count) {
#ifdef DO_MPI
  MPI_Allreduce(sendBuf, recvBuf, count, MPI_DOUBLE_INT, MPI_MINLOC,
                MPI_COMM_WORLD);
#else
  for (int ii = 0; ii < count; ++ii) {
    recvBuf[ii].val = sendBuf[ii].val;
    recvBuf[ii].rank = sendBuf[ii].rank;
  }
#endif
}
void maxRankDoubleParallel(RankReduceData *sendBuf, RankReduceData *recvBuf,
                           int count) {
#ifdef DO_MPI
  MPI_Allreduce(sendBuf, recvBuf, count, MPI_DOUBLE_INT, MPI_MAXLOC,
                MPI_COMM_WORLD);
#else
  for (int ii = 0; ii < count; ++ii) {
    recvBuf[ii].val = sendBuf[ii].val;
    recvBuf[ii].rank = sendBuf[ii].rank;
  }
#endif
}
void bcastParallel(void *buf, int count, int root) {
#ifdef DO_MPI
  MPI_Bcast(buf, count, MPI_BYTE, root, MPI_COMM_WORLD);
#endif
}
int builtWithMpi(void) {
#ifdef DO_MPI
  return 1;
#else
  return 0;
#endif
}
#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
static uint64_t getTime(void);
static double getTick(void);
static void timerStats(void);
char *timerName[numberOfTimers] = {
    "total",       "loop",           "timestep",     "  position",
    "  velocity",  "  redistribute", "    atomHalo", "  force",
    "    eamHalo", "commHalo",       "commReduce"};
typedef struct TimersSt {
  uint64_t start;
  uint64_t total;
  uint64_t count;
  uint64_t elapsed;
  int minRank;
  int maxRank;
  double minValue;
  double maxValue;
  double average;
  double stdev;
} Timers;
typedef struct TimerGlobalSt {
  double atomRate;
  double atomAllRate;
  double atomsPerUSec;
} TimerGlobal;
static Timers perfTimer[numberOfTimers];
static TimerGlobal perfGlobal;
void profileStart(const enum TimerHandle handle) {
  perfTimer[handle].start = getTime();
}
void profileStop(const enum TimerHandle handle) {
  perfTimer[handle].count += 1;
  uint64_t delta = getTime() - perfTimer[handle].start;
  perfTimer[handle].total += delta;
  perfTimer[handle].elapsed += delta;
}
double getElapsedTime(const enum TimerHandle handle) {
  double etime = getTick() * (double)perfTimer[handle].elapsed;
  perfTimer[handle].elapsed = 0;
  return etime;
}
void printPerformanceResults(int nGlobalAtoms, int printRate) {
  timerStats();
  if (!printRank()) {
    return;
  }
  double tick = getTick();
  double loopTime = perfTimer[loopTimer].total * tick;
  fprintf(screenOut, "\n\nTimings for Rank %d\n", getMyRank());
  fprintf(
      screenOut,
      "        Timer        # Calls    Avg/Call (s)   Total (s)    %% Loop\n");
  fprintf(
      screenOut,
      "___________________________________________________________________\n");
  for (int ii = 0; ii < numberOfTimers; ++ii) {
    double totalTime = perfTimer[ii].total * tick;
    if (perfTimer[ii].count > 0) {
      fprintf(screenOut, "%-16s%12" PRIu64 "     %8.4f      %8.4f    %8.2f\n",
              timerName[ii], perfTimer[ii].count,
              totalTime / (double)perfTimer[ii].count, totalTime,
              totalTime / loopTime * 100.0);
    }
  }
  fprintf(screenOut, "\nTiming Statistics Across %d Ranks:\n", getNRanks());
  fprintf(screenOut, "        Timer        Rank: Min(s)       Rank: Max(s)     "
                     " Avg(s)    Stdev(s)\n");
  fprintf(screenOut, "_________________________________________________________"
                     "____________________\n");
  for (int ii = 0; ii < numberOfTimers; ++ii) {
    if (perfTimer[ii].count > 0) {
      fprintf(screenOut, "%-16s%6d:%10.4f  %6d:%10.4f  %10.4f  %10.4f\n",
              timerName[ii], perfTimer[ii].minRank,
              perfTimer[ii].minValue * tick, perfTimer[ii].maxRank,
              perfTimer[ii].maxValue * tick, perfTimer[ii].average * tick,
              perfTimer[ii].stdev * tick);
    }
  }
  double atomsPerTask = nGlobalAtoms / (real_t)getNRanks();
  perfGlobal.atomRate =
      perfTimer[timestepTimer].average * tick * 1e6 /
      (atomsPerTask * perfTimer[timestepTimer].count * printRate);
  perfGlobal.atomAllRate =
      perfTimer[timestepTimer].average * tick * 1e6 /
      (nGlobalAtoms * perfTimer[timestepTimer].count * printRate);
  perfGlobal.atomsPerUSec = 1.0 / perfGlobal.atomAllRate;
  fprintf(screenOut, "\n---------------------------------------------------\n");
  fprintf(screenOut, " Average atom update rate:     %6.2f us/atom/task\n",
          perfGlobal.atomRate);
  fprintf(screenOut, "---------------------------------------------------\n\n");
  fprintf(screenOut, "\n---------------------------------------------------\n");
  fprintf(screenOut, " Average all atom update rate: %6.2f us/atom\n",
          perfGlobal.atomAllRate);
  fprintf(screenOut, "---------------------------------------------------\n\n");
  fprintf(screenOut, "\n---------------------------------------------------\n");
  fprintf(screenOut, " Average atom rate:            %6.2f atoms/us\n",
          perfGlobal.atomsPerUSec);
  fprintf(screenOut, "---------------------------------------------------\n\n");
}
void printPerformanceResultsYaml(FILE *file) {
  if (!printRank()) {
    return;
  }
  double tick = getTick();
  double loopTime = perfTimer[loopTimer].total * tick;
  fprintf(file, "\nPerformance Results:\n");
  fprintf(file, "  TotalRanks: %d\n", getNRanks());
  fprintf(file, "  ReportingTimeUnits: seconds\n");
  fprintf(file, "Performance Results For Rank %d:\n", getMyRank());
  for (int ii = 0; ii < numberOfTimers; ii++) {
    if (perfTimer[ii].count > 0) {
      double totalTime = perfTimer[ii].total * tick;
      fprintf(file, "  Timer: %s\n", timerName[ii]);
      fprintf(file, "    CallCount:  %" PRIu64 "\n", perfTimer[ii].count);
      fprintf(file, "    AvgPerCall: %8.4f\n",
              totalTime / (double)perfTimer[ii].count);
      fprintf(file, "    Total:      %8.4f\n", totalTime);
      fprintf(file, "    PercentLoop: %8.2f\n", totalTime / loopTime * 100);
    }
  }
  fprintf(file, "Performance Results Across Ranks:\n");
  for (int ii = 0; ii < numberOfTimers; ii++) {
    if (perfTimer[ii].count > 0) {
      fprintf(file, "  Timer: %s\n", timerName[ii]);
      fprintf(file, "    MinRank: %d\n", perfTimer[ii].minRank);
      fprintf(file, "    MinTime: %8.4f\n", perfTimer[ii].minValue * tick);
      fprintf(file, "    MaxRank: %d\n", perfTimer[ii].maxRank);
      fprintf(file, "    MaxTime: %8.4f\n", perfTimer[ii].maxValue * tick);
      fprintf(file, "    AvgTime: %8.4f\n", perfTimer[ii].average * tick);
      fprintf(file, "    StdevTime: %8.4f\n", perfTimer[ii].stdev * tick);
    }
  }
  fprintf(file, "Performance Global Update Rates:\n");
  fprintf(file, "  AtomUpdateRate:\n");
  fprintf(file, "    AverageRate: %6.2f\n", perfGlobal.atomRate);
  fprintf(file, "    Units: us/atom/task\n");
  fprintf(file, "  AllAtomUpdateRate:\n");
  fprintf(file, "    AverageRate: %6.2f\n", perfGlobal.atomAllRate);
  fprintf(file, "    Units: us/atom\n");
  fprintf(file, "  AtomRate:\n");
  fprintf(file, "    AverageRate: %6.2f\n", perfGlobal.atomsPerUSec);
  fprintf(file, "    Units: atoms/us\n");
  fprintf(file, "\n");
}
static uint64_t getTime(void) {
  struct timeval ptime;
  uint64_t t = 0;
  gettimeofday(&ptime, (struct timezone *)NULL);
  t = ((uint64_t)1000000) * (uint64_t)ptime.tv_sec + (uint64_t)ptime.tv_usec;
  return t;
}
static double getTick(void) {
  double seconds_per_cycle = 1.0e-6;
  return seconds_per_cycle;
}
void timerStats(void) {
  double sendBuf[numberOfTimers], recvBuf[numberOfTimers];
  for (int ii = 0; ii < numberOfTimers; ii++) {
    sendBuf[ii] = (double)perfTimer[ii].total;
  }
  addDoubleParallel(sendBuf, recvBuf, numberOfTimers);
  for (int ii = 0; ii < numberOfTimers; ii++) {
    perfTimer[ii].average = recvBuf[ii] / (double)getNRanks();
  }
  RankReduceData reduceSendBuf[numberOfTimers], reduceRecvBuf[numberOfTimers];
  for (int ii = 0; ii < numberOfTimers; ii++) {
    reduceSendBuf[ii].val = (double)perfTimer[ii].total;
    reduceSendBuf[ii].rank = getMyRank();
  }
  minRankDoubleParallel(reduceSendBuf, reduceRecvBuf, numberOfTimers);
  for (int ii = 0; ii < numberOfTimers; ii++) {
    perfTimer[ii].minValue = reduceRecvBuf[ii].val;
    perfTimer[ii].minRank = reduceRecvBuf[ii].rank;
  }
  maxRankDoubleParallel(reduceSendBuf, reduceRecvBuf, numberOfTimers);
  for (int ii = 0; ii < numberOfTimers; ii++) {
    perfTimer[ii].maxValue = reduceRecvBuf[ii].val;
    perfTimer[ii].maxRank = reduceRecvBuf[ii].rank;
  }
  for (int ii = 0; ii < numberOfTimers; ii++) {
    double temp = (double)perfTimer[ii].total - perfTimer[ii].average;
    sendBuf[ii] = temp * temp;
  }
  addDoubleParallel(sendBuf, recvBuf, numberOfTimers);
  for (int ii = 0; ii < numberOfTimers; ii++) {
    perfTimer[ii].stdev = sqrt(recvBuf[ii] / (double)getNRanks());
  }
}
#include <math.h>
real_t gasdev(uint64_t *seed) {
  real_t rsq, v1, v2;
  do {
    v1 = 2.0 * lcg61(seed) - 1.0;
    v2 = 2.0 * lcg61(seed) - 1.0;
    rsq = v1 * v1 + v2 * v2;
  } while (rsq >= 1.0 || rsq == 0.0);
  return v2 * sqrt(-2.0 * log(rsq) / rsq);
}
double lcg61(uint64_t *seed) {
  static const double convertToDouble = 1.0 / UINT64_C(2305843009213693951);
  *seed *= UINT64_C(437799614237992725);
  *seed %= UINT64_C(2305843009213693951);
  return *seed * convertToDouble;
}
uint64_t mkSeed(uint32_t id, uint32_t callSite) {
  uint32_t s1 = id * UINT32_C(2654435761);
  uint32_t s2 = (id + callSite) * UINT32_C(2654435761);
  uint64_t iSeed = (UINT64_C(0x100000000) * s1) + s2;
  for (unsigned jj = 0; jj < 10; ++jj) {
    lcg61(&iSeed);
  }
  return iSeed;
}
#include <omp.h>
static void advanceVelocity(SimFlat *s, int nBoxes, real_t dt);
static void advancePosition(SimFlat *s, int nBoxes, real_t dt);
double timestep(SimFlat *s, int nSteps, real_t dt) {
  for (int ii = 0; ii < nSteps; ++ii) {
    startTimer(velocityTimer);
    advanceVelocity(s, s->boxes->nLocalBoxes, 0.5 * dt);
    stopTimer(velocityTimer);
    startTimer(positionTimer);
    advancePosition(s, s->boxes->nLocalBoxes, dt);
    stopTimer(positionTimer);
    startTimer(redistributeTimer);
    redistributeAtoms(s);
    stopTimer(redistributeTimer);
    startTimer(computeForceTimer);
    computeForce(s);
    stopTimer(computeForceTimer);
    startTimer(velocityTimer);
    advanceVelocity(s, s->boxes->nLocalBoxes, 0.5 * dt);
    stopTimer(velocityTimer);
  }
  kineticEnergy(s);
  return s->ePotential;
}
void computeForce(SimFlat *s) { s->pot->force(s); }
void advanceVelocity(SimFlat *s, int nBoxes, real_t dt) {
#pragma omp parallel for
  for (int iBox = 0; iBox < nBoxes; iBox++) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 2785);
    drace_read(&dt, _tid, 1, 2785);
    for (int iOff = MAXATOMS * iBox, ii = 0; ii < s->boxes->nAtoms[iBox];
         ii++, iOff++) {
      drace_read(&s->atoms->f[iOff][0], _tid, 1, 2785);
      drace_read(&s->atoms->p[iOff][0], _tid, 1, 2785);
      drace_write(&s->atoms->p[iOff][0], _tid, 1, 2785);
      s->atoms->p[iOff][0] += dt * s->atoms->f[iOff][0];
      drace_read(&dt, _tid, 1, 2786);
      drace_read(&s, _tid, 1, 2786);
      drace_read(&s->atoms->f[iOff][1], _tid, 1, 2786);
      drace_read(&s->atoms->p[iOff][1], _tid, 1, 2786);
      drace_write(&s->atoms->p[iOff][1], _tid, 1, 2786);
      s->atoms->p[iOff][1] += dt * s->atoms->f[iOff][1];
      drace_read(&dt, _tid, 1, 2787);
      drace_read(&s, _tid, 1, 2787);
      drace_read(&s->atoms->f[iOff][2], _tid, 1, 2787);
      drace_read(&s->atoms->p[iOff][2], _tid, 1, 2787);
      drace_write(&s->atoms->p[iOff][2], _tid, 1, 2787);
      s->atoms->p[iOff][2] += dt * s->atoms->f[iOff][2];
    }
  }
}
void advancePosition(SimFlat *s, int nBoxes, real_t dt) {
#pragma omp parallel for
  for (int iBox = 0; iBox < nBoxes; iBox++) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 2796);
    for (int iOff = MAXATOMS * iBox, ii = 0; ii < s->boxes->nAtoms[iBox];
         ii++, iOff++) {
      drace_read(&s->atoms->iSpecies[iOff], _tid, 1, 2796);
      int iSpecies = s->atoms->iSpecies[iOff];
      drace_read(&s, _tid, 1, 2797);
      drace_read(&s->species[iSpecies].mass, _tid, 1, 2797);
      real_t invMass = 1.0 / s->species[iSpecies].mass;
      drace_read(&dt, _tid, 1, 2798);
      drace_read(&s, _tid, 1, 2798);
      drace_read(&s->atoms->p[iOff][0], _tid, 1, 2798);
      drace_read(&s->atoms->r[iOff][0], _tid, 1, 2798);
      drace_write(&s->atoms->r[iOff][0], _tid, 1, 2798);
      s->atoms->r[iOff][0] += dt * s->atoms->p[iOff][0] * invMass;
      drace_read(&dt, _tid, 1, 2799);
      drace_read(&s, _tid, 1, 2799);
      drace_read(&s->atoms->p[iOff][1], _tid, 1, 2799);
      drace_read(&s->atoms->r[iOff][1], _tid, 1, 2799);
      drace_write(&s->atoms->r[iOff][1], _tid, 1, 2799);
      s->atoms->r[iOff][1] += dt * s->atoms->p[iOff][1] * invMass;
      drace_read(&dt, _tid, 1, 2800);
      drace_read(&s, _tid, 1, 2800);
      drace_read(&s->atoms->p[iOff][2], _tid, 1, 2800);
      drace_read(&s->atoms->r[iOff][2], _tid, 1, 2800);
      drace_write(&s->atoms->r[iOff][2], _tid, 1, 2800);
      s->atoms->r[iOff][2] += dt * s->atoms->p[iOff][2] * invMass;
    }
  }
}
void kineticEnergy(SimFlat *s) {
  real_t eLocal[2];
  real_t kenergy = 0.0;
  eLocal[0] = s->ePotential;
  eLocal[1] = 0;
#pragma omp parallel for reduction(+ : kenergy)
  for (int iBox = 0; iBox < s->boxes->nLocalBoxes; iBox++) {
    int _tid = omp_get_thread_num();
    drace_read(&s, _tid, 1, 2813);
    for (int iOff = MAXATOMS * iBox, ii = 0; ii < s->boxes->nAtoms[iBox];
         ii++, iOff++) {
      drace_read(&s->atoms->iSpecies[iOff], _tid, 1, 2813);
      int iSpecies = s->atoms->iSpecies[iOff];
      drace_read(&s, _tid, 1, 2814);
      drace_read(&s->species[iSpecies].mass, _tid, 1, 2814);
      real_t invMass = 0.5 / s->species[iSpecies].mass;
      drace_read(&s->atoms->p[iOff][0], _tid, 1, 2815);
      drace_read(&s->atoms->p[iOff][1], _tid, 1, 2816);
      drace_read(&s->atoms->p[iOff][2], _tid, 1, 2817);
      kenergy += (s->atoms->p[iOff][0] * s->atoms->p[iOff][0] +
                  s->atoms->p[iOff][1] * s->atoms->p[iOff][1] +
                  s->atoms->p[iOff][2] * s->atoms->p[iOff][2]) *
                 invMass;
    }
  }
  eLocal[1] = kenergy;
  real_t eSum[2];
  startTimer(commReduceTimer);
  addRealParallel(eLocal, eSum, 2);
  stopTimer(commReduceTimer);
  s->ePotential = eSum[0];
  s->eKinetic = eSum[1];
}
void redistributeAtoms(SimFlat *sim) {
  updateLinkCells(sim->boxes, sim->atoms);
  startTimer(atomHaloTimer);
  haloExchange(sim->atomExchange, sim);
  stopTimer(atomHaloTimer);
#pragma omp parallel for
  for (int ii = 0; ii < sim->boxes->nTotalBoxes; ++ii) {
    sortAtomsInCell(sim->atoms, sim->boxes, ii);
  }
}
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifndef CoMD_info_hpp
#define CoMD_info_hpp
#define CoMD_VARIANT "CoMD-openmp"
#define CoMD_HOSTNAME "vm"
#define CoMD_KERNEL_NAME "'Linux'"
#define CoMD_KERNEL_RELEASE "'6.18.44-fc-v114'"
#define CoMD_PROCESSOR "'x86_64'"
#define CoMD_COMPILER "'/usr/bin/clang'"
#define CoMD_COMPILER_VERSION "'Ubuntu clang version 18.1.3 (1ubuntu1)'"
#define CoMD_CFLAGS "'-std=c99 -fopenmp -DDOUBLE'"
#define CoMD_LDFLAGS "''"
#endif
FILE *yamlFile = NULL;
static const char *CoMDVersion = "1.1";
static const char *CoMDVariant = CoMD_VARIANT;
static void getTimeString(char *timestring) {
  time_t rawtime;
  struct tm *timeinfo;
  time(&rawtime);
  timeinfo = localtime(&rawtime);
  sprintf(timestring, "%4d-%02i-%02d, %02d:%02d:%02d", timeinfo->tm_year + 1900,
          timeinfo->tm_mon + 1, timeinfo->tm_mday, timeinfo->tm_hour,
          timeinfo->tm_min, timeinfo->tm_sec);
}
void yamlBegin(void) {
  if (!printRank()) {
    return;
  }
  char filename[64];
  time_t rawtime;
  time(&rawtime);
  struct tm *ptm = localtime(&rawtime);
  char sdate[25];
  sprintf(sdate, "%04d:%02d:%02d-%02d:%02d:%02d", ptm->tm_year + 1900,
          ptm->tm_mon + 1, ptm->tm_mday, ptm->tm_hour, ptm->tm_min,
          ptm->tm_sec);
  sprintf(filename, "%s.%s.yaml", CoMDVariant, sdate);
  yamlFile = fopen(filename, "w");
}
void yamlAppInfo(FILE *file) {
  int numThreads = omp_get_max_threads();
  if (!printRank()) {
    return;
  }
  printSeparator(file);
  fprintf(file, "Mini-Application Name    : %s\n", CoMDVariant);
  fprintf(file, "Mini-Application Version : %s\n", CoMDVersion);
  fprintf(file, "Platform:\n");
  fprintf(file, "  hostname: %s\n", CoMD_HOSTNAME);
  fprintf(file, "  kernel name: %s\n", CoMD_KERNEL_NAME);
  fprintf(file, "  kernel release: %s\n", CoMD_KERNEL_RELEASE);
  fprintf(file, "  processor: %s\n", CoMD_PROCESSOR);
  fprintf(file, "Build:\n");
  fprintf(file, "  CC: %s\n", CoMD_COMPILER);
  fprintf(file, "  compiler version: %s\n", CoMD_COMPILER_VERSION);
  fprintf(file, "  CFLAGS: %s\n", CoMD_CFLAGS);
  fprintf(file, "  LDFLAGS: %s\n", CoMD_LDFLAGS);
  fprintf(file, "  using MPI: %s\n", builtWithMpi() ? "true" : "false");
  fprintf(file, "  Threading: OpenMP (%d threads) \n", numThreads);
  fprintf(file, "  Double Precision: %s\n",
          (sizeof(real_t) == sizeof(double) ? "true" : "false"));
  char timestring[32];
  getTimeString(timestring);
  fprintf(file, "Run Date/Time: %s\n", timestring);
  fprintf(file, "\n");
  fflush(file);
}
void yamlEnd(void) {
  if (!printRank()) {
    return;
  }
  fclose(yamlFile);
}
void printSeparator(FILE *file) { fprintf(file, "\n"); }
