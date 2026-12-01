#include "drace_c.h"
#define USE_MPI 0
#include <climits>
#include <vector>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/time.h>
#include <iostream>
#include <unistd.h>
#if _OPENMP
#include <omp.h>
#endif
#if !defined(USE_MPI)
#error "You should specify USE_MPI=0 or USE_MPI=1 on the compile line"
#endif
#if USE_MPI
#include <mpi.h>
#define SEDOV_SYNC_POS_VEL_EARLY 1
#endif
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <vector>
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
typedef float real4;
typedef double real8;
typedef long double real10;
typedef int32_t Int4_t;
typedef int64_t Int8_t;
typedef Int4_t Index_t;
typedef real8 Real_t;
typedef Int4_t Int_t;
enum { VolumeError = -1, QStopError = -2 };
inline real4 SQRT(real4 arg) { return sqrtf(arg); }
inline real8 SQRT(real8 arg) { return sqrt(arg); }
inline real10 SQRT(real10 arg) { return sqrtl(arg); }
inline real4 CBRT(real4 arg) { return cbrtf(arg); }
inline real8 CBRT(real8 arg) { return cbrt(arg); }
inline real10 CBRT(real10 arg) { return cbrtl(arg); }
inline real4 FABS(real4 arg) { return fabsf(arg); }
inline real8 FABS(real8 arg) { return fabs(arg); }
inline real10 FABS(real10 arg) { return fabsl(arg); }
#define XI_M 0x00007
#define XI_M_SYMM 0x00001
#define XI_M_FREE 0x00002
#define XI_M_COMM 0x00004
#define XI_P 0x00038
#define XI_P_SYMM 0x00008
#define XI_P_FREE 0x00010
#define XI_P_COMM 0x00020
#define ETA_M 0x001c0
#define ETA_M_SYMM 0x00040
#define ETA_M_FREE 0x00080
#define ETA_M_COMM 0x00100
#define ETA_P 0x00e00
#define ETA_P_SYMM 0x00200
#define ETA_P_FREE 0x00400
#define ETA_P_COMM 0x00800
#define ZETA_M 0x07000
#define ZETA_M_SYMM 0x01000
#define ZETA_M_FREE 0x02000
#define ZETA_M_COMM 0x04000
#define ZETA_P 0x38000
#define ZETA_P_SYMM 0x08000
#define ZETA_P_FREE 0x10000
#define ZETA_P_COMM 0x20000
#define MSG_COMM_SBN 1024
#define MSG_SYNC_POS_VEL 2048
#define MSG_MONOQ 3072
#define MAX_FIELDS_PER_MPI_COMM 6
#define CACHE_COHERENCE_PAD_REAL (128 / sizeof(Real_t))
#define CACHE_ALIGN_REAL(n)                                                    \
  (((n) + (CACHE_COHERENCE_PAD_REAL - 1)) & ~(CACHE_COHERENCE_PAD_REAL - 1))
template <typename T> T *Allocate(size_t size) {
  return static_cast<T *>(malloc(sizeof(T) * size));
}
template <typename T> void Release(T **ptr) {
  if (*ptr != NULL) {
    free(*ptr);
    *ptr = NULL;
  }
}
class Domain {
public:
  Domain(Int_t numRanks, Index_t colLoc, Index_t rowLoc, Index_t planeLoc,
         Index_t nx, Int_t tp, Int_t nr, Int_t balance, Int_t cost);
  ~Domain();
  void AllocateNodePersistent(Int_t numNode) {
    m_x.resize(numNode);
    m_y.resize(numNode);
    m_z.resize(numNode);
    m_xd.resize(numNode);
    m_yd.resize(numNode);
    m_zd.resize(numNode);
    m_xdd.resize(numNode);
    m_ydd.resize(numNode);
    m_zdd.resize(numNode);
    m_fx.resize(numNode);
    m_fy.resize(numNode);
    m_fz.resize(numNode);
    m_nodalMass.resize(numNode);
  }
  void AllocateElemPersistent(Int_t numElem) {
    m_nodelist.resize(8 * numElem);
    m_lxim.resize(numElem);
    m_lxip.resize(numElem);
    m_letam.resize(numElem);
    m_letap.resize(numElem);
    m_lzetam.resize(numElem);
    m_lzetap.resize(numElem);
    m_elemBC.resize(numElem);
    m_e.resize(numElem);
    m_p.resize(numElem);
    m_q.resize(numElem);
    m_ql.resize(numElem);
    m_qq.resize(numElem);
    m_v.resize(numElem);
    m_volo.resize(numElem);
    m_delv.resize(numElem);
    m_vdov.resize(numElem);
    m_arealg.resize(numElem);
    m_ss.resize(numElem);
    m_elemMass.resize(numElem);
    m_vnew.resize(numElem);
  }
  void AllocateGradients(Int_t numElem, Int_t allElem) {
    m_delx_xi = Allocate<Real_t>(numElem);
    m_delx_eta = Allocate<Real_t>(numElem);
    m_delx_zeta = Allocate<Real_t>(numElem);
    m_delv_xi = Allocate<Real_t>(allElem);
    m_delv_eta = Allocate<Real_t>(allElem);
    m_delv_zeta = Allocate<Real_t>(allElem);
  }
  void DeallocateGradients() {
    Release(&m_delx_zeta);
    Release(&m_delx_eta);
    Release(&m_delx_xi);
    Release(&m_delv_zeta);
    Release(&m_delv_eta);
    Release(&m_delv_xi);
  }
  void AllocateStrains(Int_t numElem) {
    m_dxx = Allocate<Real_t>(numElem);
    m_dyy = Allocate<Real_t>(numElem);
    m_dzz = Allocate<Real_t>(numElem);
  }
  void DeallocateStrains() {
    Release(&m_dzz);
    Release(&m_dyy);
    Release(&m_dxx);
  }
  Real_t &x(Index_t idx) { return m_x[idx]; }
  Real_t &y(Index_t idx) { return m_y[idx]; }
  Real_t &z(Index_t idx) { return m_z[idx]; }
  Real_t &xd(Index_t idx) { return m_xd[idx]; }
  Real_t &yd(Index_t idx) { return m_yd[idx]; }
  Real_t &zd(Index_t idx) { return m_zd[idx]; }
  Real_t &xdd(Index_t idx) { return m_xdd[idx]; }
  Real_t &ydd(Index_t idx) { return m_ydd[idx]; }
  Real_t &zdd(Index_t idx) { return m_zdd[idx]; }
  Real_t &fx(Index_t idx) { return m_fx[idx]; }
  Real_t &fy(Index_t idx) { return m_fy[idx]; }
  Real_t &fz(Index_t idx) { return m_fz[idx]; }
  Real_t &nodalMass(Index_t idx) { return m_nodalMass[idx]; }
  Index_t symmX(Index_t idx) { return m_symmX[idx]; }
  Index_t symmY(Index_t idx) { return m_symmY[idx]; }
  Index_t symmZ(Index_t idx) { return m_symmZ[idx]; }
  bool symmXempty() {
    drace_read(&m_symmX, omp_get_thread_num(), 9, 170);
    return m_symmX.empty(); //phase id:9
  }
  bool symmYempty() {
    drace_read(&m_symmY, omp_get_thread_num(), 9, 171);
    return m_symmY.empty(); //phase id:9
  }
  bool symmZempty() {
    drace_read(&m_symmZ, omp_get_thread_num(), 9, 172);
    return m_symmZ.empty(); //phase id:9
  }
  Index_t &regElemSize(Index_t idx) { return m_regElemSize[idx]; }
  Index_t &regNumList(Index_t idx) { return m_regNumList[idx]; }
  Index_t *regNumList() { return &m_regNumList[0]; }
  Index_t *regElemlist(Int_t r) { return m_regElemlist[r]; }
  Index_t &regElemlist(Int_t r, Index_t idx) { return m_regElemlist[r][idx]; }
  Index_t *nodelist(Index_t idx) { return &m_nodelist[Index_t(8) * idx]; }
  Index_t &lxim(Index_t idx) { return m_lxim[idx]; }
  Index_t &lxip(Index_t idx) { return m_lxip[idx]; }
  Index_t &letam(Index_t idx) { return m_letam[idx]; }
  Index_t &letap(Index_t idx) { return m_letap[idx]; }
  Index_t &lzetam(Index_t idx) { return m_lzetam[idx]; }
  Index_t &lzetap(Index_t idx) { return m_lzetap[idx]; }
  Int_t &elemBC(Index_t idx) { return m_elemBC[idx]; }
  Real_t &dxx(Index_t idx) { return m_dxx[idx]; }
  Real_t &dyy(Index_t idx) { return m_dyy[idx]; }
  Real_t &dzz(Index_t idx) { return m_dzz[idx]; }
  Real_t &vnew(Index_t idx) { return m_vnew[idx]; }
  Real_t &delv_xi(Index_t idx) { return m_delv_xi[idx]; }
  Real_t &delv_eta(Index_t idx) { return m_delv_eta[idx]; }
  Real_t &delv_zeta(Index_t idx) { return m_delv_zeta[idx]; }
  Real_t &delx_xi(Index_t idx) { return m_delx_xi[idx]; }
  Real_t &delx_eta(Index_t idx) { return m_delx_eta[idx]; }
  Real_t &delx_zeta(Index_t idx) { return m_delx_zeta[idx]; }
  Real_t &e(Index_t idx) { return m_e[idx]; }
  Real_t &p(Index_t idx) { return m_p[idx]; }
  Real_t &q(Index_t idx) { return m_q[idx]; }
  Real_t &ql(Index_t idx) { return m_ql[idx]; }
  Real_t &qq(Index_t idx) { return m_qq[idx]; }
  Real_t &v(Index_t idx) { return m_v[idx]; }
  Real_t &delv(Index_t idx) { return m_delv[idx]; }
  Real_t &volo(Index_t idx) { return m_volo[idx]; }
  Real_t &vdov(Index_t idx) { return m_vdov[idx]; }
  Real_t &arealg(Index_t idx) { return m_arealg[idx]; }
  Real_t &ss(Index_t idx) { return m_ss[idx]; }
  Real_t &elemMass(Index_t idx) { return m_elemMass[idx]; }
  Index_t nodeElemCount(Index_t idx) {
    return m_nodeElemStart[idx + 1] - m_nodeElemStart[idx];
  }
  Index_t *nodeElemCornerList(Index_t idx) {
    return &m_nodeElemCornerList[m_nodeElemStart[idx]];
  }
  Real_t u_cut() const { return m_u_cut; }
  Real_t e_cut() const { return m_e_cut; }
  Real_t p_cut() const { return m_p_cut; }
  Real_t q_cut() const { return m_q_cut; }
  Real_t v_cut() const { return m_v_cut; }
  Real_t hgcoef() const { return m_hgcoef; }
  Real_t qstop() const { return m_qstop; }
  Real_t monoq_max_slope() const { return m_monoq_max_slope; }
  Real_t monoq_limiter_mult() const { return m_monoq_limiter_mult; }
  Real_t ss4o3() const { return m_ss4o3; }
  Real_t qlc_monoq() const { return m_qlc_monoq; }
  Real_t qqc_monoq() const { return m_qqc_monoq; }
  Real_t qqc() const { return m_qqc; }
  Real_t eosvmax() const { return m_eosvmax; }
  Real_t eosvmin() const { return m_eosvmin; }
  Real_t pmin() const { return m_pmin; }
  Real_t emin() const { return m_emin; }
  Real_t dvovmax() const { return m_dvovmax; }
  Real_t refdens() const { return m_refdens; }
  Real_t &time() { return m_time; }
  Real_t &deltatime() { return m_deltatime; }
  Real_t &deltatimemultlb() { return m_deltatimemultlb; }
  Real_t &deltatimemultub() { return m_deltatimemultub; }
  Real_t &stoptime() { return m_stoptime; }
  Real_t &dtcourant() { return m_dtcourant; }
  Real_t &dthydro() { return m_dthydro; }
  Real_t &dtmax() { return m_dtmax; }
  Real_t &dtfixed() { return m_dtfixed; }
  Int_t &cycle() { return m_cycle; }
  Index_t &numRanks() { return m_numRanks; }
  Index_t &colLoc() { return m_colLoc; }
  Index_t &rowLoc() { return m_rowLoc; }
  Index_t &planeLoc() { return m_planeLoc; }
  Index_t &tp() { return m_tp; }
  Index_t &sizeX() { return m_sizeX; }
  Index_t &sizeY() { return m_sizeY; }
  Index_t &sizeZ() { return m_sizeZ; }
  Index_t &numReg() { return m_numReg; }
  Int_t &cost() { return m_cost; }
  Index_t &numElem() { return m_numElem; }
  Index_t &numNode() { return m_numNode; }
  Index_t &maxPlaneSize() { return m_maxPlaneSize; }
  Index_t &maxEdgeSize() { return m_maxEdgeSize; }
#if USE_MPI
  Real_t *commDataSend;
  Real_t *commDataRecv;
  MPI_Request recvRequest[26];
  MPI_Request sendRequest[26];
#endif
private:
  void BuildMesh(Int_t nx, Int_t edgeNodes, Int_t edgeElems);
  void SetupThreadSupportStructures();
  void CreateRegionIndexSets(Int_t nreg, Int_t balance);
  void SetupCommBuffers(Int_t edgeNodes);
  void SetupSymmetryPlanes(Int_t edgeNodes);
  void SetupElementConnectivities(Int_t edgeElems);
  void SetupBoundaryConditions(Int_t edgeElems);
  std::vector<Real_t> m_x;
  std::vector<Real_t> m_y;
  std::vector<Real_t> m_z;
  std::vector<Real_t> m_xd;
  std::vector<Real_t> m_yd;
  std::vector<Real_t> m_zd;
  std::vector<Real_t> m_xdd;
  std::vector<Real_t> m_ydd;
  std::vector<Real_t> m_zdd;
  std::vector<Real_t> m_fx;
  std::vector<Real_t> m_fy;
  std::vector<Real_t> m_fz;
  std::vector<Real_t> m_nodalMass;
  std::vector<Index_t> m_symmX;
  std::vector<Index_t> m_symmY;
  std::vector<Index_t> m_symmZ;
  Int_t m_numReg;
  Int_t m_cost;
  Index_t *m_regElemSize;
  Index_t *m_regNumList;
  Index_t **m_regElemlist;
  std::vector<Index_t> m_nodelist;
  std::vector<Index_t> m_lxim;
  std::vector<Index_t> m_lxip;
  std::vector<Index_t> m_letam;
  std::vector<Index_t> m_letap;
  std::vector<Index_t> m_lzetam;
  std::vector<Index_t> m_lzetap;
  std::vector<Int_t> m_elemBC;
  Real_t *m_dxx;
  Real_t *m_dyy;
  Real_t *m_dzz;
  Real_t *m_delv_xi;
  Real_t *m_delv_eta;
  Real_t *m_delv_zeta;
  Real_t *m_delx_xi;
  Real_t *m_delx_eta;
  Real_t *m_delx_zeta;
  std::vector<Real_t> m_e;
  std::vector<Real_t> m_p;
  std::vector<Real_t> m_q;
  std::vector<Real_t> m_ql;
  std::vector<Real_t> m_qq;
  std::vector<Real_t> m_v;
  std::vector<Real_t> m_volo;
  std::vector<Real_t> m_vnew;
  std::vector<Real_t> m_delv;
  std::vector<Real_t> m_vdov;
  std::vector<Real_t> m_arealg;
  std::vector<Real_t> m_ss;
  std::vector<Real_t> m_elemMass;
  const Real_t m_e_cut;
  const Real_t m_p_cut;
  const Real_t m_q_cut;
  const Real_t m_v_cut;
  const Real_t m_u_cut;
  const Real_t m_hgcoef;
  const Real_t m_ss4o3;
  const Real_t m_qstop;
  const Real_t m_monoq_max_slope;
  const Real_t m_monoq_limiter_mult;
  const Real_t m_qlc_monoq;
  const Real_t m_qqc_monoq;
  const Real_t m_qqc;
  const Real_t m_eosvmax;
  const Real_t m_eosvmin;
  const Real_t m_pmin;
  const Real_t m_emin;
  const Real_t m_dvovmax;
  const Real_t m_refdens;
  Real_t m_dtcourant;
  Real_t m_dthydro;
  Int_t m_cycle;
  Real_t m_dtfixed;
  Real_t m_time;
  Real_t m_deltatime;
  Real_t m_deltatimemultlb;
  Real_t m_deltatimemultub;
  Real_t m_dtmax;
  Real_t m_stoptime;
  Int_t m_numRanks;
  Index_t m_colLoc;
  Index_t m_rowLoc;
  Index_t m_planeLoc;
  Index_t m_tp;
  Index_t m_sizeX;
  Index_t m_sizeY;
  Index_t m_sizeZ;
  Index_t m_numElem;
  Index_t m_numNode;
  Index_t m_maxPlaneSize;
  Index_t m_maxEdgeSize;
  Index_t *m_nodeElemStart;
  Index_t *m_nodeElemCornerList;
  Index_t m_rowMin, m_rowMax;
  Index_t m_colMin, m_colMax;
  Index_t m_planeMin, m_planeMax;
};
typedef Real_t &(Domain::*Domain_member)(Index_t);
struct cmdLineOpts {
  Int_t its;
  Int_t nx;
  Int_t numReg;
  Int_t numFiles;
  Int_t showProg;
  Int_t quiet;
  Int_t viz;
  Int_t cost;
  Int_t balance;
};
Real_t CalcElemVolume(const Real_t x[8], const Real_t y[8], const Real_t z[8]);
void ParseCommandLineOptions(int argc, char *argv[], Int_t myRank,
                             struct cmdLineOpts *opts);
void VerifyAndWriteFinalOutput(Real_t elapsed_time, Domain &locDom, Int_t nx,
                               Int_t numRanks);
void DumpToVisit(Domain &domain, int numFiles, int myRank, int numRanks);
void CommRecv(Domain &domain, Int_t msgType, Index_t xferFields, Index_t dx,
              Index_t dy, Index_t dz, bool doRecv, bool planeOnly);
void CommSend(Domain &domain, Int_t msgType, Index_t xferFields,
              Domain_member *fieldData, Index_t dx, Index_t dy, Index_t dz,
              bool doSend, bool planeOnly);
void CommSBN(Domain &domain, Int_t xferFields, Domain_member *fieldData);
void CommSyncPosVel(Domain &domain);
void CommMonoQ(Domain &domain);
void InitMeshDecomp(Int_t numRanks, Int_t myRank, Int_t *col, Int_t *row,
                    Int_t *plane, Int_t *side);
