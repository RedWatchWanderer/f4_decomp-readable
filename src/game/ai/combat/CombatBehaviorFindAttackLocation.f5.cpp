// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AITimer.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <math.h>

// @f4 0x141108f80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFindAllyAttackLocation_Enter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor*>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
};
struct CombatPathFlag {
  __int64 iFlags;
  CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  template <class F> CombatFlagsT(const F &f) : Flags(f.iFlags) {}
};
// The location result follows the reference in the second argument register.
extern BGSWorldLocation* TESObjectREFR_GetWorldLocation(const TESObjectREFR*, BGSWorldLocation*);

class CombatActor {
public:
  ActorHandle hActor;
  float fWeightedDPS;
  float fCombatStrength;
  CombatFlagsT<int> Flags;
};
class CombatCluster;
class CombatMember : public CombatActor {
public:
  NiPointer<CombatCluster> spCluster;
};
class CombatGroup {
public:
  char groupData[0x20];
  BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
  const CombatMember& GetMember(unsigned index) const {
    return static_cast<const CombatMember*>(MemberArray.data)[index];
  }
};
struct CombatState {
  char state[0x27];
  bool bTarget360LOS;
};
struct CombatInventory {
  char combatRanges[0x1b0];
  float fMaxRange;
  char styleData[0x28];
  float fDetectionRange;
};
class CombatController {
public:
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char controllerComponents[0x10];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *cached, const ActorHandle &fallback) : direct(cached) {
    handle.iBits = (cached ? BSUntypedPointerHandle_21_5_hNull : fallback).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
  explicit ActorRef(ActorHandle handle) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, held);
    actor = held;
  }
};

class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
};


template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  ~BSScrapArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
typedef BSScrapArray<BSTTuple<BGSWorldLocation, float> > AllyLocations;

extern float Actor_GetRadius(const Actor *);
// The speed selector is a 32-bit argument.
extern float CombatPath_CalculateSpeed_Actor_CombatPath_SPEED(Actor *, int);
extern bool CombatController_CheckMovement_BGSWorldLocation_float(const CombatController *, const BGSWorldLocation &,
                          float);
extern float BGSWorldLocation_GetDistanceSquared(const BGSWorldLocation *, const BGSWorldLocation &);
extern float CombatUtilities_CalculateDistanceSquared_BGSWorldLocation_BGSWorldLocation(const BGSWorldLocation &, const BGSWorldLocation &);
// The priority selector is passed as a 32-bit integer.
extern bool Actor_Request360LOS(Actor *, Actor *, int);
class CombatThreatMap;
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_46;
// The by-value handle is passed through a temporary address.
extern bool CombatThreatMap_CheckLocationForThreats(const CombatThreatMap *, const ActorHandle&,
                          const NiPoint3 &, float, float);
extern unsigned BSTArray_Add_CombatBehaviorFindAttackLocation(AllyLocations *, BGSWorldLocation, float);
extern CombatPath *CombatPathUtilities_CreatePath_CombatPathUtilities(Actor *, const AllyLocations &,
                                 CombatFlagsT<__int64>);
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend_void(CombatBehaviorThread *);
extern float fCombatFindAllyAttackLocationDistanceMin_uValue_str, fCombatFindAllyAttackLocationDistanceMax_uValue_str, fCombatFindAllyAttackLocationAllyRadius_uValue_str, fCombatFindAttackLocationCheckLOSInitialTime_uValue_str,
    AITimer_fTimer;
class CombatBehaviorFindAllyAttackLocation {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckLOSTimer;
  void Enter();
};
static inline CombatController *GetController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// src: PC_PDB_2019 0x141108f80
void CombatBehaviorFindAllyAttackLocation::Enter() {
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)));
  AllyLocations allyLocationArray;
  controller = GetController();
  CombatGroup *group = controller->pCombatGroup;
  if (!controller->pCombatState->bTarget360LOS &&
      group->MemberArray.size > 1) {
    float detectionRange = controller->pCombatInventory->fDetectionRange;
    float maxRange = controller->pCombatInventory->fMaxRange;
    if (maxRange >= detectionRange)
      maxRange = detectionRange;
    float radius = Actor_GetRadius(spattacker.actor);
    float speed = CombatPath_CalculateSpeed_Actor_CombatPath_SPEED(spattacker.actor, 5);
    BGSWorldLocation attackerWorldLoc;
    TESObjectREFR_GetWorldLocation(spattacker.actor, &attackerWorldLoc);
    BGSWorldLocation targetWorldLoc;
    TESObjectREFR_GetWorldLocation(sptarget.actor, &targetWorldLoc);
    if (CombatController_CheckMovement_BGSWorldLocation_float(controller, targetWorldLoc, maxRange)) {
      for (unsigned i = 0; i < group->MemberArray.size; ++i) {
        ActorRef spmember(group->GetMember(i).hActor);
        Actor *member = spmember.actor;
        if (!member)
          continue;
        BGSWorldLocation memberWorldLoc;
        TESObjectREFR_GetWorldLocation(member, &memberWorldLoc);
        float dist = BGSWorldLocation_GetDistanceSquared(&attackerWorldLoc, memberWorldLoc);
        if (dist < fCombatFindAllyAttackLocationDistanceMin_uValue_str * fCombatFindAllyAttackLocationDistanceMin_uValue_str ||
            dist > fCombatFindAllyAttackLocationDistanceMax_uValue_str * fCombatFindAllyAttackLocationDistanceMax_uValue_str ||
            CombatUtilities_CalculateDistanceSquared_BGSWorldLocation_BGSWorldLocation(memberWorldLoc, targetWorldLoc) > maxRange * maxRange)
          continue;
        if (!(member->pCombatController &&
              controller->pCombatState->bTarget360LOS) &&
            !Actor_Request360LOS(member, sptarget.actor, 1))
          continue;
        if (!CombatController_CheckMovement_BGSWorldLocation_float(GetController(), memberWorldLoc, 0))
          continue;
        if (CombatThreatMap_CheckLocationForThreats(BSTSingletonSDMBase_pinstanceS_46,
                          ActorHandle(GetController()->hAttacker),
                          memberWorldLoc.Point, radius, sqrtf(dist) / speed))
          continue;
        float extraRadius = fCombatFindAllyAttackLocationAllyRadius_uValue_str;
        BSTArray_Add_CombatBehaviorFindAttackLocation(&allyLocationArray, memberWorldLoc,
                      radius + Actor_GetRadius(member) + extraRadius);
      }
    }
  }
  if (allyLocationArray.size) {
    spPath =
        CombatPathUtilities_CreatePath_CombatPathUtilities(spattacker.actor, allyLocationArray, CombatPathFlag(5));
    spPath->Start();
    float interval = fCombatFindAttackLocationCheckLOSInitialTime_uValue_str;
    CheckLOSTimer.fStartTime = AITimer_fTimer;
    CheckLOSTimer.fTargetTime = interval;
  } else {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(thread, true);
    CombatBehaviorThread_Ascend_void(thread);
  }
}
}   // namespace ns_CombatBehaviorFindAllyAttackLocation_Enter
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
