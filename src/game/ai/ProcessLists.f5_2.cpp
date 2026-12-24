// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "Actor.h"
#include "BSPointerHandle.h"

// @f4 0x140f0eb90
namespace ns_ProcessLists_DistanceListCompareFn {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abNoDisabled, bool abIgnoreWorld,
        bool abIgnoreZ) const;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

extern "C" TESObjectREFR* pPlayer_2;    // the player

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    static int DistanceListCompareFn(const BSPointerHandle<Actor>& ahCompare1,
        const BSPointerHandle<Actor>& ahCompare2);
};

// src: PC_PDB_2019 0x140f0eb90
// Orders two actors by their distance to the player: -1 when the first is closer, 1 when it is farther, 0 when they
// are as far or either actor no longer exists.
int ProcessLists::DistanceListCompareFn(const BSPointerHandle<Actor>& ahCompare1,
    const BSPointerHandle<Actor>& ahCompare2)
{
    // Look both actors up by their handles.
    // Q14: each lookup goes through an inline helper whose result is copied into a holder that keeps the pointer as
    // a member. A holder handed straight to GetSmartPointer reads both actors from the stack after every call, and
    // a holder derived from the pointer keeps the first actor in a saved register where the game reads it again
    // from its stack slot after releasing the second.
    BSScopedHandleRef<Actor> spact1(LookupActorByHandle(ahCompare1));
    BSScopedHandleRef<Actor> spact2(LookupActorByHandle(ahCompare2));

    // Compare their squared distances to the player.
    int iResult = 0;
    if (spact1 && spact2)
    {
        float fDist1 = spact1->GetDistanceSqFromReference(pPlayer_2, false, false, true);
        float fDist2 = spact2->GetDistanceSqFromReference(pPlayer_2, false, false, true);
        if (fDist1 < fDist2)
            iResult = -1;
        else
            iResult = fDist1 > fDist2;
    }
    return iResult;
}
}   // namespace ns_ProcessLists_DistanceListCompareFn

// @f4 0x140f11a30
namespace ns_CommentOnPlayerAction {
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
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  T *m_pObject;
};

// The caller passes a separate copy of each handle by address.
template <class T> class ActionHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> {
public:
  ActionHandle() { this->iBits = 0; }
  ActionHandle(const ActionHandle &other) { this->iBits = other.iBits; }
};
typedef ActionHandle<Actor> ActorHandle;
typedef ActionHandle<TESObjectREFR> ObjectRefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The lookup reads a const handle and writes an owning pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
// The nearby actor lookup also clears stale handles in the array.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorMethods {
  void (*formMethods[0x4e])();
  bool (*IsTalking)(Actor *);
  void (*actorMethods[0xc0 - 0x4f])();
  bool (*IsDead)(Actor *, bool);
  void (*stateMethods[0xfe - 0xc1])();
  bool (*IsInCombat)(Actor *);
};
struct StateMethods {
  void (*other[36])();
  int (*DoGetSitSleepState)(ActorState *);
};

static inline const ActorMethods &Methods(Actor *actor) {
  return **reinterpret_cast<const ActorMethods *const *>(actor);
}
static inline int SitSleep(ActorState *state) {
  return (*reinterpret_cast<const StateMethods *const *>(state))->DoGetSitSleepState(state);
}
class PlayerCharacter : public Actor {};
// The view caster returns a handle in caller storage.
class ViewCasterBase {
public:
  ObjectRefHandle QActivatePickRef() const;
};
extern PlayerCharacter *pPlayer_2;
extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_58;
class BGSStoryTeller;
extern BGSStoryTeller *BSTSingletonSDMBase_pinstanceS_19;
extern float fCommentOnPlayerKnockingThings_uValue_str, fTriggerAvoidPlayerDistance_uValue_str, fCommentOnPlayerActionsTimer_uValue_str;
extern unsigned ActorRelativeToPlayer_uiFront, ActorRelativeToPlayer_uiCount[];
struct NearbyActor {
  ActorHandle handle;
  float distanceSquared;
};
extern NearbyActor ActorRelativeToPlayer_ActorsA[][64];
enum PLAYER_ACTION : int { kNoAction = 0 };
class BGSDialogueBranch;
class BGSKeyword;
class TESIdleForm;
class TESTopic;
class TESTopicInfo;
// Priorities, behaviors, idle IDs and dialogue codes pass as 32-bit integers.
extern bool AIProcess_GetGreetingFlag(AIProcess const *self);
extern int Actor_RequestDetectionLevel(Actor *self, Actor *apTarget, int aePriority);
extern bool Actor_ShouldSkipFallOutBehavior(Actor *self, int aeFalloutType);
extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const *self, class TESObjectREFR const *apRef,
                           bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern bool TESObjectREFR_IsAnOwner(TESObjectREFR const *self, const Actor *apTestOwner, bool abUseFaction,
                          bool abRequiresOwner);