static inline void TimeIncrement(Domain &domain) {
  Real_t targetdt = domain.stoptime() - domain.time();
  if ((domain.dtfixed() <= Real_t(0.0)) && (domain.cycle() != Int_t(0))) {
    Real_t ratio;
    Real_t olddt = domain.deltatime();
    Real_t gnewdt = Real_t(1.0e+20);
    Real_t newdt;
    if (domain.dtcourant() < gnewdt) {
      gnewdt = domain.dtcourant() / Real_t(2.0);
    }
    if (domain.dthydro() < gnewdt) {
      gnewdt = domain.dthydro() * Real_t(2.0) / Real_t(3.0);
    }
#if USE_MPI
    MPI_Allreduce(&gnewdt, &newdt, 1,
                  ((sizeof(Real_t) == 4) ? MPI_FLOAT : MPI_DOUBLE), MPI_MIN,
                  MPI_COMM_WORLD);
#else
    newdt = gnewdt;
#endif
    ratio = newdt / olddt;
    if (ratio >= Real_t(1.0)) {
      if (ratio < domain.deltatimemultlb()) {
        newdt = olddt;
      } else if (ratio > domain.deltatimemultub()) {
        newdt = olddt * domain.deltatimemultub();
      }
    }
    if (newdt > domain.dtmax()) {
      newdt = domain.dtmax();
    }
    domain.deltatime() = newdt;
  }
  if ((targetdt > domain.deltatime()) &&
      (targetdt < (Real_t(4.0) * domain.deltatime() / Real_t(3.0)))) {
    targetdt = Real_t(2.0) * domain.deltatime() / Real_t(3.0);
  }
  if (targetdt < domain.deltatime()) {
    domain.deltatime() = targetdt;
  }
  domain.time() += domain.deltatime();
  ++domain.cycle();
}
static inline void CollectDomainNodesToElemNodes(Domain &domain,
                                                 const Index_t *elemToNode,
                                                 Real_t elemX[8],
                                                 Real_t elemY[8],
                                                 Real_t elemZ[8]) {
  Index_t nd0i = elemToNode[0];
  Index_t nd1i = elemToNode[1];
  Index_t nd2i = elemToNode[2];
  Index_t nd3i = elemToNode[3];
  Index_t nd4i = elemToNode[4];
  Index_t nd5i = elemToNode[5];
  Index_t nd6i = elemToNode[6];
  Index_t nd7i = elemToNode[7];
  drace_read(&domain.x(nd0i), omp_get_thread_num(), 1, 453);
  elemX[0] = domain.x(nd0i);
  drace_read(&domain.x(nd1i), omp_get_thread_num(), 1, 454);
  elemX[1] = domain.x(nd1i);
  drace_read(&domain.x(nd2i), omp_get_thread_num(), 1, 455);
  elemX[2] = domain.x(nd2i);
  drace_read(&domain.x(nd3i), omp_get_thread_num(), 1, 456);
  elemX[3] = domain.x(nd3i);
  drace_read(&domain.x(nd4i), omp_get_thread_num(), 1, 457);
  elemX[4] = domain.x(nd4i);
  drace_read(&domain.x(nd5i), omp_get_thread_num(), 1, 458);
  elemX[5] = domain.x(nd5i);
  drace_read(&domain.x(nd6i), omp_get_thread_num(), 1, 459);
  elemX[6] = domain.x(nd6i);
  drace_read(&domain.x(nd7i), omp_get_thread_num(), 1, 460);
  elemX[7] = domain.x(nd7i);
  drace_read(&domain.y(nd0i), omp_get_thread_num(), 1, 461);
  elemY[0] = domain.y(nd0i);
  drace_read(&domain.y(nd1i), omp_get_thread_num(), 1, 462);
  elemY[1] = domain.y(nd1i);
  drace_read(&domain.y(nd2i), omp_get_thread_num(), 1, 463);
  elemY[2] = domain.y(nd2i);
  drace_read(&domain.y(nd3i), omp_get_thread_num(), 1, 464);
  elemY[3] = domain.y(nd3i);
  drace_read(&domain.y(nd4i), omp_get_thread_num(), 1, 465);
  elemY[4] = domain.y(nd4i);
  drace_read(&domain.y(nd5i), omp_get_thread_num(), 1, 466);
  elemY[5] = domain.y(nd5i);
  drace_read(&domain.y(nd6i), omp_get_thread_num(), 1, 467);
  elemY[6] = domain.y(nd6i);
  drace_read(&domain.y(nd7i), omp_get_thread_num(), 1, 468);
  elemY[7] = domain.y(nd7i);
  drace_read(&domain.z(nd0i), omp_get_thread_num(), 1, 469);
  elemZ[0] = domain.z(nd0i);
  drace_read(&domain.z(nd1i), omp_get_thread_num(), 1, 470);
  elemZ[1] = domain.z(nd1i);
  drace_read(&domain.z(nd2i), omp_get_thread_num(), 1, 471);
  elemZ[2] = domain.z(nd2i);
  drace_read(&domain.z(nd3i), omp_get_thread_num(), 1, 472);
  elemZ[3] = domain.z(nd3i);
  drace_read(&domain.z(nd4i), omp_get_thread_num(), 1, 473);
  elemZ[4] = domain.z(nd4i);
  drace_read(&domain.z(nd5i), omp_get_thread_num(), 1, 474);
  elemZ[5] = domain.z(nd5i);
  drace_read(&domain.z(nd6i), omp_get_thread_num(), 1, 475);
  elemZ[6] = domain.z(nd6i);
  drace_read(&domain.z(nd7i), omp_get_thread_num(), 1, 476);
  elemZ[7] = domain.z(nd7i);
}
static inline void InitStressTermsForElems(Domain &domain, Real_t *sigxx,
                                           Real_t *sigyy, Real_t *sigzz,
                                           Index_t numElem) {
#pragma omp parallel for firstprivate(numElem)
  for (Index_t i = 0; i < numElem; ++i) { //phase id:1
    drace_read(&domain.p(i), omp_get_thread_num(), 1, 483);
    drace_read(&domain.q(i), omp_get_thread_num(), 1, 483);
    drace_write(&sigzz[i], omp_get_thread_num(), 1, 483);
    drace_write(&sigyy[i], omp_get_thread_num(), 1, 483);
    drace_write(&sigxx[i], omp_get_thread_num(), 1, 483);
    sigxx[i] = sigyy[i] = sigzz[i] = -domain.p(i) - domain.q(i); //phase id:1
  } //phase id:1
}
static inline void CalcElemShapeFunctionDerivatives(Real_t const x[],
                                                    Real_t const y[],
                                                    Real_t const z[],
                                                    Real_t b[][8],
                                                    Real_t *const volume) {
  const Real_t x0 = x[0];
  const Real_t x1 = x[1];
  const Real_t x2 = x[2];
  const Real_t x3 = x[3];
  const Real_t x4 = x[4];
  const Real_t x5 = x[5];
  const Real_t x6 = x[6];
  const Real_t x7 = x[7];
  const Real_t y0 = y[0];
  const Real_t y1 = y[1];
  const Real_t y2 = y[2];
  const Real_t y3 = y[3];
  const Real_t y4 = y[4];
  const Real_t y5 = y[5];
  const Real_t y6 = y[6];
  const Real_t y7 = y[7];
  const Real_t z0 = z[0];
  const Real_t z1 = z[1];
  const Real_t z2 = z[2];
  const Real_t z3 = z[3];
  const Real_t z4 = z[4];
  const Real_t z5 = z[5];
  const Real_t z6 = z[6];
  const Real_t z7 = z[7];
  Real_t fjxxi, fjxet, fjxze;
  Real_t fjyxi, fjyet, fjyze;
  Real_t fjzxi, fjzet, fjzze;
  Real_t cjxxi, cjxet, cjxze;
  Real_t cjyxi, cjyet, cjyze;
  Real_t cjzxi, cjzet, cjzze;
  fjxxi = Real_t(.125) * ((x6 - x0) + (x5 - x3) - (x7 - x1) - (x4 - x2));
  fjxet = Real_t(.125) * ((x6 - x0) - (x5 - x3) + (x7 - x1) - (x4 - x2));
  fjxze = Real_t(.125) * ((x6 - x0) + (x5 - x3) + (x7 - x1) + (x4 - x2));
  fjyxi = Real_t(.125) * ((y6 - y0) + (y5 - y3) - (y7 - y1) - (y4 - y2));
  fjyet = Real_t(.125) * ((y6 - y0) - (y5 - y3) + (y7 - y1) - (y4 - y2));
  fjyze = Real_t(.125) * ((y6 - y0) + (y5 - y3) + (y7 - y1) + (y4 - y2));
  fjzxi = Real_t(.125) * ((z6 - z0) + (z5 - z3) - (z7 - z1) - (z4 - z2));
  fjzet = Real_t(.125) * ((z6 - z0) - (z5 - z3) + (z7 - z1) - (z4 - z2));
  fjzze = Real_t(.125) * ((z6 - z0) + (z5 - z3) + (z7 - z1) + (z4 - z2));
  cjxxi = (fjyet * fjzze) - (fjzet * fjyze);
  cjxet = -(fjyxi * fjzze) + (fjzxi * fjyze);
  cjxze = (fjyxi * fjzet) - (fjzxi * fjyet);
  cjyxi = -(fjxet * fjzze) + (fjzet * fjxze);
  cjyet = (fjxxi * fjzze) - (fjzxi * fjxze);
  cjyze = -(fjxxi * fjzet) + (fjzxi * fjxet);
  cjzxi = (fjxet * fjyze) - (fjyet * fjxze);
  cjzet = -(fjxxi * fjyze) + (fjyxi * fjxze);
  cjzze = (fjxxi * fjyet) - (fjyxi * fjxet);
  b[0][0] = -cjxxi - cjxet - cjxze;
  b[0][1] = cjxxi - cjxet - cjxze;
  b[0][2] = cjxxi + cjxet - cjxze;
  b[0][3] = -cjxxi + cjxet - cjxze;
  b[0][4] = -b[0][2];
  b[0][5] = -b[0][3];
  b[0][6] = -b[0][0];
  b[0][7] = -b[0][1];
  b[1][0] = -cjyxi - cjyet - cjyze;
  b[1][1] = cjyxi - cjyet - cjyze;
  b[1][2] = cjyxi + cjyet - cjyze;
  b[1][3] = -cjyxi + cjyet - cjyze;
  b[1][4] = -b[1][2];
  b[1][5] = -b[1][3];
  b[1][6] = -b[1][0];
  b[1][7] = -b[1][1];
  b[2][0] = -cjzxi - cjzet - cjzze;
  b[2][1] = cjzxi - cjzet - cjzze;
  b[2][2] = cjzxi + cjzet - cjzze;
  b[2][3] = -cjzxi + cjzet - cjzze;
  b[2][4] = -b[2][2];
  b[2][5] = -b[2][3];
  b[2][6] = -b[2][0];
  b[2][7] = -b[2][1];
  *volume = Real_t(8.) * (fjxet * cjxet + fjyet * cjyet + fjzet * cjzet);
}
static inline void SumElemFaceNormal(
    Real_t *normalX0, Real_t *normalY0, Real_t *normalZ0, Real_t *normalX1,
    Real_t *normalY1, Real_t *normalZ1, Real_t *normalX2, Real_t *normalY2,
    Real_t *normalZ2, Real_t *normalX3, Real_t *normalY3, Real_t *normalZ3,
    const Real_t x0, const Real_t y0, const Real_t z0, const Real_t x1,
    const Real_t y1, const Real_t z1, const Real_t x2, const Real_t y2,
    const Real_t z2, const Real_t x3, const Real_t y3, const Real_t z3) {
  Real_t bisectX0 = Real_t(0.5) * (x3 + x2 - x1 - x0);
  Real_t bisectY0 = Real_t(0.5) * (y3 + y2 - y1 - y0);
  Real_t bisectZ0 = Real_t(0.5) * (z3 + z2 - z1 - z0);
  Real_t bisectX1 = Real_t(0.5) * (x2 + x1 - x3 - x0);
  Real_t bisectY1 = Real_t(0.5) * (y2 + y1 - y3 - y0);
  Real_t bisectZ1 = Real_t(0.5) * (z2 + z1 - z3 - z0);
  Real_t areaX = Real_t(0.25) * (bisectY0 * bisectZ1 - bisectZ0 * bisectY1);
  Real_t areaY = Real_t(0.25) * (bisectZ0 * bisectX1 - bisectX0 * bisectZ1);
  Real_t areaZ = Real_t(0.25) * (bisectX0 * bisectY1 - bisectY0 * bisectX1);
  *normalX0 += areaX;
  *normalX1 += areaX;
  *normalX2 += areaX;
  *normalX3 += areaX;
  *normalY0 += areaY;
  *normalY1 += areaY;
  *normalY2 += areaY;
  *normalY3 += areaY;
  *normalZ0 += areaZ;
  *normalZ1 += areaZ;
  *normalZ2 += areaZ;
  *normalZ3 += areaZ;
}
static inline void CalcElemNodeNormals(Real_t pfx[8], Real_t pfy[8],
                                       Real_t pfz[8], const Real_t x[8],
                                       const Real_t y[8], const Real_t z[8]) {
  for (Index_t i = 0; i < 8; ++i) {
    pfx[i] = Real_t(0.0);
    pfy[i] = Real_t(0.0);
    pfz[i] = Real_t(0.0);
  }
  SumElemFaceNormal(&pfx[0], &pfy[0], &pfz[0], &pfx[1], &pfy[1], &pfz[1],
                    &pfx[2], &pfy[2], &pfz[2], &pfx[3], &pfy[3], &pfz[3], x[0],
                    y[0], z[0], x[1], y[1], z[1], x[2], y[2], z[2], x[3], y[3],
                    z[3]);
  SumElemFaceNormal(&pfx[0], &pfy[0], &pfz[0], &pfx[4], &pfy[4], &pfz[4],
                    &pfx[5], &pfy[5], &pfz[5], &pfx[1], &pfy[1], &pfz[1], x[0],
                    y[0], z[0], x[4], y[4], z[4], x[5], y[5], z[5], x[1], y[1],
                    z[1]);
  SumElemFaceNormal(&pfx[1], &pfy[1], &pfz[1], &pfx[5], &pfy[5], &pfz[5],
                    &pfx[6], &pfy[6], &pfz[6], &pfx[2], &pfy[2], &pfz[2], x[1],
                    y[1], z[1], x[5], y[5], z[5], x[6], y[6], z[6], x[2], y[2],
                    z[2]);
  SumElemFaceNormal(&pfx[2], &pfy[2], &pfz[2], &pfx[6], &pfy[6], &pfz[6],
                    &pfx[7], &pfy[7], &pfz[7], &pfx[3], &pfy[3], &pfz[3], x[2],
                    y[2], z[2], x[6], y[6], z[6], x[7], y[7], z[7], x[3], y[3],
                    z[3]);
  SumElemFaceNormal(&pfx[3], &pfy[3], &pfz[3], &pfx[7], &pfy[7], &pfz[7],
                    &pfx[4], &pfy[4], &pfz[4], &pfx[0], &pfy[0], &pfz[0], x[3],
                    y[3], z[3], x[7], y[7], z[7], x[4], y[4], z[4], x[0], y[0],
                    z[0]);
  SumElemFaceNormal(&pfx[4], &pfy[4], &pfz[4], &pfx[7], &pfy[7], &pfz[7],
                    &pfx[6], &pfy[6], &pfz[6], &pfx[5], &pfy[5], &pfz[5], x[4],
                    y[4], z[4], x[7], y[7], z[7], x[6], y[6], z[6], x[5], y[5],
                    z[5]);
}
static inline void
SumElemStressesToNodeForces(const Real_t B[][8], const Real_t stress_xx,
                            const Real_t stress_yy, const Real_t stress_zz,
                            Real_t fx[], Real_t fy[], Real_t fz[]) {
  for (Index_t i = 0; i < 8; i++) {
    fx[i] = -(stress_xx * B[0][i]);
    fy[i] = -(stress_yy * B[1][i]);
    fz[i] = -(stress_zz * B[2][i]);
  }
}
static inline void IntegrateStressForElems(Domain &domain, Real_t *sigxx,
                                           Real_t *sigyy, Real_t *sigzz,
                                           Real_t *determ, Index_t numElem,
                                           Index_t numNode) {
#if _OPENMP
  Index_t numthreads = omp_get_max_threads();
#else
  Index_t numthreads = 1;
#endif
  Index_t numElem8 = numElem * 8;
  Real_t *fx_elem;
  Real_t *fy_elem;
  Real_t *fz_elem;
  Real_t fx_local[8];
  Real_t fy_local[8];
  Real_t fz_local[8];
  if (numthreads > 1) {
    fx_elem = Allocate<Real_t>(numElem8);
    fy_elem = Allocate<Real_t>(numElem8);
    fz_elem = Allocate<Real_t>(numElem8);
  }
#pragma omp parallel for firstprivate(numElem)
  for (Index_t k = 0; k < numElem; ++k) { //phase id:2
    const Index_t *const elemToNode = domain.nodelist(k); //phase id:2
    Real_t B[3][8]; //phase id:2
    Real_t x_local[8]; //phase id:2
    Real_t y_local[8]; //phase id:2
    Real_t z_local[8]; //phase id:2
    CollectDomainNodesToElemNodes(domain, elemToNode, x_local, y_local, //phase id:2
                                  z_local); //phase id:2
    drace_write(&determ[k], omp_get_thread_num(), 2, 667);
    CalcElemShapeFunctionDerivatives(x_local, y_local, z_local, B, &determ[k]); //phase id:2
    CalcElemNodeNormals(B[0], B[1], B[2], x_local, y_local, z_local); //phase id:2
    drace_read(&numthreads, omp_get_thread_num(), 2, 669);
    if (numthreads > 1) { //phase id:2
      drace_read(&sigxx[k], omp_get_thread_num(), 2, 670);
      drace_read(&sigyy[k], omp_get_thread_num(), 2, 670);
      drace_read(&sigzz[k], omp_get_thread_num(), 2, 670);
      drace_write(&fx_elem[k * 8], omp_get_thread_num(), 2, 671);
      drace_write(&fy_elem[k * 8], omp_get_thread_num(), 2, 671);
      drace_write(&fz_elem[k * 8], omp_get_thread_num(), 2, 672);
      SumElemStressesToNodeForces(B, sigxx[k], sigyy[k], sigzz[k], //phase id:2
                                  &fx_elem[k * 8], &fy_elem[k * 8], //phase id:2
                                  &fz_elem[k * 8]); //phase id:2
    } else { //phase id:2
      drace_read(&sigxx[k], omp_get_thread_num(), 2, 674);
      drace_read(&sigyy[k], omp_get_thread_num(), 2, 674);
      drace_read(&sigzz[k], omp_get_thread_num(), 2, 674);
      drace_write(fx_local, omp_get_thread_num(), 2, 674);
      drace_write(fy_local, omp_get_thread_num(), 2, 675);
      drace_write(fz_local, omp_get_thread_num(), 2, 675);
      SumElemStressesToNodeForces(B, sigxx[k], sigyy[k], sigzz[k], fx_local, //phase id:2
                                  fy_local, fz_local); //phase id:2
      for (Index_t lnode = 0; lnode < 8; ++lnode) { //phase id:2
        drace_read((void *)&elemToNode[lnode], omp_get_thread_num(), 2, 677);
        Index_t gnode = elemToNode[lnode]; //phase id:2
        drace_read(&fx_local[lnode], omp_get_thread_num(), 2, 678);
        drace_read(&domain.fx(gnode), omp_get_thread_num(), 2, 678);
        drace_write(&domain.fx(gnode), omp_get_thread_num(), 2, 678);
        domain.fx(gnode) += fx_local[lnode]; //phase id:2
        drace_read(&fy_local[lnode], omp_get_thread_num(), 2, 679);
        drace_read(&domain.fy(gnode), omp_get_thread_num(), 2, 679);
        drace_write(&domain.fy(gnode), omp_get_thread_num(), 2, 679);
        domain.fy(gnode) += fy_local[lnode]; //phase id:2
        drace_read(&fz_local[lnode], omp_get_thread_num(), 2, 680);
        drace_read(&domain.fz(gnode), omp_get_thread_num(), 2, 680);
        drace_write(&domain.fz(gnode), omp_get_thread_num(), 2, 680);
        domain.fz(gnode) += fz_local[lnode]; //phase id:2
      } //phase id:2
    } //phase id:2
  } //phase id:2
  if (numthreads > 1) {
#pragma omp parallel for firstprivate(numNode)
    for (Index_t gnode = 0; gnode < numNode; ++gnode) { //phase id:3
      Index_t count = domain.nodeElemCount(gnode); //phase id:3
      Index_t *cornerList = domain.nodeElemCornerList(gnode); //phase id:3
      Real_t fx_tmp = Real_t(0.0); //phase id:3
      Real_t fy_tmp = Real_t(0.0); //phase id:3
      Real_t fz_tmp = Real_t(0.0); //phase id:3
      for (Index_t i = 0; i < count; ++i) { //phase id:3
        drace_read(&cornerList[i], omp_get_thread_num(), 3, 693);
        Index_t ielem = cornerList[i]; //phase id:3
        drace_read(&fx_elem[ielem], omp_get_thread_num(), 3, 694);
        fx_tmp += fx_elem[ielem]; //phase id:3
        drace_read(&fy_elem[ielem], omp_get_thread_num(), 3, 695);
        fy_tmp += fy_elem[ielem]; //phase id:3
        drace_read(&fz_elem[ielem], omp_get_thread_num(), 3, 696);
        fz_tmp += fz_elem[ielem]; //phase id:3
      } //phase id:3
      drace_write(&domain.fx(gnode), omp_get_thread_num(), 3, 698);
      domain.fx(gnode) = fx_tmp; //phase id:3
      drace_write(&domain.fy(gnode), omp_get_thread_num(), 3, 699);
      domain.fy(gnode) = fy_tmp; //phase id:3
      drace_write(&domain.fz(gnode), omp_get_thread_num(), 3, 700);
      domain.fz(gnode) = fz_tmp; //phase id:3
    } //phase id:3
    Release(&fz_elem);
    Release(&fy_elem);
    Release(&fx_elem);
  }
}
static inline void VoluDer(const Real_t x0, const Real_t x1, const Real_t x2,
                           const Real_t x3, const Real_t x4, const Real_t x5,
                           const Real_t y0, const Real_t y1, const Real_t y2,
                           const Real_t y3, const Real_t y4, const Real_t y5,
                           const Real_t z0, const Real_t z1, const Real_t z2,
                           const Real_t z3, const Real_t z4, const Real_t z5,
                           Real_t *dvdx, Real_t *dvdy, Real_t *dvdz) {
  const Real_t twelfth = Real_t(1.0) / Real_t(12.0);
  *dvdx = (y1 + y2) * (z0 + z1) - (y0 + y1) * (z1 + z2) +
          (y0 + y4) * (z3 + z4) - (y3 + y4) * (z0 + z4) -
          (y2 + y5) * (z3 + z5) + (y3 + y5) * (z2 + z5);
  *dvdy = -(x1 + x2) * (z0 + z1) + (x0 + x1) * (z1 + z2) -
          (x0 + x4) * (z3 + z4) + (x3 + x4) * (z0 + z4) +
          (x2 + x5) * (z3 + z5) - (x3 + x5) * (z2 + z5);
  *dvdz = -(y1 + y2) * (x0 + x1) + (y0 + y1) * (x1 + x2) -
          (y0 + y4) * (x3 + x4) + (y3 + y4) * (x0 + x4) +
          (y2 + y5) * (x3 + x5) - (y3 + y5) * (x2 + x5);
  *dvdx *= twelfth;
  *dvdy *= twelfth;
  *dvdz *= twelfth;
}
static inline void CalcElemVolumeDerivative(Real_t dvdx[8], Real_t dvdy[8],
                                            Real_t dvdz[8], const Real_t x[8],
                                            const Real_t y[8],
                                            const Real_t z[8]) {
  VoluDer(x[1], x[2], x[3], x[4], x[5], x[7], y[1], y[2], y[3], y[4], y[5],
          y[7], z[1], z[2], z[3], z[4], z[5], z[7], &dvdx[0], &dvdy[0],
          &dvdz[0]);
  VoluDer(x[0], x[1], x[2], x[7], x[4], x[6], y[0], y[1], y[2], y[7], y[4],
          y[6], z[0], z[1], z[2], z[7], z[4], z[6], &dvdx[3], &dvdy[3],
          &dvdz[3]);
  VoluDer(x[3], x[0], x[1], x[6], x[7], x[5], y[3], y[0], y[1], y[6], y[7],
          y[5], z[3], z[0], z[1], z[6], z[7], z[5], &dvdx[2], &dvdy[2],
          &dvdz[2]);
  VoluDer(x[2], x[3], x[0], x[5], x[6], x[4], y[2], y[3], y[0], y[5], y[6],
          y[4], z[2], z[3], z[0], z[5], z[6], z[4], &dvdx[1], &dvdy[1],
          &dvdz[1]);
  VoluDer(x[7], x[6], x[5], x[0], x[3], x[1], y[7], y[6], y[5], y[0], y[3],
          y[1], z[7], z[6], z[5], z[0], z[3], z[1], &dvdx[4], &dvdy[4],
          &dvdz[4]);
  VoluDer(x[4], x[7], x[6], x[1], x[0], x[2], y[4], y[7], y[6], y[1], y[0],
          y[2], z[4], z[7], z[6], z[1], z[0], z[2], &dvdx[5], &dvdy[5],
          &dvdz[5]);
  VoluDer(x[5], x[4], x[7], x[2], x[1], x[3], y[5], y[4], y[7], y[2], y[1],
          y[3], z[5], z[4], z[7], z[2], z[1], z[3], &dvdx[6], &dvdy[6],
          &dvdz[6]);
  VoluDer(x[6], x[5], x[4], x[3], x[2], x[0], y[6], y[5], y[4], y[3], y[2],
          y[0], z[6], z[5], z[4], z[3], z[2], z[0], &dvdx[7], &dvdy[7],
          &dvdz[7]);
}
static inline void CalcElemFBHourglassForce(Real_t *xd, Real_t *yd, Real_t *zd,
                                            Real_t hourgam[][4],
                                            Real_t coefficient, Real_t *hgfx,
                                            Real_t *hgfy, Real_t *hgfz) {
  Real_t hxx[4];
  for (Index_t i = 0; i < 4; i++) {
    hxx[i] = hourgam[0][i] * xd[0] + hourgam[1][i] * xd[1] +
             hourgam[2][i] * xd[2] + hourgam[3][i] * xd[3] +
             hourgam[4][i] * xd[4] + hourgam[5][i] * xd[5] +
             hourgam[6][i] * xd[6] + hourgam[7][i] * xd[7];
  }
  for (Index_t i = 0; i < 8; i++) {
    hgfx[i] = coefficient * (hourgam[i][0] * hxx[0] + hourgam[i][1] * hxx[1] +
                             hourgam[i][2] * hxx[2] + hourgam[i][3] * hxx[3]);
  }
  for (Index_t i = 0; i < 4; i++) {
    hxx[i] = hourgam[0][i] * yd[0] + hourgam[1][i] * yd[1] +
             hourgam[2][i] * yd[2] + hourgam[3][i] * yd[3] +
             hourgam[4][i] * yd[4] + hourgam[5][i] * yd[5] +
             hourgam[6][i] * yd[6] + hourgam[7][i] * yd[7];
  }
  for (Index_t i = 0; i < 8; i++) {
    hgfy[i] = coefficient * (hourgam[i][0] * hxx[0] + hourgam[i][1] * hxx[1] +
                             hourgam[i][2] * hxx[2] + hourgam[i][3] * hxx[3]);
  }
  for (Index_t i = 0; i < 4; i++) {
    hxx[i] = hourgam[0][i] * zd[0] + hourgam[1][i] * zd[1] +
             hourgam[2][i] * zd[2] + hourgam[3][i] * zd[3] +
             hourgam[4][i] * zd[4] + hourgam[5][i] * zd[5] +
             hourgam[6][i] * zd[6] + hourgam[7][i] * zd[7];
  }
  for (Index_t i = 0; i < 8; i++) {
    hgfz[i] = coefficient * (hourgam[i][0] * hxx[0] + hourgam[i][1] * hxx[1] +
                             hourgam[i][2] * hxx[2] + hourgam[i][3] * hxx[3]);
  }
}
static inline void CalcFBHourglassForceForElems(Domain &domain, Real_t *determ,
                                                Real_t *x8n, Real_t *y8n,
                                                Real_t *z8n, Real_t *dvdx,
                                                Real_t *dvdy, Real_t *dvdz,
                                                Real_t hourg, Index_t numElem,
                                                Index_t numNode) {
#if _OPENMP
  Index_t numthreads = omp_get_max_threads();
#else
  Index_t numthreads = 1;
#endif
  Index_t numElem8 = numElem * 8;
  Real_t *fx_elem;
  Real_t *fy_elem;
  Real_t *fz_elem;
  if (numthreads > 1) {
    fx_elem = Allocate<Real_t>(numElem8);
    fy_elem = Allocate<Real_t>(numElem8);
    fz_elem = Allocate<Real_t>(numElem8);
  }
  Real_t gamma[4][8];
  gamma[0][0] = Real_t(1.);
  gamma[0][1] = Real_t(1.);
  gamma[0][2] = Real_t(-1.);
  gamma[0][3] = Real_t(-1.);
  gamma[0][4] = Real_t(-1.);
  gamma[0][5] = Real_t(-1.);
  gamma[0][6] = Real_t(1.);
  gamma[0][7] = Real_t(1.);
  gamma[1][0] = Real_t(1.);
  gamma[1][1] = Real_t(-1.);
  gamma[1][2] = Real_t(-1.);
  gamma[1][3] = Real_t(1.);
  gamma[1][4] = Real_t(-1.);
  gamma[1][5] = Real_t(1.);
  gamma[1][6] = Real_t(1.);
  gamma[1][7] = Real_t(-1.);
  gamma[2][0] = Real_t(1.);
  gamma[2][1] = Real_t(-1.);
  gamma[2][2] = Real_t(1.);
  gamma[2][3] = Real_t(-1.);
  gamma[2][4] = Real_t(1.);
  gamma[2][5] = Real_t(-1.);
  gamma[2][6] = Real_t(1.);
  gamma[2][7] = Real_t(-1.);
  gamma[3][0] = Real_t(-1.);
  gamma[3][1] = Real_t(1.);
  gamma[3][2] = Real_t(-1.);
  gamma[3][3] = Real_t(1.);
  gamma[3][4] = Real_t(1.);
  gamma[3][5] = Real_t(-1.);
  gamma[3][6] = Real_t(1.);
  gamma[3][7] = Real_t(-1.);
#pragma omp parallel for firstprivate(numElem, hourg)
  for (Index_t i2 = 0; i2 < numElem; ++i2) { //phase id:6
    Real_t *fx_local, *fy_local, *fz_local; //phase id:6
    Real_t hgfx[8], hgfy[8], hgfz[8]; //phase id:6
    Real_t coefficient; //phase id:6
    Real_t hourgam[8][4]; //phase id:6
    Real_t xd1[8], yd1[8], zd1[8]; //phase id:6
    const Index_t *elemToNode = domain.nodelist(i2); //phase id:6
    Index_t i3 = 8 * i2; //phase id:6
    drace_read(&determ[i2], omp_get_thread_num(), 6, 855);
    Real_t volinv = Real_t(1.0) / determ[i2]; //phase id:6
    Real_t ss1, mass1, volume13; //phase id:6
    for (Index_t i1 = 0; i1 < 4; ++i1) { //phase id:6
      drace_read(&x8n[i3], omp_get_thread_num(), 6, 859);
      drace_read(&gamma[i1][0], omp_get_thread_num(), 6, 859);
      drace_read(&x8n[i3 + 1], omp_get_thread_num(), 6, 859);
      drace_read(&gamma[i1][1], omp_get_thread_num(), 6, 859);
      drace_read(&x8n[i3 + 2], omp_get_thread_num(), 6, 860);
      drace_read(&gamma[i1][2], omp_get_thread_num(), 6, 860);
      drace_read(&x8n[i3 + 3], omp_get_thread_num(), 6, 860);
      drace_read(&gamma[i1][3], omp_get_thread_num(), 6, 860);
      drace_read(&x8n[i3 + 4], omp_get_thread_num(), 6, 861);
      drace_read(&gamma[i1][4], omp_get_thread_num(), 6, 861);
      drace_read(&x8n[i3 + 5], omp_get_thread_num(), 6, 861);
      drace_read(&gamma[i1][5], omp_get_thread_num(), 6, 861);
      drace_read(&x8n[i3 + 6], omp_get_thread_num(), 6, 862);
      drace_read(&gamma[i1][6], omp_get_thread_num(), 6, 862);
      drace_read(&x8n[i3 + 7], omp_get_thread_num(), 6, 862);
      drace_read(&gamma[i1][7], omp_get_thread_num(), 6, 862);
      Real_t hourmodx = //phase id:6
          x8n[i3] * gamma[i1][0] + x8n[i3 + 1] * gamma[i1][1] + //phase id:6
          x8n[i3 + 2] * gamma[i1][2] + x8n[i3 + 3] * gamma[i1][3] + //phase id:6
          x8n[i3 + 4] * gamma[i1][4] + x8n[i3 + 5] * gamma[i1][5] + //phase id:6
          x8n[i3 + 6] * gamma[i1][6] + x8n[i3 + 7] * gamma[i1][7]; //phase id:6
      drace_read(&y8n[i3], omp_get_thread_num(), 6, 864);
      drace_read(&gamma[i1][0], omp_get_thread_num(), 6, 864);
      drace_read(&y8n[i3 + 1], omp_get_thread_num(), 6, 864);
      drace_read(&gamma[i1][1], omp_get_thread_num(), 6, 864);
      drace_read(&y8n[i3 + 2], omp_get_thread_num(), 6, 865);
      drace_read(&gamma[i1][2], omp_get_thread_num(), 6, 865);
      drace_read(&y8n[i3 + 3], omp_get_thread_num(), 6, 865);
      drace_read(&gamma[i1][3], omp_get_thread_num(), 6, 865);
      drace_read(&y8n[i3 + 4], omp_get_thread_num(), 6, 866);
      drace_read(&gamma[i1][4], omp_get_thread_num(), 6, 866);
      drace_read(&y8n[i3 + 5], omp_get_thread_num(), 6, 866);
      drace_read(&gamma[i1][5], omp_get_thread_num(), 6, 866);
      drace_read(&y8n[i3 + 6], omp_get_thread_num(), 6, 867);
      drace_read(&gamma[i1][6], omp_get_thread_num(), 6, 867);
      drace_read(&y8n[i3 + 7], omp_get_thread_num(), 6, 867);
      drace_read(&gamma[i1][7], omp_get_thread_num(), 6, 867);
      Real_t hourmody = //phase id:6
          y8n[i3] * gamma[i1][0] + y8n[i3 + 1] * gamma[i1][1] + //phase id:6
          y8n[i3 + 2] * gamma[i1][2] + y8n[i3 + 3] * gamma[i1][3] + //phase id:6
          y8n[i3 + 4] * gamma[i1][4] + y8n[i3 + 5] * gamma[i1][5] + //phase id:6
          y8n[i3 + 6] * gamma[i1][6] + y8n[i3 + 7] * gamma[i1][7]; //phase id:6
      drace_read(&z8n[i3], omp_get_thread_num(), 6, 869);
      drace_read(&gamma[i1][0], omp_get_thread_num(), 6, 869);
      drace_read(&z8n[i3 + 1], omp_get_thread_num(), 6, 869);
      drace_read(&gamma[i1][1], omp_get_thread_num(), 6, 869);
      drace_read(&z8n[i3 + 2], omp_get_thread_num(), 6, 870);
      drace_read(&gamma[i1][2], omp_get_thread_num(), 6, 870);
      drace_read(&z8n[i3 + 3], omp_get_thread_num(), 6, 870);
      drace_read(&gamma[i1][3], omp_get_thread_num(), 6, 870);
      drace_read(&z8n[i3 + 4], omp_get_thread_num(), 6, 871);
      drace_read(&gamma[i1][4], omp_get_thread_num(), 6, 871);
      drace_read(&z8n[i3 + 5], omp_get_thread_num(), 6, 871);
      drace_read(&gamma[i1][5], omp_get_thread_num(), 6, 871);
      drace_read(&z8n[i3 + 6], omp_get_thread_num(), 6, 872);
      drace_read(&gamma[i1][6], omp_get_thread_num(), 6, 872);
      drace_read(&z8n[i3 + 7], omp_get_thread_num(), 6, 872);
      drace_read(&gamma[i1][7], omp_get_thread_num(), 6, 872);
      Real_t hourmodz = //phase id:6
          z8n[i3] * gamma[i1][0] + z8n[i3 + 1] * gamma[i1][1] + //phase id:6
          z8n[i3 + 2] * gamma[i1][2] + z8n[i3 + 3] * gamma[i1][3] + //phase id:6
          z8n[i3 + 4] * gamma[i1][4] + z8n[i3 + 5] * gamma[i1][5] + //phase id:6
          z8n[i3 + 6] * gamma[i1][6] + z8n[i3 + 7] * gamma[i1][7]; //phase id:6
      drace_read(&gamma[i1][0], omp_get_thread_num(), 6, 874);
      drace_read(&dvdx[i3], omp_get_thread_num(), 6, 874);
      drace_read(&dvdy[i3], omp_get_thread_num(), 6, 874);
      drace_read(&dvdz[i3], omp_get_thread_num(), 6, 875);
      hourgam[0][i1] = //phase id:6
          gamma[i1][0] - volinv * (dvdx[i3] * hourmodx + dvdy[i3] * hourmody + //phase id:6
                                   dvdz[i3] * hourmodz); //phase id:6
      drace_read(&gamma[i1][1], omp_get_thread_num(), 6, 876);
      drace_read(&dvdx[i3 + 1], omp_get_thread_num(), 6, 876);
      drace_read(&dvdy[i3 + 1], omp_get_thread_num(), 6, 877);
      drace_read(&dvdz[i3 + 1], omp_get_thread_num(), 6, 878);
      hourgam[1][i1] = gamma[i1][1] - volinv * (dvdx[i3 + 1] * hourmodx + //phase id:6
                                                dvdy[i3 + 1] * hourmody + //phase id:6
                                                dvdz[i3 + 1] * hourmodz); //phase id:6
      drace_read(&gamma[i1][2], omp_get_thread_num(), 6, 879);
      drace_read(&dvdx[i3 + 2], omp_get_thread_num(), 6, 879);
      drace_read(&dvdy[i3 + 2], omp_get_thread_num(), 6, 880);
      drace_read(&dvdz[i3 + 2], omp_get_thread_num(), 6, 881);
      hourgam[2][i1] = gamma[i1][2] - volinv * (dvdx[i3 + 2] * hourmodx + //phase id:6
                                                dvdy[i3 + 2] * hourmody + //phase id:6
                                                dvdz[i3 + 2] * hourmodz); //phase id:6
      drace_read(&gamma[i1][3], omp_get_thread_num(), 6, 882);
      drace_read(&dvdx[i3 + 3], omp_get_thread_num(), 6, 882);
      drace_read(&dvdy[i3 + 3], omp_get_thread_num(), 6, 883);
      drace_read(&dvdz[i3 + 3], omp_get_thread_num(), 6, 884);
      hourgam[3][i1] = gamma[i1][3] - volinv * (dvdx[i3 + 3] * hourmodx + //phase id:6
                                                dvdy[i3 + 3] * hourmody + //phase id:6
                                                dvdz[i3 + 3] * hourmodz); //phase id:6
      drace_read(&gamma[i1][4], omp_get_thread_num(), 6, 885);
      drace_read(&dvdx[i3 + 4], omp_get_thread_num(), 6, 885);
      drace_read(&dvdy[i3 + 4], omp_get_thread_num(), 6, 886);
      drace_read(&dvdz[i3 + 4], omp_get_thread_num(), 6, 887);
      hourgam[4][i1] = gamma[i1][4] - volinv * (dvdx[i3 + 4] * hourmodx + //phase id:6
                                                dvdy[i3 + 4] * hourmody + //phase id:6
                                                dvdz[i3 + 4] * hourmodz); //phase id:6
      drace_read(&gamma[i1][5], omp_get_thread_num(), 6, 888);
      drace_read(&dvdx[i3 + 5], omp_get_thread_num(), 6, 888);
      drace_read(&dvdy[i3 + 5], omp_get_thread_num(), 6, 889);
      drace_read(&dvdz[i3 + 5], omp_get_thread_num(), 6, 890);
      hourgam[5][i1] = gamma[i1][5] - volinv * (dvdx[i3 + 5] * hourmodx + //phase id:6
                                                dvdy[i3 + 5] * hourmody + //phase id:6
                                                dvdz[i3 + 5] * hourmodz); //phase id:6
      drace_read(&gamma[i1][6], omp_get_thread_num(), 6, 891);
      drace_read(&dvdx[i3 + 6], omp_get_thread_num(), 6, 891);
      drace_read(&dvdy[i3 + 6], omp_get_thread_num(), 6, 892);
      drace_read(&dvdz[i3 + 6], omp_get_thread_num(), 6, 893);
      hourgam[6][i1] = gamma[i1][6] - volinv * (dvdx[i3 + 6] * hourmodx + //phase id:6
                                                dvdy[i3 + 6] * hourmody + //phase id:6
                                                dvdz[i3 + 6] * hourmodz); //phase id:6
      drace_read(&gamma[i1][7], omp_get_thread_num(), 6, 894);
      drace_read(&dvdx[i3 + 7], omp_get_thread_num(), 6, 894);
      drace_read(&dvdy[i3 + 7], omp_get_thread_num(), 6, 895);
      drace_read(&dvdz[i3 + 7], omp_get_thread_num(), 6, 896);
      hourgam[7][i1] = gamma[i1][7] - volinv * (dvdx[i3 + 7] * hourmodx + //phase id:6
                                                dvdy[i3 + 7] * hourmody + //phase id:6
                                                dvdz[i3 + 7] * hourmodz); //phase id:6
    } //phase id:6
    drace_read(&domain.ss(i2), omp_get_thread_num(), 6, 898);
    ss1 = domain.ss(i2); //phase id:6
    drace_read(&domain.elemMass(i2), omp_get_thread_num(), 6, 899);
    mass1 = domain.elemMass(i2); //phase id:6
    drace_read(&determ[i2], omp_get_thread_num(), 6, 900);
    volume13 = CBRT(determ[i2]); //phase id:6
    drace_read((void *)&elemToNode[0], omp_get_thread_num(), 6, 901);
    Index_t n0si2 = elemToNode[0]; //phase id:6
    drace_read((void *)&elemToNode[1], omp_get_thread_num(), 6, 902);
    Index_t n1si2 = elemToNode[1]; //phase id:6
    drace_read((void *)&elemToNode[2], omp_get_thread_num(), 6, 903);
    Index_t n2si2 = elemToNode[2]; //phase id:6
    drace_read((void *)&elemToNode[3], omp_get_thread_num(), 6, 904);
    Index_t n3si2 = elemToNode[3]; //phase id:6
    drace_read((void *)&elemToNode[4], omp_get_thread_num(), 6, 905);
    Index_t n4si2 = elemToNode[4]; //phase id:6
    drace_read((void *)&elemToNode[5], omp_get_thread_num(), 6, 906);
    Index_t n5si2 = elemToNode[5]; //phase id:6
    drace_read((void *)&elemToNode[6], omp_get_thread_num(), 6, 907);
    Index_t n6si2 = elemToNode[6]; //phase id:6
    drace_read((void *)&elemToNode[7], omp_get_thread_num(), 6, 908);
    Index_t n7si2 = elemToNode[7]; //phase id:6
    drace_read(&domain.xd(n0si2), omp_get_thread_num(), 6, 909);
    xd1[0] = domain.xd(n0si2); //phase id:6
    drace_read(&domain.xd(n1si2), omp_get_thread_num(), 6, 910);
    xd1[1] = domain.xd(n1si2); //phase id:6
    drace_read(&domain.xd(n2si2), omp_get_thread_num(), 6, 911);
    xd1[2] = domain.xd(n2si2); //phase id:6
    drace_read(&domain.xd(n3si2), omp_get_thread_num(), 6, 912);
    xd1[3] = domain.xd(n3si2); //phase id:6
    drace_read(&domain.xd(n4si2), omp_get_thread_num(), 6, 913);
    xd1[4] = domain.xd(n4si2); //phase id:6
    drace_read(&domain.xd(n5si2), omp_get_thread_num(), 6, 914);
    xd1[5] = domain.xd(n5si2); //phase id:6
    drace_read(&domain.xd(n6si2), omp_get_thread_num(), 6, 915);
    xd1[6] = domain.xd(n6si2); //phase id:6
    drace_read(&domain.xd(n7si2), omp_get_thread_num(), 6, 916);
    xd1[7] = domain.xd(n7si2); //phase id:6
    drace_read(&domain.yd(n0si2), omp_get_thread_num(), 6, 917);
    yd1[0] = domain.yd(n0si2); //phase id:6
    drace_read(&domain.yd(n1si2), omp_get_thread_num(), 6, 918);
    yd1[1] = domain.yd(n1si2); //phase id:6
    drace_read(&domain.yd(n2si2), omp_get_thread_num(), 6, 919);
    yd1[2] = domain.yd(n2si2); //phase id:6
    drace_read(&domain.yd(n3si2), omp_get_thread_num(), 6, 920);
    yd1[3] = domain.yd(n3si2); //phase id:6
    drace_read(&domain.yd(n4si2), omp_get_thread_num(), 6, 921);
    yd1[4] = domain.yd(n4si2); //phase id:6
    drace_read(&domain.yd(n5si2), omp_get_thread_num(), 6, 922);
    yd1[5] = domain.yd(n5si2); //phase id:6
    drace_read(&domain.yd(n6si2), omp_get_thread_num(), 6, 923);
    yd1[6] = domain.yd(n6si2); //phase id:6
    drace_read(&domain.yd(n7si2), omp_get_thread_num(), 6, 924);
    yd1[7] = domain.yd(n7si2); //phase id:6
    drace_read(&domain.zd(n0si2), omp_get_thread_num(), 6, 925);
    zd1[0] = domain.zd(n0si2); //phase id:6
    drace_read(&domain.zd(n1si2), omp_get_thread_num(), 6, 926);
    zd1[1] = domain.zd(n1si2); //phase id:6
    drace_read(&domain.zd(n2si2), omp_get_thread_num(), 6, 927);
    zd1[2] = domain.zd(n2si2); //phase id:6
    drace_read(&domain.zd(n3si2), omp_get_thread_num(), 6, 928);
    zd1[3] = domain.zd(n3si2); //phase id:6
    drace_read(&domain.zd(n4si2), omp_get_thread_num(), 6, 929);
    zd1[4] = domain.zd(n4si2); //phase id:6
    drace_read(&domain.zd(n5si2), omp_get_thread_num(), 6, 930);
    zd1[5] = domain.zd(n5si2); //phase id:6
    drace_read(&domain.zd(n6si2), omp_get_thread_num(), 6, 931);
    zd1[6] = domain.zd(n6si2); //phase id:6
    drace_read(&domain.zd(n7si2), omp_get_thread_num(), 6, 932);
    zd1[7] = domain.zd(n7si2); //phase id:6
    coefficient = -hourg * Real_t(0.01) * ss1 * mass1 / volume13; //phase id:6
    CalcElemFBHourglassForce(xd1, yd1, zd1, hourgam, coefficient, hgfx, hgfy, //phase id:6
                             hgfz); //phase id:6
    drace_read(&numthreads, omp_get_thread_num(), 6, 936);
    if (numthreads > 1) { //phase id:6
      drace_read(&fx_elem, omp_get_thread_num(), 6, 937);
      fx_local = &fx_elem[i3]; //phase id:6
      drace_write(&fx_local[0], omp_get_thread_num(), 6, 938);
      fx_local[0] = hgfx[0]; //phase id:6
      drace_write(&fx_local[1], omp_get_thread_num(), 6, 939);
      fx_local[1] = hgfx[1]; //phase id:6
      drace_write(&fx_local[2], omp_get_thread_num(), 6, 940);
      fx_local[2] = hgfx[2]; //phase id:6
      drace_write(&fx_local[3], omp_get_thread_num(), 6, 941);
      fx_local[3] = hgfx[3]; //phase id:6
      drace_write(&fx_local[4], omp_get_thread_num(), 6, 942);
      fx_local[4] = hgfx[4]; //phase id:6
      drace_write(&fx_local[5], omp_get_thread_num(), 6, 943);
      fx_local[5] = hgfx[5]; //phase id:6
      drace_write(&fx_local[6], omp_get_thread_num(), 6, 944);
      fx_local[6] = hgfx[6]; //phase id:6
      drace_write(&fx_local[7], omp_get_thread_num(), 6, 945);
      fx_local[7] = hgfx[7]; //phase id:6
      drace_read(&fy_elem, omp_get_thread_num(), 6, 946);
      fy_local = &fy_elem[i3]; //phase id:6
      drace_write(&fy_local[0], omp_get_thread_num(), 6, 947);
      fy_local[0] = hgfy[0]; //phase id:6
      drace_write(&fy_local[1], omp_get_thread_num(), 6, 948);
      fy_local[1] = hgfy[1]; //phase id:6
      drace_write(&fy_local[2], omp_get_thread_num(), 6, 949);
      fy_local[2] = hgfy[2]; //phase id:6
      drace_write(&fy_local[3], omp_get_thread_num(), 6, 950);
      fy_local[3] = hgfy[3]; //phase id:6
      drace_write(&fy_local[4], omp_get_thread_num(), 6, 951);
      fy_local[4] = hgfy[4]; //phase id:6
      drace_write(&fy_local[5], omp_get_thread_num(), 6, 952);
      fy_local[5] = hgfy[5]; //phase id:6
      drace_write(&fy_local[6], omp_get_thread_num(), 6, 953);
      fy_local[6] = hgfy[6]; //phase id:6
      drace_write(&fy_local[7], omp_get_thread_num(), 6, 954);
      fy_local[7] = hgfy[7]; //phase id:6
      drace_read(&fz_elem, omp_get_thread_num(), 6, 955);
      fz_local = &fz_elem[i3]; //phase id:6
      drace_write(&fz_local[0], omp_get_thread_num(), 6, 956);
      fz_local[0] = hgfz[0]; //phase id:6
      drace_write(&fz_local[1], omp_get_thread_num(), 6, 957);
      fz_local[1] = hgfz[1]; //phase id:6
      drace_write(&fz_local[2], omp_get_thread_num(), 6, 958);
      fz_local[2] = hgfz[2]; //phase id:6
      drace_write(&fz_local[3], omp_get_thread_num(), 6, 959);
      fz_local[3] = hgfz[3]; //phase id:6
      drace_write(&fz_local[4], omp_get_thread_num(), 6, 960);
      fz_local[4] = hgfz[4]; //phase id:6
      drace_write(&fz_local[5], omp_get_thread_num(), 6, 961);
      fz_local[5] = hgfz[5]; //phase id:6
      drace_write(&fz_local[6], omp_get_thread_num(), 6, 962);
      fz_local[6] = hgfz[6]; //phase id:6
      drace_write(&fz_local[7], omp_get_thread_num(), 6, 963);
      fz_local[7] = hgfz[7]; //phase id:6
    } else { //phase id:6
      drace_read(&domain.fx(n0si2), omp_get_thread_num(), 6, 965);
      drace_write(&domain.fx(n0si2), omp_get_thread_num(), 6, 965);
      domain.fx(n0si2) += hgfx[0]; //phase id:6
      drace_read(&domain.fy(n0si2), omp_get_thread_num(), 6, 966);
      drace_write(&domain.fy(n0si2), omp_get_thread_num(), 6, 966);
      domain.fy(n0si2) += hgfy[0]; //phase id:6
      drace_read(&domain.fz(n0si2), omp_get_thread_num(), 6, 967);
      drace_write(&domain.fz(n0si2), omp_get_thread_num(), 6, 967);
      domain.fz(n0si2) += hgfz[0]; //phase id:6
      drace_read(&domain.fx(n1si2), omp_get_thread_num(), 6, 968);
      drace_write(&domain.fx(n1si2), omp_get_thread_num(), 6, 968);
      domain.fx(n1si2) += hgfx[1]; //phase id:6
      drace_read(&domain.fy(n1si2), omp_get_thread_num(), 6, 969);
      drace_write(&domain.fy(n1si2), omp_get_thread_num(), 6, 969);
      domain.fy(n1si2) += hgfy[1]; //phase id:6
      drace_read(&domain.fz(n1si2), omp_get_thread_num(), 6, 970);
      drace_write(&domain.fz(n1si2), omp_get_thread_num(), 6, 970);
      domain.fz(n1si2) += hgfz[1]; //phase id:6
      drace_read(&domain.fx(n2si2), omp_get_thread_num(), 6, 971);
      drace_write(&domain.fx(n2si2), omp_get_thread_num(), 6, 971);
      domain.fx(n2si2) += hgfx[2]; //phase id:6
      drace_read(&domain.fy(n2si2), omp_get_thread_num(), 6, 972);
      drace_write(&domain.fy(n2si2), omp_get_thread_num(), 6, 972);
      domain.fy(n2si2) += hgfy[2]; //phase id:6
      drace_read(&domain.fz(n2si2), omp_get_thread_num(), 6, 973);
      drace_write(&domain.fz(n2si2), omp_get_thread_num(), 6, 973);
      domain.fz(n2si2) += hgfz[2]; //phase id:6
      drace_read(&domain.fx(n3si2), omp_get_thread_num(), 6, 974);
      drace_write(&domain.fx(n3si2), omp_get_thread_num(), 6, 974);
      domain.fx(n3si2) += hgfx[3]; //phase id:6
      drace_read(&domain.fy(n3si2), omp_get_thread_num(), 6, 975);
      drace_write(&domain.fy(n3si2), omp_get_thread_num(), 6, 975);
      domain.fy(n3si2) += hgfy[3]; //phase id:6
      drace_read(&domain.fz(n3si2), omp_get_thread_num(), 6, 976);
      drace_write(&domain.fz(n3si2), omp_get_thread_num(), 6, 976);
      domain.fz(n3si2) += hgfz[3]; //phase id:6
      drace_read(&domain.fx(n4si2), omp_get_thread_num(), 6, 977);
      drace_write(&domain.fx(n4si2), omp_get_thread_num(), 6, 977);
      domain.fx(n4si2) += hgfx[4]; //phase id:6
      drace_read(&domain.fy(n4si2), omp_get_thread_num(), 6, 978);
      drace_write(&domain.fy(n4si2), omp_get_thread_num(), 6, 978);
      domain.fy(n4si2) += hgfy[4]; //phase id:6
      drace_read(&domain.fz(n4si2), omp_get_thread_num(), 6, 979);
      drace_write(&domain.fz(n4si2), omp_get_thread_num(), 6, 979);
      domain.fz(n4si2) += hgfz[4]; //phase id:6
      drace_read(&domain.fx(n5si2), omp_get_thread_num(), 6, 980);
      drace_write(&domain.fx(n5si2), omp_get_thread_num(), 6, 980);
      domain.fx(n5si2) += hgfx[5]; //phase id:6
      drace_read(&domain.fy(n5si2), omp_get_thread_num(), 6, 981);
      drace_write(&domain.fy(n5si2), omp_get_thread_num(), 6, 981);
      domain.fy(n5si2) += hgfy[5]; //phase id:6
      drace_read(&domain.fz(n5si2), omp_get_thread_num(), 6, 982);
      drace_write(&domain.fz(n5si2), omp_get_thread_num(), 6, 982);
      domain.fz(n5si2) += hgfz[5]; //phase id:6
      drace_read(&domain.fx(n6si2), omp_get_thread_num(), 6, 983);
      drace_write(&domain.fx(n6si2), omp_get_thread_num(), 6, 983);
      domain.fx(n6si2) += hgfx[6]; //phase id:6
      drace_read(&domain.fy(n6si2), omp_get_thread_num(), 6, 984);
      drace_write(&domain.fy(n6si2), omp_get_thread_num(), 6, 984);
      domain.fy(n6si2) += hgfy[6]; //phase id:6
      drace_read(&domain.fz(n6si2), omp_get_thread_num(), 6, 985);
      drace_write(&domain.fz(n6si2), omp_get_thread_num(), 6, 985);
      domain.fz(n6si2) += hgfz[6]; //phase id:6
      drace_read(&domain.fx(n7si2), omp_get_thread_num(), 6, 986);
      drace_write(&domain.fx(n7si2), omp_get_thread_num(), 6, 986);
      domain.fx(n7si2) += hgfx[7]; //phase id:6
      drace_read(&domain.fy(n7si2), omp_get_thread_num(), 6, 987);
      drace_write(&domain.fy(n7si2), omp_get_thread_num(), 6, 987);
      domain.fy(n7si2) += hgfy[7]; //phase id:6
      drace_read(&domain.fz(n7si2), omp_get_thread_num(), 6, 988);
      drace_write(&domain.fz(n7si2), omp_get_thread_num(), 6, 988);
      domain.fz(n7si2) += hgfz[7]; //phase id:6
    } //phase id:6
  } //phase id:6
  if (numthreads > 1) {
#pragma omp parallel for firstprivate(numNode)
    for (Index_t gnode = 0; gnode < numNode; ++gnode) { //phase id:7
      Index_t count = domain.nodeElemCount(gnode); //phase id:7
      Index_t *cornerList = domain.nodeElemCornerList(gnode); //phase id:7
      Real_t fx_tmp = Real_t(0.0); //phase id:7
      Real_t fy_tmp = Real_t(0.0); //phase id:7
      Real_t fz_tmp = Real_t(0.0); //phase id:7
      for (Index_t i = 0; i < count; ++i) { //phase id:7
        drace_read(&cornerList[i], omp_get_thread_num(), 7, 1000);
        Index_t ielem = cornerList[i]; //phase id:7
        drace_read(&fx_elem[ielem], omp_get_thread_num(), 7, 1001);
        fx_tmp += fx_elem[ielem]; //phase id:7
        drace_read(&fy_elem[ielem], omp_get_thread_num(), 7, 1002);
        fy_tmp += fy_elem[ielem]; //phase id:7
        drace_read(&fz_elem[ielem], omp_get_thread_num(), 7, 1003);
        fz_tmp += fz_elem[ielem]; //phase id:7
      } //phase id:7
      drace_read(&domain.fx(gnode), omp_get_thread_num(), 7, 1005);
      drace_write(&domain.fx(gnode), omp_get_thread_num(), 7, 1005);
      domain.fx(gnode) += fx_tmp; //phase id:7
      drace_read(&domain.fy(gnode), omp_get_thread_num(), 7, 1006);
      drace_write(&domain.fy(gnode), omp_get_thread_num(), 7, 1006);
      domain.fy(gnode) += fy_tmp; //phase id:7
      drace_read(&domain.fz(gnode), omp_get_thread_num(), 7, 1007);
      drace_write(&domain.fz(gnode), omp_get_thread_num(), 7, 1007);
      domain.fz(gnode) += fz_tmp; //phase id:7
    } //phase id:7
    Release(&fz_elem);
    Release(&fy_elem);
    Release(&fx_elem);
  }
}
static inline void CalcHourglassControlForElems(Domain &domain, Real_t determ[],
                                                Real_t hgcoef) {
  Index_t numElem = domain.numElem();
  Index_t numElem8 = numElem * 8;
  Real_t *dvdx = Allocate<Real_t>(numElem8);
  Real_t *dvdy = Allocate<Real_t>(numElem8);
  Real_t *dvdz = Allocate<Real_t>(numElem8);
  Real_t *x8n = Allocate<Real_t>(numElem8);
  Real_t *y8n = Allocate<Real_t>(numElem8);
  Real_t *z8n = Allocate<Real_t>(numElem8);
#pragma omp parallel for firstprivate(numElem)
  for (Index_t i = 0; i < numElem; ++i) { //phase id:5
    Real_t x1[8], y1[8], z1[8]; //phase id:5
    Real_t pfx[8], pfy[8], pfz[8]; //phase id:5
    Index_t *elemToNode = domain.nodelist(i); //phase id:5
    CollectDomainNodesToElemNodes(domain, elemToNode, x1, y1, z1); //phase id:5
    CalcElemVolumeDerivative(pfx, pfy, pfz, x1, y1, z1); //phase id:5
    for (Index_t ii = 0; ii < 8; ++ii) { //phase id:5
      Index_t jj = 8 * i + ii; //phase id:5
      drace_write(&dvdx[jj], omp_get_thread_num(), 5, 1033);
      dvdx[jj] = pfx[ii]; //phase id:5
      drace_write(&dvdy[jj], omp_get_thread_num(), 5, 1034);
      dvdy[jj] = pfy[ii]; //phase id:5
      drace_write(&dvdz[jj], omp_get_thread_num(), 5, 1035);
      dvdz[jj] = pfz[ii]; //phase id:5
      drace_write(&x8n[jj], omp_get_thread_num(), 5, 1036);
      x8n[jj] = x1[ii]; //phase id:5
      drace_write(&y8n[jj], omp_get_thread_num(), 5, 1037);
      y8n[jj] = y1[ii]; //phase id:5
      drace_write(&z8n[jj], omp_get_thread_num(), 5, 1038);
      z8n[jj] = z1[ii]; //phase id:5
    } //phase id:5
    drace_read(&domain.volo(i), omp_get_thread_num(), 5, 1040);
    drace_read(&domain.v(i), omp_get_thread_num(), 5, 1040);
    drace_write(&determ[i], omp_get_thread_num(), 5, 1040);
    determ[i] = domain.volo(i) * domain.v(i); //phase id:5
    drace_read(&domain.v(i), omp_get_thread_num(), 5, 1041);
    if (domain.v(i) <= Real_t(0.0)) { //phase id:5
#if USE_MPI
      MPI_Abort(MPI_COMM_WORLD, VolumeError); //phase id:5
#else
      exit(VolumeError); //phase id:5
#endif
    } //phase id:5
  } //phase id:5
  if (hgcoef > Real_t(0.)) {
    CalcFBHourglassForceForElems(domain, determ, x8n, y8n, z8n, dvdx, dvdy,
                                 dvdz, hgcoef, numElem, domain.numNode());
  }
  Release(&z8n);
  Release(&y8n);
  Release(&x8n);
  Release(&dvdz);
  Release(&dvdy);
  Release(&dvdx);
  return;
}
static inline void CalcVolumeForceForElems(Domain &domain) {
  Index_t numElem = domain.numElem();
  if (numElem != 0) {
    Real_t hgcoef = domain.hgcoef();
    Real_t *sigxx = Allocate<Real_t>(numElem);
    Real_t *sigyy = Allocate<Real_t>(numElem);
    Real_t *sigzz = Allocate<Real_t>(numElem);
    Real_t *determ = Allocate<Real_t>(numElem);
    InitStressTermsForElems(domain, sigxx, sigyy, sigzz, numElem);
    IntegrateStressForElems(domain, sigxx, sigyy, sigzz, determ, numElem,
                            domain.numNode());
#pragma omp parallel for firstprivate(numElem)
    for (Index_t k = 0; k < numElem; ++k) { //phase id:4
      drace_read(&determ[k], omp_get_thread_num(), 4, 1074);
      if (determ[k] <= Real_t(0.0)) { //phase id:4
#if USE_MPI
        MPI_Abort(MPI_COMM_WORLD, VolumeError); //phase id:4
#else
        exit(VolumeError); //phase id:4
#endif
      } //phase id:4
    } //phase id:4
    CalcHourglassControlForElems(domain, determ, hgcoef);
    Release(&determ);
    Release(&sigzz);
    Release(&sigyy);
    Release(&sigxx);
  }
}
static inline void CalcForceForNodes(Domain &domain) {
  Index_t numNode = domain.numNode();
#if USE_MPI
  CommRecv(domain, MSG_COMM_SBN, 3, domain.sizeX() + 1, domain.sizeY() + 1,
           domain.sizeZ() + 1, true, false);
#endif
#pragma omp parallel for firstprivate(numNode)
  for (Index_t i = 0; i < numNode; ++i) { //phase id:0
    drace_write(&domain.fx(i), omp_get_thread_num(), 0, 1097);
    domain.fx(i) = Real_t(0.0); //phase id:0
    drace_write(&domain.fy(i), omp_get_thread_num(), 0, 1098);
    domain.fy(i) = Real_t(0.0); //phase id:0
    drace_write(&domain.fz(i), omp_get_thread_num(), 0, 1099);
    domain.fz(i) = Real_t(0.0); //phase id:0
  } //phase id:0
  CalcVolumeForceForElems(domain);
#if USE_MPI
  Domain_member fieldData[3];
  fieldData[0] = &Domain::fx;
  fieldData[1] = &Domain::fy;
  fieldData[2] = &Domain::fz;
  CommSend(domain, MSG_COMM_SBN, 3, fieldData, domain.sizeX() + 1,
           domain.sizeY() + 1, domain.sizeZ() + 1, true, false);
  CommSBN(domain, 3, fieldData);
#endif
}
static inline void CalcAccelerationForNodes(Domain &domain, Index_t numNode) {
#pragma omp parallel for firstprivate(numNode)
  for (Index_t i = 0; i < numNode; ++i) { //phase id:8
    drace_read(&domain.fx(i), omp_get_thread_num(), 8, 1115);
    drace_read(&domain.nodalMass(i), omp_get_thread_num(), 8, 1115);
    drace_write(&domain.xdd(i), omp_get_thread_num(), 8, 1115);
    domain.xdd(i) = domain.fx(i) / domain.nodalMass(i); //phase id:8
    drace_read(&domain.fy(i), omp_get_thread_num(), 8, 1116);
    drace_read(&domain.nodalMass(i), omp_get_thread_num(), 8, 1116);
    drace_write(&domain.ydd(i), omp_get_thread_num(), 8, 1116);
    domain.ydd(i) = domain.fy(i) / domain.nodalMass(i); //phase id:8
    drace_read(&domain.fz(i), omp_get_thread_num(), 8, 1117);
    drace_read(&domain.nodalMass(i), omp_get_thread_num(), 8, 1117);
    drace_write(&domain.zdd(i), omp_get_thread_num(), 8, 1117);
    domain.zdd(i) = domain.fz(i) / domain.nodalMass(i); //phase id:8
  } //phase id:8
}
static inline void ApplyAccelerationBoundaryConditionsForNodes(Domain &domain) {
  Index_t size = domain.sizeX();
  Index_t numNodeBC = (size + 1) * (size + 1);
#pragma omp parallel
  { //phase id:9
    if (!domain.symmXempty() != 0) { //phase id:9
#pragma omp for nowait firstprivate(numNodeBC)
      for (Index_t i = 0; i < numNodeBC; ++i) { //phase id:9
        drace_read(&domain.symmX(i), omp_get_thread_num(), 9, 1128);
        drace_write(&domain.xdd(domain.symmX(i)), omp_get_thread_num(), 9, 1128);
        domain.xdd(domain.symmX(i)) = Real_t(0.0); //phase id:9
      } //phase id:9
    } //phase id:9
    if (!domain.symmYempty() != 0) { //phase id:9
#pragma omp for nowait firstprivate(numNodeBC)
      for (Index_t i = 0; i < numNodeBC; ++i) { //phase id:9
        drace_read(&domain.symmY(i), omp_get_thread_num(), 9, 1134);
        drace_write(&domain.ydd(domain.symmY(i)), omp_get_thread_num(), 9, 1134);
        domain.ydd(domain.symmY(i)) = Real_t(0.0); //phase id:9
      } //phase id:9
    } //phase id:9
    if (!domain.symmZempty() != 0) { //phase id:9
#pragma omp for nowait firstprivate(numNodeBC)
      for (Index_t i = 0; i < numNodeBC; ++i) { //phase id:9
        drace_read(&domain.symmZ(i), omp_get_thread_num(), 9, 1140);
        drace_write(&domain.zdd(domain.symmZ(i)), omp_get_thread_num(), 9, 1140);
        domain.zdd(domain.symmZ(i)) = Real_t(0.0); //phase id:9
      } //phase id:9
    } //phase id:10
  } //phase id:10
}
static inline void CalcVelocityForNodes(Domain &domain, const Real_t dt,
                                        const Real_t u_cut, Index_t numNode) {
#pragma omp parallel for firstprivate(numNode)
  for (Index_t i = 0; i < numNode; ++i) { //phase id:11
    Real_t xdtmp, ydtmp, zdtmp; //phase id:11
    drace_read(&domain.xd(i), omp_get_thread_num(), 11, 1150);
    drace_read(&domain.xdd(i), omp_get_thread_num(), 11, 1150);
    xdtmp = domain.xd(i) + domain.xdd(i) * dt; //phase id:11
    if (FABS(xdtmp) < u_cut) { //phase id:11
      xdtmp = Real_t(0.0); //phase id:11
    } //phase id:11
    drace_write(&domain.xd(i), omp_get_thread_num(), 11, 1154);
    domain.xd(i) = xdtmp; //phase id:11
    drace_read(&domain.yd(i), omp_get_thread_num(), 11, 1155);
    drace_read(&domain.ydd(i), omp_get_thread_num(), 11, 1155);
    ydtmp = domain.yd(i) + domain.ydd(i) * dt; //phase id:11
    if (FABS(ydtmp) < u_cut) { //phase id:11
      ydtmp = Real_t(0.0); //phase id:11
    } //phase id:11
    drace_write(&domain.yd(i), omp_get_thread_num(), 11, 1159);
    domain.yd(i) = ydtmp; //phase id:11
    drace_read(&domain.zd(i), omp_get_thread_num(), 11, 1160);
    drace_read(&domain.zdd(i), omp_get_thread_num(), 11, 1160);
    zdtmp = domain.zd(i) + domain.zdd(i) * dt; //phase id:11
    if (FABS(zdtmp) < u_cut) { //phase id:11
      zdtmp = Real_t(0.0); //phase id:11
    } //phase id:11
    drace_write(&domain.zd(i), omp_get_thread_num(), 11, 1164);
    domain.zd(i) = zdtmp; //phase id:11
  } //phase id:11
}
static inline void CalcPositionForNodes(Domain &domain, const Real_t dt,
                                        Index_t numNode) {
#pragma omp parallel for firstprivate(numNode)
  for (Index_t i = 0; i < numNode; ++i) { //phase id:12
    drace_read(&domain.xd(i), omp_get_thread_num(), 12, 1171);
    drace_read(&domain.x(i), omp_get_thread_num(), 12, 1171);
    drace_write(&domain.x(i), omp_get_thread_num(), 12, 1171);
    domain.x(i) += domain.xd(i) * dt; //phase id:12
    drace_read(&domain.yd(i), omp_get_thread_num(), 12, 1172);
    drace_read(&domain.y(i), omp_get_thread_num(), 12, 1172);
    drace_write(&domain.y(i), omp_get_thread_num(), 12, 1172);
    domain.y(i) += domain.yd(i) * dt; //phase id:12
    drace_read(&domain.zd(i), omp_get_thread_num(), 12, 1173);
    drace_read(&domain.z(i), omp_get_thread_num(), 12, 1173);
    drace_write(&domain.z(i), omp_get_thread_num(), 12, 1173);
    domain.z(i) += domain.zd(i) * dt; //phase id:12
  } //phase id:12
}
static inline void LagrangeNodal(Domain &domain) {
#ifdef SEDOV_SYNC_POS_VEL_EARLY
  Domain_member fieldData[6];
#endif
  const Real_t delt = domain.deltatime();
  Real_t u_cut = domain.u_cut();
  CalcForceForNodes(domain);
#if USE_MPI
#ifdef SEDOV_SYNC_POS_VEL_EARLY
  CommRecv(domain, MSG_SYNC_POS_VEL, 6, domain.sizeX() + 1, domain.sizeY() + 1,
           domain.sizeZ() + 1, false, false);
#endif
#endif
  CalcAccelerationForNodes(domain, domain.numNode());
  ApplyAccelerationBoundaryConditionsForNodes(domain);
  CalcVelocityForNodes(domain, delt, u_cut, domain.numNode());
  CalcPositionForNodes(domain, delt, domain.numNode());
#if USE_MPI
#ifdef SEDOV_SYNC_POS_VEL_EARLY
  fieldData[0] = &Domain::x;
  fieldData[1] = &Domain::y;
  fieldData[2] = &Domain::z;
  fieldData[3] = &Domain::xd;
  fieldData[4] = &Domain::yd;
  fieldData[5] = &Domain::zd;
  CommSend(domain, MSG_SYNC_POS_VEL, 6, fieldData, domain.sizeX() + 1,
           domain.sizeY() + 1, domain.sizeZ() + 1, false, false);
  CommSyncPosVel(domain);
#endif
#endif
  return;
}
static inline Real_t CalcElemVolume(
    const Real_t x0, const Real_t x1, const Real_t x2, const Real_t x3,
    const Real_t x4, const Real_t x5, const Real_t x6, const Real_t x7,
    const Real_t y0, const Real_t y1, const Real_t y2, const Real_t y3,
    const Real_t y4, const Real_t y5, const Real_t y6, const Real_t y7,
    const Real_t z0, const Real_t z1, const Real_t z2, const Real_t z3,
    const Real_t z4, const Real_t z5, const Real_t z6, const Real_t z7) {
  Real_t twelveth = Real_t(1.0) / Real_t(12.0);
  Real_t dx61 = x6 - x1;
  Real_t dy61 = y6 - y1;
  Real_t dz61 = z6 - z1;
  Real_t dx70 = x7 - x0;
  Real_t dy70 = y7 - y0;
  Real_t dz70 = z7 - z0;
  Real_t dx63 = x6 - x3;
  Real_t dy63 = y6 - y3;
  Real_t dz63 = z6 - z3;
  Real_t dx20 = x2 - x0;
  Real_t dy20 = y2 - y0;
  Real_t dz20 = z2 - z0;
  Real_t dx50 = x5 - x0;
  Real_t dy50 = y5 - y0;
  Real_t dz50 = z5 - z0;
  Real_t dx64 = x6 - x4;
  Real_t dy64 = y6 - y4;
  Real_t dz64 = z6 - z4;
  Real_t dx31 = x3 - x1;
  Real_t dy31 = y3 - y1;
  Real_t dz31 = z3 - z1;
  Real_t dx72 = x7 - x2;
  Real_t dy72 = y7 - y2;
  Real_t dz72 = z7 - z2;
  Real_t dx43 = x4 - x3;
  Real_t dy43 = y4 - y3;
  Real_t dz43 = z4 - z3;
  Real_t dx57 = x5 - x7;
  Real_t dy57 = y5 - y7;
  Real_t dz57 = z5 - z7;
  Real_t dx14 = x1 - x4;
  Real_t dy14 = y1 - y4;
  Real_t dz14 = z1 - z4;
  Real_t dx25 = x2 - x5;
  Real_t dy25 = y2 - y5;
  Real_t dz25 = z2 - z5;
#define TRIPLE_PRODUCT(x1, y1, z1, x2, y2, z2, x3, y3, z3)                     \
  ((x1) * ((y2) * (z3) - (z2) * (y3)) + (x2) * ((z1) * (y3) - (y1) * (z3)) +   \
   (x3) * ((y1) * (z2) - (z1) * (y2)))
  Real_t volume = TRIPLE_PRODUCT(dx31 + dx72, dx63, dx20, dy31 + dy72, dy63,
                                 dy20, dz31 + dz72, dz63, dz20) +
                  TRIPLE_PRODUCT(dx43 + dx57, dx64, dx70, dy43 + dy57, dy64,
                                 dy70, dz43 + dz57, dz64, dz70) +
                  TRIPLE_PRODUCT(dx14 + dx25, dx61, dx50, dy14 + dy25, dy61,
                                 dy50, dz14 + dz25, dz61, dz50);
#undef TRIPLE_PRODUCT
  volume *= twelveth;
  return volume;
}
Real_t CalcElemVolume(const Real_t x[8], const Real_t y[8], const Real_t z[8]) {
  return CalcElemVolume(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], y[0],
                        y[1], y[2], y[3], y[4], y[5], y[6], y[7], z[0], z[1],
                        z[2], z[3], z[4], z[5], z[6], z[7]);
}
static inline Real_t AreaFace(const Real_t x0, const Real_t x1, const Real_t x2,
                              const Real_t x3, const Real_t y0, const Real_t y1,
                              const Real_t y2, const Real_t y3, const Real_t z0,
                              const Real_t z1, const Real_t z2,
                              const Real_t z3) {
  Real_t fx = (x2 - x0) - (x3 - x1);
  Real_t fy = (y2 - y0) - (y3 - y1);
  Real_t fz = (z2 - z0) - (z3 - z1);
  Real_t gx = (x2 - x0) + (x3 - x1);
  Real_t gy = (y2 - y0) + (y3 - y1);
  Real_t gz = (z2 - z0) + (z3 - z1);
  Real_t area = (fx * fx + fy * fy + fz * fz) * (gx * gx + gy * gy + gz * gz) -
                (fx * gx + fy * gy + fz * gz) * (fx * gx + fy * gy + fz * gz);
  return area;
}
static inline Real_t CalcElemCharacteristicLength(const Real_t x[8],
                                                  const Real_t y[8],
                                                  const Real_t z[8],
                                                  const Real_t volume) {
  Real_t a, charLength = Real_t(0.0);
  a = AreaFace(x[0], x[1], x[2], x[3], y[0], y[1], y[2], y[3], z[0], z[1], z[2],
               z[3]);
  charLength = std::max(a, charLength);
  a = AreaFace(x[4], x[5], x[6], x[7], y[4], y[5], y[6], y[7], z[4], z[5], z[6],
               z[7]);
  charLength = std::max(a, charLength);
  a = AreaFace(x[0], x[1], x[5], x[4], y[0], y[1], y[5], y[4], z[0], z[1], z[5],
               z[4]);
  charLength = std::max(a, charLength);
  a = AreaFace(x[1], x[2], x[6], x[5], y[1], y[2], y[6], y[5], z[1], z[2], z[6],
               z[5]);
  charLength = std::max(a, charLength);
  a = AreaFace(x[2], x[3], x[7], x[6], y[2], y[3], y[7], y[6], z[2], z[3], z[7],
               z[6]);
  charLength = std::max(a, charLength);
  a = AreaFace(x[3], x[0], x[4], x[7], y[3], y[0], y[4], y[7], z[3], z[0], z[4],
               z[7]);
  charLength = std::max(a, charLength);
  charLength = Real_t(4.0) * volume / SQRT(charLength);
  return charLength;
}
static inline void
CalcElemVelocityGradient(const Real_t *const xvel, const Real_t *const yvel,
                         const Real_t *const zvel, const Real_t b[][8],
                         const Real_t detJ, Real_t *const d) {
  const Real_t inv_detJ = Real_t(1.0) / detJ;
  Real_t dyddx, dxddy, dzddx, dxddz, dzddy, dyddz;
  const Real_t *const pfx = b[0];
  const Real_t *const pfy = b[1];
  const Real_t *const pfz = b[2];
  d[0] =
      inv_detJ * (pfx[0] * (xvel[0] - xvel[6]) + pfx[1] * (xvel[1] - xvel[7]) +
                  pfx[2] * (xvel[2] - xvel[4]) + pfx[3] * (xvel[3] - xvel[5]));
  d[1] =
      inv_detJ * (pfy[0] * (yvel[0] - yvel[6]) + pfy[1] * (yvel[1] - yvel[7]) +
                  pfy[2] * (yvel[2] - yvel[4]) + pfy[3] * (yvel[3] - yvel[5]));
  d[2] =
      inv_detJ * (pfz[0] * (zvel[0] - zvel[6]) + pfz[1] * (zvel[1] - zvel[7]) +
                  pfz[2] * (zvel[2] - zvel[4]) + pfz[3] * (zvel[3] - zvel[5]));
  dyddx =
      inv_detJ * (pfx[0] * (yvel[0] - yvel[6]) + pfx[1] * (yvel[1] - yvel[7]) +
                  pfx[2] * (yvel[2] - yvel[4]) + pfx[3] * (yvel[3] - yvel[5]));
  dxddy =
      inv_detJ * (pfy[0] * (xvel[0] - xvel[6]) + pfy[1] * (xvel[1] - xvel[7]) +
                  pfy[2] * (xvel[2] - xvel[4]) + pfy[3] * (xvel[3] - xvel[5]));
  dzddx =
      inv_detJ * (pfx[0] * (zvel[0] - zvel[6]) + pfx[1] * (zvel[1] - zvel[7]) +
                  pfx[2] * (zvel[2] - zvel[4]) + pfx[3] * (zvel[3] - zvel[5]));
  dxddz =
      inv_detJ * (pfz[0] * (xvel[0] - xvel[6]) + pfz[1] * (xvel[1] - xvel[7]) +
                  pfz[2] * (xvel[2] - xvel[4]) + pfz[3] * (xvel[3] - xvel[5]));
  dzddy =
      inv_detJ * (pfy[0] * (zvel[0] - zvel[6]) + pfy[1] * (zvel[1] - zvel[7]) +
                  pfy[2] * (zvel[2] - zvel[4]) + pfy[3] * (zvel[3] - zvel[5]));
  dyddz =
      inv_detJ * (pfz[0] * (yvel[0] - yvel[6]) + pfz[1] * (yvel[1] - yvel[7]) +
                  pfz[2] * (yvel[2] - yvel[4]) + pfz[3] * (yvel[3] - yvel[5]));
  d[5] = Real_t(.5) * (dxddy + dyddx);
  d[4] = Real_t(.5) * (dxddz + dzddx);
  d[3] = Real_t(.5) * (dzddy + dyddz);
}
void CalcKinematicsForElems(Domain &domain, Real_t deltaTime, Index_t numElem) {
#pragma omp parallel for firstprivate(numElem, deltaTime)
  for (Index_t k = 0; k < numElem; ++k) { //phase id:13
    Real_t B[3][8]; //phase id:13
    Real_t D[6]; //phase id:13
    Real_t x_local[8]; //phase id:13
    Real_t y_local[8]; //phase id:13
    Real_t z_local[8]; //phase id:13
    Real_t xd_local[8]; //phase id:13
    Real_t yd_local[8]; //phase id:13
    Real_t zd_local[8]; //phase id:13
    Real_t detJ = Real_t(0.0); //phase id:13
    Real_t volume; //phase id:13
    Real_t relativeVolume; //phase id:13
    const Index_t *const elemToNode = domain.nodelist(k); //phase id:13
    CollectDomainNodesToElemNodes(domain, elemToNode, x_local, y_local, //phase id:13
                                  z_local); //phase id:13
    volume = CalcElemVolume(x_local, y_local, z_local); //phase id:13
    drace_read(&domain.volo(k), omp_get_thread_num(), 13, 1369);
    relativeVolume = volume / domain.volo(k); //phase id:13
    drace_write(&domain.vnew(k), omp_get_thread_num(), 13, 1370);
    domain.vnew(k) = relativeVolume; //phase id:13
    drace_read(&domain.v(k), omp_get_thread_num(), 13, 1371);
    drace_write(&domain.delv(k), omp_get_thread_num(), 13, 1371);
    domain.delv(k) = relativeVolume - domain.v(k); //phase id:13
    drace_write(&domain.arealg(k), omp_get_thread_num(), 13, 1372);
    domain.arealg(k) = //phase id:13
        CalcElemCharacteristicLength(x_local, y_local, z_local, volume); //phase id:13
    for (Index_t lnode = 0; lnode < 8; ++lnode) { //phase id:13
      drace_read((void *)&elemToNode[lnode], omp_get_thread_num(), 13, 1375);
      Index_t gnode = elemToNode[lnode]; //phase id:13
      drace_read(&domain.xd(gnode), omp_get_thread_num(), 13, 1376);
      xd_local[lnode] = domain.xd(gnode); //phase id:13
      drace_read(&domain.yd(gnode), omp_get_thread_num(), 13, 1377);
      yd_local[lnode] = domain.yd(gnode); //phase id:13
      drace_read(&domain.zd(gnode), omp_get_thread_num(), 13, 1378);
      zd_local[lnode] = domain.zd(gnode); //phase id:13
    } //phase id:13
    Real_t dt2 = Real_t(0.5) * deltaTime; //phase id:13
    for (Index_t j = 0; j < 8; ++j) { //phase id:13
      x_local[j] -= dt2 * xd_local[j]; //phase id:13
      y_local[j] -= dt2 * yd_local[j]; //phase id:13
      z_local[j] -= dt2 * zd_local[j]; //phase id:13
    } //phase id:13
    CalcElemShapeFunctionDerivatives(x_local, y_local, z_local, B, &detJ); //phase id:13
    CalcElemVelocityGradient(xd_local, yd_local, zd_local, B, detJ, D); //phase id:13
    drace_write(&domain.dxx(k), omp_get_thread_num(), 13, 1388);
    domain.dxx(k) = D[0]; //phase id:13
    drace_write(&domain.dyy(k), omp_get_thread_num(), 13, 1389);
    domain.dyy(k) = D[1]; //phase id:13
    drace_write(&domain.dzz(k), omp_get_thread_num(), 13, 1390);
    domain.dzz(k) = D[2]; //phase id:13
  } //phase id:13
}
static inline void CalcLagrangeElements(Domain &domain) {
  Index_t numElem = domain.numElem();
  if (numElem > 0) {
    const Real_t deltatime = domain.deltatime();
    domain.AllocateStrains(numElem);
    CalcKinematicsForElems(domain, deltatime, numElem);
#pragma omp parallel for firstprivate(numElem)
    for (Index_t k = 0; k < numElem; ++k) { //phase id:14
      drace_read(&domain.dxx(k), omp_get_thread_num(), 14, 1401);
      drace_read(&domain.dyy(k), omp_get_thread_num(), 14, 1401);
      drace_read(&domain.dzz(k), omp_get_thread_num(), 14, 1401);
      Real_t vdov = domain.dxx(k) + domain.dyy(k) + domain.dzz(k); //phase id:14
      Real_t vdovthird = vdov / Real_t(3.0); //phase id:14
      drace_write(&domain.vdov(k), omp_get_thread_num(), 14, 1403);
      domain.vdov(k) = vdov; //phase id:14
      drace_read(&domain.dxx(k), omp_get_thread_num(), 14, 1404);
      drace_write(&domain.dxx(k), omp_get_thread_num(), 14, 1404);
      domain.dxx(k) -= vdovthird; //phase id:14
      drace_read(&domain.dyy(k), omp_get_thread_num(), 14, 1405);
      drace_write(&domain.dyy(k), omp_get_thread_num(), 14, 1405);
      domain.dyy(k) -= vdovthird; //phase id:14
      drace_read(&domain.dzz(k), omp_get_thread_num(), 14, 1406);
      drace_write(&domain.dzz(k), omp_get_thread_num(), 14, 1406);
      domain.dzz(k) -= vdovthird; //phase id:14
      drace_read(&domain.vnew(k), omp_get_thread_num(), 14, 1407);
      if (domain.vnew(k) <= Real_t(0.0)) { //phase id:14
#if USE_MPI
        MPI_Abort(MPI_COMM_WORLD, VolumeError); //phase id:14
#else
        exit(VolumeError); //phase id:14
#endif
      } //phase id:14
    } //phase id:14
    domain.DeallocateStrains();
  }
}
static inline void CalcMonotonicQGradientsForElems(Domain &domain) {
  Index_t numElem = domain.numElem();
#pragma omp parallel for firstprivate(numElem)
  for (Index_t i = 0; i < numElem; ++i) { //phase id:15
    const Real_t ptiny = Real_t(1.e-36); //phase id:15
    Real_t ax, ay, az; //phase id:15
    Real_t dxv, dyv, dzv; //phase id:15
    const Index_t *elemToNode = domain.nodelist(i); //phase id:15
    drace_read((void *)&elemToNode[0], omp_get_thread_num(), 15, 1426);
    Index_t n0 = elemToNode[0]; //phase id:15
    drace_read((void *)&elemToNode[1], omp_get_thread_num(), 15, 1427);
    Index_t n1 = elemToNode[1]; //phase id:15
    drace_read((void *)&elemToNode[2], omp_get_thread_num(), 15, 1428);
    Index_t n2 = elemToNode[2]; //phase id:15
    drace_read((void *)&elemToNode[3], omp_get_thread_num(), 15, 1429);
    Index_t n3 = elemToNode[3]; //phase id:15
    drace_read((void *)&elemToNode[4], omp_get_thread_num(), 15, 1430);
    Index_t n4 = elemToNode[4]; //phase id:15
    drace_read((void *)&elemToNode[5], omp_get_thread_num(), 15, 1431);
    Index_t n5 = elemToNode[5]; //phase id:15
    drace_read((void *)&elemToNode[6], omp_get_thread_num(), 15, 1432);
    Index_t n6 = elemToNode[6]; //phase id:15
    drace_read((void *)&elemToNode[7], omp_get_thread_num(), 15, 1433);
    Index_t n7 = elemToNode[7]; //phase id:15
    drace_read(&domain.x(n0), omp_get_thread_num(), 15, 1434);
    Real_t x0 = domain.x(n0); //phase id:15
    drace_read(&domain.x(n1), omp_get_thread_num(), 15, 1435);
    Real_t x1 = domain.x(n1); //phase id:15
    drace_read(&domain.x(n2), omp_get_thread_num(), 15, 1436);
    Real_t x2 = domain.x(n2); //phase id:15
    drace_read(&domain.x(n3), omp_get_thread_num(), 15, 1437);
    Real_t x3 = domain.x(n3); //phase id:15
    drace_read(&domain.x(n4), omp_get_thread_num(), 15, 1438);
    Real_t x4 = domain.x(n4); //phase id:15
    drace_read(&domain.x(n5), omp_get_thread_num(), 15, 1439);
    Real_t x5 = domain.x(n5); //phase id:15
    drace_read(&domain.x(n6), omp_get_thread_num(), 15, 1440);
    Real_t x6 = domain.x(n6); //phase id:15
    drace_read(&domain.x(n7), omp_get_thread_num(), 15, 1441);
    Real_t x7 = domain.x(n7); //phase id:15
    drace_read(&domain.y(n0), omp_get_thread_num(), 15, 1442);
    Real_t y0 = domain.y(n0); //phase id:15
    drace_read(&domain.y(n1), omp_get_thread_num(), 15, 1443);
    Real_t y1 = domain.y(n1); //phase id:15
    drace_read(&domain.y(n2), omp_get_thread_num(), 15, 1444);
    Real_t y2 = domain.y(n2); //phase id:15
    drace_read(&domain.y(n3), omp_get_thread_num(), 15, 1445);
    Real_t y3 = domain.y(n3); //phase id:15
    drace_read(&domain.y(n4), omp_get_thread_num(), 15, 1446);
    Real_t y4 = domain.y(n4); //phase id:15
    drace_read(&domain.y(n5), omp_get_thread_num(), 15, 1447);
    Real_t y5 = domain.y(n5); //phase id:15
    drace_read(&domain.y(n6), omp_get_thread_num(), 15, 1448);
    Real_t y6 = domain.y(n6); //phase id:15
    drace_read(&domain.y(n7), omp_get_thread_num(), 15, 1449);
    Real_t y7 = domain.y(n7); //phase id:15
    drace_read(&domain.z(n0), omp_get_thread_num(), 15, 1450);
    Real_t z0 = domain.z(n0); //phase id:15
    drace_read(&domain.z(n1), omp_get_thread_num(), 15, 1451);
    Real_t z1 = domain.z(n1); //phase id:15
    drace_read(&domain.z(n2), omp_get_thread_num(), 15, 1452);
    Real_t z2 = domain.z(n2); //phase id:15
    drace_read(&domain.z(n3), omp_get_thread_num(), 15, 1453);
    Real_t z3 = domain.z(n3); //phase id:15
    drace_read(&domain.z(n4), omp_get_thread_num(), 15, 1454);
    Real_t z4 = domain.z(n4); //phase id:15
    drace_read(&domain.z(n5), omp_get_thread_num(), 15, 1455);
    Real_t z5 = domain.z(n5); //phase id:15
    drace_read(&domain.z(n6), omp_get_thread_num(), 15, 1456);
    Real_t z6 = domain.z(n6); //phase id:15
    drace_read(&domain.z(n7), omp_get_thread_num(), 15, 1457);
    Real_t z7 = domain.z(n7); //phase id:15
    drace_read(&domain.xd(n0), omp_get_thread_num(), 15, 1458);
    Real_t xv0 = domain.xd(n0); //phase id:15
    drace_read(&domain.xd(n1), omp_get_thread_num(), 15, 1459);
    Real_t xv1 = domain.xd(n1); //phase id:15
    drace_read(&domain.xd(n2), omp_get_thread_num(), 15, 1460);
    Real_t xv2 = domain.xd(n2); //phase id:15
    drace_read(&domain.xd(n3), omp_get_thread_num(), 15, 1461);
    Real_t xv3 = domain.xd(n3); //phase id:15
    drace_read(&domain.xd(n4), omp_get_thread_num(), 15, 1462);
    Real_t xv4 = domain.xd(n4); //phase id:15
    drace_read(&domain.xd(n5), omp_get_thread_num(), 15, 1463);
    Real_t xv5 = domain.xd(n5); //phase id:15
    drace_read(&domain.xd(n6), omp_get_thread_num(), 15, 1464);
    Real_t xv6 = domain.xd(n6); //phase id:15
    drace_read(&domain.xd(n7), omp_get_thread_num(), 15, 1465);
    Real_t xv7 = domain.xd(n7); //phase id:15
    drace_read(&domain.yd(n0), omp_get_thread_num(), 15, 1466);
    Real_t yv0 = domain.yd(n0); //phase id:15
    drace_read(&domain.yd(n1), omp_get_thread_num(), 15, 1467);
    Real_t yv1 = domain.yd(n1); //phase id:15
    drace_read(&domain.yd(n2), omp_get_thread_num(), 15, 1468);
    Real_t yv2 = domain.yd(n2); //phase id:15
    drace_read(&domain.yd(n3), omp_get_thread_num(), 15, 1469);
    Real_t yv3 = domain.yd(n3); //phase id:15
    drace_read(&domain.yd(n4), omp_get_thread_num(), 15, 1470);
    Real_t yv4 = domain.yd(n4); //phase id:15
    drace_read(&domain.yd(n5), omp_get_thread_num(), 15, 1471);
    Real_t yv5 = domain.yd(n5); //phase id:15
    drace_read(&domain.yd(n6), omp_get_thread_num(), 15, 1472);
    Real_t yv6 = domain.yd(n6); //phase id:15
    drace_read(&domain.yd(n7), omp_get_thread_num(), 15, 1473);
    Real_t yv7 = domain.yd(n7); //phase id:15
    drace_read(&domain.zd(n0), omp_get_thread_num(), 15, 1474);
    Real_t zv0 = domain.zd(n0); //phase id:15
    drace_read(&domain.zd(n1), omp_get_thread_num(), 15, 1475);
    Real_t zv1 = domain.zd(n1); //phase id:15
    drace_read(&domain.zd(n2), omp_get_thread_num(), 15, 1476);
    Real_t zv2 = domain.zd(n2); //phase id:15
    drace_read(&domain.zd(n3), omp_get_thread_num(), 15, 1477);
    Real_t zv3 = domain.zd(n3); //phase id:15
    drace_read(&domain.zd(n4), omp_get_thread_num(), 15, 1478);
    Real_t zv4 = domain.zd(n4); //phase id:15
    drace_read(&domain.zd(n5), omp_get_thread_num(), 15, 1479);
    Real_t zv5 = domain.zd(n5); //phase id:15
    drace_read(&domain.zd(n6), omp_get_thread_num(), 15, 1480);
    Real_t zv6 = domain.zd(n6); //phase id:15
    drace_read(&domain.zd(n7), omp_get_thread_num(), 15, 1481);
    Real_t zv7 = domain.zd(n7); //phase id:15
    drace_read(&domain.volo(i), omp_get_thread_num(), 15, 1482);
    drace_read(&domain.vnew(i), omp_get_thread_num(), 15, 1482);
    Real_t vol = domain.volo(i) * domain.vnew(i); //phase id:15
    Real_t norm = Real_t(1.0) / (vol + ptiny); //phase id:15
    Real_t dxj = Real_t(-0.25) * ((x0 + x1 + x5 + x4) - (x3 + x2 + x6 + x7)); //phase id:15
    Real_t dyj = Real_t(-0.25) * ((y0 + y1 + y5 + y4) - (y3 + y2 + y6 + y7)); //phase id:15
    Real_t dzj = Real_t(-0.25) * ((z0 + z1 + z5 + z4) - (z3 + z2 + z6 + z7)); //phase id:15
    Real_t dxi = Real_t(0.25) * ((x1 + x2 + x6 + x5) - (x0 + x3 + x7 + x4)); //phase id:15
    Real_t dyi = Real_t(0.25) * ((y1 + y2 + y6 + y5) - (y0 + y3 + y7 + y4)); //phase id:15
    Real_t dzi = Real_t(0.25) * ((z1 + z2 + z6 + z5) - (z0 + z3 + z7 + z4)); //phase id:15
    Real_t dxk = Real_t(0.25) * ((x4 + x5 + x6 + x7) - (x0 + x1 + x2 + x3)); //phase id:15
    Real_t dyk = Real_t(0.25) * ((y4 + y5 + y6 + y7) - (y0 + y1 + y2 + y3)); //phase id:15
    Real_t dzk = Real_t(0.25) * ((z4 + z5 + z6 + z7) - (z0 + z1 + z2 + z3)); //phase id:15
    ax = dyi * dzj - dzi * dyj; //phase id:15
    ay = dzi * dxj - dxi * dzj; //phase id:15
    az = dxi * dyj - dyi * dxj; //phase id:15
    drace_write(&domain.delx_zeta(i), omp_get_thread_num(), 15, 1496);
    domain.delx_zeta(i) = vol / SQRT(ax * ax + ay * ay + az * az + ptiny); //phase id:15
    ax *= norm; //phase id:15
    ay *= norm; //phase id:15
    az *= norm; //phase id:15
    dxv = Real_t(0.25) * ((xv4 + xv5 + xv6 + xv7) - (xv0 + xv1 + xv2 + xv3)); //phase id:15
    dyv = Real_t(0.25) * ((yv4 + yv5 + yv6 + yv7) - (yv0 + yv1 + yv2 + yv3)); //phase id:15
    dzv = Real_t(0.25) * ((zv4 + zv5 + zv6 + zv7) - (zv0 + zv1 + zv2 + zv3)); //phase id:15
    drace_write(&domain.delv_zeta(i), omp_get_thread_num(), 15, 1503);
    domain.delv_zeta(i) = ax * dxv + ay * dyv + az * dzv; //phase id:15
    ax = dyj * dzk - dzj * dyk; //phase id:15
    ay = dzj * dxk - dxj * dzk; //phase id:15
    az = dxj * dyk - dyj * dxk; //phase id:15
    drace_write(&domain.delx_xi(i), omp_get_thread_num(), 15, 1507);
    domain.delx_xi(i) = vol / SQRT(ax * ax + ay * ay + az * az + ptiny); //phase id:15
    ax *= norm; //phase id:15
    ay *= norm; //phase id:15
    az *= norm; //phase id:15
    dxv = Real_t(0.25) * ((xv1 + xv2 + xv6 + xv5) - (xv0 + xv3 + xv7 + xv4)); //phase id:15
    dyv = Real_t(0.25) * ((yv1 + yv2 + yv6 + yv5) - (yv0 + yv3 + yv7 + yv4)); //phase id:15
    dzv = Real_t(0.25) * ((zv1 + zv2 + zv6 + zv5) - (zv0 + zv3 + zv7 + zv4)); //phase id:15
    drace_write(&domain.delv_xi(i), omp_get_thread_num(), 15, 1514);
    domain.delv_xi(i) = ax * dxv + ay * dyv + az * dzv; //phase id:15
    ax = dyk * dzi - dzk * dyi; //phase id:15
    ay = dzk * dxi - dxk * dzi; //phase id:15
    az = dxk * dyi - dyk * dxi; //phase id:15
    drace_write(&domain.delx_eta(i), omp_get_thread_num(), 15, 1518);
    domain.delx_eta(i) = vol / SQRT(ax * ax + ay * ay + az * az + ptiny); //phase id:15
    ax *= norm; //phase id:15
    ay *= norm; //phase id:15
    az *= norm; //phase id:15
    dxv = Real_t(-0.25) * ((xv0 + xv1 + xv5 + xv4) - (xv3 + xv2 + xv6 + xv7)); //phase id:15
    dyv = Real_t(-0.25) * ((yv0 + yv1 + yv5 + yv4) - (yv3 + yv2 + yv6 + yv7)); //phase id:15
    dzv = Real_t(-0.25) * ((zv0 + zv1 + zv5 + zv4) - (zv3 + zv2 + zv6 + zv7)); //phase id:15
    drace_write(&domain.delv_eta(i), omp_get_thread_num(), 15, 1525);
    domain.delv_eta(i) = ax * dxv + ay * dyv + az * dzv; //phase id:15
  } //phase id:15
}
static inline void CalcMonotonicQRegionForElems(Domain &domain, Int_t r,
                                                Real_t ptiny) {
  Real_t monoq_limiter_mult = domain.monoq_limiter_mult();
  Real_t monoq_max_slope = domain.monoq_max_slope();
  Real_t qlc_monoq = domain.qlc_monoq();
  Real_t qqc_monoq = domain.qqc_monoq();
#pragma omp parallel for firstprivate(                                         \
        qlc_monoq, qqc_monoq, monoq_limiter_mult, monoq_max_slope, ptiny)
  for (Index_t i = 0; i < domain.regElemSize(r); ++i) { //phase id:16
    drace_read(&domain.regElemlist(r, i), omp_get_thread_num(), 16, 1537);
    Index_t ielem = domain.regElemlist(r, i); //phase id:16
    Real_t qlin, qquad; //phase id:16
    Real_t phixi, phieta, phizeta; //phase id:16
    drace_read(&domain.elemBC(ielem), omp_get_thread_num(), 16, 1540);
    Int_t bcMask = domain.elemBC(ielem); //phase id:16
    Real_t delvm = 0.0, delvp = 0.0; //phase id:16
    drace_read(&domain.delv_xi(ielem), omp_get_thread_num(), 16, 1542);
    Real_t norm = Real_t(1.) / (domain.delv_xi(ielem) + ptiny); //phase id:16
    switch (bcMask & XI_M) { //phase id:16
    case XI_M_COMM: //phase id:16
    case 0: //phase id:16
      drace_read(&domain.lxim(ielem), omp_get_thread_num(), 16, 1546);
      drace_read(&domain.delv_xi(domain.lxim(ielem)), omp_get_thread_num(), 16, 1546);
      delvm = domain.delv_xi(domain.lxim(ielem)); //phase id:16
      break; //phase id:16
    case XI_M_SYMM: //phase id:16
      drace_read(&domain.delv_xi(ielem), omp_get_thread_num(), 16, 1549);
      delvm = domain.delv_xi(ielem); //phase id:16
      break; //phase id:16
    case XI_M_FREE: //phase id:16
      delvm = Real_t(0.0); //phase id:16
      break; //phase id:16
    default: //phase id:16
      fprintf(stderr, "Error in switch at %s line %d\n", __FILE__, __LINE__); //phase id:16
      delvm = 0; //phase id:16
      break; //phase id:16
    } //phase id:16
    switch (bcMask & XI_P) { //phase id:16
    case XI_P_COMM: //phase id:16
    case 0: //phase id:16
      drace_read(&domain.lxip(ielem), omp_get_thread_num(), 16, 1562);
      drace_read(&domain.delv_xi(domain.lxip(ielem)), omp_get_thread_num(), 16, 1562);
      delvp = domain.delv_xi(domain.lxip(ielem)); //phase id:16
      break; //phase id:16
    case XI_P_SYMM: //phase id:16
      drace_read(&domain.delv_xi(ielem), omp_get_thread_num(), 16, 1565);
      delvp = domain.delv_xi(ielem); //phase id:16
      break; //phase id:16
    case XI_P_FREE: //phase id:16
      delvp = Real_t(0.0); //phase id:16
      break; //phase id:16
    default: //phase id:16
      fprintf(stderr, "Error in switch at %s line %d\n", __FILE__, __LINE__); //phase id:16
      delvp = 0; //phase id:16
      break; //phase id:16
    } //phase id:16
    delvm = delvm * norm; //phase id:16
    delvp = delvp * norm; //phase id:16
    phixi = Real_t(.5) * (delvm + delvp); //phase id:16
    delvm *= monoq_limiter_mult; //phase id:16
    delvp *= monoq_limiter_mult; //phase id:16
    if (delvm < phixi) { //phase id:16
      phixi = delvm; //phase id:16
    } //phase id:16
    if (delvp < phixi) { //phase id:16
      phixi = delvp; //phase id:16
    } //phase id:16
    if (phixi < Real_t(0.)) { //phase id:16
      phixi = Real_t(0.); //phase id:16
    } //phase id:16
    if (phixi > monoq_max_slope) { //phase id:16
      phixi = monoq_max_slope; //phase id:16
    } //phase id:16
    drace_read(&domain.delv_eta(ielem), omp_get_thread_num(), 16, 1592);
    norm = Real_t(1.) / (domain.delv_eta(ielem) + ptiny); //phase id:16
    switch (bcMask & ETA_M) { //phase id:16
    case ETA_M_COMM: //phase id:16
    case 0: //phase id:16
      drace_read(&domain.letam(ielem), omp_get_thread_num(), 16, 1596);
      drace_read(&domain.delv_eta(domain.letam(ielem)), omp_get_thread_num(), 16, 1596);
      delvm = domain.delv_eta(domain.letam(ielem)); //phase id:16
      break; //phase id:16
    case ETA_M_SYMM: //phase id:16
      drace_read(&domain.delv_eta(ielem), omp_get_thread_num(), 16, 1599);
      delvm = domain.delv_eta(ielem); //phase id:16
      break; //phase id:16
    case ETA_M_FREE: //phase id:16
      delvm = Real_t(0.0); //phase id:16
      break; //phase id:16
    default: //phase id:16
      fprintf(stderr, "Error in switch at %s line %d\n", __FILE__, __LINE__); //phase id:16
      delvm = 0; //phase id:16
      break; //phase id:16
    } //phase id:16
    switch (bcMask & ETA_P) { //phase id:16
    case ETA_P_COMM: //phase id:16
    case 0: //phase id:16
      drace_read(&domain.letap(ielem), omp_get_thread_num(), 16, 1612);
      drace_read(&domain.delv_eta(domain.letap(ielem)), omp_get_thread_num(), 16, 1612);
      delvp = domain.delv_eta(domain.letap(ielem)); //phase id:16
      break; //phase id:16
    case ETA_P_SYMM: //phase id:16
      drace_read(&domain.delv_eta(ielem), omp_get_thread_num(), 16, 1615);
      delvp = domain.delv_eta(ielem); //phase id:16
      break; //phase id:16
    case ETA_P_FREE: //phase id:16
      delvp = Real_t(0.0); //phase id:16
      break; //phase id:16
    default: //phase id:16
      fprintf(stderr, "Error in switch at %s line %d\n", __FILE__, __LINE__); //phase id:16
      delvp = 0; //phase id:16
      break; //phase id:16
    } //phase id:16
    delvm = delvm * norm; //phase id:16
    delvp = delvp * norm; //phase id:16
    phieta = Real_t(.5) * (delvm + delvp); //phase id:16
    delvm *= monoq_limiter_mult; //phase id:16
    delvp *= monoq_limiter_mult; //phase id:16
    if (delvm < phieta) { //phase id:16
      phieta = delvm; //phase id:16
    } //phase id:16
    if (delvp < phieta) { //phase id:16
      phieta = delvp; //phase id:16
    } //phase id:16
    if (phieta < Real_t(0.)) { //phase id:16
      phieta = Real_t(0.); //phase id:16
    } //phase id:16
    if (phieta > monoq_max_slope) { //phase id:16
      phieta = monoq_max_slope; //phase id:16
    } //phase id:16
    drace_read(&domain.delv_zeta(ielem), omp_get_thread_num(), 16, 1642);
    norm = Real_t(1.) / (domain.delv_zeta(ielem) + ptiny); //phase id:16
    switch (bcMask & ZETA_M) { //phase id:16
    case ZETA_M_COMM: //phase id:16
    case 0: //phase id:16
      drace_read(&domain.lzetam(ielem), omp_get_thread_num(), 16, 1646);
      drace_read(&domain.delv_zeta(domain.lzetam(ielem)), omp_get_thread_num(), 16, 1646);
      delvm = domain.delv_zeta(domain.lzetam(ielem)); //phase id:16
      break; //phase id:16
    case ZETA_M_SYMM: //phase id:16
      drace_read(&domain.delv_zeta(ielem), omp_get_thread_num(), 16, 1649);
      delvm = domain.delv_zeta(ielem); //phase id:16
      break; //phase id:16
    case ZETA_M_FREE: //phase id:16
      delvm = Real_t(0.0); //phase id:16
      break; //phase id:16
    default: //phase id:16
      fprintf(stderr, "Error in switch at %s line %d\n", __FILE__, __LINE__); //phase id:16
      delvm = 0; //phase id:16
      break; //phase id:16
    } //phase id:16
    switch (bcMask & ZETA_P) { //phase id:16
    case ZETA_P_COMM: //phase id:16
    case 0: //phase id:16
      drace_read(&domain.lzetap(ielem), omp_get_thread_num(), 16, 1662);
      drace_read(&domain.delv_zeta(domain.lzetap(ielem)), omp_get_thread_num(), 16, 1662);
      delvp = domain.delv_zeta(domain.lzetap(ielem)); //phase id:16
      break; //phase id:16
    case ZETA_P_SYMM: //phase id:16
      drace_read(&domain.delv_zeta(ielem), omp_get_thread_num(), 16, 1665);
      delvp = domain.delv_zeta(ielem); //phase id:16
      break; //phase id:16
    case ZETA_P_FREE: //phase id:16
      delvp = Real_t(0.0); //phase id:16
      break; //phase id:16
    default: //phase id:16
      fprintf(stderr, "Error in switch at %s line %d\n", __FILE__, __LINE__); //phase id:16
      delvp = 0; //phase id:16
      break; //phase id:16
    } //phase id:16
    delvm = delvm * norm; //phase id:16
    delvp = delvp * norm; //phase id:16
    phizeta = Real_t(.5) * (delvm + delvp); //phase id:16
    delvm *= monoq_limiter_mult; //phase id:16
    delvp *= monoq_limiter_mult; //phase id:16
    if (delvm < phizeta) { //phase id:16
      phizeta = delvm; //phase id:16
    } //phase id:16
    if (delvp < phizeta) { //phase id:16
      phizeta = delvp; //phase id:16
    } //phase id:16
    if (phizeta < Real_t(0.)) { //phase id:16
      phizeta = Real_t(0.); //phase id:16
    } //phase id:16
    if (phizeta > monoq_max_slope) { //phase id:16
      phizeta = monoq_max_slope; //phase id:16
    } //phase id:16
    drace_read(&domain.vdov(ielem), omp_get_thread_num(), 16, 1692);
    if (domain.vdov(ielem) > Real_t(0.)) { //phase id:16
      qlin = Real_t(0.); //phase id:16
      qquad = Real_t(0.); //phase id:16
    } else { //phase id:16
      drace_read(&domain.delv_xi(ielem), omp_get_thread_num(), 16, 1696);
      drace_read(&domain.delx_xi(ielem), omp_get_thread_num(), 16, 1696);
      Real_t delvxxi = domain.delv_xi(ielem) * domain.delx_xi(ielem); //phase id:16
      drace_read(&domain.delv_eta(ielem), omp_get_thread_num(), 16, 1697);
      drace_read(&domain.delx_eta(ielem), omp_get_thread_num(), 16, 1697);
      Real_t delvxeta = domain.delv_eta(ielem) * domain.delx_eta(ielem); //phase id:16
      drace_read(&domain.delv_zeta(ielem), omp_get_thread_num(), 16, 1698);
      drace_read(&domain.delx_zeta(ielem), omp_get_thread_num(), 16, 1698);
      Real_t delvxzeta = domain.delv_zeta(ielem) * domain.delx_zeta(ielem); //phase id:16
      if (delvxxi > Real_t(0.)) { //phase id:16
        delvxxi = Real_t(0.); //phase id:16
      } //phase id:16
      if (delvxeta > Real_t(0.)) { //phase id:16
        delvxeta = Real_t(0.); //phase id:16
      } //phase id:16
      if (delvxzeta > Real_t(0.)) { //phase id:16
        delvxzeta = Real_t(0.); //phase id:16
      } //phase id:16
      drace_read(&domain.elemMass(ielem), omp_get_thread_num(), 16, 1709);
      drace_read(&domain.volo(ielem), omp_get_thread_num(), 16, 1709);
      drace_read(&domain.vnew(ielem), omp_get_thread_num(), 16, 1709);
      Real_t rho = //phase id:16
          domain.elemMass(ielem) / (domain.volo(ielem) * domain.vnew(ielem)); //phase id:16
      qlin = //phase id:16
          -qlc_monoq * rho * //phase id:16
          (delvxxi * (Real_t(1.) - phixi) + delvxeta * (Real_t(1.) - phieta) + //phase id:16
           delvxzeta * (Real_t(1.) - phizeta)); //phase id:16
      qquad = qqc_monoq * rho * //phase id:16
              (delvxxi * delvxxi * (Real_t(1.) - phixi * phixi) + //phase id:16
               delvxeta * delvxeta * (Real_t(1.) - phieta * phieta) + //phase id:16
               delvxzeta * delvxzeta * (Real_t(1.) - phizeta * phizeta)); //phase id:16
    } //phase id:16
    drace_write(&domain.qq(ielem), omp_get_thread_num(), 16, 1719);
    domain.qq(ielem) = qquad; //phase id:16
    drace_write(&domain.ql(ielem), omp_get_thread_num(), 16, 1720);
    domain.ql(ielem) = qlin; //phase id:16
  } //phase id:16
}
static inline void CalcMonotonicQForElems(Domain &domain) {
  const Real_t ptiny = Real_t(1.e-36);
  for (Index_t r = 0; r < domain.numReg(); ++r) {
    if (domain.regElemSize(r) > 0) {
      CalcMonotonicQRegionForElems(domain, r, ptiny);
    }
  }
}
static inline void CalcQForElems(Domain &domain) {
  Index_t numElem = domain.numElem();
  if (numElem != 0) {
    Int_t allElem = numElem + 2 * domain.sizeX() * domain.sizeY() +
                    2 * domain.sizeX() * domain.sizeZ() +
                    2 * domain.sizeY() * domain.sizeZ();
    domain.AllocateGradients(numElem, allElem);
#if USE_MPI
    CommRecv(domain, MSG_MONOQ, 3, domain.sizeX(), domain.sizeY(),
             domain.sizeZ(), true, true);
#endif
    CalcMonotonicQGradientsForElems(domain);
#if USE_MPI
    Domain_member fieldData[3];
    fieldData[0] = &Domain::delv_xi;
    fieldData[1] = &Domain::delv_eta;
    fieldData[2] = &Domain::delv_zeta;
    CommSend(domain, MSG_MONOQ, 3, fieldData, domain.sizeX(), domain.sizeY(),
             domain.sizeZ(), true, true);
    CommMonoQ(domain);
#endif
    CalcMonotonicQForElems(domain);
    domain.DeallocateGradients();
    Index_t idx = -1;
    for (Index_t i = 0; i < numElem; ++i) {
      if (domain.q(i) > domain.qstop()) {
        idx = i;
        break;
      }
    }
    if (idx >= 0) {
#if USE_MPI
      MPI_Abort(MPI_COMM_WORLD, QStopError);
#else
      exit(QStopError);
#endif
    }
  }
}
static inline void CalcPressureForElems(Real_t *p_new, Real_t *bvc,
                                        Real_t *pbvc, Real_t *e_old,
                                        Real_t *compression, Real_t *vnewc,
                                        Real_t pmin, Real_t p_cut,
                                        Real_t eosvmax, Index_t length,
                                        Index_t *regElemList) {
#pragma omp parallel for firstprivate(length)
  for (Index_t i = 0; i < length; ++i) { //phase id:22
    Real_t c1s = Real_t(2.0) / Real_t(3.0); //phase id:22
    drace_read(&compression[i], omp_get_thread_num(), 22, 1779);
    drace_write(&bvc[i], omp_get_thread_num(), 22, 1779);
    bvc[i] = c1s * (compression[i] + Real_t(1.)); //phase id:22
    drace_write(&pbvc[i], omp_get_thread_num(), 22, 1780);
    pbvc[i] = c1s; //phase id:22
  } //phase id:22
#pragma omp parallel for firstprivate(length, pmin, p_cut, eosvmax)
  for (Index_t i = 0; i < length; ++i) { //phase id:23
    drace_read(&regElemList[i], omp_get_thread_num(), 23, 1784);
    Index_t ielem = regElemList[i]; //phase id:23
    drace_read(&bvc[i], omp_get_thread_num(), 23, 1785);
    drace_read(&e_old[i], omp_get_thread_num(), 23, 1785);
    drace_write(&p_new[i], omp_get_thread_num(), 23, 1785);
    p_new[i] = bvc[i] * e_old[i]; //phase id:23
    drace_read(&p_new[i], omp_get_thread_num(), 23, 1786);
    if (FABS(p_new[i]) < p_cut) { //phase id:23
      drace_write(&p_new[i], omp_get_thread_num(), 23, 1787);
      p_new[i] = Real_t(0.0); //phase id:23
    } //phase id:23
    drace_read(&vnewc[ielem], omp_get_thread_num(), 23, 1789);
    if (vnewc[ielem] >= eosvmax) { //phase id:23
      drace_write(&p_new[i], omp_get_thread_num(), 23, 1790);
      p_new[i] = Real_t(0.0); //phase id:23
    } //phase id:23
    drace_read(&p_new[i], omp_get_thread_num(), 23, 1792);
    if (p_new[i] < pmin) { //phase id:23
      drace_write(&p_new[i], omp_get_thread_num(), 23, 1793);
      p_new[i] = pmin; //phase id:23
    } //phase id:23
  } //phase id:23
}
static inline void
CalcEnergyForElems(Real_t *p_new, Real_t *e_new, Real_t *q_new, Real_t *bvc,
                   Real_t *pbvc, Real_t *p_old, Real_t *e_old, Real_t *q_old,
                   Real_t *compression, Real_t *compHalfStep, Real_t *vnewc,
                   Real_t *work, Real_t *delvc, Real_t pmin, Real_t p_cut,
                   Real_t e_cut, Real_t q_cut, Real_t emin, Real_t *qq_old,
                   Real_t *ql_old, Real_t rho0, Real_t eosvmax, Index_t length,
                   Index_t *regElemList) {
  Real_t *pHalfStep = Allocate<Real_t>(length);
#pragma omp parallel for firstprivate(length, emin)
  for (Index_t i = 0; i < length; ++i) { //phase id:21
    drace_read(&e_old[i], omp_get_thread_num(), 21, 1808);
    drace_read(&delvc[i], omp_get_thread_num(), 21, 1808);
    drace_read(&p_old[i], omp_get_thread_num(), 21, 1808);
    drace_read(&q_old[i], omp_get_thread_num(), 21, 1808);
    drace_read(&work[i], omp_get_thread_num(), 21, 1809);
    drace_write(&e_new[i], omp_get_thread_num(), 21, 1808);
    e_new[i] = e_old[i] - Real_t(0.5) * delvc[i] * (p_old[i] + q_old[i]) + //phase id:21
               Real_t(0.5) * work[i]; //phase id:21
    drace_read(&e_new[i], omp_get_thread_num(), 21, 1810);
    if (e_new[i] < emin) { //phase id:21
      drace_write(&e_new[i], omp_get_thread_num(), 21, 1811);
      e_new[i] = emin; //phase id:21
    } //phase id:21
  } //phase id:21
  CalcPressureForElems(pHalfStep, bvc, pbvc, e_new, compHalfStep, vnewc, pmin,
                       p_cut, eosvmax, length, regElemList);
#pragma omp parallel for firstprivate(length, rho0)
  for (Index_t i = 0; i < length; ++i) { //phase id:24
    drace_read(&compHalfStep[i], omp_get_thread_num(), 24, 1818);
    Real_t vhalf = Real_t(1.) / (Real_t(1.) + compHalfStep[i]); //phase id:24
    drace_read(&delvc[i], omp_get_thread_num(), 24, 1819);
    if (delvc[i] > Real_t(0.)) { //phase id:24
      drace_write(&q_new[i], omp_get_thread_num(), 24, 1820);
      q_new[i] = Real_t(0.); //phase id:24
    } else { //phase id:24
      drace_read(&pbvc[i], omp_get_thread_num(), 24, 1823);
      drace_read(&e_new[i], omp_get_thread_num(), 24, 1823);
      drace_read(&bvc[i], omp_get_thread_num(), 24, 1823);
      drace_read(&pHalfStep[i], omp_get_thread_num(), 24, 1823);
      Real_t ssc = //phase id:24
          (pbvc[i] * e_new[i] + vhalf * vhalf * bvc[i] * pHalfStep[i]) / rho0; //phase id:24
      if (ssc <= Real_t(.1111111e-36)) { //phase id:24
        ssc = Real_t(.3333333e-18); //phase id:24
      } else { //phase id:24
        ssc = SQRT(ssc); //phase id:24
      } //phase id:24
      drace_read(&ql_old[i], omp_get_thread_num(), 24, 1829);
      drace_read(&qq_old[i], omp_get_thread_num(), 24, 1829);
      drace_write(&q_new[i], omp_get_thread_num(), 24, 1829);
      q_new[i] = (ssc * ql_old[i] + qq_old[i]); //phase id:24
    } //phase id:24
    drace_read(&e_new[i], omp_get_thread_num(), 24, 1831);
    drace_read(&delvc[i], omp_get_thread_num(), 24, 1831);
    drace_read(&p_old[i], omp_get_thread_num(), 24, 1832);
    drace_read(&q_old[i], omp_get_thread_num(), 24, 1832);
    drace_read(&pHalfStep[i], omp_get_thread_num(), 24, 1833);
    drace_read(&q_new[i], omp_get_thread_num(), 24, 1833);
    drace_write(&e_new[i], omp_get_thread_num(), 24, 1831);
    e_new[i] = e_new[i] + Real_t(0.5) * delvc[i] * //phase id:24
                              (Real_t(3.0) * (p_old[i] + q_old[i]) - //phase id:24
                               Real_t(4.0) * (pHalfStep[i] + q_new[i])); //phase id:24
  } //phase id:24
#pragma omp parallel for firstprivate(length, emin, e_cut)
  for (Index_t i = 0; i < length; ++i) { //phase id:25
    drace_read(&work[i], omp_get_thread_num(), 25, 1837);
    drace_read(&e_new[i], omp_get_thread_num(), 25, 1837);
    drace_write(&e_new[i], omp_get_thread_num(), 25, 1837);
    e_new[i] += Real_t(0.5) * work[i]; //phase id:25
    drace_read(&e_new[i], omp_get_thread_num(), 25, 1838);
    if (FABS(e_new[i]) < e_cut) { //phase id:25
      drace_write(&e_new[i], omp_get_thread_num(), 25, 1839);
      e_new[i] = Real_t(0.); //phase id:25
    } //phase id:25
    drace_read(&e_new[i], omp_get_thread_num(), 25, 1841);
    if (e_new[i] < emin) { //phase id:25
      drace_write(&e_new[i], omp_get_thread_num(), 25, 1842);
      e_new[i] = emin; //phase id:25
    } //phase id:25
  } //phase id:25
  CalcPressureForElems(p_new, bvc, pbvc, e_new, compression, vnewc, pmin, p_cut,
                       eosvmax, length, regElemList);
#pragma omp parallel for firstprivate(length, rho0, emin, e_cut)
  for (Index_t i = 0; i < length; ++i) { //phase id:26
    const Real_t sixth = Real_t(1.0) / Real_t(6.0); //phase id:26
    drace_read(&regElemList[i], omp_get_thread_num(), 26, 1850);
    Index_t ielem = regElemList[i]; //phase id:26
    Real_t q_tilde; //phase id:26
    drace_read(&delvc[i], omp_get_thread_num(), 26, 1852);
    if (delvc[i] > Real_t(0.)) { //phase id:26
      q_tilde = Real_t(0.); //phase id:26
    } else { //phase id:26
      drace_read(&pbvc[i], omp_get_thread_num(), 26, 1855);
      drace_read(&e_new[i], omp_get_thread_num(), 26, 1855);
      drace_read(&vnewc[ielem], omp_get_thread_num(), 26, 1856);
      drace_read(&bvc[i], omp_get_thread_num(), 26, 1856);
      drace_read(&p_new[i], omp_get_thread_num(), 26, 1856);
      Real_t ssc = (pbvc[i] * e_new[i] + //phase id:26
                    vnewc[ielem] * vnewc[ielem] * bvc[i] * p_new[i]) / //phase id:26
                   rho0; //phase id:26
      if (ssc <= Real_t(.1111111e-36)) { //phase id:26
        ssc = Real_t(.3333333e-18); //phase id:26
      } else { //phase id:26
        ssc = SQRT(ssc); //phase id:26
      } //phase id:26
      drace_read(&ql_old[i], omp_get_thread_num(), 26, 1863);
      drace_read(&qq_old[i], omp_get_thread_num(), 26, 1863);
      q_tilde = (ssc * ql_old[i] + qq_old[i]); //phase id:26
    } //phase id:26
    drace_read(&e_new[i], omp_get_thread_num(), 26, 1865);
    drace_read(&p_old[i], omp_get_thread_num(), 26, 1865);
    drace_read(&q_old[i], omp_get_thread_num(), 26, 1865);
    drace_read(&pHalfStep[i], omp_get_thread_num(), 26, 1866);
    drace_read(&q_new[i], omp_get_thread_num(), 26, 1866);
    drace_read(&p_new[i], omp_get_thread_num(), 26, 1867);
    drace_read(&delvc[i], omp_get_thread_num(), 26, 1868);
    drace_write(&e_new[i], omp_get_thread_num(), 26, 1865);
    e_new[i] = e_new[i] - (Real_t(7.0) * (p_old[i] + q_old[i]) - //phase id:26
                           Real_t(8.0) * (pHalfStep[i] + q_new[i]) + //phase id:26
                           (p_new[i] + q_tilde)) * //phase id:26
                              delvc[i] * sixth; //phase id:26
    drace_read(&e_new[i], omp_get_thread_num(), 26, 1869);
    if (FABS(e_new[i]) < e_cut) { //phase id:26
      drace_write(&e_new[i], omp_get_thread_num(), 26, 1870);
      e_new[i] = Real_t(0.); //phase id:26
    } //phase id:26
    drace_read(&e_new[i], omp_get_thread_num(), 26, 1872);
    if (e_new[i] < emin) { //phase id:26
      drace_write(&e_new[i], omp_get_thread_num(), 26, 1873);
      e_new[i] = emin; //phase id:26
    } //phase id:26
  } //phase id:26
  CalcPressureForElems(p_new, bvc, pbvc, e_new, compression, vnewc, pmin, p_cut,
                       eosvmax, length, regElemList);
#pragma omp parallel for firstprivate(length, rho0, q_cut)
  for (Index_t i = 0; i < length; ++i) { //phase id:27
    drace_read(&regElemList[i], omp_get_thread_num(), 27, 1880);
    Index_t ielem = regElemList[i]; //phase id:27
    drace_read(&delvc[i], omp_get_thread_num(), 27, 1881);
    if (delvc[i] <= Real_t(0.)) { //phase id:27
      drace_read(&pbvc[i], omp_get_thread_num(), 27, 1882);
      drace_read(&e_new[i], omp_get_thread_num(), 27, 1882);
      drace_read(&vnewc[ielem], omp_get_thread_num(), 27, 1883);
      drace_read(&bvc[i], omp_get_thread_num(), 27, 1883);
      drace_read(&p_new[i], omp_get_thread_num(), 27, 1883);
      Real_t ssc = (pbvc[i] * e_new[i] + //phase id:27
                    vnewc[ielem] * vnewc[ielem] * bvc[i] * p_new[i]) / //phase id:27
                   rho0; //phase id:27
      if (ssc <= Real_t(.1111111e-36)) { //phase id:27
        ssc = Real_t(.3333333e-18); //phase id:27
      } else { //phase id:27
        ssc = SQRT(ssc); //phase id:27
      } //phase id:27
      drace_read(&ql_old[i], omp_get_thread_num(), 27, 1890);
      drace_read(&qq_old[i], omp_get_thread_num(), 27, 1890);
      drace_write(&q_new[i], omp_get_thread_num(), 27, 1890);
      q_new[i] = (ssc * ql_old[i] + qq_old[i]); //phase id:27
      drace_read(&q_new[i], omp_get_thread_num(), 27, 1891);
      if (FABS(q_new[i]) < q_cut) { //phase id:27
        drace_write(&q_new[i], omp_get_thread_num(), 27, 1892);
        q_new[i] = Real_t(0.); //phase id:27
      } //phase id:27
    } //phase id:27
  } //phase id:27
  Release(&pHalfStep);
  return;
}
static inline void CalcSoundSpeedForElems(Domain &domain, Real_t *vnewc,
                                          Real_t rho0, Real_t *enewc,
                                          Real_t *pnewc, Real_t *pbvc,
                                          Real_t *bvc, Real_t ss4o3,
                                          Index_t len, Index_t *regElemList) {
#pragma omp parallel for firstprivate(rho0, ss4o3)
  for (Index_t i = 0; i < len; ++i) { //phase id:29
    drace_read(&regElemList[i], omp_get_thread_num(), 29, 1906);
    Index_t ielem = regElemList[i]; //phase id:29
    drace_read(&pbvc[i], omp_get_thread_num(), 29, 1908);
    drace_read(&enewc[i], omp_get_thread_num(), 29, 1908);
    drace_read(&vnewc[ielem], omp_get_thread_num(), 29, 1908);
    drace_read(&bvc[i], omp_get_thread_num(), 29, 1908);
    drace_read(&pnewc[i], omp_get_thread_num(), 29, 1908);
    Real_t ssTmp = //phase id:29
        (pbvc[i] * enewc[i] + vnewc[ielem] * vnewc[ielem] * bvc[i] * pnewc[i]) / //phase id:29
        rho0; //phase id:29
    if (ssTmp <= Real_t(.1111111e-36)) { //phase id:29
      ssTmp = Real_t(.3333333e-18); //phase id:29
    } else { //phase id:29
      ssTmp = SQRT(ssTmp); //phase id:29
    } //phase id:29
    drace_write(&domain.ss(ielem), omp_get_thread_num(), 29, 1915);
    domain.ss(ielem) = ssTmp; //phase id:29
  } //phase id:29
}
static inline void EvalEOSForElems(Domain &domain, Real_t *vnewc,
                                   Int_t numElemReg, Index_t *regElemList,
                                   Int_t rep) {
  Real_t e_cut = domain.e_cut();
  Real_t p_cut = domain.p_cut();
  Real_t ss4o3 = domain.ss4o3();
  Real_t q_cut = domain.q_cut();
  Real_t eosvmax = domain.eosvmax();
  Real_t eosvmin = domain.eosvmin();
  Real_t pmin = domain.pmin();
  Real_t emin = domain.emin();
  Real_t rho0 = domain.refdens();
  Real_t *e_old = Allocate<Real_t>(numElemReg);
  Real_t *delvc = Allocate<Real_t>(numElemReg);
  Real_t *p_old = Allocate<Real_t>(numElemReg);
  Real_t *q_old = Allocate<Real_t>(numElemReg);
  Real_t *compression = Allocate<Real_t>(numElemReg);
  Real_t *compHalfStep = Allocate<Real_t>(numElemReg);
  Real_t *qq_old = Allocate<Real_t>(numElemReg);
  Real_t *ql_old = Allocate<Real_t>(numElemReg);
  Real_t *work = Allocate<Real_t>(numElemReg);
  Real_t *p_new = Allocate<Real_t>(numElemReg);
  Real_t *e_new = Allocate<Real_t>(numElemReg);
  Real_t *q_new = Allocate<Real_t>(numElemReg);
  Real_t *bvc = Allocate<Real_t>(numElemReg);
  Real_t *pbvc = Allocate<Real_t>(numElemReg);
  for (Int_t j = 0; j < rep; j++) {
#pragma omp parallel
    { //phase id:19
#pragma omp for nowait firstprivate(numElemReg)
      for (Index_t i = 0; i < numElemReg; ++i) { //phase id:19
        drace_read(&regElemList[i], omp_get_thread_num(), 19, 1949);
        Index_t ielem = regElemList[i]; //phase id:19
        drace_read(&domain.e(ielem), omp_get_thread_num(), 19, 1950);
        drace_write(&e_old[i], omp_get_thread_num(), 19, 1950);
        e_old[i] = domain.e(ielem); //phase id:19
        drace_read(&domain.delv(ielem), omp_get_thread_num(), 19, 1951);
        drace_write(&delvc[i], omp_get_thread_num(), 19, 1951);
        delvc[i] = domain.delv(ielem); //phase id:19
        drace_read(&domain.p(ielem), omp_get_thread_num(), 19, 1952);
        drace_write(&p_old[i], omp_get_thread_num(), 19, 1952);
        p_old[i] = domain.p(ielem); //phase id:19
        drace_read(&domain.q(ielem), omp_get_thread_num(), 19, 1953);
        drace_write(&q_old[i], omp_get_thread_num(), 19, 1953);
        q_old[i] = domain.q(ielem); //phase id:19
        drace_read(&domain.qq(ielem), omp_get_thread_num(), 19, 1954);
        drace_write(&qq_old[i], omp_get_thread_num(), 19, 1954);
        qq_old[i] = domain.qq(ielem); //phase id:19
        drace_read(&domain.ql(ielem), omp_get_thread_num(), 19, 1955);
        drace_write(&ql_old[i], omp_get_thread_num(), 19, 1955);
        ql_old[i] = domain.ql(ielem); //phase id:19
      } //phase id:19
#pragma omp for firstprivate(numElemReg)
      for (Index_t i = 0; i < numElemReg; ++i) { //phase id:20
        drace_read(&regElemList[i], omp_get_thread_num(), 20, 1959);
        Index_t ielem = regElemList[i]; //phase id:20
        Real_t vchalf; //phase id:20
        drace_read(&vnewc[ielem], omp_get_thread_num(), 20, 1961);
        drace_write(&compression[i], omp_get_thread_num(), 20, 1961);
        compression[i] = Real_t(1.) / vnewc[ielem] - Real_t(1.); //phase id:20
        drace_read(&vnewc[ielem], omp_get_thread_num(), 20, 1962);
        drace_read(&delvc[i], omp_get_thread_num(), 20, 1962);
        vchalf = vnewc[ielem] - delvc[i] * Real_t(.5); //phase id:20
        drace_write(&compHalfStep[i], omp_get_thread_num(), 20, 1963);
        compHalfStep[i] = Real_t(1.) / vchalf - Real_t(1.); //phase id:20
      } //phase id:20
      if (eosvmin != Real_t(0.)) { //phase id:20
#pragma omp for nowait firstprivate(numElemReg, eosvmin)
        for (Index_t i = 0; i < numElemReg; ++i) { //phase id:20
          drace_read(&regElemList[i], omp_get_thread_num(), 20, 1968);
          Index_t ielem = regElemList[i]; //phase id:20
          drace_read(&vnewc[ielem], omp_get_thread_num(), 20, 1969);
          if (vnewc[ielem] <= eosvmin) { //phase id:20
            drace_read(&compression[i], omp_get_thread_num(), 20, 1970);
            drace_write(&compHalfStep[i], omp_get_thread_num(), 20, 1970);
            compHalfStep[i] = compression[i]; //phase id:20
          } //phase id:20
        } //phase id:20
      } //phase id:20
      if (eosvmax != Real_t(0.)) { //phase id:20
#pragma omp for nowait firstprivate(numElemReg, eosvmax)
        for (Index_t i = 0; i < numElemReg; ++i) { //phase id:20
          drace_read(&regElemList[i], omp_get_thread_num(), 20, 1977);
          Index_t ielem = regElemList[i]; //phase id:20
          drace_read(&vnewc[ielem], omp_get_thread_num(), 20, 1978);
          if (vnewc[ielem] >= eosvmax) { //phase id:20
            drace_write(&p_old[i], omp_get_thread_num(), 20, 1979);
            p_old[i] = Real_t(0.); //phase id:20
            drace_write(&compression[i], omp_get_thread_num(), 20, 1980);
            compression[i] = Real_t(0.); //phase id:20
            drace_write(&compHalfStep[i], omp_get_thread_num(), 20, 1981);
            compHalfStep[i] = Real_t(0.); //phase id:20
          } //phase id:20
        } //phase id:20
      } //phase id:20
#pragma omp for nowait firstprivate(numElemReg)
      for (Index_t i = 0; i < numElemReg; ++i) { //phase id:20
        drace_write(&work[i], omp_get_thread_num(), 20, 1987);
        work[i] = Real_t(0.); //phase id:20
      } //phase id:20
    } //phase id:20
    CalcEnergyForElems(p_new, e_new, q_new, bvc, pbvc, p_old, e_old, q_old,
                       compression, compHalfStep, vnewc, work, delvc, pmin,
                       p_cut, e_cut, q_cut, emin, qq_old, ql_old, rho0, eosvmax,
                       numElemReg, regElemList);
  }
#pragma omp parallel for firstprivate(numElemReg)
  for (Index_t i = 0; i < numElemReg; ++i) { //phase id:28
    drace_read(&regElemList[i], omp_get_thread_num(), 28, 1997);
    Index_t ielem = regElemList[i]; //phase id:28
    drace_read(&p_new[i], omp_get_thread_num(), 28, 1998);
    drace_write(&domain.p(ielem), omp_get_thread_num(), 28, 1998);
    domain.p(ielem) = p_new[i]; //phase id:28
    drace_read(&e_new[i], omp_get_thread_num(), 28, 1999);
    drace_write(&domain.e(ielem), omp_get_thread_num(), 28, 1999);
    domain.e(ielem) = e_new[i]; //phase id:28
    drace_read(&q_new[i], omp_get_thread_num(), 28, 2000);
    drace_write(&domain.q(ielem), omp_get_thread_num(), 28, 2000);
    domain.q(ielem) = q_new[i]; //phase id:28
  } //phase id:28
  CalcSoundSpeedForElems(domain, vnewc, rho0, e_new, p_new, pbvc, bvc, ss4o3,
                         numElemReg, regElemList);
  Release(&pbvc);
  Release(&bvc);
  Release(&q_new);
  Release(&e_new);
  Release(&p_new);
  Release(&work);
  Release(&ql_old);
  Release(&qq_old);
  Release(&compHalfStep);
  Release(&compression);
  Release(&q_old);
  Release(&p_old);
  Release(&delvc);
  Release(&e_old);
}
static inline void ApplyMaterialPropertiesForElems(Domain &domain) {
  Index_t numElem = domain.numElem();
  if (numElem != 0) {
    Real_t eosvmin = domain.eosvmin();
    Real_t eosvmax = domain.eosvmax();
    Real_t *vnewc = Allocate<Real_t>(numElem);
#pragma omp parallel
    { //phase id:17
#pragma omp for firstprivate(numElem)
      for (Index_t i = 0; i < numElem; ++i) { //phase id:18
        drace_read(&domain.vnew(i), omp_get_thread_num(), 18, 2029);
        drace_write(&vnewc[i], omp_get_thread_num(), 18, 2029);
        vnewc[i] = domain.vnew(i); //phase id:18
      } //phase id:18
      if (eosvmin != Real_t(0.)) { //phase id:18
#pragma omp for nowait firstprivate(numElem)
        for (Index_t i = 0; i < numElem; ++i) { //phase id:18
          drace_read(&vnewc[i], omp_get_thread_num(), 18, 2034);
          if (vnewc[i] < eosvmin) { //phase id:18
            drace_write(&vnewc[i], omp_get_thread_num(), 18, 2035);
            vnewc[i] = eosvmin; //phase id:18
          } //phase id:18
        } //phase id:18
      } //phase id:18
      if (eosvmax != Real_t(0.)) { //phase id:18
#pragma omp for nowait firstprivate(numElem)
        for (Index_t i = 0; i < numElem; ++i) { //phase id:18
          drace_read(&vnewc[i], omp_get_thread_num(), 18, 2042);
          if (vnewc[i] > eosvmax) { //phase id:18
            drace_write(&vnewc[i], omp_get_thread_num(), 18, 2043);
            vnewc[i] = eosvmax; //phase id:18
          } //phase id:18
        } //phase id:18
      } //phase id:18
#pragma omp for nowait firstprivate(numElem)
      for (Index_t i = 0; i < numElem; ++i) { //phase id:18
        drace_read(&domain.v(i), omp_get_thread_num(), 18, 2049);
        Real_t vc = domain.v(i); //phase id:18
        if (eosvmin != Real_t(0.)) { //phase id:18
          if (vc < eosvmin) { //phase id:18
            vc = eosvmin; //phase id:18
          } //phase id:18
        } //phase id:18
        if (eosvmax != Real_t(0.)) { //phase id:18
          if (vc > eosvmax) { //phase id:18
            vc = eosvmax; //phase id:18
          } //phase id:18
        } //phase id:18
        if (vc <= 0.) { //phase id:18
#if USE_MPI
          MPI_Abort(MPI_COMM_WORLD, VolumeError); //phase id:18
#else
          exit(VolumeError); //phase id:18
#endif
        } //phase id:18
      } //phase id:18
    } //phase id:18
    for (Int_t r = 0; r < domain.numReg(); r++) {
      Index_t numElemReg = domain.regElemSize(r);
      Index_t *regElemList = domain.regElemlist(r);
      Int_t rep;
      if (r < domain.numReg() / 2) {
        rep = 1;
      }
      else if (r < (domain.numReg() - (domain.numReg() + 15) / 20)) {
        rep = 1 + domain.cost();
      }
      else {
        rep = 10 * (1 + domain.cost());
      }
      EvalEOSForElems(domain, vnewc, numElemReg, regElemList, rep);
    }
    Release(&vnewc);
  }
}
static inline void UpdateVolumesForElems(Domain &domain, Real_t v_cut,
                                         Index_t length) {
  if (length != 0) {
#pragma omp parallel for firstprivate(length, v_cut)
    for (Index_t i = 0; i < length; ++i) { //phase id:30
      drace_read(&domain.vnew(i), omp_get_thread_num(), 30, 2092);
      Real_t tmpV = domain.vnew(i); //phase id:30
      if (FABS(tmpV - Real_t(1.0)) < v_cut) { //phase id:30
        tmpV = Real_t(1.0); //phase id:30
      } //phase id:30
      drace_write(&domain.v(i), omp_get_thread_num(), 30, 2096);
      domain.v(i) = tmpV; //phase id:30
    } //phase id:30
  }
  return;
}
static inline void LagrangeElements(Domain &domain, Index_t numElem) {
  CalcLagrangeElements(domain);
  CalcQForElems(domain);
  ApplyMaterialPropertiesForElems(domain);
  UpdateVolumesForElems(domain, domain.v_cut(), numElem);
}
static inline void CalcCourantConstraintForElems(Domain &domain, Index_t length,
                                                 Index_t *regElemlist,
                                                 Real_t qqc,
                                                 Real_t &dtcourant) {
#if _OPENMP
  const Index_t threads = omp_get_max_threads();
  Index_t courant_elem_per_thread[threads];
  Real_t dtcourant_per_thread[threads];
#else
  Index_t threads = 1;
  Index_t courant_elem_per_thread[1];
  Real_t dtcourant_per_thread[1];
#endif
#pragma omp parallel firstprivate(length, qqc)
  { //phase id:31
    Real_t qqc2 = Real_t(64.0) * qqc * qqc; //phase id:31
    drace_read(&dtcourant, omp_get_thread_num(), 31, 2123);
    Real_t dtcourant_tmp = dtcourant; //phase id:31
    Index_t courant_elem = -1; //phase id:31
#if _OPENMP
    Index_t thread_num = omp_get_thread_num(); //phase id:31
#else
    Index_t thread_num = 0; //phase id:31
#endif
#pragma omp for
    for (Index_t i = 0; i < length; ++i) { //phase id:32
      drace_read(&regElemlist[i], omp_get_thread_num(), 32, 2132);
      Index_t indx = regElemlist[i]; //phase id:32
      drace_read(&domain.ss(indx), omp_get_thread_num(), 32, 2133);
      Real_t dtf = domain.ss(indx) * domain.ss(indx); //phase id:32
      drace_read(&domain.vdov(indx), omp_get_thread_num(), 32, 2134);
      if (domain.vdov(indx) < Real_t(0.)) { //phase id:32
        drace_read(&domain.arealg(indx), omp_get_thread_num(), 32, 2135);
        drace_read(&domain.vdov(indx), omp_get_thread_num(), 32, 2136);
        dtf = dtf + qqc2 * domain.arealg(indx) * domain.arealg(indx) * //phase id:32
                        domain.vdov(indx) * domain.vdov(indx); //phase id:32
      } //phase id:32
      dtf = SQRT(dtf); //phase id:32
      drace_read(&domain.arealg(indx), omp_get_thread_num(), 32, 2139);
      dtf = domain.arealg(indx) / dtf; //phase id:32
      drace_read(&domain.vdov(indx), omp_get_thread_num(), 32, 2140);
      if (domain.vdov(indx) != Real_t(0.)) { //phase id:32
        drace_read(&dtcourant, omp_get_thread_num(), 32, 2141);
        if (dtf < dtcourant) { //phase id:32
          drace_write(&dtcourant, omp_get_thread_num(), 32, 2142);
          dtcourant = dtf; //phase id:32
          courant_elem = indx; //phase id:32
        } //phase id:32
      } //phase id:32
    } //phase id:32
    drace_write(&dtcourant_per_thread[thread_num], omp_get_thread_num(), 32, 2147);
    dtcourant_per_thread[thread_num] = dtcourant_tmp; //phase id:32
    drace_write(&courant_elem_per_thread[thread_num], omp_get_thread_num(), 32, 2148);
    courant_elem_per_thread[thread_num] = courant_elem; //phase id:32
  } //phase id:32
  for (Index_t i = 1; i < threads; ++i) {
    if (dtcourant_per_thread[i] < dtcourant_per_thread[0]) {
      dtcourant_per_thread[0] = dtcourant_per_thread[i];
      courant_elem_per_thread[0] = courant_elem_per_thread[i];
    }
  }
  if (courant_elem_per_thread[0] != -1) {
    dtcourant = dtcourant_per_thread[0];
  }
  return;
}
static inline void CalcHydroConstraintForElems(Domain &domain, Index_t length,
                                               Index_t *regElemlist,
                                               Real_t dvovmax,
                                               Real_t &dthydro) {
#if _OPENMP
  const Index_t threads = omp_get_max_threads();
  Index_t hydro_elem_per_thread[threads];
  Real_t dthydro_per_thread[threads];
#else
  Index_t threads = 1;
  Index_t hydro_elem_per_thread[1];
  Real_t dthydro_per_thread[1];
#endif
#pragma omp parallel firstprivate(length, dvovmax)
  { //phase id:33
    drace_read(&dthydro, omp_get_thread_num(), 33, 2176);
    Real_t dthydro_tmp = dthydro; //phase id:33
    Index_t hydro_elem = -1; //phase id:33
#if _OPENMP
    Index_t thread_num = omp_get_thread_num(); //phase id:33
#else
    Index_t thread_num = 0; //phase id:33
#endif
#pragma omp for
    for (Index_t i = 0; i < length; ++i) { //phase id:34
      drace_read(&regElemlist[i], omp_get_thread_num(), 34, 2185);
      Index_t indx = regElemlist[i]; //phase id:34
      drace_read(&domain.vdov(indx), omp_get_thread_num(), 34, 2186);
      if (domain.vdov(indx) != Real_t(0.)) { //phase id:34
        drace_read(&domain.vdov(indx), omp_get_thread_num(), 34, 2187);
        Real_t dtdvov = dvovmax / (FABS(domain.vdov(indx)) + Real_t(1.e-20)); //phase id:34
        if (dthydro_tmp > dtdvov) { //phase id:34
          dthydro_tmp = dtdvov; //phase id:34
          hydro_elem = indx; //phase id:34
        } //phase id:34
      } //phase id:34
    } //phase id:34
    drace_write(&dthydro_per_thread[thread_num], omp_get_thread_num(), 34, 2194);
    dthydro_per_thread[thread_num] = dthydro_tmp; //phase id:34
    drace_write(&hydro_elem_per_thread[thread_num], omp_get_thread_num(), 34, 2195);
    hydro_elem_per_thread[thread_num] = hydro_elem; //phase id:34
  } //phase id:34
  for (Index_t i = 1; i < threads; ++i) {
    if (dthydro_per_thread[i] < dthydro_per_thread[0]) {
      dthydro_per_thread[0] = dthydro_per_thread[i];
      hydro_elem_per_thread[0] = hydro_elem_per_thread[i];
    }
  }
  if (hydro_elem_per_thread[0] != -1) {
    dthydro = dthydro_per_thread[0];
  }
  return;
}
static inline void CalcTimeConstraintsForElems(Domain &domain) {
  domain.dtcourant() = 1.0e+20;
  domain.dthydro() = 1.0e+20;
  for (Index_t r = 0; r < domain.numReg(); ++r) {
    CalcCourantConstraintForElems(domain, domain.regElemSize(r),
                                  domain.regElemlist(r), domain.qqc(),
                                  domain.dtcourant());
    CalcHydroConstraintForElems(domain, domain.regElemSize(r),
                                domain.regElemlist(r), domain.dvovmax(),
                                domain.dthydro());
  }
}
static inline void LagrangeLeapFrog(Domain &domain) {
#ifdef SEDOV_SYNC_POS_VEL_LATE
  Domain_member fieldData[6];
#endif
  LagrangeNodal(domain);
#ifdef SEDOV_SYNC_POS_VEL_LATE
#endif
  LagrangeElements(domain, domain.numElem());
#if USE_MPI
#ifdef SEDOV_SYNC_POS_VEL_LATE
  CommRecv(domain, MSG_SYNC_POS_VEL, 6, domain.sizeX() + 1, domain.sizeY() + 1,
           domain.sizeZ() + 1, false, false);
  fieldData[0] = &Domain::x;
  fieldData[1] = &Domain::y;
  fieldData[2] = &Domain::z;
  fieldData[3] = &Domain::xd;
  fieldData[4] = &Domain::yd;
  fieldData[5] = &Domain::zd;
  CommSend(domain, MSG_SYNC_POS_VEL, 6, fieldData, domain.sizeX() + 1,
           domain.sizeY() + 1, domain.sizeZ() + 1, false, false);
#endif
#endif
  CalcTimeConstraintsForElems(domain);
#if USE_MPI
#ifdef SEDOV_SYNC_POS_VEL_LATE
  CommSyncPosVel(domain);
#endif
#endif
}
int main(int argc, char *argv[]) {
  Domain *locDom;
  int numRanks;
  int myRank;
  struct cmdLineOpts opts;
#if USE_MPI
  Domain_member fieldData;
#ifdef _OPENMP
  int thread_support;
  MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &thread_support);
  if (thread_support == MPI_THREAD_SINGLE) {
    fprintf(stderr, "The MPI implementation has no support for threading\n");
    MPI_Finalize();
    exit(1);
  }
