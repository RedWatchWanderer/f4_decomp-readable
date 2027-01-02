// Functions of shared/ai/BGSProcedureOrbit in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/BGSPackageDataList.h"
#include "types/TESObjectCELL.h"
#include "AIProcess.h"
#include "types/BGSAIOperationsMeter.h"
#include "enums/FLY_STATE.h"
#include "NiPoint3.h"

// @f4 0x1406ea6d0  shared/ai/BGSProcedureOrbit.cpp:292
namespace ns_BGSProcedureOrbit_ProcessHigh {
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
struct BSPointerHandle_TESObjectREFR {
  unsigned iBits;
  BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR &h) : iBits(h.iBits) {}
};
class PathingRequestFlyOrbit : public BSPathingRequest {
public:
  char requestData[0x140 - 0x10];
  BSPointerHandle_TESObjectREFR actor;
  char orbitData[0x24];
  enum DIRECTION { Either, Positive, Negative };
  PathingRequestFlyOrbit(float, DIRECTION) throw();
};
extern void *operator_new(size_t) throw();
template <class T> struct RequestPtr {
  T *ptr;
  RequestPtr() : ptr(0) {}
  RequestPtr(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  RequestPtr(const RequestPtr &o) : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  template <class U> RequestPtr(const RequestPtr<U> &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  operator bool() const { return ptr != 0; }
  ~RequestPtr() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  void set(T *p) {
    T *old = ptr;
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  void clear() {
    if (ptr)
      set(0);
  }
};
struct IMovementQueryPathingState {
  virtual void reserved();
  virtual void GetCurrentRequest(RequestPtr<BSPathingRequest> &);
  virtual void GetCurrentPath();
  virtual unsigned GoalReached(const RequestPtr<BSPathingRequest> &);
  virtual unsigned GoalFailed(const RequestPtr<BSPathingRequest> &);
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void RegisterInterface();
  virtual void reserved2();
  virtual IMovementQueryPathingState *GetInterface(const void *);
  long refCount;
};
extern char IMovementQueryPathingState_TypeString;
class TESWorldSpace;
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void Clone();
  virtual void RecycleChildren();
  virtual void IsInSameSpaceAs();
  virtual void GetRefDistanceSqFrom();
  virtual void IsRefAt();
  virtual void GetOrientation();
  virtual const NiPoint3 &GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
};
struct ActorMethods;
class Actor {
public:
  ActorMethods *methods;
  char referenceData[0x130 - 8];
  unsigned state;
  char actorData[0x300 - 0x134];
  AIProcess* pCurrentProcess;
  BSPointerHandle_TESObjectREFR TESObjectREFR_GetHandle() throw();
  bool DoesFly() const throw();
  void StartFlight(int) throw();
  bool CanFly() const throw();
  const RequestPtr<MovementControllerNPC> &QMovementControllerNPC() const throw();
  void BuildRequest(const RequestPtr<BSPathingRequest> &, const NiPoint3 &,
                     TESObjectCELL *, TESWorldSpace *, float, void *,
                     bool) throw();
  bool SetPathfindingGoal(const RequestPtr<BSPathingRequest> &) throw();
};
struct ActorMethods {
  void *referenceMethods[140];
  void *(*Get3D)(Actor *);
  void *actorMethods[108];
  void (*InitiateGetUpPackage)(Actor *);
};
struct OrbitState {
  void *methods;
  IAIWorldLocation *location;
  RequestPtr<BSPathingRequest> request;
  bool startFlight;
};
class BGSProcessContext {
public:
  struct Data {
    Actor *rProcessingActor;
    void *pQuest;
    BGSPackageDataList *PackageData;
  } *rParams;
  OrbitState *rExecState;
  BGSPackageDataList &Data() const { return *rParams->PackageData; }
  void SetNodeSucceeded() throw();
  void SetNodeFailed() throw();
};
struct IPackageData {
  char header[16];
  float value;
  float GetValue() const { return value; }
};
struct ParameterArray {
  IPackageData *GetParam(unsigned, BGSPackageDataList &) const throw();
};
class BGSProcedureOrbit {
public:
  virtual ~BGSProcedureOrbit();
  virtual void Copy();
  virtual void Compare();
  virtual void Save();
  virtual void Load();
  virtual void InitItem();
  virtual void Validate();
  virtual void ValidateExecState();
  virtual void CreateExecState();
  virtual void InitExecState(BGSProcessContext &) const;
  ParameterArray Parameters;
  void ProcessHigh(BGSProcessContext &) const throw();
};
extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryTag {
  unsigned saved;
  ScopedMemoryTag() : saved(etMemContextS) { etMemContextS = 0x4a; }
  ~ScopedMemoryTag() { etMemContextS = saved; }
};
namespace BSRandom {
float Float(float, float) throw();
}

// src: PC_PDB_2019 0x1406ea6d0
void BGSProcedureOrbit::ProcessHigh(BGSProcessContext &arContext) const
    throw() {
  Actor *actor = arContext.rParams->rProcessingActor;
  OrbitState *state = arContext.rExecState;
  if (!actor->pCurrentProcess)
    return;
  InitExecState(arContext);
  if (!actor->DoesFly())
    return;
  if (state->startFlight && actor->methods->Get3D(actor)) {
    state->startFlight = false;
    actor->StartFlight(FLY_STATE_CRUISING);
    state->request.clear();
  }
  if ((actor->state & 0x1c000) == 0x8000) {
    bool bsubmitNewRequest = true;
    if (state->request.ptr) {
      RequestPtr<MovementControllerNPC> controller(actor->QMovementControllerNPC());
      if (controller) {
        IMovementQueryPathingState *pqueryPathingState =
            controller.ptr->GetInterface(&IMovementQueryPathingState_TypeString);
        if (pqueryPathingState) {
          RequestPtr<BSPathingRequest> current;
          pqueryPathingState->GetCurrentRequest(current);
          if (current.ptr && state->request.ptr == current.ptr) {
            bsubmitNewRequest = false;
            if (pqueryPathingState->GoalReached(current) == 1) {
              bsubmitNewRequest = true;
              arContext.SetNodeSucceeded();
            } else
              bsubmitNewRequest = pqueryPathingState->GoalFailed(current) == 1;
          }
        }
      }
    }
    if (!bsubmitNewRequest)
      return;
    ScopedMemoryTag tag;
    IAIWorldLocation *ploc = state->location;
    if (ploc) {
      BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->LogPathing();
      IPackageData *maxData = Parameters.GetParam(2, arContext.Data());
      IPackageData *minData = Parameters.GetParam(1, arContext.Data());
      float hi = maxData ? maxData->GetValue() : 3500.0f;
      float lo = minData ? minData->GetValue() : 3000.0f;
      if (lo > hi) {
        float t = hi;
        hi = lo;
        lo = t;
      }
      NiPoint3 centerPos(ploc->GetLocation());
      float fgoalRadius = BSRandom::Float(lo, hi);
      IPackageData *height = Parameters.GetParam(3, arContext.Data());
      centerPos.z += height ? height->GetValue() : 1000.0f;
      PathingRequestFlyOrbit::DIRECTION dir = PathingRequestFlyOrbit::Either;
      IPackageData *direction = Parameters.GetParam(4, arContext.Data());
      float value = direction ? direction->GetValue() : 0.0f;
      if (value != 0.0f)
        dir = value > 0.0f ? PathingRequestFlyOrbit::Positive
                           : PathingRequestFlyOrbit::Negative;
      RequestPtr<PathingRequestFlyOrbit> sprequest(new (operator_new(
          sizeof(PathingRequestFlyOrbit))) PathingRequestFlyOrbit(fgoalRadius, dir));
      actor->BuildRequest(sprequest, centerPos, ploc->GetCell(),
                           ploc->GetWorldSpace(), fgoalRadius, 0, false);
      sprequest.ptr->actor = actor->TESObjectREFR_GetHandle();
      if (actor->SetPathfindingGoal(sprequest))
        state->request.set(sprequest.ptr);
    } else
      arContext.SetNodeFailed();
  } else if (actor->CanFly())
    actor->methods->InitiateGetUpPackage(actor);
  else
    arContext.SetNodeFailed();
}
}   // namespace ns_BGSProcedureOrbit_ProcessHigh
