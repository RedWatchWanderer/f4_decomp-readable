// Functions of shared/ai/BGSProcedureFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1406de620
namespace ns_BGSProcedureFollowExecState_ProcessLow {
class Actor;
class TESObjectREFR;
class TESWorldSpace;
class IMovementState { public: void** methods; };
class TESObjectCELL {
public:
    char formAndComponents[0x40];
    unsigned short cellFlags;
    bool HasFlag(unsigned bit) const { return ((cellFlags >> bit) & 1) != 0; }
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void Release() {
        unsigned count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff)) DeleteThis();
    }
};
template<unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle() { value = 0; }
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[8];
    unsigned formFlags, formID;
    char formState[2];
    unsigned char formType;
    char formEnd[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct Methods {
        void* formMethods[192];
        bool (*IsDead)(TESObjectREFR*, bool);
    };
    bool IsDead(bool notInProcess) { return (*reinterpret_cast<Methods**>(this))->IsDead(this, notInProcess); }
    char referenceState[0x88];
    TESObjectCELL* pParentCell;
    char rotation[16];
    NiPoint3 location;
    char referenceTail[0x110-0xdc];
    bool HasFormFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};
class AIProcess {
public:
    void SetTarget(Actor*, ObjectHandle) throw();
};
class Actor : public TESObjectREFR {
public:
    char magicTarget[0x18];
    IMovementState movement;
    char processState[0x300-0x130];
    AIProcess* pCurrentProcess;
    ActorHandle GetActorHandle() throw();
};
class BGSProcessContext {
public:
    struct Data { Actor* pActor; } *pData;
    void SetNodeSucceeded() throw();
    void SetNodeFailed() throw();
};
class IAIWorldLocation {
public:
    struct Methods {
        void* locationMethods[5];
        bool (*IsAtLocation)(const IAIWorldLocation*, TESObjectREFR*);
    } *methods;
    bool Contains(TESObjectREFR* ref) const { return methods->IsAtLocation(this, ref); }
};
class TaskQueueInterface {
public:
    void QueueAddFollower(ActorHandle, ActorHandle, float) throw();
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern float DEG_45_BGSProcedureFollow;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
struct BSPathingGoal {
    float fTargetAngle;
    char facingPoint[8];
    float fTargetAngleTolerance;
    char goalData[0x3b-0x10];
    unsigned char flags;
    void SetPointToFace(const NiPoint3&, float) throw();
    void SetAngleToFace(const float& angle, const float& tolerance) {
        flags &= ~8;
        flags |= 4;
        const float limit = tolerance;
        fTargetAngle = angle;
        if (limit != FLT_MIN) fTargetAngleTolerance = limit;
    }
};
struct BSIntrusiveRefCounted { long refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest() throw();
    char startLocation[0x48-0xc];
    BSPathingGoal Goal;
    char requestData[0x140-0x84];
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned) throw();
};
extern void* operator_new(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
    PathingRequest() throw();
    static void* operator new(size_t n) throw() { return operator_new(n); }
};
template<class T> class RequestPointer {
public:
    T* ptr;
    RequestPointer(T* p = 0) : ptr(p) { if (p) _InterlockedIncrement(&p->refCount); }
    template<class U> RequestPointer(const RequestPointer<U>& p) : ptr(p.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~RequestPointer() { T* old = ptr; if (old && !_InterlockedDecrement(&old->refCount)) delete old; }
    __forceinline void Set(T* p) {
        T* old = ptr;
        if (p != old) {
            if (p) _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
    }
};
extern __declspec(thread) unsigned etMemContextS_2;
struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x4a; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }
};
extern bool Actor_GetCurrentPathingRequest(const Actor*, void*) throw();
extern bool Actor_IsPathingComplete(const Actor*) throw();
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR*, const TESObjectREFR*, bool, bool, bool) throw();
extern bool BGSProcedureBase_MountOrDismountHorse(BGSProcessContext&, bool) throw();
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR*) throw();
extern void Actor_BuildRequest_Actor_2(Actor*, const RequestPointer<BSPathingRequest>&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, void*, bool) throw();
extern bool Actor_GetMoving(const Actor*) throw();
extern void IMovementState_GetDirectionAngles(const IMovementState*, NiPoint3&, bool) throw();
extern bool Actor_SetPathfindingGoal_Actor(Actor*, const RequestPointer<BSPathingRequest>&) throw();
class BGSProcedureFollowExecState {
    void* methods;
    ObjectHandle hTarget;
    const IAIWorldLocation *pEndWhenFollowerAtLocation, *pEndWhenLeaderAtLocation, *pEndWhenLeaderLeavesLocation;
    RequestPointer<PathingRequest> spRequest;
    void *spTargetNotFollowingPathBuildingQueue, *spTargetNotFollowingPathRequest, *spTargetNotFollowingPathNextPath;
    char WarpUtil[12];
    float SpliceParameter, fPursueTimer, fFollowRadiusMin, fFollowRadiusMax, fDelayUntilMove;
    bool bNeedLOS, bAccompany, bOnlyNeedLOS, bWarnToLeave, bProtectLeader, TargetNotFollowingPath;
protected:
    void ProcessLow(BGSProcessContext& arContext, bool abRideHorse) throw();
};