#else
  MPI_Init(&argc, &argv);
#endif
  MPI_Comm_size(MPI_COMM_WORLD, &numRanks);
  MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
#else
  numRanks = 1;
  myRank = 0;
#endif
  opts.its = 9999999;
  opts.nx = 30;
  opts.numReg = 11;
  opts.numFiles = (int)(numRanks + 10) / 9;
  opts.showProg = 0;
  opts.quiet = 0;
  opts.viz = 0;
  opts.balance = 1;
  opts.cost = 1;
  ParseCommandLineOptions(argc, argv, myRank, &opts);
  if ((myRank == 0) && (opts.quiet == 0)) {
    std::cout << "Running problem size " << opts.nx
              << "^3 per domain until completion\n";
    std::cout << "Num processors: " << numRanks << "\n";
#if _OPENMP
    std::cout << "Num threads: " << omp_get_max_threads() << "\n";
#endif
    std::cout << "Total number of elements: "
              << ((Int8_t)numRanks * opts.nx * opts.nx * opts.nx) << " \n\n";
    std::cout << "To run other sizes, use -s <integer>.\n";
    std::cout << "To run a fixed number of iterations, use -i <integer>.\n";
    std::cout
        << "To run a more or less balanced region set, use -b <integer>.\n";
    std::cout << "To change the relative costs of regions, use -c <integer>.\n";
    std::cout << "To print out progress, use -p\n";
    std::cout << "To write an output file for VisIt, use -v\n";
    std::cout << "See help (-h) for more options\n\n";
  }
  Int_t col, row, plane, side;
  InitMeshDecomp(numRanks, myRank, &col, &row, &plane, &side);
  locDom = new Domain(numRanks, col, row, plane, opts.nx, side, opts.numReg,
                      opts.balance, opts.cost);
