// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140e80ba0
namespace ns_AIProcess_ProcessActivate_MiddleHigh {
class AIProcess;
class Actor;
class Calendar;
class DoorTeleportData;
class HandleManager;
class ObjectstoAcquire;
class TESObjectCELL;
class TESPackage;
class TESWorldSpace;

enum SIT_SLEEP_STATE {};
enum PROCESS_TYPE {};

class TESBoundObject : public TESForm {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;

  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : uiHandle(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : uiHandle(aRhs.uiHandle) {}
  BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &aRhs) {
    uiHandle = aRhs.uiHandle;
    return *this;
  }
  unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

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

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // Resolves a handle; a stale handle is cleared.
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    unsigned int uiValue = aHandle.uiHandle;
    if (!uiValue) {
      spSmartPointerOut = 0;
    } else {
      unsigned int uiIndex = uiValue & 0x1fffff;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.uiState & 0x4000000) || ((rEntry.uiState ^ uiValue) & 0x3e00000) != 0 ||
          (static_cast<unsigned int>(spSmartPointerOut->uiRefCount) >> 11) != uiIndex) {
        aHandle.uiHandle = 0;
        spSmartPointerOut = 0;
      }
    }
    return spSmartPointerOut != 0;
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool IsFurniture() const;
  DoorTeleportData *GetTeleport() const;
  bool GetMarkerUsed(unsigned int aiMarkerIndex, bool abIgnoreReservations);
  TESWorldSpace *GetWorldspace();
  bool ActivateRef(TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount, bool abDefaultProcessingOnly, bool abFromScript,
                   bool abLooping);
  Actor *AsActor() { return cFormType == 0x41 ? (Actor *)this : 0; }
  bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
  TESObjectCELL *GetParentCell() const { return pParentCell; }
  TESBoundObject *GetObjectReference() const { return pObjectReference; }

  char referenceState[0x88];
  TESObjectCELL *pParentCell;
  char angle[0x10];
  NiPoint3 Location;
  TESBoundObject *pObjectReference;
  char referenceData[0x28];
};

class ActorState {
public:
  virtual ~ActorState();
  int GetSitSleepState() const { return (*(int (***)(const ActorState *))this)[36](this); }
};

class Actor : public TESObjectREFR {
public:
  PROCESS_TYPE GetCurrentProcessType() const;
  PROCESS_TYPE GetDesiredProcessLevel() const;
  void PathingFailed() { (*(void (***)(Actor *))this)[246](this); }
  void FinishSitSleep() { (*(void (***)(Actor *))this)[249](this); }

  char magicTarget[0x18];
  ActorState State;
};

class TESPackage {
public:
  TESObjectREFR *GetLocationReference(Actor *apActor);
  bool IsAtLocation(Actor *apActor, int aiFlags) { return (*(bool (***)(TESPackage *, Actor *, int))this)[76](this, apActor, aiFlags); }
  bool IsInRange(Actor *apActor, int aiDistance) { return (*(bool (***)(TESPackage *, Actor *, int))this)[77](this, apActor, aiDistance); }
  bool GetOncePerDay() const { return (uiPackFlags >> 2) & 1; }

  void *vtbl;
  char formData[0x18];
  unsigned int uiPackFlags;
  unsigned char cPackType;
};

class ObjectstoAcquire {
public:
  unsigned int hRef;
  TESBoundObject *pObject;
};

struct ActorPackage {
  void *lock;
  TESPackage *pPackage;
  char packageState[0x20];
};

struct MiddleHighProcessData {
  char state[0xdc];
  NiPoint3 FurniturePathPoint;
  char animState[0x478 - 0xe8];
  unsigned int iCurrentFurnitureMarkerId;
  char furnitureState[0x494 - 0x47c];
  short sFurnitureAlignState;
};

extern TESPackage *AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess *self);
extern const NiPoint3 &TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR *self);
extern bool Actor_IsPathingComplete(const Actor *self);
extern bool Actor_DidPathingFail(const Actor *self);
extern float Calendar_GetHour(const Calendar *self);
extern void *ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire *self, unsigned int flags);
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);

extern TESBoundObject *pXMarker_2;
extern float fAIDistanceRadiusMinLocation_uValue_str;
extern const NiPoint3 NiPoint3_ZERO_2;
extern Calendar *BSTSingletonSDMBase_pinstanceS_34;

inline bool operator!=(const NiPoint3 &a, const NiPoint3 &b) { return a.x != b.x || a.y != b.y || a.z != b.z; }