// src: PC_PDB_2019 0x1406de620
void BGSProcedureFollowExecState::ProcessLow(BGSProcessContext& arContext, bool abRideHorse)
{
    Actor* actor = arContext.pData->pActor;
    NiPointer<TESObjectREFR> sptarget;
    RefManager::GetSmartPointer(hTarget, sptarget);
    if (bWarnToLeave) {
        TESObjectCELL* cell = sptarget.ptr->pParentCell;
        if (!cell || !cell->HasFlag(9) || actor->pParentCell != cell) {
            arContext.SetNodeSucceeded();
            return;
        }
    }
    TESObjectREFR* target = sptarget.ptr;
    if (target->IsDead(false) || target->HasFormFlag(5) || target->HasFormFlag(11)) {
        arContext.SetNodeFailed();
        return;
    }
    if (actor->pCurrentProcess) actor->pCurrentProcess->SetTarget(actor, hTarget);
    RequestPointer<PathingRequest> spcurrentRequest;
    Actor_GetCurrentPathingRequest(actor, &spcurrentRequest);
    if (spRequest.ptr != spcurrentRequest.ptr) spRequest.Set(0);
    Actor* leader = sptarget.ptr->formType == 65 ? static_cast<Actor*>(sptarget.ptr) : 0;
    if (leader) {
        TaskQueueInterface* queue = TaskQueueInterface_pInstance;
        queue->QueueAddFollower(leader->GetActorHandle(), actor->GetActorHandle(), (fFollowRadiusMin + fFollowRadiusMax) * 0.5f);
    }
    if ((pEndWhenFollowerAtLocation && pEndWhenFollowerAtLocation->Contains(actor)) ||
        (pEndWhenLeaderAtLocation && pEndWhenLeaderAtLocation->Contains(sptarget.ptr)) ||
        (pEndWhenLeaderLeavesLocation && !pEndWhenLeaderLeavesLocation->Contains(sptarget.ptr))) {
        arContext.SetNodeSucceeded();
        return;
    }
    if (spRequest.ptr && !Actor_IsPathingComplete(actor)) return;
    const float radius = fFollowRadiusMax;
    if (!(TESObjectREFR_GetDistanceSqFromReference(actor, sptarget.ptr, false, false, true) > radius * radius ||
          pEndWhenFollowerAtLocation || pEndWhenLeaderAtLocation || pEndWhenLeaderLeavesLocation)) return;
    if (BGSProcedureBase_MountOrDismountHorse(arContext, abRideHorse)) return;
    ScopedMemoryContext memory;
    const NiPoint3& position = sptarget.ptr->location;
    RequestPointer<PathingRequest> request = new PathingRequest;
    {
        RequestPointer<BSPathingRequest> base(request);
        TESObjectREFR* ref = sptarget.ptr;
        TESObjectCELL* cell = ref->pParentCell;
        Actor_BuildRequest_Actor_2(actor, base, position, cell, TESObjectREFR_GetWorldSpace(ref), fFollowRadiusMin, 0, false);
    }
    if (leader) {
        if (Actor_GetMoving(leader)) {
            NiPoint3 rotAngles;
            IMovementState_GetDirectionAngles(&leader->movement, rotAngles, true);
            request.ptr->Goal.SetAngleToFace(rotAngles.z, DEG_45_BGSProcedureFollow);
        } else request.ptr->Goal.SetPointToFace(leader->location, DEG_45_BGSProcedureFollow);
    }
    request.ptr->SetActorAvoidanceParametersIgnoreOneActor(sptarget.ptr->formID);
    BSPathingGoal& goal = request.ptr->Goal;
    goal.flags &= ~1;
    goal.flags |= 2;
    Actor_SetPathfindingGoal_Actor(actor, request);
    spRequest.Set(request.ptr);
}
}   // namespace ns_BGSProcedureFollowExecState_ProcessLow