#if USE_MPI
  fieldData = &Domain::nodalMass;
  CommRecv(*locDom, MSG_COMM_SBN, 1, locDom->sizeX() + 1, locDom->sizeY() + 1,
           locDom->sizeZ() + 1, true, false);
  CommSend(*locDom, MSG_COMM_SBN, 1, &fieldData, locDom->sizeX() + 1,
           locDom->sizeY() + 1, locDom->sizeZ() + 1, true, false);
  CommSBN(*locDom, 1, &fieldData);
  MPI_Barrier(MPI_COMM_WORLD);
#endif
#if USE_MPI
  double start = MPI_Wtime();
#else
  timeval start;
  gettimeofday(&start, NULL);
#endif
  while ((locDom->time() < locDom->stoptime()) &&
         (locDom->cycle() < opts.its)) {
    TimeIncrement(*locDom);
    LagrangeLeapFrog(*locDom);
    if ((opts.showProg != 0) && (opts.quiet == 0) && (myRank == 0)) {
      std::cout << "cycle = " << locDom->cycle() << ", " << std::scientific
                << "time = " << double(locDom->time()) << ", "
                << "dt=" << double(locDom->deltatime()) << "\n";
      std::cout.unsetf(std::ios_base::floatfield);
    }
  }
  double elapsed_time;