class AIProcess {
public:
  bool SetTargetForPackage(Actor *apActor);
  void AddToProcedureIndexRunning(Actor *apActor, int ainumb);
  void SetActionHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef);
  void ClearFurniture(Actor &arActor, SIT_SLEEP_STATE aNewState);
  void ClearTarget();
  void SetFurniture(Actor &arActor, BSPointerHandle<TESObjectREFR> ahRef);
  bool CalculateFurnitureEntryPointandAnimation(Actor &arActor, bool abPreferStandingEnters);
  void SetSitSleepState(Actor *apActor, SIT_SLEEP_STATE aeState);
  void SetTargetActivated(bool abFlag);
  void AlignToFurnitureAndAddPostAnimSitSleep(Actor &arActor);

  void *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  void *pHigh;
  ActorPackage CurrentPackage;
  char processState[0x40];
  ObjectstoAcquire *pAcquireObject;
  char targetState[0x2c];
  BSPointerHandle<TESObjectREFR> hTarget;
  BSPointerHandle<TESObjectREFR> hGenericLocation;

private:
  bool SetupPathFinding(Actor *apActor, const NiPoint3 &aDestPoint, TESObjectCELL *apDestIntCell, TESWorldSpace *apDestWorld);
  bool ProcessActivate_MiddleHigh(Actor *apActor, bool abInterateindex);
};

// src: PC_PDB_2019 0x140e80ba0
bool AIProcess::ProcessActivate_MiddleHigh(Actor *apActor, bool abInterateindex) {
  TESPackage *pPackage = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
  int eState = apActor->State.GetSitSleepState();
  if (!sptarget || sptarget->IsDeleted()) {
    SetTargetForPackage(apActor);
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
  }
  if (!sptarget) {
    AddToProcedureIndexRunning(apActor, 1);
    return false;
  }
  TESObjectREFR *pLocation = pPackage->GetLocationReference(apActor);
  if (pLocation && pLocation->IsFurniture() &&
      (sptarget->GetObjectReference()->IsHeadingMarker() || sptarget->GetObjectReference() == pXMarker_2)) {
    SetActionHeadTrackTarget(apActor, pLocation);
    return true;
  }
  if (pPackage->cPackType == 9 && !pPackage->IsInRange(apActor, 300))
    AddToProcedureIndexRunning(apActor, -1);

  bool bAtTarget = false;
  DoorTeleportData *pTeleport = sptarget->GetTeleport();
  if (pTeleport) {
    const NiPoint3 &rDoor = TESObjectREFR_GetLinkedDoorTeleportPosition(sptarget);
    float fX = rDoor.x - apActor->Location.x;
    float fY = rDoor.y - apActor->Location.y;
    float fZ = rDoor.z - apActor->Location.z;
    float fDist = fX * fX + fY * fY + fZ * fZ;
    float fRadius = fAIDistanceRadiusMinLocation_uValue_str * fAIDistanceRadiusMinLocation_uValue_str;
    if (fDist < fRadius)
      bAtTarget = true;
    else if (!(fDist > fRadius))
      bAtTarget = true;
  } else if (sptarget->IsFurniture() && eState) {
    bAtTarget = true;
  } else {
    if (sptarget->IsFurniture() && !eState && sptarget->GetMarkerUsed(pMiddleHigh->iCurrentFurnitureMarkerId, true) &&
        !Actor_IsPathingComplete(apActor)) {
      ClearFurniture(*apActor, (SIT_SLEEP_STATE)(eState + 9));
      ClearTarget();
      return false;
    }
    if (pPackage->IsAtLocation(apActor, 0))
      bAtTarget = true;
  }

  if (!bAtTarget) {
    bool bAbort = false;
    if (!Actor_DidPathingFail(apActor)) {
      if (eState == 3 || eState == 7) {
        apActor->FinishSitSleep();
        return true;
      }
      if (Actor_IsPathingComplete(apActor)) {
        if (!pTeleport) {
          TESObjectCELL *pCell = sptarget->GetParentCell();
          TESWorldSpace *pWorld = sptarget->GetWorldspace();
          if (!SetupPathFinding(apActor, sptarget->Location, pCell, pWorld))
            return false;
        } else if (sptarget->IsFurniture()) {
          SetFurniture(*apActor, hTarget);
          if (CalculateFurnitureEntryPointandAnimation(*apActor, false)) {
            if (NiPoint3_ZERO_2 != pMiddleHigh->FurniturePathPoint) {
              TESObjectCELL *pCell = sptarget->GetParentCell();
              TESWorldSpace *pWorld = sptarget->GetWorldspace();
              if (!SetupPathFinding(apActor, pMiddleHigh->FurniturePathPoint, pCell, pWorld))
                return false;
            }
          } else {
            SetSitSleepState(apActor, (SIT_SLEEP_STATE)0);
            ClearFurniture(*apActor, (SIT_SLEEP_STATE)9);
            ClearTarget();
            return false;
          }
        } else {
          TESObjectCELL *pCell = sptarget->GetParentCell();
          TESWorldSpace *pWorld = sptarget->GetWorldspace();
          if (!SetupPathFinding(apActor, TESObjectREFR_GetLinkedDoorTeleportPosition(sptarget), pCell, pWorld))
            return false;
        }
      }
      if (!Actor_IsPathingComplete(apActor)) {
        TESForm_GetFormByNumericID(0x3a);
        Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_34);
        if (apActor->GetCurrentProcessType() != 1 || apActor->GetDesiredProcessLevel() != 1)
          bAbort = true;
        else if (pPackage->IsAtLocation(apActor, 0))
          bAtTarget = true;
      }
    }
    if (bAbort || (!bAtTarget && !Actor_DidPathingFail(apActor)))
      return false;
  }

  Actor_IsPathingComplete(apActor);
  if (CurrentPackage.pPackage->cPackType == 0x1c && Actor_DidPathingFail(apActor)) {
    apActor->PathingFailed();
    return false;
  }
  if (abInterateindex) {
    if (!Actor_DidPathingFail(apActor) && !pPackage->GetOncePerDay())
      AddToProcedureIndexRunning(apActor, 1);
    if (!Actor_DidPathingFail(apActor)) {
      if (sptarget->IsFurniture()) {
        if (eState == 3 || eState == 7) {
          AddToProcedureIndexRunning(apActor, 1);
          SetTargetActivated(true);
          return true;
        }
        if (!pMiddleHigh->sFurnitureAlignState) {
          AddToProcedureIndexRunning(apActor, 1);
          hGenericLocation = BSPointerHandle<TESObjectREFR>();
          pMiddleHigh->sFurnitureAlignState = 1;
          return true;
        }
        AlignToFurnitureAndAddPostAnimSitSleep(*apActor);
      } else if (pAcquireObject) {
        sptarget->ActivateRef(apActor, pAcquireObject->pObject, 1, false, false, false);
      } else {
        if (!sptarget->AsActor() && !sptarget->ActivateRef(apActor, 0, 1, false, false, false) && pPackage->GetOncePerDay())
          AddToProcedureIndexRunning(apActor, -1);
      }
    }
  } else if (!Actor_DidPathingFail(apActor)) {
    if (sptarget->IsFurniture()) {
      if (eState == 3 || eState == 7) {
        SetTargetActivated(true);
        return true;
      }
      if (!pMiddleHigh->sFurnitureAlignState) {
        AddToProcedureIndexRunning(apActor, 1);
        hGenericLocation = BSPointerHandle<TESObjectREFR>();
        pMiddleHigh->sFurnitureAlignState = 1;
        return true;
      }
      AlignToFurnitureAndAddPostAnimSitSleep(*apActor);
    } else {
      if (pAcquireObject)
        sptarget->ActivateRef(apActor, pAcquireObject->pObject, 1, false, false, false);
      else
        sptarget->ActivateRef(apActor, 0, 1, false, false, false);
    }
  }
  if (pAcquireObject)
    ObjectstoAcquire_scalar_deleting_dtor(pAcquireObject, 1);
  pAcquireObject = 0;
  ClearTarget();
  return !Actor_DidPathingFail(apActor);
}
}   // namespace ns_AIProcess_ProcessActivate_MiddleHigh

