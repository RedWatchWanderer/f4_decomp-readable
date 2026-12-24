// Functions of shared/ai/BGSProcedurePatrol in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1406ec780
namespace ns_BGSProcedurePatrol_ProcessHigh {
class Actor;
class AIProcess;
class TESObjectREFR;
class NiAVObject;
class BGSPackageDataList;
class BGSProcessContext;
class IProcedureTreeExecState;

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFormBase {
public:
  virtual ~TESFormBase();
  virtual void formVf1(); virtual void formVf2(); virtual void formVf3(); virtual void formVf4(); virtual void formVf5();
  virtual void formVf6(); virtual void formVf7(); virtual void formVf8(); virtual void formVf9(); virtual void formVf10();
  virtual void formVf11(); virtual void formVf12(); virtual void formVf13(); virtual void formVf14();
  virtual void formVf15(); virtual void formVf16(); virtual void formVf17(); virtual void formVf18();
  virtual void formVf19(); virtual void formVf20(); virtual void formVf21(); virtual void formVf22();
  virtual void formVf23(); virtual void formVf24(); virtual void formVf25(); virtual void formVf26();
  virtual void formVf27(); virtual void formVf28(); virtual void formVf29(); virtual void formVf30();
  virtual void formVf31(); virtual void formVf32(); virtual void formVf33(); virtual void formVf34();
  virtual void formVf35(); virtual void formVf36(); virtual void formVf37(); virtual void formVf38();
  virtual void formVf39(); virtual void formVf40(); virtual void formVf41(); virtual void formVf42();
  virtual void formVf43(); virtual void formVf44(); virtual void formVf45(); virtual void formVf46();
  virtual void formVf47(); virtual void formVf48(); virtual void formVf49(); virtual void formVf50();
  virtual void formVf51(); virtual void formVf52(); virtual void formVf53(); virtual void formVf54();
  virtual void formVf55(); virtual void formVf56(); virtual void formVf57(); virtual void formVf58();
  virtual void formVf59(); virtual void formVf60(); virtual void formVf61(); virtual void formVf62();
  virtual void formVf63(); virtual void formVf64(); virtual void formVf65(); virtual void formVf66();
  virtual void formVf67(); virtual void formVf68(); virtual void formVf69(); virtual void formVf70();
  virtual void formVf71(); virtual void formVf72(); virtual void formVf73(); virtual void formVf74();
  virtual void formVf75(); virtual void formVf76(); virtual void formVf77(); virtual void formVf78();
  virtual void formVf79(); virtual void formVf80(); virtual void formVf81(); virtual void formVf82();
  virtual void formVf83(); virtual void formVf84(); virtual void formVf85(); virtual void formVf86();
  virtual void formVf87(); virtual void formVf88(); virtual void formVf89(); virtual void formVf90();
  virtual void formVf91(); virtual void formVf92(); virtual void formVf93(); virtual void formVf94();
  virtual void formVf95(); virtual void formVf96(); virtual void formVf97(); virtual void formVf98();
  virtual void formVf99(); virtual void formVf100(); virtual void formVf101(); virtual void formVf102();
  virtual void formVf103(); virtual void formVf104(); virtual void formVf105(); virtual void formVf106();
  virtual void formVf107(); virtual void formVf108(); virtual void formVf109(); virtual void formVf110();
  virtual void formVf111(); virtual void formVf112(); virtual void formVf113(); virtual void formVf114();
  virtual void formVf115(); virtual void formVf116(); virtual void formVf117(); virtual void formVf118();
  virtual void formVf119(); virtual void formVf120(); virtual void formVf121(); virtual void formVf122();
  virtual void formVf123(); virtual void formVf124(); virtual void formVf125(); virtual void formVf126();
  virtual void formVf127(); virtual void formVf128(); virtual void formVf129(); virtual void formVf130();
  virtual void formVf131(); virtual void formVf132(); virtual void formVf133(); virtual void formVf134();
  virtual void formVf135(); virtual void formVf136(); virtual void formVf137(); virtual void formVf138();
  virtual void formVf139();
  virtual NiAVObject *Get3D() const;
  virtual void refrVf141(); virtual void refrVf142(); virtual void refrVf143(); virtual void refrVf144();
  virtual void refrVf145(); virtual void refrVf146(); virtual void refrVf147(); virtual void refrVf148();
  virtual void refrVf149(); virtual void refrVf150(); virtual void refrVf151(); virtual void refrVf152();
  virtual void refrVf153(); virtual void refrVf154(); virtual void refrVf155(); virtual void refrVf156();
  virtual void refrVf157(); virtual void refrVf158(); virtual void refrVf159(); virtual void refrVf160();
  virtual void refrVf161(); virtual void refrVf162(); virtual void refrVf163(); virtual void refrVf164();
  virtual void refrVf165(); virtual void refrVf166(); virtual void refrVf167(); virtual void refrVf168();
  virtual void refrVf169(); virtual void refrVf170(); virtual void refrVf171(); virtual void refrVf172();
  virtual void refrVf173(); virtual void refrVf174(); virtual void refrVf175(); virtual void refrVf176();
  virtual void refrVf177(); virtual void refrVf178(); virtual void refrVf179(); virtual void refrVf180();
  virtual void refrVf181(); virtual void refrVf182(); virtual void refrVf183(); virtual void refrVf184();
  virtual void refrVf185(); virtual void refrVf186(); virtual void refrVf187(); virtual void refrVf188();
  virtual void refrVf189(); virtual void refrVf190(); virtual void refrVf191(); virtual void refrVf192();
  virtual void refrVf193(); virtual void refrVf194(); virtual void refrVf195(); virtual void refrVf196();
  virtual void refrVf197(); virtual void refrVf198(); virtual void refrVf199(); virtual void refrVf200();
  virtual void refrVf201(); virtual void refrVf202(); virtual void refrVf203(); virtual void refrVf204();
  virtual void refrVf205(); virtual void refrVf206(); virtual void refrVf207(); virtual void refrVf208();
  virtual void refrVf209(); virtual void refrVf210(); virtual void refrVf211(); virtual void refrVf212();
  virtual void refrVf213(); virtual void refrVf214(); virtual void refrVf215(); virtual void refrVf216();
  virtual void refrVf217(); virtual void refrVf218(); virtual void refrVf219(); virtual void refrVf220();
  virtual void refrVf221(); virtual void refrVf222(); virtual void refrVf223(); virtual void refrVf224();
  virtual void refrVf225(); virtual void refrVf226(); virtual void refrVf227(); virtual void refrVf228();
  virtual void refrVf229(); virtual void refrVf230(); virtual void refrVf231(); virtual void refrVf232();
  virtual void refrVf233(); virtual void refrVf234(); virtual void refrVf235(); virtual void refrVf236();
  virtual void refrVf237(); virtual void refrVf238(); virtual void refrVf239(); virtual void refrVf240();
  virtual void refrVf241(); virtual void refrVf242(); virtual void refrVf243(); virtual void refrVf244();
  virtual void refrVf245(); virtual void refrVf246(); virtual void refrVf247(); virtual void refrVf248();
  virtual void InitiateGetUpPackage();
  char formState[0x18];
};
class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
  char referenceState[0xf8];
  bool IsSkyMarker() const;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &arPointer) : m_pObject(arPointer.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T &operator*() const { return *m_pObject; }
};
class HandleManager;
template <class T, class Handle> class BSPointerHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  bool operator==(const BSPointerHandle &aRhs) const { return this->iBits == aRhs.iBits; }
  NiPointer<T> get() const {
    NiPointer<T> spPointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spPointer);
    return spPointer;
  }
  BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > getSmartPointer() const {
    return BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> >(*this);
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum SIT_SLEEP_STATE {
  kSitSleep_WaitingForSitAnim = 2,
  kSitSleep_IsSitting = 3,
  kSitSleep_WaitingForSleepAnim = 6,
  kSitSleep_IsSleeping = 7
};
enum FLY_STATE { kFly_None = 0, kFly_Cruising = 2, kFly_Perching = 5 };
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void moveVf1(); virtual void moveVf2(); virtual void moveVf3(); virtual void moveVf4(); virtual void moveVf5();
  virtual void moveVf6(); virtual void moveVf7(); virtual void moveVf8(); virtual void moveVf9(); virtual void moveVf10();
  virtual void moveVf11(); virtual void moveVf12(); virtual void moveVf13(); virtual void moveVf14();
  virtual void moveVf15(); virtual void moveVf16(); virtual void moveVf17(); virtual void moveVf18();
  virtual void moveVf19(); virtual void moveVf20(); virtual void moveVf21(); virtual void moveVf22();
  virtual void moveVf23(); virtual void moveVf24(); virtual void moveVf25(); virtual void moveVf26();
  virtual void moveVf27(); virtual void moveVf28(); virtual void moveVf29(); virtual void moveVf30();
  virtual void moveVf31(); virtual void moveVf32(); virtual void moveVf33(); virtual void moveVf34();
  virtual void moveVf35();
  virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};
