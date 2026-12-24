// Functions of shared/tesforms/character/TESQuestTarget in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "NiPointer.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1405fb4a0
#pragma push_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DeferredBuildPathToTarget {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSPINLOCK_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

// The copy constructor takes the destination first and returns it in the result register.
extern BSPathingLocation *BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *destination, const BSPathingLocation &source);
// The destructor receives the location whose cell reference must be released.
extern void BSPathingLocation_dtor(BSPathingLocation *location);

// Every conditional return owns a cell and is destroyed after the copy.
struct OwnedLocation : BSPathingLocation {
  OwnedLocation(const OwnedLocation &source) { BSPathingLocation_ctor_BSPathingLocation(this, source); }
  ~OwnedLocation() { BSPathingLocation_dtor(this); }
};
static_assert(sizeof(OwnedLocation) == sizeof(BSPathingLocation), "location return buffer");
// The fallback copy takes the destination in the return buffer and returns its address.
extern OwnedLocation BSPathingLocation_ctor_BSPathingLocation(const BSPathingLocation &);

class Pathing {
public:
  // Both overloads return a location in the second argument and transfer its cell reference.
  OwnedLocation MakePathingLocation(const Actor *);
  OwnedLocation MakePathingLocation(const TESObjectREFR *);
};
extern Actor *pPlayer_2;
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;
extern TESObjectREFR *TESObjectREFR_GetWorldLocationMarkerRef(const TESObjectREFR *);
// The actor and the handle return buffer are the first two arguments.
extern ActorHandle *Actor_GetActorHandle(Actor *, ActorHandle *);

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);

template <class T, template <class> class RefCount> class BSTSmartPointer {
public:
  T *pPtr;
  T *operator->() const { return pPtr; }
  BSTSmartPointer(T *ptr) : pPtr(ptr) {
    if (ptr)
      ptr->IncRef();
  }
  template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefCount> &other) : pPtr(other.pPtr) {
    if (pPtr)
      pPtr->IncRef();
  }
  ~BSTSmartPointer() {
    if (pPtr)
      pPtr->DecRef();
  }
  BSTSmartPointer &operator=(T *ptr) {
    T *old = pPtr;
    if (ptr != old) {
      if (ptr)
        ptr->IncRef();
      pPtr = ptr;
      if (old)
        old->DecRef();
    }
    return *this;
  }
};

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
  // The first virtual slot deletes the object when the last reference drops.
  virtual void *Destroy(unsigned deallocate);
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      Destroy(1);
  }
};
struct ActorLockData {
  const class TESActorBase *pActorBase;
  class TESKey *pKey1;
  class TESKey *pKey2;
  class TESKey **pOtherKeysA;
  unsigned char cOtherKeyCount;
  bool bHasLockPick, bIsAlarmed, bIsGuard;
};
class PathingLockData : public BSPathingLockData {
public:
  ActorHandle hActor;
  ActorLockData LockData;
  bool bRespectMinUse;
  PathingLockData(const unsigned *, bool);
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};

class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessage;
// The first word selects inline storage before the array count is constructed.
struct MessageAllocator : BSTSmallArrayHeapAllocator<24> {
  MessageAllocator() {
    const unsigned inlineFlag = 0x80000000u;
    memcpy(ExtendedBuffer, &inlineFlag, sizeof(inlineFlag));
  }
};
struct MessageQueueRefCount : BSIntrusiveRefCounted {
  MessageQueueRefCount() { uiRefCount = 0; }
};
class BSActorPathingMessageQueue : public MessageQueueRefCount {
public:
  BSTArray<BSActorPathingMessage, MessageAllocator> MessagesA;
  BSSpinLock MessagesALock;
  BSActorPathingMessageQueue() {}
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1);
  }
};
struct BSPathingStart {
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char client = Location.uiClientData;
    BSPathingLocation_operator_assign(&Location, loc);
    Location.uiClientData = client;
  }
  BSPathingLocation Location;
  float Tangent;
};
struct BSPathingGoal {
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char client = Location.uiClientData;
    BSPathingLocation_operator_assign(&Location, loc);
    Location.uiClientData = client;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  // The first virtual slot deletes the object when the last reference drops.
  virtual void *Destroy(unsigned deallocate);
  BSPathingStart Start;
  BSPathingGoal Goal;
  unsigned char RestrictionsAndSearchParameters[0x28];
  unsigned char ActorAttributeValues[0x18];
  unsigned uiData;
  unsigned char remainingRequestState[0x140 - 0xdc];
  void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &);
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)))
      Destroy(1);
  }
};
class QuestPathingRequest : public BSPathingRequest {
public:
  unsigned char TelPath[0x50];
  QuestPathingRequest();
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
  void SetStraightLinePath(bool);
  void SetFallbackStartAndEnd(BSPathingLocation &, BSPathingLocation &);
};