#if USE_MPI
  elapsed_time = MPI_Wtime() - start;
#else
  timeval end;
  gettimeofday(&end, NULL);
  elapsed_time = (double)(end.tv_sec - start.tv_sec) +
                 ((double)(end.tv_usec - start.tv_usec)) / 1000000;
#endif
  double elapsed_timeG;
#if USE_MPI
  MPI_Reduce(&elapsed_time, &elapsed_timeG, 1, MPI_DOUBLE, MPI_MAX, 0,
             MPI_COMM_WORLD);
#else
  elapsed_timeG = elapsed_time;
#endif
  if (opts.viz) {
    DumpToVisit(*locDom, opts.numFiles, myRank, numRanks);
  }
  if ((myRank == 0) && (opts.quiet == 0)) {
    VerifyAndWriteFinalOutput(elapsed_timeG, *locDom, opts.nx, numRanks);
  }
  delete locDom;
#if USE_MPI
  MPI_Finalize();
#endif
  return 0;
}
#if USE_MPI
#include <mpi.h>
#include <string.h>
#define ALLOW_UNPACKED_PLANE false
#define ALLOW_UNPACKED_ROW false
#define ALLOW_UNPACKED_COL false
void CommRecv(Domain &domain, Int_t msgType, Index_t xferFields, Index_t dx,
              Index_t dy, Index_t dz, bool doRecv, bool planeOnly) {
  if (domain.numRanks() == 1) {
    return;
  }
  int myRank;
  Index_t maxPlaneComm = xferFields * domain.maxPlaneSize();
  Index_t maxEdgeComm = xferFields * domain.maxEdgeSize();
  Index_t pmsg = 0;
  Index_t emsg = 0;
  Index_t cmsg = 0;
  MPI_Datatype baseType = ((sizeof(Real_t) == 4) ? MPI_FLOAT : MPI_DOUBLE);
  bool rowMin, rowMax, colMin, colMax, planeMin, planeMax;
  rowMin = rowMax = colMin = colMax = planeMin = planeMax = true;
  if (domain.rowLoc() == 0) {
    rowMin = false;
  }
  if (domain.rowLoc() == (domain.tp() - 1)) {
    rowMax = false;
  }
  if (domain.colLoc() == 0) {
    colMin = false;
  }
  if (domain.colLoc() == (domain.tp() - 1)) {
    colMax = false;
  }
  if (domain.planeLoc() == 0) {
    planeMin = false;
  }
  if (domain.planeLoc() == (domain.tp() - 1)) {
    planeMax = false;
  }
  for (Index_t i = 0; i < 26; ++i) {
    domain.recvRequest[i] = MPI_REQUEST_NULL;
  }
  MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
  if (planeMin && doRecv) {
    int fromRank = myRank - domain.tp() * domain.tp();
    int recvCount = dx * dy * xferFields;
    MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm], recvCount, baseType,
              fromRank, msgType, MPI_COMM_WORLD, &domain.recvRequest[pmsg]);
    ++pmsg;
  }
  if (planeMax) {
    int fromRank = myRank + domain.tp() * domain.tp();
    int recvCount = dx * dy * xferFields;
    MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm], recvCount, baseType,
              fromRank, msgType, MPI_COMM_WORLD, &domain.recvRequest[pmsg]);
    ++pmsg;
  }
  if (rowMin && doRecv) {
    int fromRank = myRank - domain.tp();
    int recvCount = dx * dz * xferFields;
    MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm], recvCount, baseType,
              fromRank, msgType, MPI_COMM_WORLD, &domain.recvRequest[pmsg]);
    ++pmsg;
  }
  if (rowMax) {
    int fromRank = myRank + domain.tp();
    int recvCount = dx * dz * xferFields;
    MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm], recvCount, baseType,
              fromRank, msgType, MPI_COMM_WORLD, &domain.recvRequest[pmsg]);
    ++pmsg;
  }
  if (colMin && doRecv) {
    int fromRank = myRank - 1;
    int recvCount = dy * dz * xferFields;
    MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm], recvCount, baseType,
              fromRank, msgType, MPI_COMM_WORLD, &domain.recvRequest[pmsg]);
    ++pmsg;
  }
  if (colMax) {
    int fromRank = myRank + 1;
    int recvCount = dy * dz * xferFields;
    MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm], recvCount, baseType,
              fromRank, msgType, MPI_COMM_WORLD, &domain.recvRequest[pmsg]);
    ++pmsg;
  }
  if (!planeOnly) {
    if (rowMin && colMin && doRecv) {
      int fromRank = myRank - domain.tp() - 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dz * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMin && planeMin && doRecv) {
      int fromRank = myRank - domain.tp() * domain.tp() - domain.tp();
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dx * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (colMin && planeMin && doRecv) {
      int fromRank = myRank - domain.tp() * domain.tp() - 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dy * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMax && colMax) {
      int fromRank = myRank + domain.tp() + 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dz * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMax && planeMax) {
      int fromRank = myRank + domain.tp() * domain.tp() + domain.tp();
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dx * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (colMax && planeMax) {
      int fromRank = myRank + domain.tp() * domain.tp() + 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dy * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMax && colMin) {
      int fromRank = myRank + domain.tp() - 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dz * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMin && planeMax) {
      int fromRank = myRank + domain.tp() * domain.tp() - domain.tp();
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dx * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (colMin && planeMax) {
      int fromRank = myRank + domain.tp() * domain.tp() - 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dy * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMin && colMax && doRecv) {
      int fromRank = myRank - domain.tp() + 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dz * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMax && planeMin && doRecv) {
      int fromRank = myRank - domain.tp() * domain.tp() + domain.tp();
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dx * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (colMax && planeMin && doRecv) {
      int fromRank = myRank - domain.tp() * domain.tp() + 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm],
                dy * xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMin && colMin && planeMin && doRecv) {
      int fromRank = myRank - domain.tp() * domain.tp() - domain.tp() - 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                                     cmsg * CACHE_COHERENCE_PAD_REAL],
                xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMin && colMin && planeMax) {
      int fromRank = myRank + domain.tp() * domain.tp() - domain.tp() - 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                                     cmsg * CACHE_COHERENCE_PAD_REAL],
                xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMin && colMax && planeMin && doRecv) {
      int fromRank = myRank - domain.tp() * domain.tp() - domain.tp() + 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                                     cmsg * CACHE_COHERENCE_PAD_REAL],
                xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMin && colMax && planeMax) {
      int fromRank = myRank + domain.tp() * domain.tp() - domain.tp() + 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                                     cmsg * CACHE_COHERENCE_PAD_REAL],
                xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMax && colMin && planeMin && doRecv) {
      int fromRank = myRank - domain.tp() * domain.tp() + domain.tp() - 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                                     cmsg * CACHE_COHERENCE_PAD_REAL],
                xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMax && colMin && planeMax) {
      int fromRank = myRank + domain.tp() * domain.tp() + domain.tp() - 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                                     cmsg * CACHE_COHERENCE_PAD_REAL],
                xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMax && colMax && planeMin && doRecv) {
      int fromRank = myRank - domain.tp() * domain.tp() + domain.tp() + 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                                     cmsg * CACHE_COHERENCE_PAD_REAL],
                xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMax && colMax && planeMax) {
      int fromRank = myRank + domain.tp() * domain.tp() + domain.tp() + 1;
      MPI_Irecv(&domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                                     cmsg * CACHE_COHERENCE_PAD_REAL],
                xferFields, baseType, fromRank, msgType, MPI_COMM_WORLD,
                &domain.recvRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
  }
}
void CommSend(Domain &domain, Int_t msgType, Index_t xferFields,
              Domain_member *fieldData, Index_t dx, Index_t dy, Index_t dz,
              bool doSend, bool planeOnly) {
  if (domain.numRanks() == 1) {
    return;
  }
  int myRank;
  Index_t maxPlaneComm = xferFields * domain.maxPlaneSize();
  Index_t maxEdgeComm = xferFields * domain.maxEdgeSize();
  Index_t pmsg = 0;
  Index_t emsg = 0;
  Index_t cmsg = 0;
  MPI_Datatype baseType = ((sizeof(Real_t) == 4) ? MPI_FLOAT : MPI_DOUBLE);
  MPI_Status status[26];
  Real_t *destAddr;
  bool rowMin, rowMax, colMin, colMax, planeMin, planeMax;
  rowMin = rowMax = colMin = colMax = planeMin = planeMax = true;
  if (domain.rowLoc() == 0) {
    rowMin = false;
  }
  if (domain.rowLoc() == (domain.tp() - 1)) {
    rowMax = false;
  }
  if (domain.colLoc() == 0) {
    colMin = false;
  }
  if (domain.colLoc() == (domain.tp() - 1)) {
    colMax = false;
  }
  if (domain.planeLoc() == 0) {
    planeMin = false;
  }
  if (domain.planeLoc() == (domain.tp() - 1)) {
    planeMax = false;
  }
  for (Index_t i = 0; i < 26; ++i) {
    domain.sendRequest[i] = MPI_REQUEST_NULL;
  }
  MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
  if (planeMin | planeMax) {
    int sendCount = dx * dy;
    if (planeMin) {
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < sendCount; ++i) {
          destAddr[i] = (domain.*src)(i);
        }
        destAddr += sendCount;
      }
      destAddr -= xferFields * sendCount;
      MPI_Isend(destAddr, xferFields * sendCount, baseType,
                myRank - domain.tp() * domain.tp(), msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg]);
      ++pmsg;
    }
    if (planeMax && doSend) {
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < sendCount; ++i) {
          destAddr[i] = (domain.*src)(dx * dy * (dz - 1) + i);
        }
        destAddr += sendCount;
      }
      destAddr -= xferFields * sendCount;
      MPI_Isend(destAddr, xferFields * sendCount, baseType,
                myRank + domain.tp() * domain.tp(), msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg]);
      ++pmsg;
    }
  }
  if (rowMin | rowMax) {
    int sendCount = dx * dz;
    if (rowMin) {
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dx; ++j) {
            destAddr[i * dx + j] = (domain.*src)(i * dx * dy + j);
          }
        }
        destAddr += sendCount;
      }
      destAddr -= xferFields * sendCount;
      MPI_Isend(destAddr, xferFields * sendCount, baseType,
                myRank - domain.tp(), msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg]);
      ++pmsg;
    }
    if (rowMax && doSend) {
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dx; ++j) {
            destAddr[i * dx + j] =
                (domain.*src)(dx * (dy - 1) + i * dx * dy + j);
          }
        }
        destAddr += sendCount;
      }
      destAddr -= xferFields * sendCount;
      MPI_Isend(destAddr, xferFields * sendCount, baseType,
                myRank + domain.tp(), msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg]);
      ++pmsg;
    }
  }
  if (colMin | colMax) {
    int sendCount = dy * dz;
    if (colMin) {
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dy; ++j) {
            destAddr[i * dy + j] = (domain.*src)(i * dx * dy + j * dx);
          }
        }
        destAddr += sendCount;
      }
      destAddr -= xferFields * sendCount;
      MPI_Isend(destAddr, xferFields * sendCount, baseType, myRank - 1, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg]);
      ++pmsg;
    }
    if (colMax && doSend) {
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dy; ++j) {
            destAddr[i * dy + j] = (domain.*src)(dx - 1 + i * dx * dy + j * dx);
          }
        }
        destAddr += sendCount;
      }
      destAddr -= xferFields * sendCount;
      MPI_Isend(destAddr, xferFields * sendCount, baseType, myRank + 1, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg]);
      ++pmsg;
    }
  }
  if (!planeOnly) {
    if (rowMin && colMin) {
      int toRank = myRank - domain.tp() - 1;
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          destAddr[i] = (domain.*src)(i * dx * dy);
        }
        destAddr += dz;
      }
      destAddr -= xferFields * dz;
      MPI_Isend(destAddr, xferFields * dz, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMin && planeMin) {
      int toRank = myRank - domain.tp() * domain.tp() - domain.tp();
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dx; ++i) {
          destAddr[i] = (domain.*src)(i);
        }
        destAddr += dx;
      }
      destAddr -= xferFields * dx;
      MPI_Isend(destAddr, xferFields * dx, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (colMin && planeMin) {
      int toRank = myRank - domain.tp() * domain.tp() - 1;
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dy; ++i) {
          destAddr[i] = (domain.*src)(i * dx);
        }
        destAddr += dy;
      }
      destAddr -= xferFields * dy;
      MPI_Isend(destAddr, xferFields * dy, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMax && colMax && doSend) {
      int toRank = myRank + domain.tp() + 1;
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          destAddr[i] = (domain.*src)(dx * dy - 1 + i * dx * dy);
        }
        destAddr += dz;
      }
      destAddr -= xferFields * dz;
      MPI_Isend(destAddr, xferFields * dz, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMax && planeMax && doSend) {
      int toRank = myRank + domain.tp() * domain.tp() + domain.tp();
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dx; ++i) {
          destAddr[i] = (domain.*src)(dx * (dy - 1) + dx * dy * (dz - 1) + i);
        }
        destAddr += dx;
      }
      destAddr -= xferFields * dx;
      MPI_Isend(destAddr, xferFields * dx, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (colMax && planeMax && doSend) {
      int toRank = myRank + domain.tp() * domain.tp() + 1;
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dy; ++i) {
          destAddr[i] = (domain.*src)(dx * dy * (dz - 1) + dx - 1 + i * dx);
        }
        destAddr += dy;
      }
      destAddr -= xferFields * dy;
      MPI_Isend(destAddr, xferFields * dy, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMax && colMin && doSend) {
      int toRank = myRank + domain.tp() - 1;
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          destAddr[i] = (domain.*src)(dx * (dy - 1) + i * dx * dy);
        }
        destAddr += dz;
      }
      destAddr -= xferFields * dz;
      MPI_Isend(destAddr, xferFields * dz, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMin && planeMax && doSend) {
      int toRank = myRank + domain.tp() * domain.tp() - domain.tp();
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dx; ++i) {
          destAddr[i] = (domain.*src)(dx * dy * (dz - 1) + i);
        }
        destAddr += dx;
      }
      destAddr -= xferFields * dx;
      MPI_Isend(destAddr, xferFields * dx, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (colMin && planeMax && doSend) {
      int toRank = myRank + domain.tp() * domain.tp() - 1;
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dy; ++i) {
          destAddr[i] = (domain.*src)(dx * dy * (dz - 1) + i * dx);
        }
        destAddr += dy;
      }
      destAddr -= xferFields * dy;
      MPI_Isend(destAddr, xferFields * dy, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMin && colMax) {
      int toRank = myRank - domain.tp() + 1;
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          destAddr[i] = (domain.*src)(dx - 1 + i * dx * dy);
        }
        destAddr += dz;
      }
      destAddr -= xferFields * dz;
      MPI_Isend(destAddr, xferFields * dz, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMax && planeMin) {
      int toRank = myRank - domain.tp() * domain.tp() + domain.tp();
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dx; ++i) {
          destAddr[i] = (domain.*src)(dx * (dy - 1) + i);
        }
        destAddr += dx;
      }
      destAddr -= xferFields * dx;
      MPI_Isend(destAddr, xferFields * dx, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (colMax && planeMin) {
      int toRank = myRank - domain.tp() * domain.tp() + 1;
      destAddr = &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member src = fieldData[fi];
        for (Index_t i = 0; i < dy; ++i) {
          destAddr[i] = (domain.*src)(dx - 1 + i * dx);
        }
        destAddr += dy;
      }
      destAddr -= xferFields * dy;
      MPI_Isend(destAddr, xferFields * dy, baseType, toRank, msgType,
                MPI_COMM_WORLD, &domain.sendRequest[pmsg + emsg]);
      ++emsg;
    }
    if (rowMin && colMin && planeMin) {
      int toRank = myRank - domain.tp() * domain.tp() - domain.tp() - 1;
      Real_t *comBuf =
          &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                               cmsg * CACHE_COHERENCE_PAD_REAL];
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        comBuf[fi] = (domain.*fieldData[fi])(0);
      }
      MPI_Isend(comBuf, xferFields, baseType, toRank, msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMin && colMin && planeMax && doSend) {
      int toRank = myRank + domain.tp() * domain.tp() - domain.tp() - 1;
      Real_t *comBuf =
          &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                               cmsg * CACHE_COHERENCE_PAD_REAL];
      Index_t idx = dx * dy * (dz - 1);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        comBuf[fi] = (domain.*fieldData[fi])(idx);
      }
      MPI_Isend(comBuf, xferFields, baseType, toRank, msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMin && colMax && planeMin) {
      int toRank = myRank - domain.tp() * domain.tp() - domain.tp() + 1;
      Real_t *comBuf =
          &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                               cmsg * CACHE_COHERENCE_PAD_REAL];
      Index_t idx = dx - 1;
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        comBuf[fi] = (domain.*fieldData[fi])(idx);
      }
      MPI_Isend(comBuf, xferFields, baseType, toRank, msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMin && colMax && planeMax && doSend) {
      int toRank = myRank + domain.tp() * domain.tp() - domain.tp() + 1;
      Real_t *comBuf =
          &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                               cmsg * CACHE_COHERENCE_PAD_REAL];
      Index_t idx = dx * dy * (dz - 1) + (dx - 1);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        comBuf[fi] = (domain.*fieldData[fi])(idx);
      }
      MPI_Isend(comBuf, xferFields, baseType, toRank, msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMax && colMin && planeMin) {
      int toRank = myRank - domain.tp() * domain.tp() + domain.tp() - 1;
      Real_t *comBuf =
          &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                               cmsg * CACHE_COHERENCE_PAD_REAL];
      Index_t idx = dx * (dy - 1);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        comBuf[fi] = (domain.*fieldData[fi])(idx);
      }
      MPI_Isend(comBuf, xferFields, baseType, toRank, msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMax && colMin && planeMax && doSend) {
      int toRank = myRank + domain.tp() * domain.tp() + domain.tp() - 1;
      Real_t *comBuf =
          &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                               cmsg * CACHE_COHERENCE_PAD_REAL];
      Index_t idx = dx * dy * (dz - 1) + dx * (dy - 1);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        comBuf[fi] = (domain.*fieldData[fi])(idx);
      }
      MPI_Isend(comBuf, xferFields, baseType, toRank, msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMax && colMax && planeMin) {
      int toRank = myRank - domain.tp() * domain.tp() + domain.tp() + 1;
      Real_t *comBuf =
          &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                               cmsg * CACHE_COHERENCE_PAD_REAL];
      Index_t idx = dx * dy - 1;
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        comBuf[fi] = (domain.*fieldData[fi])(idx);
      }
      MPI_Isend(comBuf, xferFields, baseType, toRank, msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
    if (rowMax && colMax && planeMax && doSend) {
      int toRank = myRank + domain.tp() * domain.tp() + domain.tp() + 1;
      Real_t *comBuf =
          &domain.commDataSend[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                               cmsg * CACHE_COHERENCE_PAD_REAL];
      Index_t idx = dx * dy * dz - 1;
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        comBuf[fi] = (domain.*fieldData[fi])(idx);
      }
      MPI_Isend(comBuf, xferFields, baseType, toRank, msgType, MPI_COMM_WORLD,
                &domain.sendRequest[pmsg + emsg + cmsg]);
      ++cmsg;
    }
  }
  MPI_Waitall(26, domain.sendRequest, status);
}
void CommSBN(Domain &domain, Int_t xferFields, Domain_member *fieldData) {
  if (domain.numRanks() == 1) {
    return;
  }
  int myRank;
  Index_t maxPlaneComm = xferFields * domain.maxPlaneSize();
  Index_t maxEdgeComm = xferFields * domain.maxEdgeSize();
  Index_t pmsg = 0;
  Index_t emsg = 0;
  Index_t cmsg = 0;
  Index_t dx = domain.sizeX() + 1;
  Index_t dy = domain.sizeY() + 1;
  Index_t dz = domain.sizeZ() + 1;
  MPI_Status status;
  Real_t *srcAddr;
  Index_t rowMin, rowMax, colMin, colMax, planeMin, planeMax;
  rowMin = rowMax = colMin = colMax = planeMin = planeMax = 1;
  if (domain.rowLoc() == 0) {
    rowMin = 0;
  }
  if (domain.rowLoc() == (domain.tp() - 1)) {
    rowMax = 0;
  }
  if (domain.colLoc() == 0) {
    colMin = 0;
  }
  if (domain.colLoc() == (domain.tp() - 1)) {
    colMax = 0;
  }
  if (domain.planeLoc() == 0) {
    planeMin = 0;
  }
  if (domain.planeLoc() == (domain.tp() - 1)) {
    planeMax = 0;
  }
  MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
  if (planeMin | planeMax) {
    Index_t opCount = dx * dy;
    if (planeMin) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(i) += srcAddr[i];
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
    if (planeMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(dx * dy * (dz - 1) + i) += srcAddr[i];
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
  }
  if (rowMin | rowMax) {
    Index_t opCount = dx * dz;
    if (rowMin) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dx; ++j) {
            (domain.*dest)(i * dx * dy + j) += srcAddr[i * dx + j];
          }
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
    if (rowMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dx; ++j) {
            (domain.*dest)(dx * (dy - 1) + i * dx * dy + j) +=
                srcAddr[i * dx + j];
          }
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
  }
  if (colMin | colMax) {
    Index_t opCount = dy * dz;
    if (colMin) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dy; ++j) {
            (domain.*dest)(i * dx * dy + j * dx) += srcAddr[i * dy + j];
          }
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
    if (colMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dy; ++j) {
            (domain.*dest)(dx - 1 + i * dx * dy + j * dx) +=
                srcAddr[i * dy + j];
          }
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
  }
  if (rowMin & colMin) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dz; ++i) {
        (domain.*dest)(i * dx * dy) += srcAddr[i];
      }
      srcAddr += dz;
    }
    ++emsg;
  }
  if (rowMin & planeMin) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dx; ++i) {
        (domain.*dest)(i) += srcAddr[i];
      }
      srcAddr += dx;
    }
    ++emsg;
  }
  if (colMin & planeMin) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dy; ++i) {
        (domain.*dest)(i * dx) += srcAddr[i];
      }
      srcAddr += dy;
    }
    ++emsg;
  }
  if (rowMax & colMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dz; ++i) {
        (domain.*dest)(dx * dy - 1 + i * dx * dy) += srcAddr[i];
      }
      srcAddr += dz;
    }
    ++emsg;
  }
  if (rowMax & planeMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dx; ++i) {
        (domain.*dest)(dx * (dy - 1) + dx * dy * (dz - 1) + i) += srcAddr[i];
      }
      srcAddr += dx;
    }
    ++emsg;
  }
  if (colMax & planeMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dy; ++i) {
        (domain.*dest)(dx * dy * (dz - 1) + dx - 1 + i * dx) += srcAddr[i];
      }
      srcAddr += dy;
    }
    ++emsg;
  }
  if (rowMax & colMin) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dz; ++i) {
        (domain.*dest)(dx * (dy - 1) + i * dx * dy) += srcAddr[i];
      }
      srcAddr += dz;
    }
    ++emsg;
  }
  if (rowMin & planeMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dx; ++i) {
        (domain.*dest)(dx * dy * (dz - 1) + i) += srcAddr[i];
      }
      srcAddr += dx;
    }
    ++emsg;
  }
  if (colMin & planeMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dy; ++i) {
        (domain.*dest)(dx * dy * (dz - 1) + i * dx) += srcAddr[i];
      }
      srcAddr += dy;
    }
    ++emsg;
  }
  if (rowMin & colMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dz; ++i) {
        (domain.*dest)(dx - 1 + i * dx * dy) += srcAddr[i];
      }
      srcAddr += dz;
    }
    ++emsg;
  }
  if (rowMax & planeMin) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dx; ++i) {
        (domain.*dest)(dx * (dy - 1) + i) += srcAddr[i];
      }
      srcAddr += dx;
    }
    ++emsg;
  }
  if (colMax & planeMin) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dy; ++i) {
        (domain.*dest)(dx - 1 + i * dx) += srcAddr[i];
      }
      srcAddr += dy;
    }
    ++emsg;
  }
  if (rowMin & colMin & planeMin) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(0) += comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMin & colMin & planeMax) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy * (dz - 1);
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) += comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMin & colMax & planeMin) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx - 1;
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) += comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMin & colMax & planeMax) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy * (dz - 1) + (dx - 1);
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) += comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMax & colMin & planeMin) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * (dy - 1);
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) += comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMax & colMin & planeMax) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy * (dz - 1) + dx * (dy - 1);
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) += comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMax & colMax & planeMin) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy - 1;
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) += comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMax & colMax & planeMax) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy * dz - 1;
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) += comBuf[fi];
    }
    ++cmsg;
  }
}
void CommSyncPosVel(Domain &domain) {
  if (domain.numRanks() == 1) {
    return;
  }
  int myRank;
  bool doRecv = false;
  Index_t xferFields = 6;
  Domain_member fieldData[6];
  Index_t maxPlaneComm = xferFields * domain.maxPlaneSize();
  Index_t maxEdgeComm = xferFields * domain.maxEdgeSize();
  Index_t pmsg = 0;
  Index_t emsg = 0;
  Index_t cmsg = 0;
  Index_t dx = domain.sizeX() + 1;
  Index_t dy = domain.sizeY() + 1;
  Index_t dz = domain.sizeZ() + 1;
  MPI_Status status;
  Real_t *srcAddr;
  bool rowMin, rowMax, colMin, colMax, planeMin, planeMax;
  rowMin = rowMax = colMin = colMax = planeMin = planeMax = true;
  if (domain.rowLoc() == 0) {
    rowMin = false;
  }
  if (domain.rowLoc() == (domain.tp() - 1)) {
    rowMax = false;
  }
  if (domain.colLoc() == 0) {
    colMin = false;
  }
  if (domain.colLoc() == (domain.tp() - 1)) {
    colMax = false;
  }
  if (domain.planeLoc() == 0) {
    planeMin = false;
  }
  if (domain.planeLoc() == (domain.tp() - 1)) {
    planeMax = false;
  }
  fieldData[0] = &Domain::x;
  fieldData[1] = &Domain::y;
  fieldData[2] = &Domain::z;
  fieldData[3] = &Domain::xd;
  fieldData[4] = &Domain::yd;
  fieldData[5] = &Domain::zd;
  MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
  if (planeMin | planeMax) {
    Index_t opCount = dx * dy;
    if (planeMin && doRecv) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(i) = srcAddr[i];
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
    if (planeMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(dx * dy * (dz - 1) + i) = srcAddr[i];
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
  }
  if (rowMin | rowMax) {
    Index_t opCount = dx * dz;
    if (rowMin && doRecv) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dx; ++j) {
            (domain.*dest)(i * dx * dy + j) = srcAddr[i * dx + j];
          }
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
    if (rowMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dx; ++j) {
            (domain.*dest)(dx * (dy - 1) + i * dx * dy + j) =
                srcAddr[i * dx + j];
          }
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
  }
  if (colMin | colMax) {
    Index_t opCount = dy * dz;
    if (colMin && doRecv) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dy; ++j) {
            (domain.*dest)(i * dx * dy + j * dx) = srcAddr[i * dy + j];
          }
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
    if (colMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < dz; ++i) {
          for (Index_t j = 0; j < dy; ++j) {
            (domain.*dest)(dx - 1 + i * dx * dy + j * dx) = srcAddr[i * dy + j];
          }
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
  }
  if (rowMin && colMin && doRecv) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dz; ++i) {
        (domain.*dest)(i * dx * dy) = srcAddr[i];
      }
      srcAddr += dz;
    }
    ++emsg;
  }
  if (rowMin && planeMin && doRecv) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dx; ++i) {
        (domain.*dest)(i) = srcAddr[i];
      }
      srcAddr += dx;
    }
    ++emsg;
  }
  if (colMin && planeMin && doRecv) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dy; ++i) {
        (domain.*dest)(i * dx) = srcAddr[i];
      }
      srcAddr += dy;
    }
    ++emsg;
  }
  if (rowMax && colMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dz; ++i) {
        (domain.*dest)(dx * dy - 1 + i * dx * dy) = srcAddr[i];
      }
      srcAddr += dz;
    }
    ++emsg;
  }
  if (rowMax && planeMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dx; ++i) {
        (domain.*dest)(dx * (dy - 1) + dx * dy * (dz - 1) + i) = srcAddr[i];
      }
      srcAddr += dx;
    }
    ++emsg;
  }
  if (colMax && planeMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dy; ++i) {
        (domain.*dest)(dx * dy * (dz - 1) + dx - 1 + i * dx) = srcAddr[i];
      }
      srcAddr += dy;
    }
    ++emsg;
  }
  if (rowMax && colMin) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dz; ++i) {
        (domain.*dest)(dx * (dy - 1) + i * dx * dy) = srcAddr[i];
      }
      srcAddr += dz;
    }
    ++emsg;
  }
  if (rowMin && planeMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dx; ++i) {
        (domain.*dest)(dx * dy * (dz - 1) + i) = srcAddr[i];
      }
      srcAddr += dx;
    }
    ++emsg;
  }
  if (colMin && planeMax) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dy; ++i) {
        (domain.*dest)(dx * dy * (dz - 1) + i * dx) = srcAddr[i];
      }
      srcAddr += dy;
    }
    ++emsg;
  }
  if (rowMin && colMax && doRecv) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dz; ++i) {
        (domain.*dest)(dx - 1 + i * dx * dy) = srcAddr[i];
      }
      srcAddr += dz;
    }
    ++emsg;
  }
  if (rowMax && planeMin && doRecv) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dx; ++i) {
        (domain.*dest)(dx * (dy - 1) + i) = srcAddr[i];
      }
      srcAddr += dx;
    }
    ++emsg;
  }
  if (colMax && planeMin && doRecv) {
    srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm];
    MPI_Wait(&domain.recvRequest[pmsg + emsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      Domain_member dest = fieldData[fi];
      for (Index_t i = 0; i < dy; ++i) {
        (domain.*dest)(dx - 1 + i * dx) = srcAddr[i];
      }
      srcAddr += dy;
    }
    ++emsg;
  }
  if (rowMin && colMin && planeMin && doRecv) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(0) = comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMin && colMin && planeMax) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy * (dz - 1);
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) = comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMin && colMax && planeMin && doRecv) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx - 1;
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) = comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMin && colMax && planeMax) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy * (dz - 1) + (dx - 1);
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) = comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMax && colMin && planeMin && doRecv) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * (dy - 1);
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) = comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMax && colMin && planeMax) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy * (dz - 1) + dx * (dy - 1);
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) = comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMax && colMax && planeMin && doRecv) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy - 1;
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) = comBuf[fi];
    }
    ++cmsg;
  }
  if (rowMax && colMax && planeMax) {
    Real_t *comBuf =
        &domain.commDataRecv[pmsg * maxPlaneComm + emsg * maxEdgeComm +
                             cmsg * CACHE_COHERENCE_PAD_REAL];
    Index_t idx = dx * dy * dz - 1;
    MPI_Wait(&domain.recvRequest[pmsg + emsg + cmsg], &status);
    for (Index_t fi = 0; fi < xferFields; ++fi) {
      (domain.*fieldData[fi])(idx) = comBuf[fi];
    }
    ++cmsg;
  }
}
void CommMonoQ(Domain &domain) {
  if (domain.numRanks() == 1) {
    return;
  }
  int myRank;
  Index_t xferFields = 3;
  Domain_member fieldData[3];
  Index_t fieldOffset[3];
  Index_t maxPlaneComm = xferFields * domain.maxPlaneSize();
  Index_t pmsg = 0;
  Index_t dx = domain.sizeX();
  Index_t dy = domain.sizeY();
  Index_t dz = domain.sizeZ();
  MPI_Status status;
  Real_t *srcAddr;
  bool rowMin, rowMax, colMin, colMax, planeMin, planeMax;
  rowMin = rowMax = colMin = colMax = planeMin = planeMax = true;
  if (domain.rowLoc() == 0) {
    rowMin = false;
  }
  if (domain.rowLoc() == (domain.tp() - 1)) {
    rowMax = false;
  }
  if (domain.colLoc() == 0) {
    colMin = false;
  }
  if (domain.colLoc() == (domain.tp() - 1)) {
    colMax = false;
  }
  if (domain.planeLoc() == 0) {
    planeMin = false;
  }
  if (domain.planeLoc() == (domain.tp() - 1)) {
    planeMax = false;
  }
  fieldData[0] = &Domain::delv_xi;
  fieldData[1] = &Domain::delv_eta;
  fieldData[2] = &Domain::delv_zeta;
  fieldOffset[0] = domain.numElem();
  fieldOffset[1] = domain.numElem();
  fieldOffset[2] = domain.numElem();
  MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
  if (planeMin | planeMax) {
    Index_t opCount = dx * dy;
    if (planeMin) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(fieldOffset[fi] + i) = srcAddr[i];
        }
        srcAddr += opCount;
        fieldOffset[fi] += opCount;
      }
      ++pmsg;
    }
    if (planeMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(fieldOffset[fi] + i) = srcAddr[i];
        }
        srcAddr += opCount;
        fieldOffset[fi] += opCount;
      }
      ++pmsg;
    }
  }
  if (rowMin | rowMax) {
    Index_t opCount = dx * dz;
    if (rowMin) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(fieldOffset[fi] + i) = srcAddr[i];
        }
        srcAddr += opCount;
        fieldOffset[fi] += opCount;
      }
      ++pmsg;
    }
    if (rowMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(fieldOffset[fi] + i) = srcAddr[i];
        }
        srcAddr += opCount;
        fieldOffset[fi] += opCount;
      }
      ++pmsg;
    }
  }
  if (colMin | colMax) {
    Index_t opCount = dy * dz;
    if (colMin) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(fieldOffset[fi] + i) = srcAddr[i];
        }
        srcAddr += opCount;
        fieldOffset[fi] += opCount;
      }
      ++pmsg;
    }
    if (colMax) {
      srcAddr = &domain.commDataRecv[pmsg * maxPlaneComm];
      MPI_Wait(&domain.recvRequest[pmsg], &status);
      for (Index_t fi = 0; fi < xferFields; ++fi) {
        Domain_member dest = fieldData[fi];
        for (Index_t i = 0; i < opCount; ++i) {
          (domain.*dest)(fieldOffset[fi] + i) = srcAddr[i];
        }
        srcAddr += opCount;
      }
      ++pmsg;
    }
  }
}
#endif
#include <math.h>
#if USE_MPI
#include <mpi.h>
#endif
#if _OPENMP
#include <omp.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <cstdlib>
Domain::Domain(Int_t numRanks, Index_t colLoc, Index_t rowLoc, Index_t planeLoc,
               Index_t nx, Int_t tp, Int_t nr, Int_t balance, Int_t cost)
    : m_e_cut(Real_t(1.0e-7)), m_p_cut(Real_t(1.0e-7)), m_q_cut(Real_t(1.0e-7)),
      m_v_cut(Real_t(1.0e-10)), m_u_cut(Real_t(1.0e-7)), m_hgcoef(Real_t(3.0)),
      m_ss4o3(Real_t(4.0) / Real_t(3.0)), m_qstop(Real_t(1.0e+12)),
      m_monoq_max_slope(Real_t(1.0)), m_monoq_limiter_mult(Real_t(2.0)),
      m_qlc_monoq(Real_t(0.5)), m_qqc_monoq(Real_t(2.0) / Real_t(3.0)),
      m_qqc(Real_t(2.0)), m_eosvmax(Real_t(1.0e+9)), m_eosvmin(Real_t(1.0e-9)),
      m_pmin(Real_t(0.)), m_emin(Real_t(-1.0e+15)), m_dvovmax(Real_t(0.1)),
      m_refdens(Real_t(1.0)),
      m_regNumList(0), m_nodeElemStart(0), m_nodeElemCornerList(0),
      m_regElemSize(0), m_regElemlist(0)