class ActorState : public IMovementState {
public:
  unsigned int nMoveMode : 14;
  unsigned int nFlyState : 3;
  unsigned int nLifeState : 4;
  unsigned int nKnockState : 4;
  unsigned int nMeleeAttackState : 3;
  unsigned int stateFlags2;
  FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(nFlyState); }
  bool IsFlying() const { return GetFlyState() != kFly_None && GetFlyState() != kFly_Perching; }
};
class PathingRequest {
public:
  virtual ~PathingRequest();
  long uiRefCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *pOld = pPtr;
    if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
      delete pOld;
  }
  const BSTSmartPointer &operator=(T *apRhs);
  operator T *() const { return pPtr; }
};
class Actor : public TESObjectREFR, public ActorState {
public:
  char actorData[0x1c8];
  AIProcess *pCurrentProcess;
  bool CanMove() const;
  bool CanFly() const;
  void StartFlight(FLY_STATE aeState);
  bool IsInSittingSleepingState(bool abIncludeMount);
  void InitiateLandingPackage(TESObjectREFR *apLandingMarker, bool abAllowSearch, bool abAllowSearchNearDest,
                              bool abUseFlightHeightOffset, bool abProceduralCrashLandC);
};
extern bool Actor_GetCurrentPathingRequest(const Actor *self, BSTSmartPointer<PathingRequest> &aspRetPathingRequest);
extern bool Actor_IsPathing(const Actor *self);
extern bool Actor_IsPathValid(const Actor *self);
extern bool Actor_DoesFly(const Actor *self);

class AIProcess {
public:
  ObjectRefHandle GetCurrentFurniture() const;
  ObjectRefHandle GetOccupiedFurniture() const;
};
class PatrolActorPackageData {
public:
  enum PATROL_STATE { kNone = 0, kTravelToRef = 1, kTravelingToNextRef = 2, kAtRef = 3 };
  void *vtbl;
  PATROL_STATE eState;
  ObjectRefHandle GetCurrentReference();
  bool QHasPatrolPoints() const;
  bool SetNextReferenceForPatrol(bool abRepeatable, bool abWaitForOccupiedPoints);
};
class IPackageData {
public:
  virtual ~IPackageData();
};
class BGSPackageDataBool : public IPackageData {
public:
  bool bInitialized : 1;
  bool bValue : 1;
};
class BGSProcedureSitSleepExecState {
public:
  void Process(BGSProcessContext &arContext);
};
class BGSProcedureTreeExecStateFactory {
public:
  static void DestroySafe(IProcedureTreeExecState *apExecState);
};
class BGSProcedurePatrolExecState {
public:
  char treeState[0x10];
  PatrolActorPackageData *pPatrolData;
  void *pIdleMarkerState;
  BGSProcedureSitSleepExecState *pSitSleepState;
  char travelState[0x20];
  BSTSmartPointer<PathingRequest> spCurrentRequest;
  void *pRequestState;
  void *pBuiltRequests;
  char queueState[0x10];
  void *pBuildQueue;
  bool bComplete;
  bool bAtRef;
  bool bStartFlight;
  bool IsBuildQueueEmpty() const { return pBuildQueue == 0; }

protected:
  friend class BGSProcedurePatrol;
  float GetPatrolPointRadius() const;
};
struct BGSProcessContextData {
  Actor *pActor;
  void *pPackage;
  BGSPackageDataList *pPackageDataList;
  char processState[0x1b];
  bool bProcedureRunning;
};
class BGSProcessContext {
public:
  BGSProcessContextData *pData;
  BGSProcedurePatrolExecState *pExecState;
  BGSPackageDataList &GetPackageDataList() const { return *pData->pPackageDataList; }
  void SetNodeFailed();
};
class BGSAIWorldLocation {
public:
  virtual ~BGSAIWorldLocation();
  char locationState[8];
};
class BGSAIWorldLocationRefRadius : public BGSAIWorldLocation {
public:
  BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR> &arRef, float afRadius, float afZRadius);
  virtual bool IsRefAt(TESObjectREFR *apThatRef) const;
  char refRadiusState[0x10];
};
class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    void *pParams;
  };
  virtual ~BGSProcedureBase();
  virtual void procVf1(); virtual void procVf2(); virtual void procVf3(); virtual void procVf4(); virtual void procVf5();
  virtual void procVf6(); virtual void procVf7(); virtual void procVf8();
  virtual void StartProcedure(BGSProcessContext &arContext) const;
  ParameterArray Params;
};
extern float fAIPatrolHysteresisWidth_uValue_str;
extern IPackageData *BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(BGSProcedureBase::ParameterArray *self, unsigned int aiIndex,
                                   BGSPackageDataList &aPackageDataList);

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
  bool GetParamBool(BGSProcessContext &arContext, unsigned int aiIndex) const {
    BGSPackageDataBool *pParam = static_cast<BGSPackageDataBool *>(
        BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(const_cast<ParameterArray *>(&Params), aiIndex, arContext.GetPackageDataList()));
    if (pParam)
      return pParam->bValue;
    return false;
  }
  void ProcessHigh(BGSProcessContext &arContext) const;
  void AtRef(BGSProcessContext &arContext, bool abRideHorse) const;
  void StartAtRefBehavior(BGSProcessContext &arContext) const;
  void StartTravelToRef(BGSProcessContext &arContext, bool abRideHorse, bool abImperative) const;
  void TravelingToNextRef(BGSProcessContext &arContext, bool abRideHorse) const;
  void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext &arContext, bool abPathRepeatableC) const;
  bool UpdateBuildQueue(BGSProcessContext &arContext, const TESObjectREFR &arCurrentPatrolReferenceC,
                        bool abPathRepeatableC) const;
  bool ShouldPathThroughReference(BGSProcessContext &arContext, const TESObjectREFR &arReferenceC) const;
  bool StartUsingQueuedBuiltPath(BGSProcessContext &arContext, bool abRideHorseC) const;
  void ClearBuildQueueAndRequests(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406ec780
void BGSProcedurePatrol::ProcessHigh(BGSProcessContext &arContext) const {
  Actor *pActor = arContext.pData->pActor;
  BGSProcedurePatrolExecState *pState = arContext.pExecState;
  AIProcess *pProcess = pActor->pCurrentProcess;
  if (!pProcess)
    return;
  if (pActor->DoGetSitSleepState() == 0 && !pActor->CanMove())
    return;
  PatrolActorPackageData *pPatrolData = pState->pPatrolData;
  if (!pPatrolData) {
    arContext.SetNodeFailed();
    return;
  }
  if (pState->bStartFlight) {
    if (pActor->CanFly()) {
      if (pActor->Get3D()) {
        pActor->StartFlight(kFly_Cruising);
        pState->bStartFlight = false;
      }
      return;
    }
    pState->bStartFlight = false;
  }
  bool bRideHorse = GetParamBool(arContext, 4);
  if (pState->bAtRef) {
    AtRef(arContext, bRideHorse);
  } else if (pState->pSitSleepState) {
    if (pPatrolData->GetCurrentReference() == pProcess->GetOccupiedFurniture() &&
        (pActor->DoGetSitSleepState() == kSitSleep_WaitingForSitAnim ||
         pActor->DoGetSitSleepState() == kSitSleep_IsSitting ||
         pActor->DoGetSitSleepState() == kSitSleep_WaitingForSleepAnim ||
         pActor->DoGetSitSleepState() == kSitSleep_IsSleeping)) {
      BGSProcedureTreeExecStateFactory::DestroySafe(reinterpret_cast<IProcedureTreeExecState *>(pState->pSitSleepState));
      pState->pSitSleepState = 0;
      StartAtRefBehavior(arContext);
    } else {
      pState->pSitSleepState->Process(arContext);
      BSTSmartPointer<PathingRequest> spactorCurrentRequest;
      Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
      pState->spCurrentRequest = spactorCurrentRequest.pPtr;
    }
  } else {
    if (pPatrolData->eState == PatrolActorPackageData::kNone) {
      StartProcedure(arContext);
      if (pState->pPatrolData->QHasPatrolPoints())
        pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
    }
    if (pActor->IsInSittingSleepingState(false) &&
        !(pPatrolData->GetCurrentReference() == pProcess->GetCurrentFurniture())) {
      pActor->InitiateGetUpPackage();
    } else if (!(pState->spCurrentRequest && Actor_IsPathing(pActor) && !Actor_IsPathValid(pActor))) {
      if (pPatrolData->eState != PatrolActorPackageData::kTravelToRef) {
        BSTSmartPointer<PathingRequest> spactorCurrentRequest;
        Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
        if (!spactorCurrentRequest || spactorCurrentRequest != pState->spCurrentRequest)
          StartTravelToRef(arContext, GetParamBool(arContext, 4), true);
      }
      if (Actor_DoesFly(pActor)) {
        NiPointer<TESObjectREFR> spref = pPatrolData->GetCurrentReference().get();
        if (spref) {
          if (spref->IsSkyMarker()) {
            if (pActor->GetFlyState() != kFly_Cruising) {
              pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
              pActor->InitiateGetUpPackage();
              return;
            }
          } else {
            if (pActor->IsFlying()) {
              pPatrolData->eState = PatrolActorPackageData::kTravelToRef;
              if (pActor->GetFlyState() == kFly_Cruising)
                pActor->InitiateLandingPackage(spref, false, false, false, false);
              else
                pActor->InitiateGetUpPackage();
              return;
            }
          }
        }
      }
      if (pState->pPatrolData->QHasPatrolPoints()) {
        switch (pPatrolData->eState) {
        case PatrolActorPackageData::kTravelToRef: {
          BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref =
              pPatrolData->GetCurrentReference().getSmartPointer();
          bool bRepeatable = GetParamBool(arContext, 2);
          float fRadiusPadding = fAIPatrolHysteresisWidth_uValue_str;
          BGSAIWorldLocationRefRadius tempDest(spref, pState->GetPatrolPointRadius() + fRadiusPadding, 180.0f);
          bool bTravel = true;
          if (spref && tempDest.IsRefAt(pActor)) {
            if (!pState->pBuildQueue) {
              CreateQueueAndBuildPathToNextAndPathToFuture(arContext, bRepeatable);
              bTravel = pState->IsBuildQueueEmpty();
            } else if (UpdateBuildQueue(arContext, *spref, bRepeatable) && !pState->pBuiltRequests) {
              bTravel = false;
            }
            if (bTravel && !pState->pBuiltRequests && ShouldPathThroughReference(arContext, *spref)) {
              pState->pPatrolData->SetNextReferenceForPatrol(bRepeatable, true);
              BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                  pPatrolData->GetCurrentReference(), spref);
            }
          }
          if (bTravel) {
            if (pState->pBuiltRequests) {
              StartUsingQueuedBuiltPath(arContext, bRideHorse);
              ClearBuildQueueAndRequests(arContext);
              if (pState->pPatrolData->SetNextReferenceForPatrol(bRepeatable, false))
                CreateQueueAndBuildPathToNextAndPathToFuture(arContext, bRepeatable);
            } else {
              StartTravelToRef(arContext, bRideHorse, false);
            }
          }
          break;
        }
        case PatrolActorPackageData::kTravelingToNextRef:
          TravelingToNextRef(arContext, bRideHorse);
          break;
        case PatrolActorPackageData::kAtRef:
          AtRef(arContext, bRideHorse);
          break;
        }
      }
    }
  }
  if (!pState->bComplete)
    arContext.pData->bProcedureRunning = true;
}
}   // namespace ns_BGSProcedurePatrol_ProcessHigh

