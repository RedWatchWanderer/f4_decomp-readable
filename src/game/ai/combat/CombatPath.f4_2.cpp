// Functions of game/ai/combat/CombatPath in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1411d9e00
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPath_GetPathDistance_float {
#define NIPOINT3_SPECIAL_MEMBERS

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};


class BSPathingLocation;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  unsigned GetSize() const { return size; }
};
class BSPathingNode;
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  char virtualPathingNodeStorage[0x88 - sizeof(long)];
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  float GetLastParameter() const {
    unsigned index = CurrentPathingNodes.GetSize() - 1;
    return float(index);
  }
  float ComputeTotalPathLength() const;
  float ComputeDistanceBetweenParameters(float, float) const;
  static __forceinline void Destroy(BSPathingSolution *solution) {
    BSPathingSolution_dtor(solution);
    MemoryManager::Instance().Deallocate(solution, false);
  }
};
class MovementControllerNPC;
class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessageQueue {
public:
  long refCount;
  static void Destroy(BSActorPathingMessageQueue *queue) { BSActorPathingMessageQueue_scalar_deleting_dtor(queue, 1); }
};
class BSPathingRequest {
public:
  virtual void *DestroyInPlace(unsigned freeStorage);
  long refCount;
  static void Destroy(BSPathingRequest *request) { request->DestroyInPlace(1); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *object = 0) : pPtr(object) {
    if (object)
      _InterlockedIncrement(&object->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      T::Destroy(old);
  }
  T *operator->() const { return pPtr; }
  const BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *old = pPtr;
    T *object = rhs.pPtr;
    if (object != old) {
      if (object)
        _InterlockedIncrement(&object->refCount);
      pPtr = object;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        T::Destroy(old);
    }
    return *this;
  }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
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
  char referenceState[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  const BSTSmartPointer<MovementControllerNPC> &QMovementControllerNPC() const;
};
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
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(BSPointerHandle<Actor> hActor) {
    ActorHandles::GetSmartPointer(hActor, spHeld);
    pActor = spHeld.pObject;
  }
  Actor *Get() const { return pActor; }
};
class IMovementQueryPathingState {
public:
  virtual ~IMovementQueryPathingState();
  virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &) const;
  virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution> &) const;
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual int IsRequestProcessing(const BSTSmartPointer<BSPathingRequest> &) const;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Update();
  virtual void *QueryInterface(const void *);
};

extern char IMovementQueryPathingState_TypeString;
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned uiWriterThread, uiLock;
};
struct BSReadLockGuard {
  BSReadWriteLock *pLock;
  explicit BSReadLockGuard(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForRead(); }
  ~BSReadLockGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
class CombatPath;
class CombatPathManager {
public:
  struct QueuedPathData {
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
  };
  struct Entry {
    const CombatPath *key;
    QueuedPathData value;
    Entry *next;
  };
  struct PathTable {
    uint64_t allocator;
    unsigned metadata, capacity;
    unsigned freeCount, lastFree;
    Entry *sentinel;
    uint64_t allocatorState;
    Entry *entries;
    bool GetAt(const CombatPath *const &apPath, QueuedPathData &pathData) const {
      Entry *entry = Find(apPath);
      bool found = entry != 0;
      if (found) {
        pathData = entry->value;
      }
      return found;
    }
    __forceinline Entry *Find(const CombatPath *path) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(path), 0);
      Entry *found = 0;
      if (entries) {
        Entry *entry = entries + (size_t(capacity - 1) & hash);
        if (entry && entry->next) {
          do {
            if (entry->key == path) {
              found = entry;
              break;
            }
            entry = entry->next;
          } while (entry && entry != sentinel);
        }
      }
      return found;
    }
  };
  uint64_t singletonStorage;
  PathTable PathMap;
  BSReadWriteLock Lock;
  bool GetPath(const CombatPath *, BSTSmartPointer<BSPathingRequest> &,
               BSTSmartPointer<BSPathingSolution> &);
};

// @f4-second-body 0x1411ded10
inline bool CombatPathManager::GetPath(const CombatPath *apPath,
                                       BSTSmartPointer<BSPathingRequest> &arspRequest,
                                       BSTSmartPointer<BSPathingSolution> &arspPath) {
  bool result = false;
  QueuedPathData pathData;
  bool found;
  {
    BSReadLockGuard guard(Lock);
    found = PathMap.GetAt(apPath, pathData);
  }
  if (found) {
    arspRequest = pathData.spRequest;
    arspPath = pathData.spSolution;
    result = arspPath.pPtr != 0;
  }
  return result;
}

extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_112;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void vf16();
  virtual BSPathingRequest *GetPathingRequest() const;
  virtual BSPathingRequest *GetRequest() const;
  BSPointerHandle<Actor> hActor;
  enum STATE { kQueuedPath = 8 };
  STATE eState;
};
class IMovementPathManager {
public:
  virtual ~IMovementPathManager();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual bool GetPathDistance(float &) const;
};
extern char IMovementQueryPathFollowing_TypeString;
extern NiPoint3 NiPoint3_ZERO_2;
extern SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold;
extern void BSPathingSolution_FindClosestPointOnPath(BSPathingSolution *, const NiPoint3 &, float, float &, NiPoint3 &);
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const NiPoint3 &);
};