#if USE_MPI
      ,
      commDataSend(0), commDataRecv(0)
#endif
{
  Index_t edgeElems = nx;
  Index_t edgeNodes = edgeElems + 1;
  this->cost() = cost;
  m_tp = tp;
  m_numRanks = numRanks;
  m_colLoc = colLoc;
  m_rowLoc = rowLoc;
  m_planeLoc = planeLoc;
  m_sizeX = edgeElems;
  m_sizeY = edgeElems;
  m_sizeZ = edgeElems;
  m_numElem = edgeElems * edgeElems * edgeElems;
  m_numNode = edgeNodes * edgeNodes * edgeNodes;
  m_regNumList = new Index_t[numElem()];
  AllocateElemPersistent(numElem());
  AllocateNodePersistent(numNode());
  SetupCommBuffers(edgeNodes);
  for (Index_t i = 0; i < numElem(); ++i) {
    e(i) = Real_t(0.0);
    p(i) = Real_t(0.0);
    q(i) = Real_t(0.0);
    ss(i) = Real_t(0.0);
  }
  for (Index_t i = 0; i < numElem(); ++i) {
    v(i) = Real_t(1.0);
  }
  for (Index_t i = 0; i < numNode(); ++i) {
    xd(i) = Real_t(0.0);
    yd(i) = Real_t(0.0);
    zd(i) = Real_t(0.0);
  }
  for (Index_t i = 0; i < numNode(); ++i) {
    xdd(i) = Real_t(0.0);
    ydd(i) = Real_t(0.0);
    zdd(i) = Real_t(0.0);
  }
  for (Index_t i = 0; i < numNode(); ++i) {
    nodalMass(i) = Real_t(0.0);
  }
  BuildMesh(nx, edgeNodes, edgeElems);
#if _OPENMP
  SetupThreadSupportStructures();
#endif
  CreateRegionIndexSets(nr, balance);
  SetupSymmetryPlanes(edgeNodes);
  SetupElementConnectivities(edgeElems);
  SetupBoundaryConditions(edgeElems);
  dtfixed() = Real_t(-1.0e-6);
  stoptime() = Real_t(1.0e-2);
  deltatimemultlb() = Real_t(1.1);
  deltatimemultub() = Real_t(1.2);
  dtcourant() = Real_t(1.0e+20);
  dthydro() = Real_t(1.0e+20);
  dtmax() = Real_t(1.0e-2);
  time() = Real_t(0.);
  cycle() = Int_t(0);
  for (Index_t i = 0; i < numElem(); ++i) {
    Real_t x_local[8], y_local[8], z_local[8];
    Index_t *elemToNode = nodelist(i);
    for (Index_t lnode = 0; lnode < 8; ++lnode) {
      Index_t gnode = elemToNode[lnode];
      x_local[lnode] = x(gnode);
      y_local[lnode] = y(gnode);
      z_local[lnode] = z(gnode);
    }
    Real_t volume = CalcElemVolume(x_local, y_local, z_local);
    volo(i) = volume;
    elemMass(i) = volume;
    for (Index_t j = 0; j < 8; ++j) {
      Index_t idx = elemToNode[j];
      nodalMass(idx) += volume / Real_t(8.0);
    }
  }
  const Real_t ebase = Real_t(3.948746e+7);
  Real_t scale = (nx * m_tp) / Real_t(45.0);
  Real_t einit = ebase * scale * scale * scale;
  if (m_rowLoc + m_colLoc + m_planeLoc == 0) {
    e(0) = einit;
  }
  deltatime() = (Real_t(.5) * cbrt(volo(0))) / sqrt(Real_t(2.0) * einit);
}
Domain::~Domain() {
  delete[] m_regNumList;
  delete[] m_nodeElemStart;
  delete[] m_nodeElemCornerList;
  delete[] m_regElemSize;
  for (Index_t i = 0; i < numReg(); ++i) {
    delete[] m_regElemlist[i];
  }
  delete[] m_regElemlist;
#if USE_MPI
  delete[] commDataSend;
  delete[] commDataRecv;
#endif
}
void Domain::BuildMesh(Int_t nx, Int_t edgeNodes, Int_t edgeElems) {
  Index_t meshEdgeElems = m_tp * nx;
  Index_t nidx = 0;
  Real_t tz = Real_t(1.125) * Real_t(m_planeLoc * nx) / Real_t(meshEdgeElems);
  for (Index_t plane = 0; plane < edgeNodes; ++plane) {
    Real_t ty = Real_t(1.125) * Real_t(m_rowLoc * nx) / Real_t(meshEdgeElems);
    for (Index_t row = 0; row < edgeNodes; ++row) {
      Real_t tx = Real_t(1.125) * Real_t(m_colLoc * nx) / Real_t(meshEdgeElems);
      for (Index_t col = 0; col < edgeNodes; ++col) {
        x(nidx) = tx;
        y(nidx) = ty;
        z(nidx) = tz;
        ++nidx;
        tx = Real_t(1.125) * Real_t(m_colLoc * nx + col + 1) /
             Real_t(meshEdgeElems);
      }
      ty = Real_t(1.125) * Real_t(m_rowLoc * nx + row + 1) /
           Real_t(meshEdgeElems);
    }
    tz = Real_t(1.125) * Real_t(m_planeLoc * nx + plane + 1) /
         Real_t(meshEdgeElems);
  }
  Index_t zidx = 0;
  nidx = 0;
  for (Index_t plane = 0; plane < edgeElems; ++plane) {
    for (Index_t row = 0; row < edgeElems; ++row) {
      for (Index_t col = 0; col < edgeElems; ++col) {
        Index_t *localNode = nodelist(zidx);
        localNode[0] = nidx;
        localNode[1] = nidx + 1;
        localNode[2] = nidx + edgeNodes + 1;
        localNode[3] = nidx + edgeNodes;
        localNode[4] = nidx + edgeNodes * edgeNodes;
        localNode[5] = nidx + edgeNodes * edgeNodes + 1;
        localNode[6] = nidx + edgeNodes * edgeNodes + edgeNodes + 1;
        localNode[7] = nidx + edgeNodes * edgeNodes + edgeNodes;
        ++zidx;
        ++nidx;
      }
      ++nidx;
    }
    nidx += edgeNodes;
  }
}
void Domain::SetupThreadSupportStructures() {
#if _OPENMP
  Index_t numthreads = omp_get_max_threads();
#else
  Index_t numthreads = 1;
#endif
  if (numthreads > 1) {
    Index_t *nodeElemCount = new Index_t[numNode()];
    for (Index_t i = 0; i < numNode(); ++i) {
      nodeElemCount[i] = 0;
    }
    for (Index_t i = 0; i < numElem(); ++i) {
      Index_t *nl = nodelist(i);
      for (Index_t j = 0; j < 8; ++j) {
        ++(nodeElemCount[nl[j]]);
      }
    }
    m_nodeElemStart = new Index_t[numNode() + 1];
    m_nodeElemStart[0] = 0;
    for (Index_t i = 1; i <= numNode(); ++i) {
      m_nodeElemStart[i] = m_nodeElemStart[i - 1] + nodeElemCount[i - 1];
    }
    m_nodeElemCornerList = new Index_t[m_nodeElemStart[numNode()]];
    for (Index_t i = 0; i < numNode(); ++i) {
      nodeElemCount[i] = 0;
    }
    for (Index_t i = 0; i < numElem(); ++i) {
      Index_t *nl = nodelist(i);
      for (Index_t j = 0; j < 8; ++j) {
        Index_t m = nl[j];
        Index_t k = i * 8 + j;
        Index_t offset = m_nodeElemStart[m] + nodeElemCount[m];
        m_nodeElemCornerList[offset] = k;
        ++(nodeElemCount[m]);
      }
    }
    Index_t clSize = m_nodeElemStart[numNode()];
    for (Index_t i = 0; i < clSize; ++i) {
      Index_t clv = m_nodeElemCornerList[i];
      if ((clv < 0) || (clv > numElem() * 8)) {
        fprintf(stderr, "AllocateNodeElemIndexes(): nodeElemCornerList entry "
                        "out of range!\n");
#if USE_MPI
        MPI_Abort(MPI_COMM_WORLD, -1);
#else
        exit(-1);
#endif
      }
    }
    delete[] nodeElemCount;
  }
}
void Domain::SetupCommBuffers(Int_t edgeNodes) {
  Index_t maxEdgeSize =
      MAX(this->sizeX(), MAX(this->sizeY(), this->sizeZ())) + 1;
  m_maxPlaneSize = CACHE_ALIGN_REAL(maxEdgeSize * maxEdgeSize);
  m_maxEdgeSize = CACHE_ALIGN_REAL(maxEdgeSize);
  m_rowMin = (m_rowLoc == 0) ? 0 : 1;
  m_rowMax = (m_rowLoc == m_tp - 1) ? 0 : 1;
  m_colMin = (m_colLoc == 0) ? 0 : 1;
  m_colMax = (m_colLoc == m_tp - 1) ? 0 : 1;
  m_planeMin = (m_planeLoc == 0) ? 0 : 1;
  m_planeMax = (m_planeLoc == m_tp - 1) ? 0 : 1;
#if USE_MPI
  Index_t comBufSize =
      (m_rowMin + m_rowMax + m_colMin + m_colMax + m_planeMin + m_planeMax) *
      m_maxPlaneSize * MAX_FIELDS_PER_MPI_COMM;
  comBufSize += ((m_rowMin & m_colMin) + (m_rowMin & m_planeMin) +
                 (m_colMin & m_planeMin) + (m_rowMax & m_colMax) +
                 (m_rowMax & m_planeMax) + (m_colMax & m_planeMax) +
                 (m_rowMax & m_colMin) + (m_rowMin & m_planeMax) +
                 (m_colMin & m_planeMax) + (m_rowMin & m_colMax) +
                 (m_rowMax & m_planeMin) + (m_colMax & m_planeMin)) *
                m_maxEdgeSize * MAX_FIELDS_PER_MPI_COMM;
  comBufSize +=
      ((m_rowMin & m_colMin & m_planeMin) + (m_rowMin & m_colMin & m_planeMax) +
       (m_rowMin & m_colMax & m_planeMin) + (m_rowMin & m_colMax & m_planeMax) +
       (m_rowMax & m_colMin & m_planeMin) + (m_rowMax & m_colMin & m_planeMax) +
       (m_rowMax & m_colMax & m_planeMin) +
       (m_rowMax & m_colMax & m_planeMax)) *
      CACHE_COHERENCE_PAD_REAL;
  this->commDataSend = new Real_t[comBufSize];
  this->commDataRecv = new Real_t[comBufSize];
  memset(this->commDataSend, 0, comBufSize * sizeof(Real_t));
  memset(this->commDataRecv, 0, comBufSize * sizeof(Real_t));
#endif
  if (m_colLoc == 0) {
    m_symmX.resize(edgeNodes * edgeNodes);
  }
  if (m_rowLoc == 0) {
    m_symmY.resize(edgeNodes * edgeNodes);
  }
  if (m_planeLoc == 0) {
    m_symmZ.resize(edgeNodes * edgeNodes);
  }
}
void Domain::CreateRegionIndexSets(Int_t nr, Int_t balance) {
#if USE_MPI
  int myRank;
  MPI_Comm_rank(MPI_COMM_WORLD, &myRank);
  srand(myRank);
#else
  srand(0);
  Index_t myRank = 0;
#endif
  this->numReg() = nr;
  m_regElemSize = new Index_t[numReg()];
  m_regElemlist = new Index_t *[numReg()];
  Index_t nextIndex = 0;
  if (numReg() == 1) {
    while (nextIndex < numElem()) {
      this->regNumList(nextIndex) = 1;
      nextIndex++;
    }
    regElemSize(0) = 0;
  }
  else {
    Int_t regionNum;
    Int_t regionVar;
    Int_t lastReg = -1;
    Int_t binSize;
    Index_t elements;
    Index_t runto = 0;
    Int_t costDenominator = 0;
    Int_t *regBinEnd = new Int_t[numReg()];
    for (Index_t i = 0; i < numReg(); ++i) {
      regElemSize(i) = 0;
      costDenominator += pow((i + 1), balance);
      regBinEnd[i] = costDenominator;
    }
    while (nextIndex < numElem()) {
      regionVar = rand() % costDenominator;
      Index_t i = 0;
      while (regionVar >= regBinEnd[i]) {
        i++;
      }
      regionNum = ((i + myRank) % numReg()) + 1;
      while (regionNum == lastReg) {
        regionVar = rand() % costDenominator;
        i = 0;
        while (regionVar >= regBinEnd[i]) {
          i++;
        }
        regionNum = ((i + myRank) % numReg()) + 1;
      }
      binSize = rand() % 1000;
      if (binSize < 773) {
        elements = rand() % 15 + 1;
      } else if (binSize < 937) {
        elements = rand() % 16 + 16;
      } else if (binSize < 970) {
        elements = rand() % 32 + 32;
      } else if (binSize < 974) {
        elements = rand() % 64 + 64;
      } else if (binSize < 978) {
        elements = rand() % 128 + 128;
      } else if (binSize < 981) {
        elements = rand() % 256 + 256;
      } else {
        elements = rand() % 1537 + 512;
      }
      runto = elements + nextIndex;
      while (nextIndex < runto && nextIndex < numElem()) {
        this->regNumList(nextIndex) = regionNum;
        nextIndex++;
      }
      lastReg = regionNum;
    }
    delete[] regBinEnd;
  }
  for (Index_t i = 0; i < numElem(); ++i) {
    int r = this->regNumList(i) - 1;
    regElemSize(r)++;
  }
  for (Index_t i = 0; i < numReg(); ++i) {
    m_regElemlist[i] = new Index_t[regElemSize(i)];
    regElemSize(i) = 0;
  }
  for (Index_t i = 0; i < numElem(); ++i) {
    Index_t r = regNumList(i) - 1;
    Index_t regndx = regElemSize(r)++;
    regElemlist(r, regndx) = i;
  }
}
void Domain::SetupSymmetryPlanes(Int_t edgeNodes) {
  Index_t nidx = 0;
  for (Index_t i = 0; i < edgeNodes; ++i) {
    Index_t planeInc = i * edgeNodes * edgeNodes;
    Index_t rowInc = i * edgeNodes;
    for (Index_t j = 0; j < edgeNodes; ++j) {
      if (m_planeLoc == 0) {
        m_symmZ[nidx] = rowInc + j;
      }
      if (m_rowLoc == 0) {
        m_symmY[nidx] = planeInc + j;
      }
      if (m_colLoc == 0) {
        m_symmX[nidx] = planeInc + j * edgeNodes;
      }
      ++nidx;
    }
  }
}
void Domain::SetupElementConnectivities(Int_t edgeElems) {
  lxim(0) = 0;
  for (Index_t i = 1; i < numElem(); ++i) {
    lxim(i) = i - 1;
    lxip(i - 1) = i;
  }
  lxip(numElem() - 1) = numElem() - 1;
  for (Index_t i = 0; i < edgeElems; ++i) {
    letam(i) = i;
    letap(numElem() - edgeElems + i) = numElem() - edgeElems + i;
  }
  for (Index_t i = edgeElems; i < numElem(); ++i) {
    letam(i) = i - edgeElems;
    letap(i - edgeElems) = i;
  }
  for (Index_t i = 0; i < edgeElems * edgeElems; ++i) {
    lzetam(i) = i;
    lzetap(numElem() - edgeElems * edgeElems + i) =
        numElem() - edgeElems * edgeElems + i;
  }
  for (Index_t i = edgeElems * edgeElems; i < numElem(); ++i) {
    lzetam(i) = i - edgeElems * edgeElems;
    lzetap(i - edgeElems * edgeElems) = i;
  }
}
void Domain::SetupBoundaryConditions(Int_t edgeElems) {
  Index_t ghostIdx[6];
  for (Index_t i = 0; i < numElem(); ++i) {
    elemBC(i) = Int_t(0);
  }
  for (Index_t i = 0; i < 6; ++i) {
    ghostIdx[i] = INT_MIN;
  }
  Int_t pidx = numElem();
  if (m_planeMin != 0) {
    ghostIdx[0] = pidx;
    pidx += sizeX() * sizeY();
  }
  if (m_planeMax != 0) {
    ghostIdx[1] = pidx;
    pidx += sizeX() * sizeY();
  }
  if (m_rowMin != 0) {
    ghostIdx[2] = pidx;
    pidx += sizeX() * sizeZ();
  }
  if (m_rowMax != 0) {
    ghostIdx[3] = pidx;
    pidx += sizeX() * sizeZ();
  }
  if (m_colMin != 0) {
    ghostIdx[4] = pidx;
    pidx += sizeY() * sizeZ();
  }
  if (m_colMax != 0) {
    ghostIdx[5] = pidx;
  }
  for (Index_t i = 0; i < edgeElems; ++i) {
    Index_t planeInc = i * edgeElems * edgeElems;
    Index_t rowInc = i * edgeElems;
    for (Index_t j = 0; j < edgeElems; ++j) {
      if (m_planeLoc == 0) {
        elemBC(rowInc + j) |= ZETA_M_SYMM;
      } else {
        elemBC(rowInc + j) |= ZETA_M_COMM;
        lzetam(rowInc + j) = ghostIdx[0] + rowInc + j;
      }
      if (m_planeLoc == m_tp - 1) {
        elemBC(rowInc + j + numElem() - edgeElems * edgeElems) |= ZETA_P_FREE;
      } else {
        elemBC(rowInc + j + numElem() - edgeElems * edgeElems) |= ZETA_P_COMM;
        lzetap(rowInc + j + numElem() - edgeElems * edgeElems) =
            ghostIdx[1] + rowInc + j;
      }
      if (m_rowLoc == 0) {
        elemBC(planeInc + j) |= ETA_M_SYMM;
      } else {
        elemBC(planeInc + j) |= ETA_M_COMM;
        letam(planeInc + j) = ghostIdx[2] + rowInc + j;
      }
      if (m_rowLoc == m_tp - 1) {
        elemBC(planeInc + j + edgeElems * edgeElems - edgeElems) |= ETA_P_FREE;
      } else {
        elemBC(planeInc + j + edgeElems * edgeElems - edgeElems) |= ETA_P_COMM;
        letap(planeInc + j + edgeElems * edgeElems - edgeElems) =
            ghostIdx[3] + rowInc + j;
      }
      if (m_colLoc == 0) {
        elemBC(planeInc + j * edgeElems) |= XI_M_SYMM;
      } else {
        elemBC(planeInc + j * edgeElems) |= XI_M_COMM;
        lxim(planeInc + j * edgeElems) = ghostIdx[4] + rowInc + j;
      }
      if (m_colLoc == m_tp - 1) {
        elemBC(planeInc + j * edgeElems + edgeElems - 1) |= XI_P_FREE;
      } else {
        elemBC(planeInc + j * edgeElems + edgeElems - 1) |= XI_P_COMM;
        lxip(planeInc + j * edgeElems + edgeElems - 1) =
            ghostIdx[5] + rowInc + j;
      }
    }
  }
}
void InitMeshDecomp(Int_t numRanks, Int_t myRank, Int_t *col, Int_t *row,
                    Int_t *plane, Int_t *side) {
  Int_t testProcs;
  Int_t dx, dy, dz;
  Int_t myDom;
  testProcs = Int_t(cbrt(Real_t(numRanks)) + 0.5);
  if (testProcs * testProcs * testProcs != numRanks) {
    printf("Num processors must be a cube of an integer (1, 8, 27, ...)\n");
#if USE_MPI
    MPI_Abort(MPI_COMM_WORLD, -1);
#else
    exit(-1);
#endif
  }
  if (sizeof(Real_t) != 4 && sizeof(Real_t) != 8) {
    printf("MPI operations only support float and double right now...\n");
#if USE_MPI
    MPI_Abort(MPI_COMM_WORLD, -1);
#else
    exit(-1);
#endif
  }
  if (MAX_FIELDS_PER_MPI_COMM > CACHE_COHERENCE_PAD_REAL) {
    printf("corner element comm buffers too small.  Fix code.\n");
#if USE_MPI
    MPI_Abort(MPI_COMM_WORLD, -1);
#else
    exit(-1);
#endif
  }
  dx = testProcs;
  dy = testProcs;
  dz = testProcs;
  if (dx * dy * dz != numRanks) {
    printf("error -- must have as many domains as procs\n");
#if USE_MPI
    MPI_Abort(MPI_COMM_WORLD, -1);
#else
    exit(-1);
#endif
  }
  Int_t remainder = dx * dy * dz % numRanks;
  if (myRank < remainder) {
    myDom = myRank * (1 + (dx * dy * dz / numRanks));
  } else {
    myDom = remainder * (1 + (dx * dy * dz / numRanks)) +
            (myRank - remainder) * (dx * dy * dz / numRanks);
  }
  *col = myDom % dx;
  *row = (myDom / dx) % dy;
  *plane = myDom / (dx * dy);
  *side = testProcs;
  return;
}
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <iostream>
#include <iomanip>
#if USE_MPI
#include <mpi.h>
#endif
template <typename IntT> int StrToInt(const char *token, IntT *retVal) {
  const char *c;
  char *endptr;
  const int decimal_base = 10;
  if (token == NULL) {
    return 0;
  }
  c = token;
  *retVal = strtol(c, &endptr, decimal_base);
  if ((endptr != c) && ((*endptr == ' ') || (*endptr == '\0'))) {
    return 1;
  } else {
    return 0;
  }
}
static void PrintCommandLineOptions(char *execname, int myRank) {
  if (myRank == 0) {
    printf("Usage: %s [opts]\n", execname);
    printf(" where [opts] is one or more of:\n");
    printf(" -q              : quiet mode - suppress all stdout\n");
    printf(" -i <iterations> : number of cycles to run\n");
    printf(" -s <size>       : length of cube mesh along side\n");
    printf(" -r <numregions> : Number of distinct regions (def: 11)\n");
    printf(" -b <balance>    : Load balance between regions of a domain (def: "
           "1)\n");
    printf(
        " -c <cost>       : Extra cost of more expensive regions (def: 1)\n");
    printf(" -f <numfiles>   : Number of files to split viz dump into (def: "
           "(np+10)/9)\n");
    printf(" -p              : Print out progress\n");
    printf(" -v              : Output viz file (requires compiling with "
           "-DVIZ_MESH\n");
    printf(" -h              : This message\n");
    printf("\n\n");
  }
}
static void ParseError(const char *message, int myRank) {
  if (myRank == 0) {
    printf("%s\n", message);
#if USE_MPI
    MPI_Abort(MPI_COMM_WORLD, -1);
#else
    exit(-1);
#endif
  }
}
void ParseCommandLineOptions(int argc, char *argv[], Int_t myRank,
                             struct cmdLineOpts *opts) {
  if (argc > 1) {
    int i = 1;
    while (i < argc) {
      int ok;
      if (strcmp(argv[i], "-i") == 0) {
        if (i + 1 >= argc) {
          ParseError("Missing integer argument to -i", myRank);
        }
        ok = StrToInt(argv[i + 1], &(opts->its));
        if (!ok) {
          ParseError("Parse Error on option -i integer value required after "
                     "argument\n",
                     myRank);
        }
        i += 2;
      }
      else if (strcmp(argv[i], "-s") == 0) {
        if (i + 1 >= argc) {
          ParseError("Missing integer argument to -s\n", myRank);
        }
        ok = StrToInt(argv[i + 1], &(opts->nx));
        if (!ok) {
          ParseError("Parse Error on option -s integer value required after "
                     "argument\n",
                     myRank);
        }
        i += 2;
      }
      else if (strcmp(argv[i], "-r") == 0) {
        if (i + 1 >= argc) {
          ParseError("Missing integer argument to -r\n", myRank);
        }
        ok = StrToInt(argv[i + 1], &(opts->numReg));
        if (!ok) {
          ParseError("Parse Error on option -r integer value required after "
                     "argument\n",
                     myRank);
        }
        i += 2;
      }
      else if (strcmp(argv[i], "-f") == 0) {
        if (i + 1 >= argc) {
          ParseError("Missing integer argument to -f\n", myRank);
        }
        ok = StrToInt(argv[i + 1], &(opts->numFiles));
        if (!ok) {
          ParseError("Parse Error on option -f integer value required after "
                     "argument\n",
                     myRank);
        }
        i += 2;
      }
      else if (strcmp(argv[i], "-p") == 0) {
        opts->showProg = 1;
        i++;
      }
      else if (strcmp(argv[i], "-q") == 0) {
        opts->quiet = 1;
        i++;
      } else if (strcmp(argv[i], "-b") == 0) {
        if (i + 1 >= argc) {
          ParseError("Missing integer argument to -b\n", myRank);
        }
        ok = StrToInt(argv[i + 1], &(opts->balance));
        if (!ok) {
          ParseError("Parse Error on option -b integer value required after "
                     "argument\n",
                     myRank);
        }
        i += 2;
      } else if (strcmp(argv[i], "-c") == 0) {
        if (i + 1 >= argc) {
          ParseError("Missing integer argument to -c\n", myRank);
        }
        ok = StrToInt(argv[i + 1], &(opts->cost));
        if (!ok) {
          ParseError("Parse Error on option -c integer value required after "
                     "argument\n",
                     myRank);
        }
        i += 2;
      }
      else if (strcmp(argv[i], "-v") == 0) {
#if VIZ_MESH
        opts->viz = 1;
#else
        ParseError("Use of -v requires compiling with -DVIZ_MESH\n", myRank);
#endif
        i++;
      }
      else if (strcmp(argv[i], "-h") == 0) {
        PrintCommandLineOptions(argv[0], myRank);
#if USE_MPI
        MPI_Abort(MPI_COMM_WORLD, 0);
#else
        exit(0);
#endif
      } else {
        char msg[80];
        PrintCommandLineOptions(argv[0], myRank);
        sprintf(msg, "ERROR: Unknown command line argument: %s\n", argv[i]);
        ParseError(msg, myRank);
      }
    }
  }
}
void VerifyAndWriteFinalOutput(Real_t elapsed_time, Domain &locDom, Int_t nx,
                               Int_t numRanks) {
  Int8_t nx8 = nx;
  Real_t grindTime1 =
      ((elapsed_time * 1e6) / locDom.cycle()) / (nx8 * nx8 * nx8);
  Real_t grindTime2 =
      ((elapsed_time * 1e6) / locDom.cycle()) / (nx8 * nx8 * nx8 * numRanks);
  Index_t ElemId = 0;
  std::cout << "Run completed:\n";
  std::cout << "   Problem size        =  " << nx << "\n";
  std::cout << "   MPI tasks           =  " << numRanks << "\n";
  std::cout << "   Iteration count     =  " << locDom.cycle() << "\n";
  std::cout << "   Final Origin Energy =  ";
  std::cout << std::scientific << std::setprecision(6);
  std::cout << std::setw(12) << locDom.e(ElemId) << "\n";
  Real_t MaxAbsDiff = Real_t(0.0);
  Real_t TotalAbsDiff = Real_t(0.0);
  Real_t MaxRelDiff = Real_t(0.0);
  for (Index_t j = 0; j < nx; ++j) {
    for (Index_t k = j + 1; k < nx; ++k) {
      Real_t AbsDiff = FABS(locDom.e(j * nx + k) - locDom.e(k * nx + j));
      TotalAbsDiff += AbsDiff;
      if (MaxAbsDiff < AbsDiff) {
        MaxAbsDiff = AbsDiff;
      }
      Real_t RelDiff = AbsDiff / locDom.e(k * nx + j);
      if (MaxRelDiff < RelDiff) {
        MaxRelDiff = RelDiff;
      }
    }
  }
  std::cout << "   Testing Plane 0 of Energy Array on rank 0:\n";
  std::cout << "        MaxAbsDiff   = " << std::setw(12) << MaxAbsDiff << "\n";
  std::cout << "        TotalAbsDiff = " << std::setw(12) << TotalAbsDiff
            << "\n";
  std::cout << "        MaxRelDiff   = " << std::setw(12) << MaxRelDiff << "\n";
  std::cout.unsetf(std::ios_base::floatfield);
  std::cout << std::setprecision(2);
  std::cout << "\nElapsed time         = " << std::setw(10) << elapsed_time
            << " (s)\n";
  std::cout << std::setprecision(8);
  std::cout << "Grind time (us/z/c)  = " << std::setw(10) << grindTime1
            << " (per dom)  (" << std::setw(10) << elapsed_time
            << " overall)\n";
  std::cout << "FOM                  = " << std::setw(10) << 1000.0 / grindTime2
            << " (z/s)\n\n";
  return;
}
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#ifdef VIZ_MESH
#ifdef __cplusplus
extern "C" {
#endif
#include "silo.h"
#if USE_MPI
#include "pmpio.h"
#endif
#ifdef __cplusplus
}
#endif
static void DumpDomainToVisit(DBfile *db, Domain &domain, int myRank);
static
#if USE_MPI
    void DumpMultiblockObjects(DBfile *db, PMPIO_baton_t *bat, char basename[],
                               int numRanks);