extern bool Actor_RequestLOS(Actor *self, Actor *apTarget, int aePriority);
extern bool Actor_IsRunningRunOnce(Actor *self);
extern bool Actor_GetMoving(Actor const *self);
extern bool Actor_InitiateAvoidPackage(Actor *self, TESObjectREFR *apAvoidRef, float afTimer);
extern void AIProcess_SetPlayerActionReactionType(AIProcess *self, PLAYER_ACTION aeAction);
extern void AIProcess_SetPickNewIdle(AIProcess *self, bool abNew);
extern bool AIProcess_SetupSpecialIdle(AIProcess *self, Actor &arActor, int aeDefaultAction, TESIdleForm *apIdle,
                          bool abTestConditions, TESObjectREFR *apTargetOverride);
extern void PlayerCharacter_RemovePlayerAction(PlayerCharacter *self, PLAYER_ACTION aeAction,
                          TESObjectREFR *apActObject);
extern TESTopicInfo *BGSStoryTeller_GetRunningQuestTopicInfo(BGSStoryTeller *self, int aeType, int aeSubtype,
                                   TESObjectREFR *apActor, TESObjectREFR *apTarget,
                                   TESTopic *apPrevTopic, BGSDialogueBranch *apBranch,
                                   BGSKeyword *apKeyword);
extern bool Actor_StartGreetingPlayer(Actor *self, TESTopicInfo *apTopicInfo, bool abActivated);

// The predicate receives a copy of the handle by address.
extern bool CheckCanComment(ActorHandle);
extern const float real_481c4000;

