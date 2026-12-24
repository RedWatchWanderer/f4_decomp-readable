// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"

// @f4 0x14113c060
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFlee_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(const NiPointer &o) {
    T *p = o.ptr;
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  void Release(T *p) { if (p) p->DecRefCount(); }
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
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};


extern float AITimer_fTimer, fCombatFleeDistanceInterior_uValue_str, fCombatFleeDistanceExterior_uValue_str;
extern const float real_40800000;
extern bool TESObjectREFR_GetInterior(const TESObjectREFR *);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(const TESObjectREFR *, const TESObjectREFR *);
extern bool Actor_DoesSwim(const Actor *);
extern void CombatBehaviorContextFlee_AddFleeAvoidNodes(class CombatPath *, float);
class CombatController {
public:
  char state[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
template <class T> class CombatFlagsT {
public:
  T flags;
};

struct PathState {
  char pathData[0xba];
  unsigned short pathFlags;
  char movementData[0x20];
  unsigned char movementFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual PathState *GetState();
};
struct CombatPathingSearchPolicyStandard {
  void *pState, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
class CombatPathingRequest {
public:
  // Slot zero receives the free-storage flag after the final release.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
};
template<class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *const &value) {
    if (value && !_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, template<class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    Policy<T>::Release(ptr);
  }
};
template <class T> struct CombatPathRequest {
  BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spRequest;
};
template <class Goal, class Search = CombatPathingSearchPolicyStandard> class CombatPathRequestGeneric : CombatPathRequest<CombatPathingRequest> {
public:
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &goal, const Search &search)
      : GoalData(goal), SearchData(search) {}
};
struct CombatPathingGoalPolicy {
  class CombatPathingSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
struct CombatPathingGoalPolicyFlee : CombatPathingGoalPolicy {
  NiPoint3 TargetLocation;
  float fFleeDistance;
  CombatPathingGoalPolicyFlee(const NiPoint3 &target, float distance)
      : TargetLocation(target), fFleeDistance(distance) {}
};
struct CombatPathDestinationNone {};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFlee> FleeRequest;
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatBehaviorFlee_2(Actor *, const FleeRequest &,
                                 const CombatPathDestinationNone &,
                                 CombatFlagsT<__int64>);
struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  enum PRIORITY { FleePriority = 5 };
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void Update();
  char command[0x24];
  unsigned Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(Flags >> bit)) & 1) != 0; }
  // The constructor takes the current controller as an opaque pointer.
  CombatDisableAimController(void *, unsigned, CommandOptions);
  // Allocation failure skips the constructor.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class CombatBehaviorFleeBase {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAim;
};
class CombatBehaviorFlee : public CombatBehaviorFleeBase {
public:
  float fAvoidNodeCost;
  void Enter();
};

// src: PC_PDB_2019 0x14113c060
void CombatBehaviorFlee::Enter() {
  CombatController *state = CurrentController();
  ActorRef spattacker(
      ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
  state = CurrentController();
  ActorRef sptarget(
      ActorSource(state->spCachedTarget, ActorHandle(state->hTarget)));
  float range = TESObjectREFR_GetInterior(spattacker.actor) ? fCombatFleeDistanceInterior_uValue_str : fCombatFleeDistanceExterior_uValue_str;
  float dist2 = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(spattacker.actor, sptarget.actor);
  if (dist2 > range * range * real_40800000) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else {
    CombatPathingGoalPolicyFlee fleePolicy(sptarget.actor->data.Location,
                                           sqrtf(dist2) + range);
    CombatPathDestinationNone destination;
    CombatFlagsT<__int64> parameters = {7};
    CombatPath *path = CombatPathUtilities_CreateCombatPath_CombatBehaviorFlee_2(
        spattacker.actor, FleeRequest(fleePolicy, CombatPathingSearchPolicyStandard()),
        destination, parameters);
    spPath = path;
    CombatBehaviorContextFlee_AddFleeAvoidNodes(spPath.ptr, fAvoidNodeCost);
    spPath.ptr->GetState()->pathFlags |= 1;
    CombatPath *fleePath = spPath.ptr;
    bool walk = Actor_DoesSwim(spattacker.actor);
    PathState *movement = fleePath->GetState();
    if (walk)
      movement->movementFlags |= 2;
    else
      movement->movementFlags &= ~2;
    spPath.ptr->Start();
    spAim = new CombatDisableAimController(
        CurrentController(), CombatDisableAimController::FleePriority,
        CommandFlag(0));
    CombatDisableAimController *aim = spAim.ptr;
    if (AITimer_fTimer - aim->UpdateTimer.fStartTime >=
            aim->UpdateTimer.fTargetTime &&
        aim->IsClear(1))
      aim->Update();
  }
}
}   // namespace ns_CombatBehaviorFlee_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