static void *LULESH_PMPIO_Create(const char *fname, const char *dname,
                                 void *udata);
static void *LULESH_PMPIO_Open(const char *fname, const char *dname,
                               PMPIO_iomode_t ioMode, void *udata);
static void LULESH_PMPIO_Close(void *file, void *udata);
#else
    void DumpMultiblockObjects(DBfile *db, char basename[], int numRanks);
#endif
void DumpToVisit(Domain &domain, int numFiles, int myRank, int numRanks) {
  char subdirName[32];
  char basename[32];
  DBfile *db;
  sprintf(basename, "lulesh_plot_c%d", domain.cycle());
  sprintf(subdirName, "data_%d", myRank);
#if USE_MPI
  PMPIO_baton_t *bat = PMPIO_Init(numFiles, PMPIO_WRITE, MPI_COMM_WORLD, 10101,
                                  LULESH_PMPIO_Create, LULESH_PMPIO_Open,
                                  LULESH_PMPIO_Close, NULL);
  int myiorank = PMPIO_GroupRank(bat, myRank);
  char fileName[64];
  if (myiorank == 0) {
    strcpy(fileName, basename);
  } else {
    sprintf(fileName, "%s.%03d", basename, myiorank);
  }
  db = (DBfile *)PMPIO_WaitForBaton(bat, fileName, subdirName);
  DumpDomainToVisit(db, domain, myRank);
  if (myRank == 0) {
    DumpMultiblockObjects(db, bat, basename, numRanks);
  }
  PMPIO_HandOffBaton(bat, db);
  PMPIO_Finish(bat);
#else
  db = (DBfile *)DBCreate(basename, DB_CLOBBER, DB_LOCAL, NULL, DB_HDF5X);
  if (db) {
    DBMkDir(db, subdirName);
    DBSetDir(db, subdirName);
    DumpDomainToVisit(db, domain, myRank);
    DumpMultiblockObjects(db, basename, numRanks);
    DBClose(db);
  } else {
    printf("Error writing out viz file - rank %d\n", myRank);
  }
#endif
}
static void DumpDomainToVisit(DBfile *db, Domain &domain, int myRank) {
  int ok = 0;
  DBoptlist *optlist;
  int shapetype[1] = {DB_ZONETYPE_HEX};
  int shapesize[1] = {8};
  int shapecnt[1] = {domain.numElem()};
  int *conn = new int[domain.numElem() * 8];
  int ci = 0;
  for (int ei = 0; ei < domain.numElem(); ++ei) {
    Index_t *elemToNode = domain.nodelist(ei);
    for (int ni = 0; ni < 8; ++ni) {
      conn[ci++] = elemToNode[ni];
    }
  }
  ok += DBPutZonelist2(db, "connectivity", domain.numElem(), 3, conn,
                       domain.numElem() * 8, 0, 0, 0, shapetype, shapesize,
                       shapecnt, 1, NULL);
  delete[] conn;
  const char *coordnames[3] = {"X", "Y", "Z"};
  float *coords[3];
  coords[0] = new float[domain.numNode()];
  coords[1] = new float[domain.numNode()];
  coords[2] = new float[domain.numNode()];
  for (int ni = 0; ni < domain.numNode(); ++ni) {
    coords[0][ni] = float(domain.x(ni));
    coords[1][ni] = float(domain.y(ni));
    coords[2][ni] = float(domain.z(ni));
  }
  optlist = DBMakeOptlist(2);
  ok += DBAddOption(optlist, DBOPT_DTIME, &domain.time());
  ok += DBAddOption(optlist, DBOPT_CYCLE, &domain.cycle());
  ok += DBPutUcdmesh(db, "mesh", 3, (char **)&coordnames[0], (float **)coords,
                     domain.numNode(), domain.numElem(), "connectivity", 0,
                     DB_FLOAT, optlist);
  ok += DBFreeOptlist(optlist);
  delete[] coords[2];
  delete[] coords[1];
  delete[] coords[0];
  int *matnums = new int[domain.numReg()];
  int dims[1] = {domain.numElem()};
  for (int i = 0; i < domain.numReg(); ++i) {
    matnums[i] = i + 1;
  }
  ok += DBPutMaterial(db, "regions", "mesh", domain.numReg(), matnums,
                      domain.regNumList(), dims, 1, NULL, NULL, NULL, NULL, 0,
                      DB_FLOAT, NULL);
  delete[] matnums;
  float *e = new float[domain.numElem()];
  for (int ei = 0; ei < domain.numElem(); ++ei) {
    e[ei] = float(domain.e(ei));
  }
  ok += DBPutUcdvar1(db, "e", "mesh", e, domain.numElem(), NULL, 0, DB_FLOAT,
                     DB_ZONECENT, NULL);
  delete[] e;
  float *p = new float[domain.numElem()];
  for (int ei = 0; ei < domain.numElem(); ++ei) {
    p[ei] = float(domain.p(ei));
  }
  ok += DBPutUcdvar1(db, "p", "mesh", p, domain.numElem(), NULL, 0, DB_FLOAT,
                     DB_ZONECENT, NULL);
  delete[] p;
  float *v = new float[domain.numElem()];
  for (int ei = 0; ei < domain.numElem(); ++ei) {
    v[ei] = float(domain.v(ei));
  }
  ok += DBPutUcdvar1(db, "v", "mesh", v, domain.numElem(), NULL, 0, DB_FLOAT,
                     DB_ZONECENT, NULL);
  delete[] v;
  float *q = new float[domain.numElem()];
  for (int ei = 0; ei < domain.numElem(); ++ei) {
    q[ei] = float(domain.q(ei));
  }
  ok += DBPutUcdvar1(db, "q", "mesh", q, domain.numElem(), NULL, 0, DB_FLOAT,
                     DB_ZONECENT, NULL);
  delete[] q;
  float *zd = new float[domain.numNode()];
  float *yd = new float[domain.numNode()];
  float *xd = new float[domain.numNode()];
  float *speed = new float[domain.numNode()];
  for (int ni = 0; ni < domain.numNode(); ++ni) {
    xd[ni] = float(domain.xd(ni));
    yd[ni] = float(domain.yd(ni));
    zd[ni] = float(domain.zd(ni));
    speed[ni] =
        float(sqrt((xd[ni] * xd[ni]) + (yd[ni] * yd[ni]) + (zd[ni] * zd[ni])));
  }
  ok += DBPutUcdvar1(db, "speed", "mesh", speed, domain.numNode(), NULL, 0,
                     DB_FLOAT, DB_NODECENT, NULL);
  delete[] speed;
  ok += DBPutUcdvar1(db, "xd", "mesh", xd, domain.numNode(), NULL, 0, DB_FLOAT,
                     DB_NODECENT, NULL);
  delete[] xd;
  ok += DBPutUcdvar1(db, "yd", "mesh", yd, domain.numNode(), NULL, 0, DB_FLOAT,
                     DB_NODECENT, NULL);
  delete[] yd;
  ok += DBPutUcdvar1(db, "zd", "mesh", zd, domain.numNode(), NULL, 0, DB_FLOAT,
                     DB_NODECENT, NULL);
  delete[] zd;
  if (ok != 0) {
    printf("Error writing out viz file - rank %d\n", myRank);
  }
}
#if USE_MPI
void DumpMultiblockObjects(DBfile *db, PMPIO_baton_t *bat, char basename[],
                           int numRanks)