// @f4 0x1406dec30
namespace ns_BGSProcedureFollowExecState_ValidateTargetNotFollowingPathRequest {
// src: PC_PDB_2019 0x1406dec30

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    explicit NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    __m128 Quad() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const { return NiPoint3A(_mm_sub_ps(Quad(), other.Quad())); }

    float SqrLength() const
    {
        __m128 squares = _mm_mul_ps(Quad(), Quad());
        __m128 upper = _mm_shuffle_ps(squares, squares, 0x99);
        squares = _mm_add_ss(squares, upper);
        upper = _mm_shuffle_ps(upper, upper, 0x55);
        squares = _mm_add_ss(squares, upper);
        return _mm_cvtss_f32(squares);
    }
};

class BGSProcessContext;

class BGSProcedureBase {
public:
    static bool MountOrDismountHorse(BGSProcessContext& context, bool rideHorse);
};

class BSNavmeshMath {
public:
    static float SqrDistanceFromLine(const NiPoint3A& point, const NiPoint3A& linePoint, const NiPoint3A& lineDirection);
};

namespace MovementUtils {
float ComputeAngleBetweenVectors(const NiPoint3& first, const NiPoint3& second);
}

class IMovementState {
public:
    bool RequestedMoving() const;  // CurrentlyMoving
    void GetDirectionAngles(NiPoint3& direction, bool worldSpace) const;
    void* pMovementStateVtable;
};

class Actor {
public:
    void* pFormVtable;
    unsigned char formData[0xc8];
    NiPoint3A position;
    unsigned char referenceData[0x48];
    IMovementState movementState;
};

struct BSPathingPoint {
    NiPoint3 position;
    uint32_t triangle;
    void* pNavmeshInfo;
    void* pNavmesh;
    NiPoint3 normal;
    float speed;
    uint32_t flags;
    float length;
    NiPoint3 direction;
    uint32_t pointType;
};

class BSPathingSolution {
public:
    bool FindClosestPointOnPath(const NiPoint3& point, float startParameter, float& parameter, NiPoint3& closestPoint) const;  // FindClosestPointOnPathXY
    bool FindTangentOnPath(float parameter, NiPoint3& tangent) const;

    const BSPathingPoint* GetLastPoint() const { return pointCount == 0 ? 0 : &points.data[pointCount - 1]; }
    uint32_t GetPointCount() const { return pointCount; }

    struct PointBlock {
        BSPathingPoint* data;
        uint32_t capacity;
    };

    void* pVtable;
    uint32_t refCount;
    unsigned char solutionData[0x84];
    PointBlock points;
    uint32_t pointCount;
};