// @f4 0x1406ed110
namespace ns_BGSProcedurePatrol_StartAtRefBehavior {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown6ED110SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown6ED110SinkArray sinks;
    Unknown6ED110SinkArray pendingRegisters;
    Unknown6ED110SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// A form with bounds.  src: PC_PDB_2019 TESBoundObject
class TESBoundObject : public TESForm {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: f4decomp_symbols.json (AIProcess::SetIdleTimer)
    void SetIdleTimer(float afTime);
};

// A character; form type 0x41.  src: PC_PDB_2019 (Actor layout)
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::ClearLookAtTarget)
    void ClearLookAtTarget();

    // The bases and fields from 0x110 to 0x300 are not used here.
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* pCurrentProcess;
};

// The per-actor data of a running package.  src: PC_PDB_2019 ActorPackageData
class ActorPackageData {
public:
    virtual ~ActorPackageData();
};

// The per-actor data of a patrol package.  src: PC_PDB_2019 PatrolActorPackageData
class PatrolActorPackageData : public ActorPackageData {
public:
    // src: PC_PDB_2019 PatrolActorPackageData::PATROL_STATE
    enum PATROL_STATE {
    };

    // src: f4decomp_symbols.json (PatrolActorPackageData::GetCurrentReference)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentReference();

    PATROL_STATE eState;
    float fCurrentTimeAtReference;
};

class TESQuest;
class BGSPackageDataList;
class ActorPackage;
class IVisitProcedures;

// src: PC_PDB_2019 BGSProcessParams
struct BGSProcessParams {
    Actor& rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList& PackageData;
    ActorPackage& rActorPackage;
    IVisitProcedures& rVisitor;
};

// The state a procedure keeps while it runs.  src: PC_PDB_2019 IProcedureTreeExecState
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// src: PC_PDB_2019 BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>
template <class T, class Base>
class BGSTypedItem : public Base {
};

// The state of a running patrol.  src: PC_PDB_2019 BGSProcedurePatrolExecState
class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    float fStandardPatrolPointRadius;
    PatrolActorPackageData* pPatrolData;
};

// src: PC_PDB_2019 BGSProcessContext
class BGSProcessContext {
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// A patrol procedure.  src: PC_PDB_2019 BGSProcedurePatrol
class BGSProcedurePatrol {
protected:
    void StartAtRefBehavior(BGSProcessContext& arContext) const;
};

// Starts waiting at the current patrol point; the idle timer is cleared unless the point is a form of type 0x31.
// src: PC_PDB_2019 0x1406ed110
void BGSProcedurePatrol::StartAtRefBehavior(BGSProcessContext& arContext) const
{
    Actor& rActor = arContext.rParams.rProcessingActor;
    BGSProcedurePatrolExecState& rExecState = static_cast<BGSProcedurePatrolExecState&>(arContext.rExecState);
    AIProcess* pProcess = rActor.pCurrentProcess;
    if (pProcess) {
        rExecState.pPatrolData->fCurrentTimeAtReference = 0.0f;
        rExecState.pPatrolData->eState = static_cast<PatrolActorPackageData::PATROL_STATE>(3);
        rActor.ClearLookAtTarget();
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = rExecState.pPatrolData->GetCurrentReference();
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
        if (!spref || spref->data.pObjectReference->formType != 0x31) {
            pProcess->SetIdleTimer(0.0f);
        }
    }
}
}   // namespace ns_BGSProcedurePatrol_StartAtRefBehavior