// src: PC_PDB_2019 0x1411d9e00
bool CombatPath::GetPathDistance(float &arfPathDistance) const {
  bool success = false;
  if (eState == kQueuedPath) {
    BSTSmartPointer<BSPathingSolution> sppath(0);
    bool found;
    {
      BSTSmartPointer<BSPathingRequest> sprequest(0);
      found = BSTSingletonSDMBase_pinstanceS_112->GetPath(this, sprequest, sppath);
    }
    if (found && sppath->CurrentPathingNodes.size) {
      arfPathDistance = sppath->ComputeTotalPathLength();
      success = true;
    }
  } else {
    CombatActorPtr spactor(hActor);
    BSTSmartPointer<BSPathingRequest> sprequest(GetRequest());
    if (spactor.Get()) {
      IMovementQueryPathingState *state = static_cast<IMovementQueryPathingState *>(
          spactor.Get()->QMovementControllerNPC()->QueryInterface(&IMovementQueryPathingState_TypeString));
      if (state && state->IsRequestProcessing(sprequest) == 2) {
        BSTSmartPointer<BSPathingSolution> sppath(0);
        IMovementPathManager *manager = static_cast<IMovementPathManager *>(
            spactor.Get()->QMovementControllerNPC()->QueryInterface(&IMovementQueryPathFollowing_TypeString));
        if (manager && manager->GetPathDistance(arfPathDistance)) {
          success = true;
        } else if (state->GetCurrentPath(sppath)) {
          NiPoint3 closestPoint(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
          float fclosestPathParameter = 0.0f;
          BSPathingSolution_FindClosestPointOnPath(sppath.pPtr, spactor.Get()->data.Location, 0.0f, fclosestPathParameter,
                        closestPoint);
          float threshold = fCombatPathingGetPathDistanceThreshold.uValue.f;
          float distanceSquared =
              CombatUtilities::CalculateDistanceSquared(spactor.Get(), closestPoint);
          if (!(distanceSquared >= threshold * threshold)) {
            arfPathDistance = sppath->ComputeDistanceBetweenParameters(fclosestPathParameter,
                                                                       sppath->GetLastParameter());
            success = true;
          }
        }
      }
    }
  }
  return success;
}
}   // namespace ns_CombatPath_GetPathDistance_float
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411da220
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("invalidPathParameter")
namespace ns_CombatPath_CalculatePathLocation {
extern const float real_7f7fffff;
#define invalidPathParameter real_7f7fffff
#define NIPOINT3_SPECIAL_MEMBERS

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};


class BSPathingLocation;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  unsigned GetSize() const { return size; }
};
class BSPathingNode;
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  char virtualPathingNodeStorage[0x88 - sizeof(long)];
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void ComputeApproxLocationForDistance(float, float, float&, NiPoint3&) const;
  static __forceinline void Destroy(BSPathingSolution *solution) {
    BSPathingSolution_dtor(solution);
    MemoryManager::Instance().Deallocate(solution, false);
  }
};
class MovementControllerNPC;
class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessageQueue {
public:
  long refCount;
  static void Destroy(BSActorPathingMessageQueue *queue) { BSActorPathingMessageQueue_scalar_deleting_dtor(queue, 1); }
};
class BSPathingRequest {
public:
  virtual void *DestroyInPlace(unsigned freeStorage);
  long refCount;
  static void Destroy(BSPathingRequest *request) { request->DestroyInPlace(1); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *object = 0) : pPtr(object) {
    if (object)
      _InterlockedIncrement(&object->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      T::Destroy(old);
  }
  T *operator->() const { return pPtr; }
  const BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *old = pPtr;
    T *object = rhs.pPtr;
    if (object != old) {
      if (object)
        _InterlockedIncrement(&object->refCount);
      pPtr = object;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        T::Destroy(old);
    }
    return *this;
  }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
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
  char referenceState[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {
public:
  const BSTSmartPointer<MovementControllerNPC> &QMovementControllerNPC() const;
};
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
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(BSPointerHandle<Actor> hActor) {
    ActorHandles::GetSmartPointer(hActor, spHeld);
    pActor = spHeld.pObject;
  }
  Actor *Get() const { return pActor; }
};
class IMovementQueryPathingState {
public:
  virtual ~IMovementQueryPathingState();
  virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &) const;
  virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution> &) const;
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual int IsRequestProcessing(const BSTSmartPointer<BSPathingRequest> &) const;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Update();
  virtual void *QueryInterface(const void *);
};