class PathingRequest {
public:
    void* pVtable;
    uint32_t refCount;
    unsigned char requestData[0x77];
    enum {
        kBuildStateMask = 0xc,
        kBuildStateQueued = 0x4
    };
    uint8_t GetBuildState() const { return flags & kBuildStateMask; }

    uint8_t flags;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

extern float real_bf800000;
extern NiPoint3 NiPoint3_ZERO_2;
extern float fMaxAngleToConsiderForwardC_BGSProcedureFollow;

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureFollowExecState : public IProcedureTreeExecState {
protected:
    bool ValidateTargetNotFollowingPathRequest(BGSProcessContext& arContext, bool aRideHorseC, const Actor* apTarget, float aMinRadiusSqr) const;

    uint32_t hTarget;
    const void* pEndWhenFollowerAtLocation;
    const void* pEndWhenLeaderAtLocation;
    const void* pEndWhenLeaderLeavesLocation;
    BSTSmartPointer<PathingRequest> spRequest;
    BSTSmartPointer<void> spTargetNotFollowingPathBuildingQueue;
    BSTSmartPointer<PathingRequest> spTargetNotFollowingPathRequest;
    BSTSmartPointer<BSPathingSolution> spTargetNotFollowingPathNextPath;
};

bool BGSProcedureFollowExecState::ValidateTargetNotFollowingPathRequest(BGSProcessContext& arContext, bool aRideHorseC, const Actor* apTarget, float aMinRadiusSqr) const
{
    bool bInvalid = BGSProcedureBase::MountOrDismountHorse(arContext, aRideHorseC);
    if (!bInvalid) {
        if (spTargetNotFollowingPathRequest && !spTargetNotFollowingPathNextPath) {
            // Still building: give up when the target stops while we wait, or moves once the build has started.
            bool bTargetMoving = apTarget && apTarget->movementState.RequestedMoving();
            uint8_t buildState = spTargetNotFollowingPathRequest->GetBuildState();
            bool bWaiting = buildState == PathingRequest::kBuildStateQueued;
            bInvalid = !apTarget || (bWaiting && !bTargetMoving) ||
                       (buildState != 0 && !bWaiting && bTargetMoving);
        } else if (spTargetNotFollowingPathRequest && spTargetNotFollowingPathNextPath && apTarget) {
            const BSPathingPoint* pLastPoint = spTargetNotFollowingPathNextPath->GetLastPoint();
            const NiPoint3A& targetPosition = apTarget->position;
            if (pLastPoint && (pLastPoint->direction.x != 0.0f || pLastPoint->direction.y != 0.0f)) {
                const NiPoint3A lastPoint(pLastPoint->position);
                if ((lastPoint - targetPosition).SqrLength() > aMinRadiusSqr &&
                    BSNavmeshMath::SqrDistanceFromLine(targetPosition, lastPoint, NiPoint3A(pLastPoint->direction)) > aMinRadiusSqr) {
                    NiPoint3A closestPointOnPath;
                    NiPoint3A closestPointTangent;
                    float closestParameter = real_bf800000;
                    spTargetNotFollowingPathNextPath->FindClosestPointOnPath(targetPosition, 0.0f, closestParameter, closestPointOnPath);
                    if (spTargetNotFollowingPathNextPath->FindTangentOnPath(closestParameter, closestPointTangent)) {
                        if (closestParameter == float(spTargetNotFollowingPathNextPath->GetPointCount() - 1)) {
                            bInvalid = true;
                        } else {
                            NiPoint3A targetDirection_WS = NiPoint3_ZERO_2;
                            apTarget->movementState.GetDirectionAngles(targetDirection_WS, true);
                            bInvalid = MovementUtils::ComputeAngleBetweenVectors(closestPointTangent, targetDirection_WS) > fMaxAngleToConsiderForwardC_BGSProcedureFollow;
                        }
                    }
                }
            }
        }
    }
    return !bInvalid;
}
}   // namespace ns_BGSProcedureFollowExecState_ValidateTargetNotFollowingPathRequest