// @f4 0x1406ed1d0
namespace ns_BGSProcedurePatrol_TravelingToNextRef {
class Actor;
class AIProcess;
class BGSPackageDataList;
class BGSProcedurePatrol;
class IProcedureTreeExecState;
class PatrolPathQueue;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

class TESBoundObject {};

class TESFurniture : public TESBoundObject {
public:
    bool CanSleepOn();
};

class TESObjectREFR {
public:
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    bool IsFurniture() const;

    unsigned char referenceBases[0x20];
    BSHandleRefObject handleRefObject;
    unsigned char referenceData[0xb0];
    TESBoundObject* baseObject;
};

class Actor : public TESObjectREFR {
public:
    unsigned char actorData[0x218];
    AIProcess* currentProcess;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRefCount() == 0)
            delete object;
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T>
class NiPointer {
public:
    template <class Handle>
    explicit NiPointer(const Handle& handle);
    ~NiPointer() {
        if (ptr)
            ptr->handleRefObject.DecRefCount();
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned int INDEX_BITS, unsigned int GENERATION_BITS>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class UntypedHandle>
class BSPointerHandle {
    UntypedHandle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>&, NiPointer<T>&);
};

template <class T>
template <class Handle>
NiPointer<T>::NiPointer(const Handle& handle) : ptr(nullptr) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}

class PatrolActorPackageData {
public:
    ObjectRefHandle GetCurrentReference();
    bool SetNextReferenceForPatrol(bool repeatPatrol, bool skipQueuedPath);
};

class BGSAIWorldLocation {
public:
    virtual ~BGSAIWorldLocation();
    virtual bool IsRefAt(TESObjectREFR*) const;
};

class BGSAIWorldLocationRefRadius : public BGSAIWorldLocation {
public:
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>&, float radius, float height);
    bool IsRefAt(TESObjectREFR*) const override;

private:
    ObjectRefHandle reference;
    float radius;
    float height;
    float angleTolerance;
    bool checkHeading;
};

class IAITarget {
public:
    virtual ~IAITarget();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class BGSPackageDataBool : public IPackageData {
public:
    unsigned char valueFlags;
};

enum PACK_TARG_TYPE { PACK_TARG_REFERENCE };

class PackageTarget {
public:
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);
};

class BGSPackageDataRef : public IAITarget, public IPackageData {
public:
    void* worldLocation;
    PackageTarget* target;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState {
public:
    void InitSit(IAITarget*);
    void InitSleep(IAITarget*);
};

class BGSProcedurePatrolExecState {
    friend class BGSProcedurePatrol;

public:
    virtual ~BGSProcedurePatrolExecState();

protected:
    float GetPatrolPointRadius() const;

private:
    float patrolPointRadius;
    PatrolActorPackageData* patrolData;
    IProcedureTreeExecState* travelState;
    BGSProcedureSitSleepExecState* furnitureState;
    BGSPackageDataRef furnitureTarget;
    BSTSmartPointer<BSPathingRequest> travelRequest;
    BSTSmartPointer<BSPathingRequest> queuedRequest;
    PatrolPathQueue* builtPathQueue;
    unsigned char otherPathingState[0x18];
    bool pathingActive;
    bool atReference;
};

struct BGSProcessContextData {
    Actor* actor;
    void* actorPackage;
    const BGSPackageDataList* packageDataList;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();

    BGSProcessContextData* data;
    BGSProcedurePatrolExecState* execState;
};

class BSFixedString {
public:
    const char* text;
};

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create();
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int&, uint64_t, unsigned int);
}

template <class K, class Creator, unsigned int Capacity, template <class> class Singleton>
class BSTFactoryManager {
public:
    struct Entry {
        K key;
        Creator* creator;
        Entry* next;
    };

    Entry* FindEntry(const K& key, unsigned int hash) const {
        if (entries) {
            Entry* entry = entries + ((entryCount - 1) & hash);
            if (entry && entry->next) {
                const char* name = key.text;
                do {
                    if (entry->key.text == name)
                        break;
                    entry = entry->next;
                    if (entry && entry == endEntry)
                        return nullptr;
                } while (entry);
                return entry;
            }
        }
        return nullptr;
    }

private:
    unsigned char tableData[0xc];
    unsigned int entryCount;
    unsigned char freeEntryData[8];
    Entry* endEntry;
    Entry inlineEntries[Capacity];
    Entry* entries;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit>
    ProcedureExecStateFactory;
extern const BSFixedString BGSTypedItem_TypeName_23;
extern const float fAIPatrolHysteresisWidth_uValue_str;
extern const float real_43340000;

void* PackageDataArray_GetAt(void*, unsigned int, void*);

struct PackageDataArray {
    uint64_t* entries;
    unsigned char arrayData[0x10];
    bool usePointers;

    bool GetRepeatPatrol(const BGSPackageDataList* dataList) {
        const BGSPackageDataBool* repeat = static_cast<const BGSPackageDataBool*>(
            PackageDataArray_GetAt(this, 2, const_cast<BGSPackageDataList*>(dataList)));
        return repeat ? (repeat->valueFlags & 2) != 0 : false;
    }
};

bool Actor_GetCurrentPathingRequest(const Actor*, BSTSmartPointer<BSPathingRequest>&); // GetCurrentPathingRequest
bool Actor_DidPathingFail(const Actor*); // DidPathingFail
bool Actor_IsPathingComplete(const Actor*); // IsPathingComplete
void SetDesiredMoveModeAndPathingSpeed_Actor_AIProcess_PathingRequest_float_float(Actor*, AIProcess*, BSPathingRequest*, float distanceSq, float arrivalRadius); // UpdateMovementMode

class BGSProcedurePatrol {
public:
    virtual ~BGSProcedurePatrol();

protected:
    void TravelingToNextRef(BGSProcessContext&, bool) const;
    void StartTravelToRef(BGSProcessContext&, bool, bool) const;
    void StartAtRefBehavior(BGSProcessContext&) const;
    bool UpdateBuildQueue(BGSProcessContext&, const TESObjectREFR&, bool) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext&, bool) const;
    void ClearBuildQueueAndRequests(BGSProcessContext&) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext&, bool) const;

private:
    mutable PackageDataArray packageData;
};