// Resolving a quest target takes a handle by value and passes a separate copy to the lookup.
struct TargetHandle : RefHandle {
  TargetHandle(const RefHandle &other) { iBits = other.iBits; }
  TargetHandle(const TargetHandle &other) { iBits = other.iBits; }
};
class TESQuestTarget {
public:
  struct REF_DATA {
    unsigned char _TeleportPath[0x50];
    RefHandle hReference;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;
    RefHandle GetReference(bool) const;
  };
};
class BSPathManager;
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern BSPathManager *BSPathManager_ctor(BSPathManager *);
// The path manager registers a cleanup callback after initialization.
extern void atexit_BSPathManager_QInstance_instance();

class BSPathManager {
public:
  void *pImpl;
  unsigned char timers[17];
  bool bForceImmediate;
  static BSPathManager &Instance() {
    if (!(BSPathManager_QInstance_local_static_guard & 1)) {
      BSPathManager_QInstance_local_static_guard |= 1;
      BSPathManager_ctor(&BSPathManager_QInstance_instance);
      atexit(atexit_BSPathManager_QInstance_instance);
    }
    return BSPathManager_QInstance_instance;
  }
  bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &,
                 const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> &,
                 bool);
};
static_assert(sizeof(PathingLockData) == 0x48, "pathing lock data");
static_assert(sizeof(BSActorPathingMessageQueue) == 0x38, "message queue");
static_assert(sizeof(QuestPathingRequest) == 0x190, "quest pathing request");

static inline void ResolveTarget(TargetHandle handle, NiPointer<TESObjectREFR> &target) {
  const RefHandle copy = handle;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(copy, target);
}

// src: PC_PDB_2019 0x1405fb4a0
void DeferredBuildPathToTarget(TESQuestTarget::REF_DATA *apRefData, bool abIgnoreLocks,
                               bool abUseStraightLinePath) {
  if (!apRefData || apRefData->spPathMessageQueue.pPtr)
    return;

  OwnedLocation playerLoc = BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(pPlayer_2);
  const TESObjectREFR *marker = TESObjectREFR_GetWorldLocationMarkerRef(pPlayer_2);
  OwnedLocation playerMarkerRefLoc =
      marker ? BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(marker) : BSPathingLocation_ctor_BSPathingLocation(playerLoc);

  TargetHandle handle(apRefData->GetReference(true));
  NiPointer<TESObjectREFR> sptargetRef;
  ResolveTarget(handle, sptargetRef);
  Actor *targetActor = sptargetRef->cFormType == 0x41 ? static_cast<Actor *>(&*sptargetRef) : 0;
  OwnedLocation targetLoc = targetActor ? BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(targetActor)
                                        : BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(sptargetRef);
  marker = TESObjectREFR_GetWorldLocationMarkerRef(sptargetRef);
  OwnedLocation targetMarkerRefLoc =
      marker ? BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(marker) : BSPathingLocation_ctor_BSPathingLocation(targetLoc);

  ActorHandle playerHandle;
  BSTSmartPointer<PathingLockData, BSTSmartPointerIntrusiveRefCount> lockData =
      new PathingLockData(&Actor_GetActorHandle(pPlayer_2, &playerHandle)->iBits, true);
  apRefData->spPathMessageQueue = new BSActorPathingMessageQueue;
  BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> request =
      new QuestPathingRequest();
  request->SetActorLockData(lockData);
  unsigned &flags = request->uiData;
  flags &= ~12u;
  flags |= abIgnoreLocks ? 4 : 12;
  request->SetStraightLinePath(abUseStraightLinePath);
  request->Start.SetLocation(playerLoc);
  request->Goal.SetLocation(targetLoc);
  request->SetFallbackStartAndEnd(playerMarkerRefLoc, targetMarkerRefLoc);
  BSPathManager::Instance().BuildPath(request, apRefData->spPathMessageQueue, true);
}
}   // namespace ns_DeferredBuildPathToTarget
#pragma pop_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
