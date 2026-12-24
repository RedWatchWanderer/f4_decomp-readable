// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include "NiPoint3.h"

// @f4 0x1410fa710
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorBackoff_Enter {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<Actor *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.ptr->m_uiRefCount >> 11) != index) {
      out.Set(0);
    }
  } else
    out.reset();
  return out.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) {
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

class CombatInventory {
public:
  char inventoryState[0x1b4];
  float reach;
};
class CombatState {
public:
  char trackingState[0x22];
  bool melee;
};
template <class T> class CombatFlagsT;
class CombatController {
public:
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
  char controllerState[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char controllerLinks[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatRange {
public:
  float min, max;
};

class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  void SetFailed(bool);
  void Ascend();
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatPath;
template <> class NiPointer<CombatPath> {
public:
  CombatPath *ptr;
};
class CombatPath {
public:
  virtual void UnresolvedSlot0();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void UnresolvedSlot4();
  virtual void UnresolvedSlot5();
  virtual void UnresolvedSlot6();
  virtual void Start();
  enum SPEED : int;
  enum DIRECTION : int;
  static float CalculateSpeed(Actor *, SPEED, DIRECTION);
};
class CombatBehaviorBackoff {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Enter();
};
extern float DEG_60_CombatBehaviorCloseMovement, fCombatBackoffMinDistanceMult_uValue_str, AITimer_fTimer;
class CombatUtilities {
public:
  static bool IsActorMovingAway(Actor *, Actor *);
};
// Both actor queries take the attacker as their first argument.
extern bool Actor_IsMovementAnimationDriven(const Actor *);
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
class CombatAIFormulas {
public:
  static void CalcAdvanceRanges(Actor *, Actor *, CombatRange &);
};

template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT(T v) : bits(v) {}
};

class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float,
                                        CombatFlagsT<__int64>);
};
// The shared assignment takes the path member and the result of
// CreateStraightPath.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatPath(NiPointer<CombatPath> *,
                                            CombatPath *);

// src: PC_PDB_2019 0x1410fa710
void CombatBehaviorBackoff::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  controller = CurrentController();
  ActorRef sptarget(
      ActorSource(controller->spCachedTarget, controller->hTarget));
  Actor *attacker = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &targetPos = target->data.Location;

  if (!CombatUtilities::IsActorMovingAway(target, attacker) &&
      !Actor_IsMovementAnimationDriven(attacker) &&
      Actor_IsPointInAimCone(attacker, targetPos, DEG_60_CombatBehaviorCloseMovement) &&
      CurrentController()->pCombatState->melee) {
    float reach = CurrentController()->pCombatInventory->reach;
    CombatRange advanceRanges = {0, 0};
    CombatAIFormulas::CalcAdvanceRanges(attacker, target, advanceRanges);
    NiPoint3 pos = attacker->data.Location;
    NiPoint3 vec = pos - targetPos;
    reach += advanceRanges.min;
    float threshold = fCombatBackoffMinDistanceMult_uValue_str * reach;
    if (vec.x * vec.x + vec.y * vec.y + vec.z * vec.z < threshold * threshold) {
      reach -= vec.UnitizeGetLength();
      NiPoint3 offset;
      NiPoint3 destination;
      offset.x = vec.x * reach;
      offset.y = vec.y * reach;
      offset.z = vec.z * reach;
      destination.x = pos.x + offset.x;
      destination.y = pos.y + offset.y;
      destination.z = pos.z + offset.z;
      float speed = CombatPath::CalculateSpeed(
          attacker, static_cast<CombatPath::SPEED>(2),
          static_cast<CombatPath::DIRECTION>(1));
      if (CurrentController()->CheckStraightPath(destination, speed, 64.f, 1)) {
        NiPointer_CombatPath_operator_assign_CombatPath(&spPath, CombatPathUtilities::CreateStraightPath(
                                   attacker, destination, -1.f, 2));
        spPath.ptr->Start();
        CheckPathTimer.fStartTime = AITimer_fTimer;
        CheckPathTimer.fTargetTime = .1f;
      }
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorBackoff_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