// src: reasoned name from the patrol procedure and its travel-phase callees
void BGSProcedurePatrol::TravelingToNextRef(BGSProcessContext& context, bool allowPathing) const {
    BGSProcedurePatrolExecState& state = *context.execState;
    Actor* actor = context.data->actor;
    BSTSmartPointer<BSPathingRequest> currentRequest;
    Actor_GetCurrentPathingRequest(actor, currentRequest);
    if (state.travelRequest.get() == currentRequest.get() && Actor_DidPathingFail(actor)) {
        StartTravelToRef(context, allowPathing, false);
    } else if (AIProcess* process = actor->currentProcess) {
        NiPointer<TESObjectREFR> reference(state.patrolData->GetCurrentReference());

        if (TESObjectREFR* patrolPoint = reference.get()) {
            const float radius = state.GetPatrolPointRadius();
            const float distanceSq = actor->GetDistanceSqFromReference(patrolPoint, false, false, true);
            SetDesiredMoveModeAndPathingSpeed_Actor_AIProcess_PathingRequest_float_float(actor, process, nullptr, distanceSq, radius);
            if (reference.get() && reference.get()->IsFurniture() && !state.furnitureState) {
                TESFurniture* furniture = static_cast<TESFurniture*>(reference.get()->baseObject);
                ProcedureExecStateFactory& factory = BSTSingletonImplicit<ProcedureExecStateFactory>::QInstance();
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(BGSTypedItem_TypeName_23.text), 0);
                ProcedureExecStateFactory::Entry* entry = factory.FindEntry(BGSTypedItem_TypeName_23, hash);
                IBSTCreator<IProcedureTreeExecState>* creator = entry ? entry->creator : nullptr;
                BGSProcedureSitSleepExecState* furnitureState =
                    creator ? static_cast<BGSProcedureSitSleepExecState*>(creator->Create()) : nullptr;
                PackageTarget* target = state.furnitureTarget.target;
                state.furnitureState = furnitureState;
                target->SetTargType(PACK_TARG_REFERENCE);
                target->SetTargReference(reference.get());
                if (furniture->CanSleepOn())
                    state.furnitureState->InitSleep(&state.furnitureTarget);
                else
                    state.furnitureState->InitSit(&state.furnitureTarget);
            }
        }

        if (!state.furnitureState) {
            if (reference.get() && state.pathingActive) {
                PackageDataArray& patrolParameters = packageData;
                const bool repeatPatrol = patrolParameters.GetRepeatPatrol(context.data->packageDataList);
                const bool clearQueue = !UpdateBuildQueue(context, *reference.get(), repeatPatrol);
                bool startedTravel = false;
                const bool pathingComplete = Actor_IsPathingComplete(actor);

                if (pathingComplete) {
                    if (state.builtPathQueue && state.patrolData->SetNextReferenceForPatrol(repeatPatrol, false)) {
                        StartUsingQueuedBuiltPath(context, allowPathing);
                        startedTravel = true;
                        goto rebuildQueue;
                    }
                    if (!state.builtPathQueue)
                        goto advancePatrol;
                } else {
                    bool atReference;
                    {
                        const float arrivalPadding = fAIPatrolHysteresisWidth_uValue_str;
                        const float radius = state.GetPatrolPointRadius() + arrivalPadding;
                        BGSAIWorldLocationRefRadius location(reference, radius, real_43340000);
                        atReference = location.IsRefAt(actor);
                    }
                    if (!atReference)
                        goto finishPatrol;
                }

                if (!state.queuedRequest.get()) {
                advancePatrol:
                    const bool repeat = patrolParameters.GetRepeatPatrol(context.data->packageDataList);
                    if (state.patrolData->SetNextReferenceForPatrol(repeat, true)) {
                        StartTravelToRef(context, allowPathing, false);
                        startedTravel = true;
                        goto rebuildQueue;
                    } else if (pathingComplete) {
                        state.atReference = true;
                        context.SetNodeSucceeded();
                        goto rebuildQueue;
                    }
                }

            finishPatrol:
                if (clearQueue) {
                rebuildQueue:
                    ClearBuildQueueAndRequests(context);
                    if (startedTravel)
                        CreateQueueAndBuildPathToNextAndPathToFuture(context, repeatPatrol);
                }
            } else if (Actor_IsPathingComplete(actor)) {
                StartAtRefBehavior(context);
            }
        }
    }
}
}   // namespace ns_BGSProcedurePatrol_TravelingToNextRef

// @f4 0x1406ed620
namespace ns_BGSProcedurePatrol_AtRef {
// src: PC_PDB_2019 0x1406ed620

class TESObjectREFR;
class BGSPackageDataList;
class AIProcess;
class HandleManager;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    const char* pData;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspPointer);
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x12];
    uint8_t cFormType;
    char pad1b[0x5];
};

class TESBoundObject : public TESForm {};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xE0 - 0x30];
    TESBoundObject* pObjectReference;
    char pade8[0x110 - 0xE8];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char pad08[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual void Vf38();
    virtual void Vf40();
    virtual void Vf48();
    virtual void Vf50();
    virtual void Vf58();
    virtual void Vf60();
    virtual void Vf68();
    virtual void Vf70();
    virtual void Vf78();
    virtual void Vf80();
    virtual void Vf88();
    virtual void Vf90();
    virtual void Vf98();
    virtual void VfA0();
    virtual void VfA8();
    virtual void VfB0();
    virtual void VfB8();
    virtual void VfC0();
    virtual void VfC8();
    virtual void VfD0();
    virtual void VfD8();
    virtual void VfE0();
    virtual void VfE8();
    virtual void VfF0();
    virtual void VfF8();
    virtual void Vf100();
    virtual void Vf108();
    virtual void Vf110();
    virtual void Vf118();
    virtual int GetFurnitureState() const; // +0x120
    uint32_t uiStateFlags;
    uint32_t pad0c;
    unsigned int GetSitSleepState() const { return (uiStateFlags >> 14) & 7; }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool IsCloseTo(const BSPathingLocation& arOther, float afDistance) const;
    char pad00[0x2A];
    uint8_t ucFlags;
    char pad2b[0x5];
};

class PathingRequest
{
public:
    virtual ~PathingRequest();
    long uiRefCount;
    char pad0c[0x58 - 0xC];
    BSPathingLocation kGoal;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
    const BSTSmartPointer& operator=(T* apPtr);
    void Reset()
    {
        T* p = pPtr;
        if (p) {
            pPtr = 0;
            if (_InterlockedDecrement(&p->uiRefCount) == 0) {
                delete p;
            }
        }
    }
    T* get() const { return pPtr; }
    T* pPtr;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
};

class BGSProcessParams
{
public:
    Actor* pActor;
    void* pad08;
    BGSPackageDataList* pDataList;
    void* pCleanUp;
    void* pad20;
    float fTimeDelta;
};

class PatrolActorPackageData
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentReference();
    bool SetNextReferenceForPatrol(bool abLoop, bool abReverse);
    char pad00[0xC];
    float fTimeAtPoint;
};

struct ProcedureCleanUpContext
{
    Actor* pActor;
    void* pCleanUp;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(ProcedureCleanUpContext& arContext);
};

class BGSProcessContext;

class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void Init(BSPointerHandle<TESObjectREFR> ahMarker, bool abFlag);
    void Process(BGSProcessContext& arContext);
};

class BGSProcedurePatrolExecState : public IProcedureTreeExecState
{
    friend class BGSProcedurePatrol;
protected:
    float GetPatrolPointRadius() const;
public:
    char pad08[0x8];
    PatrolActorPackageData* pPatrolData;              // +10
    BGSProcedureUseIdleMarkerExecState* pIdleState;   // +18
    char pad20[0x48 - 0x20];
    BSTSmartPointer<PathingRequest> spPathRequest;    // +48
    char pad50[0x8];
    void* pQueuedPath;                                // +58
    char pad60[0x70 - 0x60];
    void* pPendingRequest;                            // +70
    char pad78;
    bool bAtPatrolPoint;                              // +79
};

class BGSProcessContext
{
public:
    BGSPackageDataList* GetDataList() const { return rParams.pDataList; }
    BGSProcessParams& rParams;
    BGSProcedurePatrolExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key kKey;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xC];
    unsigned int uiCapacity;    // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;           // +18
    char pad20[0x1820 - 0x20];
    Entry* pEntries;            // +1820
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactory;

class BGSProcedureTreeExecStateFactory
{
public:
    static void DestroySafe(IProcedureTreeExecState* apState);
};

struct BGSPackageDataBool
{
    void* vtable;
    uint8_t bFlag0 : 1;
    uint8_t bLoop : 1;
};

// BGSProcedureBase::ParameterArray::GetParam
BGSPackageDataBool* BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(void* apArray, uint32_t auiIndex, BGSPackageDataList* apList);
// BGSProcessContext::SetNodeSucceeded
void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* apContext);
// Actor::GetCurrentPathingSolution
void Actor_GetCurrentPathingRequest(Actor* apActor, BSTSmartPointer<PathingRequest>& arspRequest);
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetOccupiedFurniture();  // GetOccupiedFurniture
    void SetPickNewIdle(bool abPick);
};

extern "C" Pathing* BSTSingletonSDMBase_pinstanceS_3;
extern "C" float fAIPatrolHysteresisWidth_uValue_str;
extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_33;