extern char IMovementQueryPathingState_TypeString;
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned uiWriterThread, uiLock;
};
struct BSReadLockGuard {
  BSReadWriteLock *pLock;
  explicit BSReadLockGuard(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForRead(); }
  ~BSReadLockGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
class CombatPath;
class CombatPathManager {
public:
  struct QueuedPathData {
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
  };
  struct Entry {
    const CombatPath *key;
    QueuedPathData value;
    Entry *next;
  };
  struct PathTable {
    uint64_t allocator;
    unsigned metadata, capacity;
    unsigned freeCount, lastFree;
    Entry *sentinel;
    uint64_t allocatorState;
    Entry *entries;
    bool GetAt(const CombatPath *const &apPath, QueuedPathData &pathData) const {
      Entry *entry = Find(apPath);
      bool found = entry != 0;
      if (found) {
        pathData = entry->value;
      }
      return found;
    }
    __forceinline Entry *Find(const CombatPath *path) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(path), 0);
      Entry *found = 0;
      if (entries) {
        Entry *entry = entries + (size_t(capacity - 1) & hash);
        if (entry && entry->next) {
          do {
            if (entry->key == path) {
              found = entry;
              break;
            }
            entry = entry->next;
          } while (entry && entry != sentinel);
        }
      }
      return found;
    }
  };
  uint64_t singletonStorage;
  PathTable PathMap;
  BSReadWriteLock Lock;
  bool GetPath(const CombatPath *, BSTSmartPointer<BSPathingRequest> &,
               BSTSmartPointer<BSPathingSolution> &);
};

// @f4-second-body 0x1411ded10
inline bool CombatPathManager::GetPath(const CombatPath *apPath,
                                       BSTSmartPointer<BSPathingRequest> &arspRequest,
                                       BSTSmartPointer<BSPathingSolution> &arspPath) {
  bool result = false;
  QueuedPathData pathData;
  bool found;
  {
    BSReadLockGuard guard(Lock);
    found = PathMap.GetAt(apPath, pathData);
  }
  if (found) {
    arspRequest = pathData.spRequest;
    arspPath = pathData.spSolution;
    result = arspPath.pPtr != 0;
  }
  return result;
}

extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_112;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void vf16();
  virtual BSPathingRequest *GetPathingRequest() const;
  virtual BSPathingRequest *GetRequest() const;
  BSPointerHandle<Actor> hActor;
  enum STATE { kQueuedPath = 8 };
  STATE eState;
};
class IMovementPathManager {
public:
  virtual ~IMovementPathManager();
  virtual void Slot1();
  virtual void Slot2();
  virtual float GetCurrentPathParameter() const;

};
extern char IMovementQueryPathFollowing_TypeString;
extern NiPoint3 NiPoint3_ZERO_2;
extern SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold;
extern void BSPathingSolution_FindClosestPointOnPath(BSPathingSolution *, const NiPoint3 &, float, float &, NiPoint3 &);
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const NiPoint3 &);
};


// src: PC_PDB_2019 0x1411da220
bool CombatPath::CalculatePathLocation(float afDistance, NiPoint3& arPathLocation) const {
  bool success = false;
  if (eState == kQueuedPath) {
    BSTSmartPointer<BSPathingSolution> sppath(0);
    bool found;
    {
      BSTSmartPointer<BSPathingRequest> request(0);
      found = BSTSingletonSDMBase_pinstanceS_112->GetPath(this, request, sppath);
    }
    if (found && sppath->CurrentPathingNodes.size) {
      float parameter;
      sppath->ComputeApproxLocationForDistance(0.0f, afDistance, parameter, arPathLocation);
      success = true;
    }
  } else {
    CombatActorPtr spactor(hActor);
    BSTSmartPointer<BSPathingRequest> sprequest(GetRequest());
    BSTSmartPointer<BSPathingSolution> sppath;
    if (spactor.Get()) {
      IMovementQueryPathingState* state = static_cast<IMovementQueryPathingState*>(
        spactor.Get()->QMovementControllerNPC()->QueryInterface(&IMovementQueryPathingState_TypeString));
      if (state && state->IsRequestProcessing(sprequest) == 2 && state->GetCurrentPath(sppath)) {
        do {
          float fcurrentPathParameter = invalidPathParameter;
          IMovementPathManager* manager = static_cast<IMovementPathManager*>(
            spactor.Get()->QMovementControllerNPC()->QueryInterface(&IMovementQueryPathFollowing_TypeString));
          if (manager) {
            fcurrentPathParameter = manager->GetCurrentPathParameter();
          } else {
            NiPoint3 closestPoint(NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z);
            BSPathingSolution_FindClosestPointOnPath(sppath.pPtr, spactor.Get()->data.Location, 0.0f, fcurrentPathParameter, closestPoint);
            float threshold = fCombatPathingGetPathDistanceThreshold.uValue.f;
            if (CombatUtilities::CalculateDistanceSquared(spactor.Get(), closestPoint) >= threshold * threshold)
              break;
          }
          if (!(fcurrentPathParameter >= invalidPathParameter)) {
            sppath->ComputeApproxLocationForDistance(fcurrentPathParameter, afDistance, fcurrentPathParameter, arPathLocation);
            success = true;
          }
        } while (false);
      }
    }
  }
  return success;
}
}   // namespace ns_CombatPath_CalculatePathLocation
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("invalidPathParameter")