static inline bool GetFlag(const Actor *actor, unsigned bit) { return (actor->uiFlags >> bit) & 1; }
struct PickedReference : NiPointer<TESObjectREFR> {
  explicit PickedReference(const ObjectRefHandle &handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
};
static inline unsigned CollectNearby(ActorHandle *out, unsigned capacity, float maxDistanceSquared,
                                     bool (*filter)(ActorHandle)) {
  unsigned list = ActorRelativeToPlayer_uiFront;
  NearbyActor *actor = ActorRelativeToPlayer_ActorsA[list];
  unsigned limit = ActorRelativeToPlayer_uiCount[list] < capacity ? ActorRelativeToPlayer_uiCount[list] : capacity;
  unsigned count = 0;
  while (limit--) {
    if (!(actor->distanceSquared < maxDistanceSquared))
      break;
    if (!filter || filter(actor->handle))
      out[count++] = actor->handle;
    ++actor;
  }
  return count;
}

// src: PC_PDB_2019 0x140f11a30
void CommentOnPlayerAction(PLAYER_ACTION eAction, TESObjectREFR *apObject,
                           float &fPlayerActionCommentTimer, float fPlayerKnockObjectCommentTimer) {
  if (eAction == kNoAction)
    return;
  int subtype = 0;
  Actor *speaker = 0;
  ActorHandle combat;
  combat.iBits = pPlayer_2->hCurrentCombatTarget.iBits;
  NiPointer<Actor> spcombatTarget;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(combat, spcombatTarget);
  const PickedReference sppickref(BSTSingletonSDMBase_pinstanceS_58->QActivatePickRef());
  if (eAction == 8) {
    subtype = 109;
    if (sppickref.m_pObject) {
      speaker =
          sppickref.m_pObject->cFormType == 65 ? static_cast<Actor *>(sppickref.m_pObject) : 0;
      if (!speaker || SitSleep(speaker) == 7 || !GetFlag(speaker, 13) ||
          (Methods(speaker).IsTalking(speaker) && AIProcess_GetGreetingFlag(speaker->pCurrentProcess) &&
           Actor_RequestDetectionLevel(speaker, pPlayer_2, 3) <= 0) ||
          Actor_ShouldSkipFallOutBehavior(speaker, 4) ||
          TESObjectREFR_GetDistanceSqFromReference(speaker, pPlayer_2, false, false, true) > real_481c4000 ||
          Methods(speaker).IsDead(speaker, false) || Methods(speaker).IsInCombat(speaker))
        speaker = 0;
    }
  } else if (!apObject || sppickref.m_pObject == apObject || eAction == 6) {
    ActorHandle closeToPlayerA[10];
    unsigned count = CollectNearby(closeToPlayerA, 10, 122500.f, CheckCanComment);
    for (unsigned i = 0; i < count; ++i) {
      NiPointer<Actor> spact;
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(closeToPlayerA[i], spact);
      Actor *actor = spact.m_pObject;
      if (!actor)
        continue;
      float distanceSquared = TESObjectREFR_GetDistanceSqFromReference(actor, pPlayer_2, false, false, true);
      if (fPlayerActionCommentTimer <= 0 && !speaker) {
        if (eAction == 4 || eAction == 6) {
          if (apObject && TESObjectREFR_IsAnOwner(apObject, actor, true, false) &&
              fPlayerKnockObjectCommentTimer <= 0) {
            fPlayerKnockObjectCommentTimer = fCommentOnPlayerKnockingThings_uValue_str;
            speaker = actor;
          }
        } else
          speaker = actor;
        switch (eAction) {
        case 1: subtype = 89; break;
        case 3: subtype = 90; break;
        case 4: subtype = 91; break;
        case 5: subtype = 92; break;
        case 6: subtype = 93; break;
        case 9: subtype = 94; break;
        case 7: subtype = 95; break;
        case 10: subtype = 96; break;
        case 11: subtype = 97; break;
        case 2: subtype = 101; break;
        case 12: subtype = 102; break;
        case 13: subtype = 103; break;
        }
        switch (eAction) {
        case 1:
        case 2:
        case 3:
          if (distanceSquared < fTriggerAvoidPlayerDistance_uValue_str * fTriggerAvoidPlayerDistance_uValue_str &&
              Actor_RequestLOS(actor, pPlayer_2, 3) && !Actor_IsRunningRunOnce(actor) &&
              (!Actor_GetMoving(actor) || Actor_InitiateAvoidPackage(actor, pPlayer_2, 1.f))) {
            AIProcess *process = actor->pCurrentProcess;
            AIProcess_SetPlayerActionReactionType(process, eAction);
            AIProcess_SetPickNewIdle(process, true);
            AIProcess_SetupSpecialIdle(process, *actor, 53, 0, true, 0);
            AIProcess_SetPlayerActionReactionType(process, kNoAction);
          }
          break;
        }
      }
    }
  }
  if (fPlayerActionCommentTimer <= 0 && eAction == 1)
    PlayerCharacter_RemovePlayerAction(pPlayer_2, eAction, 0);
  if (speaker) {
    TESTopicInfo *info = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_19, 7, subtype, speaker, pPlayer_2, 0, 0, 0);
    if (info)
      Actor_StartGreetingPlayer(speaker, info, false);
    fPlayerActionCommentTimer = fCommentOnPlayerActionsTimer_uValue_str;
  }
}
}   // namespace ns_CommentOnPlayerAction