class BGSProcedurePatrol
{
protected:
    void AtRef(BGSProcessContext& arContext, bool abRideHorse) const;
    void StartTravelToRef(BGSProcessContext& arContext, bool abRideHorse, bool abFlag) const;
    void StartAtRefBehavior(BGSProcessContext& arContext) const;
    bool UpdateBuildQueue(BGSProcessContext& arContext, const TESObjectREFR& arRef, bool abLoop) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext& arContext, bool abRideHorse) const;
    void ClearBuildQueueAndRequests(BGSProcessContext& arContext) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abRideHorse) const;
    float GetWaitTimeForPatrolPoint(const BGSPackageDataList& arList, const TESObjectREFR* apRef) const;
    __forceinline bool GetLoop(BGSProcessContext& arContext) const
    {
        BGSPackageDataBool* pLoop = BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2((void*)ParamArray, 2, arContext.GetDataList());
        if (pLoop) {
            return pLoop->bLoop;
        }
        return false;
    }
    void* vtable;
    char ParamArray[0x30];
};

void BGSProcedurePatrol::AtRef(BGSProcessContext& arContext, bool abRideHorse) const
{
    Actor* pActor = arContext.rParams.pActor;
    BGSProcedurePatrolExecState& rExecState = arContext.rExecState;
    AIProcess* pProcess = pActor->pCurrentProcess;
    if (!pProcess) {
        return;
    }
    BSPointerHandle<TESObjectREFR> href = rExecState.pPatrolData->GetCurrentReference();
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
    if (!spref) {
        if (rExecState.pPatrolData->SetNextReferenceForPatrol(GetLoop(arContext), false)) {
            StartTravelToRef(arContext, abRideHorse, false);
        } else {
            rExecState.bAtPatrolPoint = true;
            BGSProcessContext_SetNodeSucceeded(&arContext);
        }
        return;
    }

    BSTSmartPointer<PathingRequest> spactorCurrentRequest;
    Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest);
    if (spactorCurrentRequest.get() != rExecState.spPathRequest.get()) {
        rExecState.spPathRequest.Reset();
    }

    bool bAtRef = false;
    if (rExecState.spPathRequest.get()) {
        ActorState& rState = *pActor;
        unsigned int uiState = rState.GetSitSleepState();
        if (uiState == 0 || uiState == 5) {
            if (rState.GetFurnitureState() && rExecState.pPatrolData->GetCurrentReference() == pProcess->GetOccupiedFurniture()) {
                bAtRef = true;
            } else {
                const BSPathingLocation& rGoal = rExecState.spPathRequest.get()->kGoal;
                if (!((rGoal.ucFlags & 2) > 0)) {
                    BSPathingLocation refLoc = BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(spref);
                    float fPad = fAIPatrolHysteresisWidth_uValue_str;
                    bAtRef = rGoal.IsCloseTo(refLoc, rExecState.GetPatrolPointRadius() + fPad);
                }
            }
        }
    }

    if (bAtRef) {
        float fWaitTime = GetWaitTimeForPatrolPoint(*arContext.GetDataList(), spref);
        if (fWaitTime > 0.0f || rExecState.bAtPatrolPoint) {
            if (spref->pObjectReference->cFormType == 0x31) {
                if (!rExecState.pIdleState) {
                    IProcedureTreeExecState* pNew = 0;
                    const ExecStateFactory::Entry* pEntry = BSTSingletonImplicit<ExecStateFactory>::QInstance().Find(BGSProcedureTyped_ProcedureTypeName_33);
                    if (pEntry) {
                        const IBSTCreator<IProcedureTreeExecState>* pCreator = pEntry->pValue;
                        if (pCreator) {
                            pNew = pCreator->Create();
                        }
                    }
                    rExecState.pIdleState = static_cast<BGSProcedureUseIdleMarkerExecState*>(pNew);
                    rExecState.pIdleState->Init(href, false);
                }
                rExecState.pIdleState->Process(arContext);
                pProcess->SetPickNewIdle(false);
                BSTSmartPointer<PathingRequest> spactorCurrentRequest2;
                Actor_GetCurrentPathingRequest(pActor, spactorCurrentRequest2);
                rExecState.spPathRequest = spactorCurrentRequest2.get();
            }
            if (rExecState.bAtPatrolPoint) {
                BGSProcessContext_SetNodeSucceeded(&arContext);
                return;
            }
        }

        bool bClear = !UpdateBuildQueue(arContext, *spref, GetLoop(arContext));
        bool bCreate = !(rExecState.pPatrolData->fTimeAtPoint > 0.0f);
        rExecState.pPatrolData->fTimeAtPoint += arContext.rParams.fTimeDelta;
        if (!(fWaitTime > rExecState.pPatrolData->fTimeAtPoint) && !rExecState.pPendingRequest) {
            if (rExecState.pPatrolData->SetNextReferenceForPatrol(GetLoop(arContext), false)) {
                if (rExecState.pIdleState) {
                    ProcedureCleanUpContext cleanUpContext = { arContext.rParams.pActor, arContext.rParams.pCleanUp };
                    rExecState.pIdleState->CleanUp(cleanUpContext);
                    BGSProcedureTreeExecStateFactory::DestroySafe(rExecState.pIdleState);
                    rExecState.pIdleState = 0;
                }
                BSPointerHandle<TESObjectREFR> hnewRef = rExecState.pPatrolData->GetCurrentReference();
                if (href == hnewRef) {
                    StartAtRefBehavior(arContext);
                    rExecState.bAtPatrolPoint = true;
                } else if (rExecState.pQueuedPath) {
                    StartUsingQueuedBuiltPath(arContext, abRideHorse);
                    bCreate = true;
                } else {
                    StartTravelToRef(arContext, abRideHorse, false);
                }
            } else {
                rExecState.bAtPatrolPoint = true;
                BGSProcessContext_SetNodeSucceeded(&arContext);
            }
        }
        if (bCreate || bClear) {
            ClearBuildQueueAndRequests(arContext);
            if (bCreate) {
                CreateQueueAndBuildPathToNextAndPathToFuture(arContext, abRideHorse);
            }
        }
    } else {
        rExecState.bAtPatrolPoint = false;
        StartTravelToRef(arContext, abRideHorse, false);
    }
}
}   // namespace ns_BGSProcedurePatrol_AtRef

// @f4 0x1406eedf0
namespace ns_BGSProcedurePatrol_StartUsingQueuedBuiltPath {
class HandleManager;

// Reference-counted base of the game's objects.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

// Reference count whose low ten bits count the strong references.
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

// Base of the objects held by BSTSmartPointer.
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    static void Release(T* apObject) {
        if (apObject && apObject->DecRefCount() == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject) {
        if (pObject) {
            RefManager<T>::Acquire(pObject);
        }
    }
    template <class U>
    BSTSmartPointer(U* const& apObject) : pObject(apObject) {
        if (apObject) {
            RefManager<U>::Acquire(apObject);
        }
    }
    BSTSmartPointer(BSTSmartPointer&& arPointer) : pObject(arPointer.pObject) { arPointer.pObject = nullptr; }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }
    BSTSmartPointer& operator=(BSTSmartPointer&& arPointer) {
        if (pObject != arPointer.pObject) {
            T* old = pObject;
            pObject = arPointer.pObject;
            arPointer.pObject = old;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

class BSPathingRequest : public BSIntrusiveRefCounted {};

class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abUseBound, bool abSkipDisabled) const;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

// Smart pointer that holds a reference on its object.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

class Actor;

class AIProcess {
public:
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget);
};

class BSPathingSolution : public BSIntrusiveRefCounted {};
class PathingRequest : public BSPathingRequest {};

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementSetGoal : public IMovementInterface {
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& aspRequest);
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution>& aspSolution, const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unk01();
    virtual void Unk02();
    virtual IMovementInterface* QueryInterface(const BSFixedString& arName);
};

enum FLY_STATE {
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5,
    FLY_STATE_ACTION = 6
};

