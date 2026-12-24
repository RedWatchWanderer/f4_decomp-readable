// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140015280
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSProcedureRange_DoGuidedRanging {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSPathingRequest;
class BSPathingAvoidNodeArray;

// The shared interfaces omit GetLinearVelocity and leave pathing slot 2 unnamed.
struct ReferenceMethods {
  void *beforeVelocity[172];
  void (*GetLinearVelocity)(const TESObjectREFR *, NiPoint3 &);
};
struct MovementMethods {
  void *beforePathingLocation[2];
  void (*GetPathingLocation)(const IMovementState *, BSPathingLocation &);
};

// The actor is the implicit first argument of these calls.
// The returned pointer is compared to the active request and released with it.
extern bool Actor_GetCurrentPathingRequest(const Actor *, void *);
extern bool Actor_DidPathingFail(const Actor *);
extern float Actor_GetNormalizedAcceleration(const Actor *);
extern float Actor_GetNormalizedDeceleration(const Actor *);
extern float Actor_GetNormalizedAngleAcceleration(const Actor *);
extern void Actor_BuildRequest_Actor(Actor *, void *, BSPathingLocation &, float,
                          BSPathingAvoidNodeArray *, bool);
extern bool Actor_SetPathfindingGoal_Actor(Actor *, void *);

struct BSNavmeshWaypoint {
  NiPoint3 Position;
  unsigned short usTriangleIndex;
  unsigned int uiFlags;
};

// Both locations are constructed in place and destroyed in reverse order.
extern void BSPathingLocation_ctor_void(BSPathingLocation *);
extern void BSPathingLocation_ctor_NiPoint3_BSPathingLocation(BSPathingLocation *, const NiPoint3 &, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct PathLocation : BSPathingLocation {
  PathLocation() { BSPathingLocation_ctor_void(this); }
  PathLocation(const NiPoint3 &position, const BSPathingLocation &origin) {
    BSPathingLocation_ctor_NiPoint3_BSPathingLocation(this, position, origin);
  }
  ~PathLocation() { BSPathingLocation_dtor(this); }
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (_InterlockedExchangeAdd(reinterpret_cast<long *>(&uiRefCount), -1) - 1 == 0)
      delete this;
  }
};
class MovementParameters : public IMovementParameters {
public:
  NiPoint3 MaxRotationSpeedMult;
  float fMaxSpeed, fAcceleration, fDeceleration, fAngleAcceleration;
};
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  BSTSmartPointer(T *p) : pObject(p) {
    if (p)
      p->IncRef();
  }
  ~BSTSmartPointer() {
    T *obj = pObject;
    if (obj)
      obj->DecRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    T *old = pObject;
    if (p.pObject != old) {
      if (p.pObject)
        p.pObject->IncRef();
      pObject = p.pObject;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  T *operator->() const { return pObject; }
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char pathingData[0x100 - 0xc];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char searchData[0x38];
  void DecRef() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) == 0)
      delete this;
  }
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  static void *operator new(size_t);
};
extern void *operator_new(size_t);
inline void *PathingRequest::operator new(size_t size) {
  return operator_new(size);
}

class BSPathingSolution;
class IProcedureTreeExecState {};
class BGSProcedureRangeExecState : public IProcedureTreeExecState {
public:
  char execState[0x18];
  BSPathingLocation CurrentTargetLocation;
  char ValidWaypoints[0x18];
  char InvalidWaypoints[0x18];
  BSNavmeshWaypoint CurrentWaypoint;
  char WarpUtil[0xc];
  float fLastWaypointEvalTime;
  unsigned hActor;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<MovementParameters> spParameters;
  void *spMessageQueue;
  BSPathingRequest *spRequestFromLeaderToLocation;
  enum RANGE_STATE { Unset, Guided = 4 } eState;
  unsigned eDestination;
  BSPathingSolution *spSolution;
  int iSpliceStartIndex, iSpliceEndIndex;
  float MovementTimer, GoToLeaderCooldown, SideSwitchCooldown;
  NiPoint3 IdleWanderPoint;
  bool bDoSplice, bPreferRightSide, RequiresDirectPathFromLeader, IsVisible;
  TESObjectREFR *spLeaderRef;
};

class BGSProcessParams {
public:
  Actor &rProcessingActor;
};
class BGSProcessContext {
public:
  BGSProcessParams &rParams;
  IProcedureTreeExecState &rExecState;
};
class BGSProcedureRange {
public:
  bool DoGuidedRanging(BGSProcessContext &arContext) const;
};

extern Actor *pPlayer_2;
extern float fAIRangeWaypointVelocityFactor_uValue_str, appTimer_fDelta, fRangingSearchDistanceSC_uValue_str, fRangingRetainCurrentWaypointTimeoutSC_uValue_str,
    fRangingGoalRadiusSC_uValue_str;
extern float real_3c23d70a;
extern uint64_t appTimer_uiLastTime;
extern NiPoint3 DefaultRotationSpeedMultS_BGSProcedureRange;

// Member calls pass the state or location first.
extern bool BGSProcedureRangeExecState_ShouldIdle(BGSProcedureRangeExecState const *);
extern bool IsPlayerInDialogue_void();
extern void BGSProcedureRangeExecState_UpdateInvalidWaypoints(BGSProcedureRangeExecState *, float);
extern void BGSProcedureRangeExecState_AddInvalidWaypoint(BGSProcedureRangeExecState *,
                          BSNavmeshWaypoint const &, float);
extern bool BGSProcedureRangeExecState_SelectBestWaypointForActor(BGSProcedureRangeExecState *, Actor const *,
                          BSNavmeshWaypoint &);
