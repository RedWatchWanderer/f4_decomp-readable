// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x140e5e190
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_ProcessTakeBackItem_High {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESObjectREFR;
class Actor;
namespace RE {
__forceinline void free(void *memory) {
  MemoryManager::Instance().Deallocate(memory, false);
}
} // namespace RE
class ExtraDataList;
class Crime;
class AIProcess;
class ProcessLists;
struct IMovementState {
  struct Methods {
    void *movementMethods[34];
    void (*SetWeaponState)(IMovementState *, unsigned);
  } *methods;
};
struct TESFaction {
  char factionData[0xd0];
  TESObjectREFR *pMerchantContainer;
};
template <unsigned, unsigned> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { value = v; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ObjectHandle GetHandle();
  char eventState[0xc0 - 0x30];
  OBJ_REFR data;
  char inventory[0x100 - 0xf0];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  bool RequestRotate(NiPoint3, float);
  ActorHandle GetActorHandle();
  struct Methods {
    void *actorMethods[249];
    void (*GetUp)(Actor *);
  };
  char magicTarget[0x128 - 0x110];
  IMovementState movement;
  char movementData[0x2d0 - 0x130];
  unsigned m_uFlags;
  char actorProcesses[0x330 - 0x2d4];
  TESFaction *pVendorFaction;
  char dialogueData[0x37c - 0x338];
  unsigned hDialogueItemTarget;
  void GetUp() { (*reinterpret_cast<Methods **>(this))->GetUp(this); }
};
class TESPackage : public TESForm {
public:
  struct Methods {
    void *packageMethods[76];
    bool (*InLocation)(TESPackage *, Actor *, bool);
  };
  unsigned packageFlags;
  unsigned char type;
  bool InLocation(Actor *actor) {
    return (*reinterpret_cast<Methods **>(this))
        ->InLocation(this, actor, false);
  }
};
class Crime {
public:
  unsigned id, ecrime;
  char details[0x74 - 8];
  bool bProcessed;
  ~Crime();
  void AddtoActorKnowList(ActorHandle);
  static void operator delete(void *p) { RE::free(p); }
};
typedef BSSimpleList<Crime *> CrimeList;

extern void BSSimpleList_Crime_dtor(CrimeList *);
struct HighProcessData {
  char packages[0x2cc];
  float fTakeBackTimer;
  char movement[0x344 - 0x2d0];
  float fDistanceSqFromPlayer;
  char proximity[0x3dc - 0x348];
  float idleTimer;
  char idleData[0x578 - 0x3e0];
  bool dialogueIdle;
};
class AIProcess {
  void *pMiddleLow;
  void *pMiddleHigh;
  HighProcessData *pHigh;
  char targetData[0xbc - 0x18];
  ObjectHandle hTarget;

public:
  void SetTarget(Actor *, ObjectHandle);

private:
  void ProcessTakeBackItem_High(Actor *apActor);
};
template <class T> class NiPointer {
public:
  T *ptr;
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->ReleaseHandleRef();
    }
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
};
extern Actor *pPlayer_2;
extern unsigned hPlayer_2, BSUntypedPointerHandle_21_5_hNull;
extern float appTimer_fDelta;
extern float fTakeBackTimerSetting_uValue_str, fAIForceGreetingTimer_uValue_str;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_15;
extern TESPackage *AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess *);
extern bool Actor_IsInSittingSleepingState(Actor *, bool);

extern CrimeList *ExtraDataList_GetPlayerCrimeList(ExtraDataList *);

extern bool Actor_StartCombat(Actor *, Actor *, Actor *);
extern void AIProcess_ProcessTravel(AIProcess *, Actor *, bool, bool, int, bool);
extern bool AIProcess_GetCurrentActionComplete(const AIProcess *);
extern bool Actor_CalculateIsFacingActor(const Actor *, TESObjectREFR *);

class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};
extern bool AIProcess_StopCurrentIdle(AIProcess *, Actor &, bool, bool);
extern bool IMovementState_RequestedMoving(const IMovementState *);
extern void AIProcess_SetCurrentActionComplete(AIProcess *, bool);
extern bool AIProcess_FindSpecialIdletoPlay(AIProcess *, Actor &, int, TESBoundObject *,
                          TESObjectREFR *);
extern void TESObjectREFR_RemoveStolenItems(TESObjectREFR *, TESObjectREFR *);
extern void ProcessLists_RemoveCrimeGlobalCrimeList(ProcessLists *, Crime *);
extern TESPackage *ExtraDataList_GetPackageExtra(const ExtraDataList *);
extern void AIProcess_ProcessFollow(AIProcess *, Actor *, bool, int, bool);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *, Actor *, int);