class ActorState {
public:
    virtual ~ActorState();

    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(flyState); }
    bool IsFlying() const { return GetFlyState() != FLY_STATE_NONE && GetFlyState() != FLY_STATE_PERCHING; }

    uint32_t moveMode : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t knockState : 4;
    uint32_t meleeAttackState : 3;
    uint32_t talkingToPlayer : 1;
    uint32_t forceRun : 1;
    uint32_t forceSneak : 1;
    uint32_t headTracking : 1;
    uint32_t stateFlags2;
};

class TESObjectREFRBody : public TESObjectREFR {
public:
    uint8_t pad30[0xF8];
};

class Actor : public TESObjectREFRBody, public ActorState {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    uint8_t pad138[0x1C8];
    AIProcess* currentProcess;
};

class PatrolActorPackageData {
public:
    BSPointerHandle<TESObjectREFR> GetCurrentReference();

    uint8_t pad00[0x8];
    uint32_t iState;
};

class IProcedureTreeExecState;

struct ProcedureExecArgs {
    Actor* pActor;
    void* pPackage;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void Exit(const ProcedureExecArgs& arArgs);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual const BSFixedString& GetName() const;
};

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create() const;
    virtual void Destroy(T* apObject) const;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class Key, class Creator, int SIZE, template <class> class Singleton>
class BSTFactoryManager {
public:
    const Creator* GetFactory(const Key& arKey);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactoryManager;

void SetDesiredMoveModeAndPathingSpeed_Actor_AIProcess_PathingRequest_float_float(Actor* apActor, AIProcess* apProcess, PathingRequest* apRequest, float afDistanceSq, float afRadius);

extern const BSFixedString IMovementSetGoal_TypeString;

class BGSProcedurePatrol;

class BGSProcedurePatrolExecState {
    friend class BGSProcedurePatrol;

protected:
    float GetPatrolPointRadius() const;

public:

    uint8_t pad00[0x10];
    PatrolActorPackageData* pPackageData;
    IProcedureTreeExecState* pSubState;
    uint8_t pad20[0x28];
    BSTSmartPointer<PathingRequest> spRequest;
    BSTSmartPointer<PathingRequest> spQueuedRequest;
    BSTSmartPointer<BSPathingSolution> spQueuedSolution;
    uint8_t pad60[0x18];
    bool bPathThroughReference;
};

struct ProcedureContextData {
    Actor* pActor;
    uint8_t pad08[0x10];
    void* pPackage;
};

class BGSProcessContext {
public:
    ProcedureContextData* pData;
    BGSProcedurePatrolExecState* pExecState;
};

class BGSProcedureBase {
public:
    static bool MountOrDismountHorse(BGSProcessContext& arContext, bool abAllowMount);
};

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
    bool ShouldPathThroughReference(BGSProcessContext& arContext, const TESObjectREFR& arRef) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abAllowMount) const;
};

// src: PC_PDB_2019 0x1406eedf0
bool BGSProcedurePatrol::StartUsingQueuedBuiltPath(BGSProcessContext& arContext, bool abAllowMount) const {
    Actor* actor = arContext.pData->pActor;
    BGSProcedurePatrolExecState* state = arContext.pExecState;
    AIProcess* process = actor->currentProcess;
    if (state->pSubState) {
        ProcedureExecArgs args = {actor, arContext.pData->pPackage};
        state->pSubState->Exit(args);
        IProcedureTreeExecState* subState = state->pSubState;
        if (subState) {
            const IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ExecStateFactoryManager>::QInstance().GetFactory(subState->GetName());
            if (creator) {
                creator->Destroy(subState);
            }
        }
        state->pSubState = nullptr;
    }
    bool waiting;
    if (MountOrDismountHorse(arContext, abAllowMount) || (actor->IsFlying() && actor->GetFlyState() != FLY_STATE_CRUISING)) {
        waiting = true;
    } else {
        waiting = false;
        IMovementSetGoal* setGoal = static_cast<IMovementSetGoal*>(actor->QMovementControllerNPC()->QueryInterface(IMovementSetGoal_TypeString));
        if (setGoal) {
            setGoal->SetPath(state->spQueuedSolution, state->spQueuedRequest.get());
        }
        {
            BSTSmartPointer<PathingRequest> oldRequest(static_cast<BSTSmartPointer<PathingRequest>&&>(state->spQueuedRequest));
            state->spQueuedRequest = static_cast<BSTSmartPointer<PathingRequest>&&>(state->spRequest);
            state->spRequest = static_cast<BSTSmartPointer<PathingRequest>&&>(oldRequest);
        }
        BSPointerHandle<TESObjectREFR> target = state->pPackageData->GetCurrentReference();
        NiPointer<TESObjectREFR> targetRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(target, targetRef);
        if (targetRef) {
            state->bPathThroughReference = ShouldPathThroughReference(arContext, *targetRef);
        }
        if (process) {
            process->SetTarget(actor, target);
            PathingRequest* path = state->bPathThroughReference ? state->spRequest.get() : nullptr;
            SetDesiredMoveModeAndPathingSpeed_Actor_AIProcess_PathingRequest_float_float(actor, process, path, actor->GetDistanceSqFromReference(targetRef, false, false, true),
                          state->GetPatrolPointRadius());
        }
        state->pPackageData->iState = 2;
    }
    return !waiting;
}
}   // namespace ns_BGSProcedurePatrol_StartUsingQueuedBuiltPath

// @f4 0x1406efd40
namespace ns_BGSProcedurePatrol_ProcessStaticPath {
// src: PC_PDB_2019 (declaration, local names)

class TESObjectREFR;
class TESWorldSpace;
class Actor;
class ActorMover;
class TESPackage;

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& arItem);
    T* QData() const { return (T*)this->data; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            T* pItems = this->QData();
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            BSScrapArrayAllocator::Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            T::Release(p);
    }
    const BSTSmartPointer& operator=(T* apObject);
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSPathingRequest
{
public:
    virtual void DeleteThis(uint32_t auiFlags);
    static void Release(BSPathingRequest* p)
    {
        if (_InterlockedDecrement(&p->iRefCount) == 0)
            p->DeleteThis(1);
    }

    volatile long iRefCount;
};

class PathingRequest : public BSPathingRequest
{
};

class BSPathingSolution
{
public:
    ~BSPathingSolution();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    static void Release(BSPathingSolution* p)
    {
        if (_InterlockedDecrement(&p->iRefCount) == 0)
        {
            p->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    volatile long iRefCount;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();

    char pad00[0x30];
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

class BSPathing
{
public:
    bool MakeSimplePathFromPoints(const BSScrapArray<BSPathingLocation>& arPoints, BSTSmartPointer<BSPathingSolution>& arPath) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_3;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t DecRefCount()
    {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }

    volatile long iRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <int A, int B> class BSUntypedPointerHandle { public: uint32_t iHandle; };

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H kHandle;
};

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arPointer);
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x40];
    uint8_t cCellFlags;
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();
    uint32_t DecRefCount() { return kHandleRef.DecRefCount(); }
    TESObjectCELL* GetInteriorCell() const
    {
        TESObjectCELL* pCell = parentCell;
        if (pCell && !pCell->IsInterior())
            pCell = 0;
        return pCell;
    }

    char pad00[0x20];
    BSHandleRefObject kHandleRef;
    char pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
};

class AIProcess
{
public:
    void SetActorsAnimation(Actor* apActor, int aiAnim, bool abForce);
};

class Actor : public TESObjectREFR
{
public:
    ActorMover* GetCurrentActorMover() const;
    void GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest>& arRequest) const;
    bool IsPathingComplete() const;

    char pad0c0[0x300 - 0xc0];
    AIProcess* currentProcess;
};

class ActorMover
{
public:
    bool SetStaticPath(const BSTSmartPointer<BSPathingSolution>& arPath, BSTSmartPointer<BSPathingRequest>& arRequest);
};

class PatrolActorPackageData
{
public:
    bool QHasPatrolPoints() const;

    char pad00[0x08];
    int iState;
    char pad0c[0x18 - 0x0c];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> kPatrolPoints;
};