extern bool BSPathingLocation_ResolveNavMeshInfo_void(BSPathingLocation *);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *,
                                        BSPathingLocation const &);
// These assignments receive the smart pointer by address and discard its returned reference.
extern void *BSTSmartPointer_operator_assign_BSPathingRequest(void *, BSPathingRequest *);
extern void *BSTSmartPointer_operator_assign_BSPathingSolution(void *, BSPathingSolution *);

static inline float LengthSquared(const NiPoint3 &p) {
  return p.Dot(p);
}

// src: PC_PDB_2019 0x140015280
bool BGSProcedureRange::DoGuidedRanging(BGSProcessContext &arContext) const
    {
  BGSProcedureRangeExecState &state =
      static_cast<BGSProcedureRangeExecState &>(arContext.rExecState);
  bool guided = false;
  TESObjectREFR *ref = state.spLeaderRef;
  Actor *leader =
      ref ? (ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0) : 0;
  if (leader) {
    Actor *actor = &arContext.rParams.rProcessingActor;
    if (BGSProcedureRangeExecState_ShouldIdle(&state) &&
        (leader != pPlayer_2 || !IsPlayerInDialogue_void())) {
      guided = false;
    } else {
      NiPoint3 actorPos = actor->data.Location;
      NiPoint3 leaderPos = leader->data.Location;
      NiPoint3 leaderVel;
      const ReferenceMethods *methods = *reinterpret_cast<const ReferenceMethods *const *>(leader);
      methods->GetLinearVelocity(leader, leaderVel);
      float speedSquared = LengthSquared(leaderVel);

      leaderPos += leaderVel * (appTimer_fDelta * fAIRangeWaypointVelocityFactor_uValue_str);
      leaderPos -= actorPos;
      if (LengthSquared(leaderPos) <
          4.f * fRangingSearchDistanceSC_uValue_str * fRangingSearchDistanceSC_uValue_str) {
        float currentTime = static_cast<float>(appTimer_uiLastTime) * 0.001f;
        BGSProcedureRangeExecState_UpdateInvalidWaypoints(&state, currentTime);
        BSTSmartPointer<BSPathingRequest> spcurrentRequest;
        Actor_GetCurrentPathingRequest(actor, &spcurrentRequest);
        if (spcurrentRequest.pObject &&
            state.spRequest.pObject == spcurrentRequest.pObject &&
            Actor_DidPathingFail(actor) &&
            state.CurrentWaypoint.usTriangleIndex != 0xffff)
          BGSProcedureRangeExecState_AddInvalidWaypoint(&state, state.CurrentWaypoint, currentTime);
        if (state.CurrentWaypoint.usTriangleIndex != 0xffff &&
            state.spRequest.pObject &&
            !(speedSquared > real_3c23d70a &&
              currentTime - state.fLastWaypointEvalTime > fRangingRetainCurrentWaypointTimeoutSC_uValue_str) &&
            currentTime - state.fLastWaypointEvalTime < 3.f) {
          guided = true;
        } else {
          BSNavmeshWaypoint targetWaypoint;
          if (BGSProcedureRangeExecState_SelectBestWaypointForActor(&state, actor, targetWaypoint)) {
            if (!state.spRequest.pObject ||
                targetWaypoint.usTriangleIndex !=
                    state.CurrentWaypoint.usTriangleIndex ||
                !(LengthSquared(targetWaypoint.Position -
                                state.CurrentWaypoint.Position) <
                  real_3c23d70a) ||
                state.eState != state.Guided) {
              state.CurrentWaypoint = targetWaypoint;
              NiPoint3 newTargetPos(targetWaypoint.Position);
              PathLocation currentLoc;
              const IMovementState *movement = actor;
              const MovementMethods *movementMethods =
                  *reinterpret_cast<const MovementMethods *const *>(movement);
              movementMethods->GetPathingLocation(movement, currentLoc);
              PathLocation targetLocation(newTargetPos, currentLoc);
              BSPathingLocation_ResolveNavMeshInfo_void(&targetLocation);
              BSPathingLocation_operator_assign(&state.CurrentTargetLocation, targetLocation);
              BSTSmartPointer_operator_assign_BSPathingRequest(&state.spRequest, new PathingRequest);
              state.spParameters->fMaxSpeed = 2.5f;
              state.spParameters->MaxRotationSpeedMult = DefaultRotationSpeedMultS_BGSProcedureRange;
              state.spParameters->fAcceleration = Actor_GetNormalizedAcceleration(actor);
              state.spParameters->fDeceleration = Actor_GetNormalizedDeceleration(actor);
              state.spParameters->fAngleAcceleration = Actor_GetNormalizedAngleAcceleration(actor);
              state.bDoSplice = false;
              BSTSmartPointer_operator_assign_BSPathingSolution(&state.spSolution, 0);
              Actor_BuildRequest_Actor(actor, &state.spRequest, state.CurrentTargetLocation,
                            fRangingGoalRadiusSC_uValue_str, 0, false);
              state.spRequest->spDefaultParameters = state.spParameters.pObject;
              Actor_SetPathfindingGoal_Actor(actor, &state.spRequest);
              state.eState = state.Guided;
            }
            guided = true;
          } else {
            state.CurrentWaypoint.usTriangleIndex = 0xffff;
          }
        }
      }
    }
  }
  if (!guided && state.eState == state.Guided) {
    state.eState = state.Unset;
    state.eDestination = 0;
    state.RequiresDirectPathFromLeader = false;
    state.IsVisible = (arContext.rParams.rProcessingActor.nVisFlags & 1) != 0;
    state.fLastWaypointEvalTime = -FLT_MAX;
  }
  return guided;
}
}   // namespace ns_BGSProcedureRange_DoGuidedRanging
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
