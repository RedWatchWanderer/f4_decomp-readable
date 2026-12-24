// Functions of shared/ai/BGSProcedurePatrol in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <float.h>
#include <math.h>
#include <stdlib.h>

// @f4 0x1406ee010
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSProcedurePatrol_UpdateBuildQueue {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Both path tangents occupy separate 16-byte aligned stack slots.
typedef __declspec(align(16)) NiPoint3A AlignedPoint;
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
class PatrolActorPackageData {
public:
    // The caller supplies handle storage immediately after the object pointer.
    RefHandle &GetFutureReference(RefHandle &result, unsigned lookAhead, bool allowLoop);
};
template <class T> class NiPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  explicit NiPointer(const RefHandle &handle);
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

template <> inline NiPointer<TESObjectREFR>::NiPointer(const RefHandle &handle) : pObject(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
}

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
extern float NiPoint3_GetZAngleFromVector(const NiPoint3 *);
class Pathing {
public:
    // The call passes result storage in the second argument and returns its address.
    BSPathingLocation &MakePathingLocation(BSPathingLocation &result, const TESObjectREFR *);
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;
class BSPathingStart {
public:
    BSPathingLocation Location;
    float Tangent;
    __forceinline void SetLocation(const BSPathingLocation &loc) {
        unsigned char clientData = Location.uiClientData;
        BSPathingLocation_operator_assign(&Location, loc);
        Location.uiClientData = clientData;
    }
    __forceinline void SetHeading(float angle) {
        Tangent = angle;
        (&Location.uiClientData)[0] &= ~2;
        (&Location.uiClientData)[0] |= 1;
    }
    __forceinline void SetMoving(bool moving) {
        Location.uiClientData &= ~8;
        Location.uiClientData |= moving ? 8 : 0;
    }
};
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
    float GetZAngle(const NiPoint3 &, float) const;
    __forceinline float Heading(float fallback) const { return GetZAngle(Location.Location, fallback); }
    __forceinline void SetHeading(float angle) {
        Location.uiClientData &= ~8;
        Location.uiClientData |= 4;
        TargetPoint.x = angle;
    }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    volatile long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    __forceinline void AddRef() { _InterlockedIncrement(&refCount); }
    __forceinline void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
};
class PathingRequest : public BSPathingRequest {};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
    volatile long refCount;
    bool IsValid() const;
    bool FindTangentOnPath(float, NiPoint3 &) const;
    __forceinline void AddRef() { _InterlockedIncrement(&refCount); }
    __forceinline void Release() {
        if (!_InterlockedDecrement(&refCount)) {
            BSPathingSolution_dtor(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};
class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
template<class T> class PathingPtr {
public:
    T *pPtr;
    explicit PathingPtr(T *p = 0) : pPtr(p) { if (p) p->AddRef(); }
    __forceinline ~PathingPtr() { T *old = pPtr; if (old) old->Release(); }
    T *operator->() const { return pPtr; }
    __forceinline void Clear() {
        T *old = pPtr;
        if (old) {
            pPtr = 0;
            old->Release();
        }
    }
    PathingPtr &operator=(const PathingPtr &rhs) {
        T *old = pPtr;
        T *next = rhs.pPtr;
        if (next != old) {
            if (next) next->AddRef();
            pPtr = next;
            if (old) old->Release();
        }
        return *this;
    }
};
class BSActorPathingMessage {
public:
    int msgType;
    PathingPtr<BSPathingRequest> spRequest;
    PathingPtr<BSPathingSolution> spSolution;
    BSActorPathingMessage();
};
class BSActorPathingMessageQueue {
public:
    volatile long refCount;
    bool TryPop(BSActorPathingMessage &);
    __forceinline void Release() { if (!_InterlockedDecrement(&refCount)) BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1); }
};
class BSPathManager;
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern void atexit_BSPathManager_QInstance_instance();
extern BSPathManager *BSPathManager_ctor(BSPathManager *);
extern bool BSPathManager_BuildPath(BSPathManager *, const PathingPtr<BSPathingRequest> &,
                           const PathingPtr<BSActorPathingMessageQueue> &, bool);
class BSPathManager {
public:
    static __forceinline BSPathManager *Instance() {
        if (!(BSPathManager_QInstance_local_static_guard & 1)) {
            BSPathManager_QInstance_local_static_guard |= 1;
            BSPathManager_ctor(&BSPathManager_QInstance_instance);
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }
};
class BGSProcedureUseIdleMarkerExecState;
class BGSProcedureSitSleepExecState;
class BGSProcedurePatrolExecState {
public:
    void *methods;
    float fStandardPatrolPointRadius;
    PatrolActorPackageData *pPatrolData;
    BGSProcedureUseIdleMarkerExecState *pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState *pSitSleepExecState;
    char FurnTarget[0x20];
    PathingPtr<PathingRequest> spPathRequest, spNextPathRequest;
    PathingPtr<BSPathingSolution> spNextPath;
    PathingPtr<PathingRequest> spToOneAheadMarkerPathRequest, spOneToTwoAheadMarkerPathRequest;
    PathingPtr<BSActorPathingMessageQueue> spBuildingNextPathQueue;
protected:
    friend class BGSProcedurePatrol;
    float GetPatrolPointRadius() const;
};
class BGSProcessParams;
class BGSProcessContext {
public:
    BGSProcessParams &rParams;
    BGSProcedurePatrolExecState &rExecState;
};
class BGSProcedurePatrol {
protected:
    bool UpdateBuildQueue(BGSProcessContext &, const TESObjectREFR &, bool) const;
};
extern void BGSProcedurePatrol_BuildAppropriatePathingRequest(const BGSProcedurePatrol *, const BGSProcessContext &, const TESObjectREFR &,
                          float, PathingPtr<PathingRequest> &);
extern const float TWOPI_BGSProcedurePatrol;
extern const float real_3f800000;
extern float fMaxAngleToBlendPathTangentsSC;
static const float pi = 3.141592654f;
static __forceinline float NormalizeAngle(float angle) {
    if (angle > pi) angle = fmodf(angle - -pi, 2.0f * pi) - pi;
    else if (angle < -pi) angle = fmodf(angle - -pi, 2.0f * pi) + pi;
    return angle;
}

// src: PC_PDB_2019 0x1406ee010
bool BGSProcedurePatrol::UpdateBuildQueue(BGSProcessContext &arContext,
    const TESObjectREFR &arCurrentPatrolReferenceC, bool abPathRepeatableC) const {
    MemoryContext memory(0x4a);
    BGSProcedurePatrolExecState &state = arContext.rExecState;
    bool success = true;
    BSActorPathingMessage pathMessage;
    while (state.spBuildingNextPathQueue.pPtr && state.spBuildingNextPathQueue->TryPop(pathMessage)) {
        if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr ||
            pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr) {
            bool failed = true;
            if (pathMessage.spSolution.pPtr && pathMessage.spSolution->IsValid()) {
                if (!state.spNextPathRequest.pPtr) {
                    RefHandle handle;
                    NiPointer<TESObjectREFR> sponeRefAhead(state.pPatrolData->GetFutureReference(handle, 1, abPathRepeatableC));
                    if (sponeRefAhead.pObject) {
                        BGSProcedurePatrol_BuildAppropriatePathingRequest(this, arContext, *sponeRefAhead.pObject, state.GetPatrolPointRadius(), state.spNextPathRequest);
                        PathingRequest *request = state.spNextPathRequest.pPtr;
                        BSPathingLocation start;
                        request->Start.SetLocation(BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(start, &arCurrentPatrolReferenceC));
                        BSPathingLocation_dtor(&start);
                        if (state.spPathRequest.pPtr) {
                            float heading = state.spPathRequest->Goal.Heading(arCurrentPatrolReferenceC.data.Angle.z);
                            state.spNextPathRequest->Start.SetHeading(heading);
                        }
                        float angle = sponeRefAhead->data.Angle.z;
                        AlignedPoint pathTangent = NiPoint3::ZERO;
                        if ((pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr &&
                             pathMessage.spSolution->FindTangentOnPath(real_3f800000, pathTangent)) ||
                            (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr &&
                             pathMessage.spSolution->FindTangentOnPath(0.0f, pathTangent))) {
                            if (pathTangent.x != 0 || pathTangent.y != 0)
                                angle = NiPoint3_GetZAngleFromVector(&pathTangent);
                        }
                        state.spNextPathRequest->Goal.SetHeading(angle);
                        state.spNextPathRequest->Goal.fNormalizedSpeedAtGoal = 1.0f;
                        failed = false;
                    }
                } else {
                    float incoming = state.spNextPathRequest->Goal.Heading(FLT_MAX);
                    float outgoing = state.spNextPathRequest->Goal.Heading(FLT_MAX);
                    AlignedPoint pathTangent = NiPoint3::ZERO;
                    if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr &&
                        pathMessage.spSolution->FindTangentOnPath(real_3f800000, pathTangent) &&
                        (pathTangent.x != 0 || pathTangent.y != 0)) {
                        incoming = NiPoint3_GetZAngleFromVector(&pathTangent);
                        failed = false;
                    } else if (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr &&
                               pathMessage.spSolution->FindTangentOnPath(0.0f, pathTangent) &&
                               (pathTangent.x != 0 || pathTangent.y != 0)) {
                        outgoing = NiPoint3_GetZAngleFromVector(&pathTangent);
                        failed = false;
                    }
                    incoming = NormalizeAngle(incoming);
                    outgoing = NormalizeAngle(outgoing);
                    if (!failed) {
                        float delta = outgoing - incoming;
                        if (delta > pi) delta -= TWOPI_BGSProcedurePatrol;
                        else if (delta < -pi) delta += TWOPI_BGSProcedurePatrol;
                        float heading = fabsf(NormalizeAngle(delta)) < fMaxAngleToBlendPathTangentsSC ? incoming + delta * 0.5f : outgoing;
                        state.spNextPathRequest->Goal.SetHeading(heading);
                        state.spNextPathRequest->Start.SetMoving(state.spPathRequest.pPtr &&
                            state.spPathRequest->Goal.fNormalizedSpeedAtGoal > 0.0f);
                        PathingPtr<BSPathingRequest> baseRequest(state.spNextPathRequest.pPtr);
                        BSPathManager_BuildPath(BSPathManager::Instance(), baseRequest, state.spBuildingNextPathQueue, true);
                    }
                }
                if (pathMessage.spRequest.pPtr == state.spToOneAheadMarkerPathRequest.pPtr)
                    state.spToOneAheadMarkerPathRequest.Clear();
                else if (pathMessage.spRequest.pPtr == state.spOneToTwoAheadMarkerPathRequest.pPtr)
                    state.spOneToTwoAheadMarkerPathRequest.Clear();
            }
            success = !failed;
        } else if (pathMessage.spRequest.pPtr == state.spNextPathRequest.pPtr &&
                   pathMessage.spSolution.pPtr && pathMessage.spSolution->IsValid()) {
            state.spNextPath = pathMessage.spSolution;
            state.spBuildingNextPathQueue.Clear();
        }
    }
    return success;
}
}   // namespace ns_BGSProcedurePatrol_UpdateBuildQueue
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