struct BuildPathingLocationArrayFromRefs
{
    BuildPathingLocationArrayFromRefs(BSScrapArray<BSPathingLocation>& arPoints) : pPoints(&arPoints) {}
    BSScrapArray<BSPathingLocation>* pPoints;
};

void BSTArray_ForEach_BuildPathingLocationArrayFromRefs(BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>* apArray, BuildPathingLocationArrayFromRefs& arFunctor);

class BGSPackageParam
{
public:
    bool IsSet() const { return bSet; }

    char pad00[0x08];
    uint16_t bFlag0 : 1;
    uint16_t bSet : 1;
};

struct BGSProcessParams
{
    Actor* pActor;
    char pad08[0x10 - 0x08];
    TESPackage* pPackage;
};

class IProcedureTreeExecState
{
public:
    char pad00[0x10];
    PatrolActorPackageData* pPatrolData;
    char pad18[0x48 - 0x18];
    BSTSmartPointer<PathingRequest> spRequest;
    char pad50[0x79 - 0x50];
    bool bDone;
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureBase
{
public:
    class ParameterArray
    {
    public:
        BGSPackageParam* GetParam(uint32_t auiIndex, TESPackage* apPackage) const;
    };

    virtual ~BGSProcedureBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09(BGSProcessContext& arContext) const;

    ParameterArray kParams;
};

class BGSProcedurePatrol : public BGSProcedureBase
{
protected:
    void ProcessStaticPath(BGSProcessContext& arContext) const;
};

static __forceinline bool InSameSpace(TESObjectREFR* apA, TESObjectREFR* apB)
{
    TESObjectCELL* pCellA = apA->parentCell;
    TESObjectCELL* pCellB = apB->parentCell;
    if (pCellA && !pCellA->IsInterior())
        pCellA = 0;
    if (pCellB && !pCellB->IsInterior())
        pCellB = 0;
    if (pCellB || pCellA)
        return pCellB == pCellA;
    TESWorldSpace* pSpaceB = apB->GetWorldspace();
    return apA->GetWorldspace() == pSpaceB;
}

void BGSProcedurePatrol::ProcessStaticPath(BGSProcessContext& arContext) const
{
    IProcedureTreeExecState& rState = arContext.rExecState;
    Actor* pActor = arContext.rParams.pActor;
    BSTSmartPointer<BSPathingRequest> spactorCurrentRequest;
    pActor->GetCurrentPathingRequest(spactorCurrentRequest);
    if (spactorCurrentRequest && spactorCurrentRequest.get() == rState.spRequest.get())
    {
        if (!pActor->IsPathingComplete())
            goto done;
        TESPackage* pPackage = arContext.rParams.pPackage;
        BGSPackageParam* pParam = kParams.GetParam(2, pPackage);
        bool bSet = pParam ? pParam->IsSet() : false;
        if (!bSet)
        {
            rState.bDone = true;
            arContext.SetNodeSucceeded();
            goto done;
        }
        rState.pPatrolData->iState = 0;
    }
    if (rState.pPatrolData->iState == 0)
    {
        ActorMover* pMover = pActor->GetCurrentActorMover();
        if (pMover)
        {
            Unk09(arContext);
            if (rState.pPatrolData->QHasPatrolPoints())
            {
                NiPointer<TESObjectREFR> spstart;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rState.pPatrolData->kPatrolPoints.QData()[0], spstart);
                if (spstart)
                {
                    if (InSameSpace(pActor, spstart))
                    {
                        rState.pPatrolData->iState = 2;
                        BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>& rPoints = rState.pPatrolData->kPatrolPoints;
                        BSScrapArray<BSPathingLocation> pointsA(rPoints.size + 1);
                        BSTSmartPointer<BSPathingSolution> sppath;
                        pointsA.Add(BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(pActor));
                        BuildPathingLocationArrayFromRefs addToArray(pointsA);
                        BSTArray_ForEach_BuildPathingLocationArrayFromRefs(&rPoints, addToArray);
                        BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->MakeSimplePathFromPoints(pointsA, sppath);
                        if (sppath)
                        {
                            pMover->SetStaticPath(sppath, spactorCurrentRequest);
                            rState.spRequest = (PathingRequest*)spactorCurrentRequest.get();
                        }
                    }
                }
            }
            else
            {
                arContext.SetNodeFailed();
            }
        }
    }
done:
    if (pActor->currentProcess)
        pActor->currentProcess->SetActorsAnimation(pActor, 0x41, true);
}
}   // namespace ns_BGSProcedurePatrol_ProcessStaticPath

// @f4 0x1406f0150
namespace ns_BGSProcedurePatrolExecState_ctor {
class BSFixedString {
public:
    char data[8];
};
extern const BSFixedString kPackageDataRef2TypeName;
class IAITarget;
class PackageTarget;
class IAIWorldLocationHandle {
public:
    virtual void getWorldLocation();
};
class IPackageData {
public:
    virtual void getPackageData();
};
class IProcedureTreeExecState {
public:
    virtual void getExecState();
};

template <class A, class B, const BSFixedString& Name>
class BGSPackageDataPointerTemplate : public IAIWorldLocationHandle, public IPackageData {
public:
    BGSPackageDataPointerTemplate();
    virtual void getWorldLocation();
    virtual void getPackageData();
    char reserved[16];
};

class BGSPackageDataRef : public BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName> {
public:
    BGSPackageDataRef() {}
};

template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem() {}
};

class PatrolActorPackageData {
public:
    PatrolActorPackageData();
};

extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" __declspec(thread) unsigned int etMemContextS_2;

class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    BGSProcedurePatrolExecState();  // src: PC_PDB_2019 0x1406f0150

    float fStandardPatrolPointRadius;
    void* pPatrolData;
    void* pUseIdleMarkerExecState;
    void* pSitSleepExecState;
    BGSPackageDataRef FurnTarget;
    void* spPathRequest;
    void* spNextPathRequest;
    void* spNextPath;
    void* spToOneAheadMarkerPathRequest;
    void* spOneToTwoAheadMarkerPathRequest;
    void* spBuildingNextPathQueue;
    bool bPathThroughMarker;
    bool bCompleted;
    bool bInitInFlight;
};

BGSProcedurePatrolExecState::BGSProcedurePatrolExecState()
    : fStandardPatrolPointRadius(0.0f)
    , pPatrolData(nullptr)
    , pUseIdleMarkerExecState(nullptr)
    , pSitSleepExecState(nullptr)
    , FurnTarget()
    , spPathRequest(nullptr)
    , spNextPathRequest(nullptr)
    , spNextPath(nullptr)
    , spToOneAheadMarkerPathRequest(nullptr)
    , spOneToTwoAheadMarkerPathRequest(nullptr)
    , spBuildingNextPathQueue(nullptr)
    , bPathThroughMarker(false)
    , bCompleted(false)
    , bInitInFlight(false)
{
    struct Saved { unsigned int value; } saved;
    saved.value = etMemContextS_2;
    etMemContextS_2 = 0x70;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* raw = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(0x40, 0, false);
    PatrolActorPackageData* data = nullptr;
    if (raw)
        data = new (raw) PatrolActorPackageData();
    pPatrolData = data;
    etMemContextS_2 = saved.value;
}
}   // namespace ns_BGSProcedurePatrolExecState_ctor

// @f4 0x1406f1d20
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol_2 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSPathingLocation {
public:
    // src: PC_PDB_2019
    BSPathingLocation(const BSPathingLocation& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 0x1406f1d20
template <>
uint32_t BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Add(const BSPathingLocation& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingLocation));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSPathingLocation*>(data) + index) BSPathingLocation(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol_2

// @f4 0x1406f1e80
namespace ns_BSTDerivedCreator_BGSProcedurePatrol_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList
{
    UnkList() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedurePatrol : public BGSProcedureBase
{
public:
    virtual ~BGSProcedurePatrol();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedurePatrol_IProcedure_Create()
{
    return new BGSProcedurePatrol();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedurePatrol_IProcedure_Create
