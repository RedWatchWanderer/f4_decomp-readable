// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x141118dc0
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorStalk_Update {
#define NIREFOBJECT_SPECIAL_MEMBERS
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer(const NiPointer &arPointer) {
    T *pObject = arPointer.m_pObject;
    m_pObject = pObject;
    if (pObject)
      pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &arPointer) {
    return *this = arPointer.m_pObject;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!((_InterlockedExchangeAdd(reinterpret_cast<long *>(&m_uiRefCount),
                                   -1) -
           1) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  unsigned int QRefCount() const { return BSHandleRefObject::GetRefCount(); }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x130 - 0x30];
  unsigned stateFlags;
  bool IsMovementAnimationDriven() const;
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
struct AITimer {
  AITimer(float start, float target) : fStartTime(start), fTargetTime(target) {}
  float Elapsed(float now) const { return now - fStartTime; }
  bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

  float fStartTime, fTargetTime;
};

template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T aFlags) : Flags(aFlags) {}
};
extern void *operator_new(size_t);
class __declspec(novtable) CombatObject : public NiRefObject {
public:
  CombatObject() {
    m_uiRefCount = 0;
    _InterlockedIncrement(reinterpret_cast<long *>(&ms_uiObjects));
  }
  static void *operator new(size_t n) throw() { return operator_new(n); }
  static void operator delete(void *);
};
class CombatState {
public:
  char targetState[0x22];
  bool bMelee;
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange, fOptimalMinRange;
};
class CombatController {
public:
  char eventSource[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char controllerState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  bool CheckTargetReachable(float) const;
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
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatUtilities {
public:
  static float CalculateMeleeDistanceSquared(const Actor *apAttacker,
                                             const Actor *apTarget);
};
class CombatPath;
class __declspec(novtable) CombatPathController : public CombatObject {
protected:
  CombatPathController() {}
  NiPointer<CombatPathController> spNextController;
};
class CombatApproachTargetPathController : public CombatPathController {
public:
  CombatApproachTargetPathController(ActorHandle ahTarget, float afRadius,
                                     float afFullSpeedRadius,
                                     unsigned int aeSpeed, unsigned int aFlags)
      : hTarget(ahTarget), fInnerRadius(afRadius),
        fOuterRadius(afFullSpeedRadius + afRadius), fPathingDistance(FLT_MAX),
        eSpeed(aeSpeed), UpdateTimer(-FLT_MAX, -FLT_MAX), Flags(aFlags) {}
  virtual ~CombatApproachTargetPathController();
  ActorHandle hTarget;
  float fInnerRadius, fOuterRadius, fPathingDistance;
  unsigned int eSpeed;
  AITimer UpdateTimer;
  unsigned int Flags;
};
class CombatPath : public CombatObject {
public:
  unsigned hActor, eState;
  bool IsMoving() const { return eState >= 1 && eState <= 4; }
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  struct CombatPathingRequest {
    char movementParameters[0x83];
    unsigned char flags;
  };
  enum SPEED {};
  virtual void *GetPathDestination(unsigned type);
  virtual bool GetPathDestination(class BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, class NiPoint3 &) const;
  virtual void SetSpeed(float);
  virtual void SetSpeed(SPEED);
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void *GetPathRequest(unsigned type);
  virtual CombatPathingRequest *GetRequest() const;
  void AddPathController(CombatPathController *apPathController);
};
extern CombatApproachTargetPathController *CombatPath_GetPathController_CombatApproachTargetPathController(const CombatPath *);
class CombatBehaviorContextFlankingMovement {
public:
  bool CheckShouldStop(float);
};
extern CombatBehaviorContextFlankingMovement *CombatBehaviorContextChild_GetContext_CombatBehaviorFlankingMovement(void *);
extern CombatPath *CombatPathUtilities_CreatePath_Actor_Actor_float_CombatFlagsT_int64(Actor *, Actor *, float,
                                 CombatFlagsT<__int64>);
extern void *NiPointer_CombatPath_operator_assign_CombatPath(NiPointer<CombatPath> *, CombatPath *);
extern SettingT<GameSettingCollection> fCombatFlankingStalkTimeMax,
    fCombatFlankingStalkRange;
class CombatBehavior {
protected:
  bool CheckTargetChanged();
};
class CombatBehaviorStalk : public CombatBehavior {
public:
  NiPointer<CombatPath> spPath;
  AITimer StalkTimer;
  class CombatTrackTargetAimController *spAimController;
  void Update();
};

// src: PC_PDB_2019 0x141118dc0
void CombatBehaviorStalk::Update() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  unsigned weaponState = (attacker->stateFlags >> 25) & 7;
  if (CheckTargetChanged() ||
      StalkTimer.Elapsed(AITimer_fTimer) >
          fCombatFlankingStalkTimeMax.uValue.f ||
      (StalkTimer.Expired() && (weaponState == 0 || weaponState - 4u <= 1u) &&
       !attacker->IsMovementAnimationDriven())) {
    CombatBehaviorController_pCurrentThread->Ascend();
    return;
  }
  controller = CurrentController();
  CombatInventory *inventory = controller->pCombatInventory;
  float radius = inventory->fOptimalMinRange;
  if (spPath) {
    spPath->Update();
    if (spPath->IsMoving() && (CombatPath_GetPathController_CombatApproachTargetPathController(spPath)->Flags & 1) &&
        CombatBehaviorContextChild_GetContext_CombatBehaviorFlankingMovement(this)->CheckShouldStop(inventory->fOptimalMinRange)) {
      spPath = 0;
    } else if (!spPath->IsMoving())
      spPath = 0;
  } else {
    ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                  ActorHandle(controller->hTarget)));
    Actor *target = sptarget.actor;
    float range = inventory->fMaxRange;
    if (CombatUtilities::CalculateMeleeDistanceSquared(attacker, target) >
            range * range &&
        controller->CheckTargetReachable(radius)) {
      NiPointer_CombatPath_operator_assign_CombatPath(&spPath, CombatPathUtilities_CreatePath_Actor_Actor_float_CombatFlagsT_int64(attacker, target, radius, 4));
      spPath->AddPathController(new CombatApproachTargetPathController(
          CurrentController()->hTarget, radius,
          fCombatFlankingStalkRange.uValue.f, 5, 0));
      CombatPath::CombatPathingRequest *request = spPath->GetRequest();
      request->flags &= ~1;
      request->flags |= 2;
      spPath->Start();
    }
  }
}
}   // namespace ns_CombatBehaviorStalk_Update
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
