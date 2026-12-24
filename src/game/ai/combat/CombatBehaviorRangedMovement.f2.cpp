// Functions of game/ai/combat/CombatBehaviorRangedMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "Actor.h"
#include "AITimer.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14118c350
namespace ns_CombatBehaviorCrouch_Exit {
extern float fCombatCrouchDelayTime_uValue_str;
extern float AITimer_fTimer;
extern unsigned CrouchRestrictionTimer_uiOffset;

extern void CombatController_ClearStance(void* controller);

// src: PDB 1.10.155 (CombatBehaviorCrouch::CrouchTimer, AITimer)
struct CombatBehaviorCrouch
{
    float fTimer;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatControllerSlot
{
    char pad0[0x68];
    void* controller;
};

// src: PDB 1.10.155
struct CrouchTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union EntryStorage
{
    CrouchTimerEntry* external;
    CrouchTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    unsigned timerIndex;
    char pad134[0x24];
    CombatControllerSlot* controllerSlot;
};

// The per-thread combat state pointer.
extern __declspec(thread) ThreadCombatState* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (AITimer value written to the restriction timer)
struct TimerValue
{
    float fTimer;
    float fTargetTime;
};

void CombatBehaviorCrouch_Exit(CombatBehaviorCrouch* self) // src: PDB 1.10.155 (CombatBehaviorCrouch::Exit)
{
    if (self->fTargetTime > -FLT_MAX)
    {
        CombatController_ClearStance(CombatBehaviorController_pCurrentThread->controllerSlot->controller);

        TimerValue value;
        value.fTimer = AITimer_fTimer;
        value.fTargetTime = fCombatCrouchDelayTime_uValue_str;

        CombatTimerArray* timers = CombatBehaviorController_pCurrentThread->timerArray;
        CrouchTimerEntry* entries;
        if (timers->flags & 0x80000000u)
            entries = timers->storage.inlineEntries;
        else
            entries = timers->storage.external;

        unsigned targetOffset = entries[CombatBehaviorController_pCurrentThread->timerIndex].offset;
        unsigned char* destination = (unsigned char*)timers->base + CrouchRestrictionTimer_uiOffset + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }
}
}   // namespace ns_CombatBehaviorCrouch_Exit

// @f4 0x14118c450
namespace ns_CombatBehaviorCheckRangedTarget_Update {
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &, NiPointer<Actor> &);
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
  void Resolve(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatState {
  char detectionState[0x27];
  bool bTarget360LOS;
  char lastLocations[0x20];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp LastSeen() const { return fTargetLastSeenTimeStamp; }
};

struct CombatAimController {
  char aimState[0x34];
  unsigned Flags;
  bool CheckFlag(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
};

class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  void *pCombatInventory, *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char inventoryAndStance[0x40];
  CombatAimController *pActiveAimController;
  char behaviorStateAfterAim[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};

struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};

struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
class CombatBehaviorContextRangedMovement;
extern CombatBehaviorContextRangedMovement *CombatBehaviorContextChild_GetContext_CombatBehaviorRangedMovement(void *);
extern bool CombatBehaviorContextRangedMovement_CheckOutOfRange(CombatBehaviorContextRangedMovement *);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(const TESObjectREFR *, const TESObjectREFR *);
extern void CombatBehaviorThread_Ascend_void(CombatBehaviorThread *);
extern float AITimer_fTimer, fCombatCheckRangedTargetLastSeenTime_uValue_str, fCombatCheckRangedTargetLostLOSDistance_uValue_str, fCombatCheckRangedTargetUpdateTime_uValue_str;

// Q14: Keep the source and result together for the duration of the distance check.
struct TargetLookup {
  ActorRef result;
  ActorSource source;
  TargetLookup(CombatController *controller)
      : source(controller->spCachedTarget, ActorHandle(controller->hTarget)) {}
};

static inline bool TooClose(const ActorSource &attacker,
                            TargetLookup &&target, float range) {
  // Both temporary references are released before the distance call.
  Actor *actor = attacker.direct;
  ActorRef &targetRef = target.result;
  targetRef.Resolve(target.source);
  if (targetRef.held.ptr) {
    targetRef.held.ptr->DecRefCount();
    actor = attacker.direct;
  }

  ActorRef attackerRef;
  if (attacker.handle.iBits) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(attacker.handle, attackerRef.held);
    attackerRef.actor = attackerRef.held.ptr;
    actor = attackerRef.actor;
    if (actor) {
      actor->DecRefCount();
      actor = attackerRef.actor;
    }
  }
  return CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(actor, targetRef.actor) < range * range;
}
static inline ActorSource Attacker(CombatController *s) {
  return ActorSource(s->spCachedAttacker, ActorHandle(s->hAttacker));
}
class CombatBehaviorCheckRangedTarget {
public:
  AITimer UpdateTimer;
  void Update();
};

// src: PC_PDB_2019 0x14118c450
void CombatBehaviorCheckRangedTarget::Update() {
  if (AITimer_fTimer - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime) {
    CombatController *controller =
        CombatBehaviorController_pCurrentThread->pController->pCombatController;
    if (controller->pActiveAimController &&
        controller->pActiveAimController->CheckFlag(5)) {
      CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
    } else if (AITimer_fTimer - controller->pCombatState->LastSeen().fTimeStamp >
               fCombatCheckRangedTargetLastSeenTime_uValue_str) {
      CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
    } else if (CombatBehaviorContextRangedMovement_CheckOutOfRange(CombatBehaviorContextChild_GetContext_CombatBehaviorRangedMovement(this))) {
      CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
    } else if (!controller->pCombatState->bTarget360LOS) {
      float range = fCombatCheckRangedTargetLostLOSDistance_uValue_str;
      CombatController *current = CombatBehaviorController_pCurrentThread->pController->pCombatController;
      if (TooClose(Attacker(current), TargetLookup(current), range))
        CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
    }
    float interval = fCombatCheckRangedTargetUpdateTime_uValue_str;
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatBehaviorCheckRangedTarget_Update

// @f4 0x14118e1e0
namespace ns_CombatBehaviorAcquireOptimalRange_Update {
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
class CombatGroup;
class CombatArea;
class CombatState {
public:
  bool GetTargetLastSuspectedLocation(NiPoint3 &) const;
};
class CombatInventory;
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatState &GetCombatState() const { return *pCombatState; }
  CombatInventory *pCombatInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  CombatArea *spCombatArea;
  char actorData[0x78];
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
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &src) {
    if (src.handle.iBits) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.m_pObject;
    } else
      actor = src.direct;
  }
};

struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatPath : public NiRefObject {
public:
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update();
  enum STATE { kIdle, kFirstActive, kLastActive = 4, kFailed = 6 };
  unsigned hActor;
  STATE eState;
  bool Active() const {
    return eState >= kFirstActive && eState <= kLastActive;
  }
  void Stop();
};
class CombatBehavior {
protected:
  bool CheckTargetChanged();
};
class CombatRange {
public:
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
  float fMinRange, fMaxRange;
};
class CombatAIFormulas {
public:
  static void CalcOptimalRanges(Actor *, const NiPoint3 &, CombatRange &);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &);
};
class CombatBehaviorContextFindAttackLocation {
public:
  static bool CheckTargetVisible();
};
extern float fCombatAcquireOptimalRangeUpdateTime_uValue_str;
class CombatBehaviorAcquireOptimalRange : public CombatBehavior {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckPathTimer;
  void Update() throw();
};
// src: PC_PDB_2019 0x14118e1e0
void CombatBehaviorAcquireOptimalRange::Update() throw() {
  spPath->Update();
  if (spPath->eState == CombatPath::kFailed) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
    return;
  }
  if (!spPath->Active() || CheckTargetChanged()) {
    CombatBehaviorController_pCurrentThread->Ascend();
    return;
  }
  if (AITimer_fTimer - CheckPathTimer.fStartTime >= CheckPathTimer.fTargetTime) {
    NiPoint3 targetLocation;
    if (CurrentController()->GetCombatState().GetTargetLastSuspectedLocation(
            targetLocation)) {
      CombatController *controller = CurrentController();
      ActorRef spattacker(
          ActorSource(controller->spCachedAttacker, controller->hAttacker));
      CombatRange optimalRange;
      CombatAIFormulas::CalcOptimalRanges(spattacker.actor, targetLocation,
                                          optimalRange);
      float distance = CombatUtilities::CalculateDistanceSquared(
          spattacker.actor, targetLocation);
      if (distance >= optimalRange.fMinRange * optimalRange.fMinRange &&
          distance <= optimalRange.fMaxRange * optimalRange.fMaxRange &&
          CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
        spPath->Stop();
    }
    float interval = fCombatAcquireOptimalRangeUpdateTime_uValue_str;
    CheckPathTimer.fStartTime = AITimer_fTimer;
    CheckPathTimer.fTargetTime = interval;
  }
}
}   // namespace ns_CombatBehaviorAcquireOptimalRange_Update

// @f4 0x141193f30
namespace ns_CombatRange_ClampDistance {
// Reasoned: a range (min at 0x00, max at 0x04); clamps a value into it.
struct CombatRange_ClampDistance_Range
{
    float CombatRange_ClampDistance(float value) const;

    float minimum; // 0x00
    float maximum; // 0x04
};

float CombatRange_ClampDistance_Range::CombatRange_ClampDistance(float value) const
{
    float lo = minimum;
    if (value > maximum)
        return maximum;
    if (value < lo)
        return lo;
    return value;
}
}   // namespace ns_CombatRange_ClampDistance
