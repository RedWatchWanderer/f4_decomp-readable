#define BSSPINLOCK_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "Actor.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include "NiPoint3.h"
#include "AIProcess.h"
#include "shared/SubgraphIdentifier.h"
#include "types/Calendar.h"
#include "shared/IProcedureTreeExecState.h"
#include "enums/BGSSandbox.h"
#include "enums/BGSSandbox_ACTIVITY.h"

class TESQuest;
class TESIdleForm;
class BSActorPathingMessageQueue;
class BGSProcedureSandboxExecState;
class BGSProcessContext;
struct BGSProcessParams {
  Actor *rProcessingActor;
  TESQuest *pQuest;
};
class BGSProcessContext {
public:
  BGSProcessParams *rParams;
  TESQuest *GetQuest() const { return rParams->pQuest; }
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
static inline ObjectRefHandle invalidTarget() {
  ObjectRefHandle h;
  h.iBits = BSUntypedPointerHandle_21_5_hNull;
  return h;
}

extern void BGSProcedureSandboxExecState_SetUpNextActivity(BGSProcedureSandboxExecState *self);
extern void BGSProcedureSandboxExecState_ScanWorld(BGSProcedureSandboxExecState *self,
                          class Actor &arActor, class TESQuest *apQuest,
                          bool abInitializingProcedure);
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *self,
                           unsigned int deleteFlags);
extern unsigned int BGSProcedureSandboxExecState_SelectNextProcedure(BGSProcedureSandboxExecState const *self,
                                  class Actor &arActor);
// Each resolver fills a single owning pointer. Its caller releases the handle reference.
template<class T> struct HandleOwner;
typedef HandleOwner<TESObjectREFR> RefOwner;
typedef HandleOwner<Actor> ActorOwner;
extern void Actor_ClearLookAtTarget(Actor *self);
extern void AIProcess_SetupNewPackage(AIProcess *self);
extern bool TESObjectREFR_SetMarkerReserved(TESObjectREFR *self, unsigned int aiMarkerIndex,
                          class Actor *apActor, bool abVal,
                          bool abAllowOverwriting);
extern void AIProcess_SetFurnitureMarkerID(AIProcess *self, unsigned int aiId);
extern void AIProcess_SetFurnitureIdle(AIProcess *self,
                          class TESIdleForm const *apFurnitureIdle);
extern void AIProcess_SetFurnitureEntryPosition(AIProcess *self,
                          class NiPoint3 const &arPoint);
extern void AIProcess_SetFurnitureEntryAngle(AIProcess *self, float afAngle);
extern void
AIProcess_SetFurnitureSubgraphID(AIProcess *self,
              struct SubgraphIdentifier const &arNewSubgraphID);
extern void AIProcess_SetFurnitureEntryFootstepDeltaTarget(AIProcess *self, float afNewTimeTargetC);
extern void AIProcess_CalculateAndStoreWalkingFurnitureEntryInfo(AIProcess *self, float afLeftFootAnimTime,
                          float afRightFootTime);
extern void AIProcess_LoadFurnitureSubGraph(AIProcess *self, class Actor const &arActor,
                          class TESObjectREFR &arFurniture,
                          bool abResetFurnitureAnimPlayed);
extern unsigned int TESObjectREFR_SetFirstFreeMarkerReserved(TESObjectREFR *self, class Actor *apActor,
                                  bool abIgnoreReservations);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern float Calendar_GetHour(Calendar const *self);
extern float AiFormulas_ComputeRandomSandboxSubProcessDuration(float afEngergyLevel, int aiProcIndex);
extern bool BGSProcedureSandboxExecState_IsActivityActive(BGSProcedureSandboxExecState const *self);
// The three setters receive the address of a separate copy of each handle.
extern void BGSProcedureSandboxExecState_SetProcedureAndTarget(BGSProcedureSandboxExecState *, BGSProcessContext &,
                          int, const ObjectRefHandle&);