// @f4 0x140e89d40
namespace ns_BSTArray_ForEach_SearchCommandedActorsFunctor {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The commanded actor's AI state; only the priority the search compares is named.
struct CommandedActorState
{
    char cPad00[0x78];
    float fPriority;   // 0x78
};

// src: PC_PDB_2019 (CommandedActorData, 16 bytes: the actor's handle, then its state)
struct CommandedActorData
{
    unsigned int hCommandedActor;      // 0x00 BSPointerHandle<Actor>
    CommandedActorState* pState;       // 0x08
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};
namespace
{
// Finds the commanded actor entry that matches the query (and stops there), else keeps the one with the highest priority.
// src: PC_PDB_2019 (`anonymous namespace'::SearchCommandedActorsFunctor)
class SearchCommandedActorsFunctor
{
public:
    BSContainer::ForEachResult operator()(CommandedActorData& arData)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arData.hCommandedActor == pQuery->hCommandedActor && arData.pState == pQuery->pState)
        {
            bFound = true;
            pBest = 0;
            eResult = BSContainer::kStop;
        }
        else if (!pBest || !arData.pState || (pBest->pState && arData.pState->fPriority > pBest->pState->fPriority))
        {
            pBest = &arData;
        }
        return eResult;
    }

    CommandedActorData* pBest;           // 0x00
    const CommandedActorData* pQuery;    // 0x08
    bool bFound;                         // 0x10
};
}

// src: PC_PDB_2019 0x140e89d40
template BSContainer::ForEachResult BSTArray<CommandedActorData, BSTArrayHeapAllocator>::ForEach<SearchCommandedActorsFunctor>(SearchCommandedActorsFunctor& arFunctor);
}   // namespace ns_BSTArray_ForEach_SearchCommandedActorsFunctor