inline ActorHandle GetDialogueHandle(Actor *player) {
  if (player && !(player->m_uiRefCount & 0x3ff))
    return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(
      player);
}
// src: PC_PDB_2019 0x140e5e190
void AIProcess::ProcessTakeBackItem_High(Actor *apActor) {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
  if (Actor_IsInSittingSleepingState(apActor, true))
    apActor->GetUp();
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hTarget,
                                                                  sptarget);
  Actor *target = 0;
  if (sptarget.ptr) {
    target = sptarget.ptr->cFormType == 0x41
                 ? static_cast<Actor *>(sptarget.ptr)
                 : 0;
  } else {
    SetTarget(apActor, ObjectHandle(hPlayer_2));
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(hTarget,
                                                                    sptarget);
  }
  if (!target)
    target = pPlayer_2;
  if (pHigh->fTakeBackTimer == -1.0f)
    pHigh->fTakeBackTimer = fTakeBackTimerSetting_uValue_str;
  else
    pHigh->fTakeBackTimer -= appTimer_fDelta;
  if (pHigh->fTakeBackTimer <= 0) {
    for (CrimeList *list = ExtraDataList_GetPlayerCrimeList(apActor->spExtraList);
         list && list->m_item; list = list->m_pkNext) {
      Crime *crime = list->m_item;
      if (crime->ecrime <= 1) {
        crime->AddtoActorKnowList(apActor->GetActorHandle());
        crime->bProcessed = true;
        Actor_StartCombat(apActor, target, 0);
        break;
      }
    }
  } else if (package && !package->InLocation(apActor)) {
    if (pHigh->fDistanceSqFromPlayer > 250000.0f)
      AIProcess_ProcessTravel(this, apActor, false, false, 0x81, false);
    else
      AIProcess_ProcessTravel(this, apActor, false, false, 0x41, false);
  } else if (!AIProcess_GetCurrentActionComplete(this) && !Actor_CalculateIsFacingActor(apActor, pPlayer_2)) {
    apActor->RequestRotate(pPlayer_2->data.Location, FLT_MIN);
  } else if (!AIProcess_GetCurrentActionComplete(this)) {
    apActor->movement.methods->SetWeaponState(&apActor->movement, 4);
    Actor *player = pPlayer_2;
    ActorHandle handle = GetDialogueHandle(player);
    apActor->hDialogueItemTarget = handle.value;
    pHigh->dialogueIdle = true;
    AIProcess_StopCurrentIdle(this, *apActor, false, true);
    if (!IMovementState_RequestedMoving(&apActor->movement)) {
      AIProcess_SetCurrentActionComplete(this, true);
      AIProcess_FindSpecialIdletoPlay(this, *apActor, 43, pPlayer_2->data.pObjectReference,
                    pPlayer_2);
      CrimeList *list = ExtraDataList_GetPlayerCrimeList(apActor->spExtraList);
      while (list && list->m_item) {
        Crime *crime = list->m_item;
        if (crime->ecrime <= 1) {
          TESObjectREFR *container =
              apActor->pVendorFaction
                  ? apActor->pVendorFaction->pMerchantContainer
                  : apActor;
          if (!container)
            container = apActor;
          TESObjectREFR_RemoveStolenItems(target, container);
          if (pHigh)
            pHigh->idleTimer = fAIForceGreetingTimer_uValue_str;
          if (list->m_pkNext || list->m_item) {
            CrimeList *current = list;
            CrimeList *previous = current;
            while (current) {
              if (current->m_item == crime) {
                if (current == list) {
                  if (list->m_pkNext) {
                    CrimeList *next = list->m_pkNext;
                    list->m_pkNext = next->m_pkNext;
                    list->m_item = next->m_item;

                    next->m_pkNext = 0;
                    BSSimpleList_Crime_dtor(next);
                    RE::free(next);

                  } else
                    list->m_item = 0;
                } else {
                  previous->m_pkNext = current->m_pkNext;

                  current->m_pkNext = 0;
                  BSSimpleList_Crime_dtor(current);
                  RE::free(current);
                }
                break;
              }
              previous = current;
              current = current->m_pkNext;
            }
          }
          ProcessLists_RemoveCrimeGlobalCrimeList(BSTSingletonSDMBase_pinstanceS_15, crime);
          delete crime;
          list = ExtraDataList_GetPlayerCrimeList(apActor->spExtraList);
        } else
          list = list->m_pkNext;
      }
      apActor->m_uFlags &= ~0x8000u;
    }
  } else {
    TESPackage *extra = ExtraDataList_GetPackageExtra(apActor->spExtraList);
    if (extra && extra->type == 4) {
      SetTarget(apActor, target->GetHandle());
      AIProcess_ProcessFollow(this, apActor, false, -1, false);
    } else
      AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
  }
}
}   // namespace ns_AIProcess_ProcessTakeBackItem_High
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