#else
void DumpMultiblockObjects(DBfile *db, char basename[], int numRanks)
#endif
{
  char **multimeshObjs;
  char **multimatObjs;
  char ***multivarObjs;
  int *blockTypes;
  int *varTypes;
  int ok = 0;
  char vars[][10] = {"p", "e", "v", "q", "speed", "xd", "yd", "zd"};
  int numvars = sizeof(vars) / sizeof(vars[0]);
  DBSetDir(db, "/");
  multimeshObjs = new char *[numRanks];
  multimatObjs = new char *[numRanks];
  multivarObjs = new char **[numvars];
  blockTypes = new int[numRanks];
  varTypes = new int[numRanks];
  for (int v = 0; v < numvars; ++v) {
    multivarObjs[v] = new char *[numRanks];
  }
  for (int i = 0; i < numRanks; ++i) {
    multimeshObjs[i] = new char[64];
    multimatObjs[i] = new char[64];
    for (int v = 0; v < numvars; ++v) {
      multivarObjs[v][i] = new char[64];
    }
    blockTypes[i] = DB_UCDMESH;
    varTypes[i] = DB_UCDVAR;
  }
  for (int i = 0; i < numRanks; ++i) {
#if USE_MPI
    int iorank = PMPIO_GroupRank(bat, i);
#else
    int iorank = 0;
#endif
    if (iorank == 0) {
      snprintf(multimeshObjs[i], 64, "/data_%d/mesh", i);
      snprintf(multimatObjs[i], 64, "/data_%d/regions", i);
      for (int v = 0; v < numvars; ++v) {
        snprintf(multivarObjs[v][i], 64, "/data_%d/%s", i, vars[v]);
      }
    } else {
      snprintf(multimeshObjs[i], 64, "%s.%03d:/data_%d/mesh", basename, iorank,
               i);
      snprintf(multimatObjs[i], 64, "%s.%03d:/data_%d/regions", basename,
               iorank, i);
      for (int v = 0; v < numvars; ++v) {
        snprintf(multivarObjs[v][i], 64, "%s.%03d:/data_%d/%s", basename,
                 iorank, i, vars[v]);
      }
    }
  }
  ok += DBPutMultimesh(db, "mesh", numRanks, (char **)multimeshObjs, blockTypes,
                       NULL);
  ok += DBPutMultimat(db, "regions", numRanks, (char **)multimatObjs, NULL);
  for (int v = 0; v < numvars; ++v) {
    ok += DBPutMultivar(db, vars[v], numRanks, (char **)multivarObjs[v],
                        varTypes, NULL);
  }
  for (int v = 0; v < numvars; ++v) {
    for (int i = 0; i < numRanks; i++) {
      delete multivarObjs[v][i];
    }
    delete multivarObjs[v];
  }
  for (int i = 0; i < numRanks; i++) {
    delete multimeshObjs[i];
    delete multimatObjs[i];
  }
  delete[] multimeshObjs;
  delete[] multimatObjs;
  delete[] multivarObjs;
  delete[] blockTypes;
  delete[] varTypes;
  if (ok != 0) {
    printf("Error writing out multiXXX objs to viz file - rank 0\n");
  }
}
#if USE_MPI
static void *LULESH_PMPIO_Create(const char *fname, const char *dname,
                                 void *udata) {
  DBfile *db = DBCreate(fname, DB_CLOBBER, DB_LOCAL, NULL, DB_HDF5X);
  if (db) {
    DBMkDir(db, dname);
    DBSetDir(db, dname);
  }
  return (void *)db;
}
static void *LULESH_PMPIO_Open(const char *fname, const char *dname,
                               PMPIO_iomode_t ioMode, void *udata) {
  DBfile *db = DBOpen(fname, DB_UNKNOWN, DB_APPEND);
  if (db) {
    DBMkDir(db, dname);
    DBSetDir(db, dname);
  }
  return (void *)db;
}
static void LULESH_PMPIO_Close(void *file, void *udata) {
  DBfile *db = (DBfile *)file;
  if (db) {
    DBClose(db);
  }
}
#endif
#else
void DumpToVisit(Domain &domain, int numFiles, int myRank, int numRanks) {
  if (myRank == 0) {
    printf("Must enable -DVIZ_MESH at compile time to call DumpDomain\n");
  }
}
#endif
