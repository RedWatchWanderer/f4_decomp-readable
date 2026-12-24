// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1410fae00
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorCircleDistant_Enter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char rotation[0x10];
  NiPoint3 Location;
};
class Actor : public TESObjectREFR {};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage> class BSPointerHandle : public Storage {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *p, const ActorHandle &h) : direct(p), handle(p ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.pObject;
    } else {
      actor = source.direct;
    }
  }
};
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T value) : flags(value) {}
};
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker;
  Actor *spCachedTarget;
  ActorHandle GetAttackerHandle() const { return hAttacker; }
  ActorHandle GetTargetHandle() const { return hTarget; }
  bool CheckStraightPath(NiPoint3 &, float, float, CombatFlagsT<int>) const;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char threadState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
class CombatPath : public NiRefObject {
public:
  virtual void SaveGame(class BGSSaveGameBuffer *);
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Queue();
  virtual void Start();
  void DecRef() { NiRefObject::DecRefCount(); }
};
class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
};
class CombatBehaviorCircleDistant {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};
extern bool Actor_IsMovementAnimationDriven(const Actor *);
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
extern float BSRandom_Float0To1();
extern float CombatAIFormulas_CalcCircleAngle(Actor *, Actor *);
extern void BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(const NiPoint3 &, float, NiPoint3 &, unsigned);
extern float Actor_GetRadius(const Actor *);
extern float CombatPath_CalculateSpeed_Actor_CombatPath_SPEED_CombatPath_DIRECTION(Actor *, int, int);
extern float DEG_60_CombatBehaviorCloseMovement, DEG_1_CombatBehaviorCloseMovement, fCombatCircleMinMovementDistance_uValue_str;
extern const NiPoint3 NiPoint3_ZERO_2;

// src: PC_PDB_2019 0x1410fae00
void CombatBehaviorCircleDistant::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->GetAttackerHandle()));
  controller = CurrentController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget, controller->GetTargetHandle()));
  Actor *attacker = spattacker.actor;
  Actor *target = sptarget.actor;
  const NiPoint3 &targetLocation = target->Location;
  if (!Actor_IsMovementAnimationDriven(attacker) && Actor_IsPointInAimCone(attacker, targetLocation, DEG_60_CombatBehaviorCloseMovement)) {
    const NiPoint3 attackerPosition(attacker->Location.x, attacker->Location.y, attacker->Location.z);
    NiPoint3 vec = attackerPosition - targetLocation;
    NiPoint3 newLocation(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
    bool left = !(BSRandom_Float0To1() > 0.5f);
    float angle = CombatAIFormulas_CalcCircleAngle(attacker, target) * DEG_1_CombatBehaviorCloseMovement;
    for (unsigned attempt = 0; attempt < 2; left = !left, ++attempt) {
      BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(vec, left ? -angle : angle, newLocation, 2);
      newLocation += targetLocation;
      float minimum = fCombatCircleMinMovementDistance_uValue_str;
      float radius = Actor_GetRadius(attacker);
      if (!(radius > minimum))
        radius = minimum;
      controller = CurrentController();
      float speed = CombatPath_CalculateSpeed_Actor_CombatPath_SPEED_CombatPath_DIRECTION(attacker, 2, left ? 2 : 3);
      if (controller->CheckStraightPath(newLocation, speed, radius, 1)) {
        spPath = CombatPathUtilities::CreateStraightPath(attacker, newLocation, -1.0f, 2);
        spPath.pObject->Start();
        break;
      }
    }
  }
  if (!spPath.pObject) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorCircleDistant_Enter
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
