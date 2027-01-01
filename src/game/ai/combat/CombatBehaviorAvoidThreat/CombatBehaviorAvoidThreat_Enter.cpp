#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS
#include "NiPoint3A.h"
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include <new>

#include "AITimer.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "shared/CombatPathDestinationNone.h"

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> spObject;
  Actor *pObject;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, spObject);
      pObject = spObject.ptr;
    } else {
      pObject = source.direct;
    }
  }
};

class CombatState {
public:
  char trackingState[0x7c];
  float fThreatScore;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  class CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
template <> class BSTSmallArrayHeapAllocator<256> {
public:
  void *GetBuffer() const { return bLocal ? (void *)&acLocal : pHeap; }
  uint32_t uiCapacity : 31;
  uint32_t bLocal : 1;
  union {
    void *pHeap;
    char acLocal[256];
  };
};
struct CombatBehaviorStack {
  char *pBuffer;
  unsigned uiBufferSize, uiSize;
};
class CombatBehaviorTreeNode;
struct CombatBehaviorThread {
  struct StackFrame {
    const CombatBehaviorTreeNode *node;
    unsigned offset;
  };
  struct ObjectPtr {
    CombatBehaviorThread *pThread;
    unsigned uiStackIndex;
    template <class T> T *GetObject() const {
      return reinterpret_cast<T *>(pThread->GetStackObject(uiStackIndex));
    }
  };
  CombatBehaviorStack Stack;
  struct FrameArray : BSTSmallArrayHeapAllocator<0x100> {
    unsigned iSize;
    const StackFrame &operator[](unsigned i) const {
      return static_cast<const StackFrame *>(GetBuffer())[i];
    }
  };
  FrameArray StackFrameArray;
  unsigned uiStackPosition;
  ObjectPtr ContextPtr;
  ObjectPtr GetContext() const { return ContextPtr; }
  const StackFrame &GetFrame(unsigned i) const { return StackFrameArray[i]; }
  char *GetStackObject(unsigned i) const { return Stack.pBuffer + GetFrame(i).offset; }
  char executionState[0x20];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

extern bool Actor_HasActivePath(const Actor *);
// The current goal getter forwards the output directly to the mover's point overload.
extern bool Actor_GetCurrentPathfindingGoal_NiPoint3(Actor *, NiPoint3 &);
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(const TESObjectREFR *, const NiPoint3 &);
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
class CombatThreatMap;
class CombatObject : public NiRefObject {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class CombatThreat : public CombatObject {
public:
  unsigned iThreatID;
  RefHandle hThreatRef;
  NiPoint3 ThreatLocation, ThreatAngle;
  float fRadius, fDamage, fLength, fHeight, fAngle, fGravity;
  float fStartTimeStamp, fEndTimeStamp;
  unsigned Flags;
  RefHandle hOwner, hTarget;
  NiPoint3 CachedLinearVelocity;
};
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern float CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat(const CombatThreatMap *, Actor *, const NiPoint3 &, float, float,
                           const CombatThreat *);
extern void Actor_StopMoving(Actor *, float);
extern void Actor_ForceRepath(Actor *);
extern float TESObjectREFR_GetHealth(const TESObjectREFR *);
extern float Actor_GetRadius(const Actor *);

extern bool CombatUtilities_CheckStraightPath(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float, float);

class BSPathingSolution {
public:
  long references;
  static __forceinline void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
extern BSPathingSolution *CombatPathUtilities_BuildStraightPath_Actor(Actor *, const NiPoint3 &);
extern void BSPathingSolution_dtor(BSPathingSolution *);

// Packed loads and stores require aligned point temporaries.
struct __declspec(align(16)) SimdPoint : NiPoint3A {
  SimdPoint(const NiPoint3 &p) : NiPoint3A(p) {}
  SimdPoint(__m128 v) : NiPoint3A(v) {}
};
static inline NiPoint3 ToPoint(SimdPoint p) { return NiPoint3(p.x, p.y, p.z); }
static inline SimdPoint Subtract(const NiPoint3A &a, SimdPoint b) { return _mm_sub_ps(a, b); }
static inline SimdPoint Add(const NiPoint3A &a, SimdPoint b) {
  return _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x));
}
namespace CombatMathUtilities {
class LineSegment {
public:
  NiPoint3 Start, Vector;
  float fSquaredLength;
  LineSegment(const NiPoint3 &s, const NiPoint3 &e) : Start(s), Vector(e - s) {
    fSquaredLength = Vector.x * Vector.x + Vector.y * Vector.y + Vector.z * Vector.z;
  }
};
void CalculateClosestPoint(const LineSegment &, const NiPoint3 &, NiPoint3 &);
} // namespace CombatMathUtilities
struct CombatBehaviorContextAvoidThreat {
  CombatThreat *pThreat;
};
class CombatPath : public NiRefObject {
public:
  enum SPEED { SPEED_RUN = 5 };
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Start();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void v13();
  virtual void v14();
  virtual void SetAccelerationDecelerationMult(float, float);
};
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T f) : flags(f) {}
};