extern void AIProcess_SetFurniture(AIProcess *, Actor &, const ObjectRefHandle&);
// GetMarkerUser takes the object first and returns its handle through the second argument.
extern const ActorHandle& TESObjectREFR_GetMarkerUser(const TESObjectREFR *, ActorHandle&, unsigned, bool);
// SetTarget also takes a pointer to a temporary copy of the handle.
extern void AIProcess_SetTarget(AIProcess *, Actor *, const ObjectRefHandle&);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier *);
extern float AITimer_fTimer;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern const int BGSProcedureSandboxExecState_ProceduresForActivities[];
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject* spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T>
struct HandleOwner {
  T *ptr;
  HandleOwner() : ptr(0) {}
  ~HandleOwner() {
    if (ptr)
      ptr->BSHandleRefObject::DecRefCount();
  }
  HandleOwner& operator=(T* object) {
    if (ptr != object) {
      T *old = ptr;
      if (object)
        object->BSHandleRefObject::IncRefCount();
      ptr = object;
      if (old)
        old->BSHandleRefObject::DecRefCount();
    }
    return *this;
  }
};

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, RefOwner& spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& aHandle, ActorOwner& spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor*>(rEntry.spPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, RefOwner& spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}


class BSActorPathingMessageQueue {
public:
  long uiRefCount;

  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  struct Messages {
    unsigned capacity;
    __declspec(align(8)) char localMessages[24];
    BSTArrayBase count;
    Messages() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
  } MessagesA;
  BSSpinLock MessagesALock;
  BSActorPathingMessageQueue() : uiRefCount(0), MessagesALock() {}
};
static_assert(sizeof(BSActorPathingMessageQueue) == 56, "Queue size");
struct QueuePtr {
  BSActorPathingMessageQueue *pPtr;
  void operator=(BSActorPathingMessageQueue *p) {
    BSActorPathingMessageQueue *old = pPtr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->uiRefCount);
      pPtr = p;
      if (old && !_InterlockedDecrement(&old->uiRefCount))
        BSActorPathingMessageQueue_scalar_deleting_dtor(old, 1);
    }
  }
};
struct BSPathingRequest {
  virtual ~BSPathingRequest();
  long uiRefCount;
};
struct SandBoxTarget {
  ObjectRefHandle hTarget;
  int eProcedure, iBaseScore;
  unsigned iFurnitureIndex;
  int iCachedScore;
};
struct EntryPoint {
  NiPoint3 Position;
  const TESIdleForm *pIdle;
  SubgraphIdentifier SubGraphID;
  float fRotation, fLeftFootAnimTime, fRightFootAnimTime;
  EntryPoint() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(&SubGraphID); }
};
struct SandboxFurnitureInfo {
  unsigned status;
  BSPathingRequest *path;
  EntryPoint entryData;
  unsigned marker;
  char queryState[12];
};
static_assert(sizeof(SandboxFurnitureInfo) == 80, "Furniture record size");
template <class T>
class SandboxArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned idx) { return static_cast<T *>(data)[idx]; }
};
class BGSProcedureSandboxExecState {
public:
  void *vftable;
  unsigned eState;
  SandboxArray<SandBoxTarget> PotentialTargets;
  SandboxArray<SandboxFurnitureInfo> PotentialFurnitures;
  void *pLocation, *pAllowedTargets;
  BSPathingRequest *spPathRequest;
  QueuePtr spPathToFurnitureQueue;
  int iNumPendingPathRequests;
  unsigned uiBitFlag;
  int eProcedure;
  IProcedureTreeExecState* pProcedureExecState;
  char TargetWrapper[32];
  float fProcedureDuration, fLastTimeChanged;
  float NextTimeToChangeLocations, NextTimeToScanWorld, AtLocationLongEnough;
  int iIdleMarkers;
  float HeightUp, HeightDown;
  ObjectRefHandle hCurrentTargetObject;
  unsigned char cCurrentTargetMarker;
  ObjectRefHandle hPrevTargetObject;
  unsigned iActivityStartDay;
  float fActivityStartHour, fActivityDuration, fEnergy, fMinWanderDist;
  int eActivity;
  unsigned char ucProcedureWeight[7];
  bool bStarted, bShouldPickNewProcedure, bChair, bBed, bWanderPreferred,
      bMightHaveNextLocation, bReservationWasStolen;
  bool hasFurnitureForActivity() const {
    switch (eActivity) {
    case BGSSandbox::ACTIVITY_SLEEP:
      return bBed;
    case BGSSandbox::ACTIVITY_BREAKFAST:
    case BGSSandbox::ACTIVITY_LUNCH:
    case BGSSandbox::ACTIVITY_DINNER:
      return bChair;
    default:
      return false;
    }
  }
  void clearActivityFurniture() {
    switch (eActivity) {
    case BGSSandbox::ACTIVITY_SLEEP:
      bBed = false;
      break;
    case BGSSandbox::ACTIVITY_BREAKFAST:
    case BGSSandbox::ACTIVITY_LUNCH:
    case BGSSandbox::ACTIVITY_DINNER:
      bChair = false;
      break;
    }
  }

protected:
  unsigned PickProcedure(BGSProcessContext &, Actor &, bool, unsigned,
                         bool);
};
// src: PC_PDB_2019 0x1406f6a50
unsigned BGSProcedureSandboxExecState::PickProcedure(
    BGSProcessContext &arContext, Actor &arActor, bool abInitializingProcedure,
    unsigned auiNextTargetIndex, bool abUseFurnitureInfo) {
  bStarted = true;
  bShouldPickNewProcedure = false;
  bool bkeptOldTarget = true;
  if (auiNextTargetIndex == ~0u) {
    BGSProcedureSandboxExecState_SetUpNextActivity(this);
    if (!(NextTimeToScanWorld - AITimer_fTimer > 0.f) || abInitializingProcedure)
      BGSProcedureSandboxExecState_ScanWorld(this, arActor, arContext.GetQuest(),
                    abInitializingProcedure);
    spPathToFurnitureQueue = new BSActorPathingMessageQueue;
    for (unsigned i = 0; i < PotentialFurnitures.size; ++i) {
      BSPathingRequest *old = PotentialFurnitures[i].path;
      if (old) {
        PotentialFurnitures[i].path = 0;
        if (!_InterlockedDecrement(&old->uiRefCount))
          delete old;
      }
      PotentialFurnitures[i].status = 0;
    }
    auiNextTargetIndex = BGSProcedureSandboxExecState_SelectNextProcedure(this, arActor);
    if (auiNextTargetIndex != ~0u) {
      RefOwner spnewTarget;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(PotentialTargets[auiNextTargetIndex].hTarget, spnewTarget);
      RefOwner spoldTarget;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hCurrentTargetObject, spoldTarget);
      if (spoldTarget.ptr != spnewTarget.ptr) {
        int proc = PotentialTargets[auiNextTargetIndex].eProcedure;
        if (proc != 2 && proc != 4 && proc != 5)
          eState = BGSSandbox::STATE_TESTING_FURNITURE_PATHS;
      }
    }
  }
  if (eState != BGSSandbox::STATE_TESTING_FURNITURE_PATHS) {
    if (auiNextTargetIndex != ~0u) {
      SandBoxTarget &target = PotentialTargets[auiNextTargetIndex];
      int proc = target.eProcedure;
      RefOwner spnewTarget;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(target.hTarget, spnewTarget);
      RefOwner spoldTarget;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hCurrentTargetObject, spoldTarget);
      if (proc != -1 &&
          (proc != eProcedure || spoldTarget.ptr != spnewTarget.ptr) &&
          (proc != 3 || eProcedure != BGSSandbox::PROCEDURE_EAT ||
           (spnewTarget.ptr != spoldTarget.ptr && spoldTarget.ptr)) &&
          (proc != 2 || eProcedure != BGSSandbox::PROCEDURE_EAT_SITTING ||
           (spnewTarget.ptr != spoldTarget.ptr && spnewTarget.ptr))) {
        Actor *actor = arContext.rParams->rProcessingActor;
        AIProcess *pproc = actor->pCurrentProcess;
        Actor_ClearLookAtTarget(actor);
        AIProcess_SetupNewPackage(pproc);
        bkeptOldTarget = false;
        hPrevTargetObject = hCurrentTargetObject;
        unsigned char previousMarker = cCurrentTargetMarker;
        if (spoldTarget.ptr)
          TESObjectREFR_SetMarkerReserved(spoldTarget.ptr, previousMarker, &arActor, false, false);
        BGSProcedureSandboxExecState_SetProcedureAndTarget(this, arContext, target.eProcedure, ObjectRefHandle(target.hTarget));
        for (unsigned i = 0; i < 7; ++i) {
          unsigned char ucoldWeight = ucProcedureWeight[i], next = ucoldWeight + 1;
          ucProcedureWeight[i] = next >= ucoldWeight ? next : 255;
        }
        RefOwner spcurrentTargetObject;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hCurrentTargetObject, spcurrentTargetObject);
        unsigned uitargetMarker;
        TESObjectREFR *currentTarget = spcurrentTargetObject.ptr;
        if (abUseFurnitureInfo) {
          SandboxFurnitureInfo &furniture =
              PotentialFurnitures[PotentialTargets[auiNextTargetIndex].iFurnitureIndex];
          EntryPoint entryData;
          entryData = furniture.entryData;
          uitargetMarker = furniture.marker;
          cCurrentTargetMarker = static_cast<unsigned char>(uitargetMarker);
          pproc = actor->pCurrentProcess;
          if (pproc) {
            AIProcess_SetFurniture(pproc, *actor, ObjectRefHandle(hCurrentTargetObject));
            AIProcess_SetFurnitureMarkerID(pproc, uitargetMarker);
            AIProcess_SetFurnitureIdle(pproc, entryData.pIdle);
            AIProcess_SetFurnitureEntryPosition(pproc, entryData.Position);
            AIProcess_SetFurnitureEntryAngle(pproc, entryData.fRotation);
            AIProcess_SetFurnitureSubgraphID(pproc, entryData.SubGraphID);
            if (entryData.fLeftFootAnimTime == FLT_MAX && entryData.fRightFootAnimTime == FLT_MAX)
              AIProcess_SetFurnitureEntryFootstepDeltaTarget(pproc, -1.f);
            else
              AIProcess_CalculateAndStoreWalkingFurnitureEntryInfo(pproc, entryData.fLeftFootAnimTime, entryData.fRightFootAnimTime);
            if (currentTarget)
              AIProcess_LoadFurnitureSubGraph(pproc, *actor, *currentTarget, true);
          }
        } else {
          if (currentTarget)
            uitargetMarker = TESObjectREFR_SetFirstFreeMarkerReserved(currentTarget, &arActor, false);
          else
            uitargetMarker = ~0u;
          cCurrentTargetMarker = uitargetMarker == ~0u ? 0 : static_cast<unsigned char>(uitargetMarker);
        }
        ucProcedureWeight[eProcedure] = 1;
        if (eProcedure == BGSSandbox::PROCEDURE_EAT) {
          eProcedure = BGSSandbox::PROCEDURE_NONE;
          RefOwner spprev;
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hPrevTargetObject, spprev);
          if (spprev.ptr) {
            ActorHandle user;
            const ActorHandle& markerUser = TESObjectREFR_GetMarkerUser(spprev.ptr, user, previousMarker, false);
            ActorOwner spcurrentUser;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(markerUser, spcurrentUser);
            if (!spcurrentUser.ptr || spcurrentUser.ptr == &arActor) {
              TESObjectREFR_SetMarkerReserved(spprev.ptr, uitargetMarker, &arActor, true, false);
              eProcedure = BGSSandbox::PROCEDURE_EAT;
              ObjectRefHandle& current = hCurrentTargetObject;
              current = hPrevTargetObject;
              cCurrentTargetMarker = previousMarker;
              BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(current, spcurrentTargetObject);
            }
          }
        }
        AIProcess_SetTarget(arActor.pCurrentProcess, &arActor, ObjectRefHandle(hCurrentTargetObject));
        fLastTimeChanged = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
        eState = BGSSandbox::STATE_GETTING_UP;
      }
      if (eProcedure == BGSSandbox::PROCEDURE_NONE)
        bShouldPickNewProcedure = true;
      else if (bkeptOldTarget) {
        fProcedureDuration = AiFormulas_ComputeRandomSandboxSubProcessDuration(fEnergy, eProcedure);
        fLastTimeChanged = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
      }
    } else {
      bShouldPickNewProcedure = true;
      eProcedure = BGSSandbox::PROCEDURE_NONE;
    }
    if (BGSProcedureSandboxExecState_IsActivityActive(this)) {
      bool usingFurniture = hasFurnitureForActivity();
      if (usingFurniture && eProcedure != BGSProcedureSandboxExecState_ProceduresForActivities[eActivity] &&
          !(eProcedure == BGSSandbox::PROCEDURE_EAT && BGSProcedureSandboxExecState_ProceduresForActivities[eActivity] == 3)) {
        clearActivityFurniture();
      }
    }
    if (bReservationWasStolen) {
      bReservationWasStolen = false;
      if (bkeptOldTarget || eProcedure == BGSSandbox::PROCEDURE_NONE) {
        bShouldPickNewProcedure = false;
        BGSProcedureSandboxExecState_SetProcedureAndTarget(this, arContext, BGSSandbox::PROCEDURE_WANDER, invalidTarget());
      }
    }
  }
  return auiNextTargetIndex;
}