extern float CombatPath_CalculateSpeed_Actor(Actor *, CombatPath::SPEED);
class CombatAimController;
extern void CombatPath_SetSearchDistance(CombatPath *, float);
// The path setter receives the address of the single pointer retained below.
extern void CombatPath_SetPath(CombatPath *, BSPathingSolution *const &);
class CombatPathingRequest {
public:
  // The first virtual call receives the free-storage flag on the final release.
  virtual void *Destroy(int flags);
  long uiRefCount;
};
class CombatNavmeshSearch;
struct CombatPathingGoalPolicyAvoidThreat {
  CombatNavmeshSearch* pSearch;
  float fCurrentThreatScore, fActorHealth;
  CombatPathingGoalPolicyAvoidThreat() : pSearch(0) {}
};
struct CombatPathingSearchPolicyStandard {
  void *pSearch, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pSearch(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
struct CombatPathRequest {
  CombatPathingRequest *spRequest;
  CombatPathingGoalPolicyAvoidThreat GoalData;
  CombatPathingSearchPolicyStandard SearchData;
  CombatPathRequest(const CombatPathingGoalPolicyAvoidThreat &goal,
                    const CombatPathingSearchPolicyStandard &search)
      : spRequest(0), GoalData(goal), SearchData(search) {}
  ~CombatPathRequest() {
    if (spRequest && !_InterlockedDecrement(&spRequest->uiRefCount))
      spRequest->Destroy(1);
  }
};
// The request contains the intrusive owner, avoidance goal and standard search in that order.
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat(Actor *, const CombatPathRequest &,
                                 const CombatPathDestinationNone &, CombatFlagsT<__int64>);

class CombatViewController : public CombatObject {
public:
  enum PRIORITY { VERY_HIGH = 4 };
  char viewState[0x20];
};
class CombatViewControllerGlance : public CombatViewController {
public:
  RefHandle hRef;
  AITimer Timer;

  // Allocation failure skips construction.
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};
// The glance constructor receives the copied reference handle by address.
extern CombatViewControllerGlance *CombatViewControllerGlance_ctor(void *, CombatController *,
                                                 CombatViewController::PRIORITY, const RefHandle &,
                                                 float, float);
extern void CombatController_AddCombatObject(CombatController *, CombatObject *);
extern const float fCombatAvoidThreatPathingTargetDistance_uValue_str, fCombatAvoidThreatPathingAnticipateTime_uValue_str, fCombatAvoidThreatGlanceTime_uValue_str, fCombatAvoidThreatDecelerationMult_uValue_str, fCombatAvoidThreatAccelerationMult_uValue_str, fCombatAvoidThreatSearchDistance_uValue_str, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str, fCombatAvoidThreatStraightPathMinimumDistance_uValue_str, fCombatAvoidThreatStraightPathBufferDistance_uValue_str, fCombatAvoidThreatThreatScorePercentage_uValue_str;

struct CombatBehaviorAvoidThreatBase {
  NiPointer<CombatPath> spPath;
  NiPointer<CombatPath> spInterruptedPath;
};
class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatAimController> spAimController;
  AITimer WaitTimer;
  AITimer CheckThreatTimer;
  float fThreatScore;
  void Enter();
};

static inline bool NearDestination(Actor *actor, const NiPoint3 &dest, float distance) {
  return CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, dest) < distance * distance;
}
static inline bool SaferDestination(Actor *actor, const NiPoint3 &dest, CombatThreat *threat,
                                    const float &score, float ratio) {
  return CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, actor, dest, 0.0f, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str, threat) < ratio * score;
}
// src: PC_PDB_2019 0x1410e2900
void CombatBehaviorAvoidThreat::Enter() {
  CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
  CombatBehaviorContextAvoidThreat *context =
      thread->GetContext().GetObject<CombatBehaviorContextAvoidThreat>();
  if (context->pThreat) {
    fThreatScore = CurrentController()->pCombatState->fThreatScore;
    CombatController *state = CurrentController();
    ActorRef spattacker(ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));

    bool brepath = false;
    bool bStop = false;
    if (Actor_HasActivePath(spattacker.pObject)) {
      CombatController *cc = CurrentController();
      ActorRef sptarget(ActorSource(cc->spCachedTarget, ActorHandle(cc->hTarget)));
      NiPoint3 currentDestination;

      if (Actor_GetCurrentPathfindingGoal_NiPoint3(spattacker.pObject, currentDestination) &&
          NearDestination(sptarget.pObject, currentDestination, fCombatAvoidThreatPathingTargetDistance_uValue_str)) {
        brepath = true;
      } else {
        NiPoint3 anticipatedLocation;
        CombatUtilities_CalculateAnticipatedLocation(spattacker.pObject, fCombatAvoidThreatPathingAnticipateTime_uValue_str, anticipatedLocation);
        if (!(CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, spattacker.pObject, anticipatedLocation, 0.0f,
                            fCombatAvoidThreatPathingAnticipateTime_uValue_str, 0) > 0.0f)) {
          brepath = true;
        } else if (!(CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, spattacker.pObject, spattacker.pObject->data.Location,
                                   0.0f, fCombatAvoidThreatPathingAnticipateTime_uValue_str, 0) > 0.0f)) {
          bStop = true;
        }
      }
    }
    if (brepath || bStop) {
      if (brepath)
        Actor_ForceRepath(spattacker.pObject);
      else
        Actor_StopMoving(spattacker.pObject, 1.0f);
      void *mem = CombatViewControllerGlance::operator new(sizeof(CombatViewControllerGlance));
      CombatViewControllerGlance *glance =
          mem ? CombatViewControllerGlance_ctor(mem, CurrentController(), CombatViewController::VERY_HIGH,
                              RefHandle(context->pThreat->hThreatRef), 0.0f, fCombatAvoidThreatGlanceTime_uValue_str)
              : 0;
      CombatController_AddCombatObject(CurrentController(), glance);
      CombatBehaviorThread *activeThread = CombatBehaviorController_pCurrentThread;
      activeThread->SetFailed(brepath);
      activeThread->Ascend();
    } else {
      CombatPath *newPath;
      {
        CombatPathDestinationNone destination;
        CombatFlagsT<__int64> parameters(0x407);
        CombatPathingGoalPolicyAvoidThreat goal;
        goal.fCurrentThreatScore = fThreatScore;
        goal.fActorHealth = TESObjectREFR_GetHealth(spattacker.pObject);
        newPath = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyAvoidThreat(spattacker.pObject,
                                CombatPathRequest(goal, CombatPathingSearchPolicyStandard()),
                                destination, parameters);
      }
      spPath = newPath;
      spPath.ptr->SetAccelerationDecelerationMult(fCombatAvoidThreatAccelerationMult_uValue_str, fCombatAvoidThreatDecelerationMult_uValue_str);
      CombatPath_SetSearchDistance(spPath.ptr, fCombatAvoidThreatSearchDistance_uValue_str);
      const CombatThreat *threat = context->pThreat;
      NiPoint3 threatClosestLocation = NiPoint3::ZERO;
      CombatMathUtilities::LineSegment segment(
          threat->ThreatLocation, context->pThreat->ThreatLocation +
                                      context->pThreat->CachedLinearVelocity * fCombatAvoidThreatCalculateThreatScoreTime_uValue_str);
      CombatMathUtilities::CalculateClosestPoint(segment, spattacker.pObject->data.Location,
                                                 threatClosestLocation);
      NiPoint3 diff =
          ToPoint(Subtract(spattacker.pObject->data.Location, SimdPoint(threatClosestLocation)));
      diff.z = 0.0f;
      float len = diff.UnitizeGetLength();
      float clearance = context->pThreat->fRadius - len;
      if (!(clearance > fCombatAvoidThreatStraightPathMinimumDistance_uValue_str))
        clearance = fCombatAvoidThreatStraightPathMinimumDistance_uValue_str;
      const float extra = fCombatAvoidThreatStraightPathBufferDistance_uValue_str;
      float total = Actor_GetRadius(spattacker.pObject) + clearance + extra;
      NiPoint3 endLocation = ToPoint(Add(spattacker.pObject->data.Location, SimdPoint(diff * total)));
      float fspeed = CombatPath_CalculateSpeed_Actor(spattacker.pObject, CombatPath::SPEED_RUN);
      if (CombatUtilities_CheckStraightPath(spattacker.pObject, spattacker.pObject->data.Location, endLocation, fspeed,
                        clearance) &&
          SaferDestination(spattacker.pObject, endLocation, context->pThreat, fThreatScore,
                           fCombatAvoidThreatThreatScorePercentage_uValue_str)) {
        BSPathingSolution *spSolution = CombatPathUtilities_BuildStraightPath_Actor(spattacker.pObject, endLocation);
        if (spSolution)
          _InterlockedIncrement(&spSolution->references);
        CombatPath_SetPath(spPath.ptr, spSolution);
        BSPathingSolution *solution = spSolution;
        if (solution && !_InterlockedDecrement(&solution->references)) {
          BSPathingSolution_dtor(solution);
          BSPathingSolution::operator delete(solution);
        }
      }
      spPath.ptr->Start();
    }

  } else {
    thread->SetFailed(true);
    thread->Ascend();
  }
}
