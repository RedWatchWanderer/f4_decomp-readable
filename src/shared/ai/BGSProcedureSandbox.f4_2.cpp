// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1406fa940
namespace ns_BGSProcedureSandboxExecState_ReleaseReservations {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool SetMarkerReserved(unsigned int auiMarkerIndex, Actor* apActor, bool abReserved, bool abSkipReservationCheck);
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

class ProcessLists;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_17; // the process lists

// The flag at offset 0x100d of the process lists is not in the shared headers yet.
inline bool QProcessListsFlag(const ProcessLists* apLists)
{
    return *(reinterpret_cast<const bool*>(apLists) + 0x100d);
}

class BGSProcedureSandboxExecState
{
private:
    void ReleaseReservations();

    // The reserved marker's reference (offset 0xb8) and marker index (offset 0xbc) are not in the shared headers yet.
    BSPointerHandle<TESObjectREFR>& QReservedRef() { return *reinterpret_cast<BSPointerHandle<TESObjectREFR>*>(reinterpret_cast<char*>(this) + 0xb8); }
    unsigned char& QMarkerIndex() { return *(reinterpret_cast<unsigned char*>(this) + 0xbc); }
};

// src: PC_PDB_2019 0x1406fa940
void BGSProcedureSandboxExecState::ReleaseReservations()
{
    if (!BSTSingletonSDMBase_pinstanceS_17 || !QProcessListsFlag(BSTSingletonSDMBase_pinstanceS_17))
    {
        NiPointer<TESObjectREFR> spMarker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(QReservedRef(), spMarker);
        if (spMarker)
            spMarker->SetMarkerReserved(QMarkerIndex(), 0, false, false);
    }
    QReservedRef() = BSUntypedPointerHandle_21_5_hNull;
    QMarkerIndex() = 0xff;
}
}   // namespace ns_BGSProcedureSandboxExecState_ReleaseReservations

// @f4 0x1406faa00
namespace ns_BGSProcedureSandboxExecState_ScanWorld {
extern unsigned BSUntypedPointerHandle_21_5_hNull;

class Actor;
class TESFurniture;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      if (apObject)
        apObject->IncRefCount();
      T *pOld = m_pObject;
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
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectCELL {
public:
  bool IsInterior() const { return (cellFlags & 1) != 0; }
  TESWorldSpace *GetWorldSpace() const {
    return IsInterior() ? 0 : pWorldSpace;
  }
  char form[0x40];
  unsigned char cellFlags;
  char cellData[0xc8 - 0x41];
  TESWorldSpace *pWorldSpace;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {};

class BSActorPathingMessageQueue;
class MemoryManager;
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
extern void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned) throw();
class BSActorPathingMessageQueue {
public:
  long refs;

  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
  struct Messages {
    unsigned capacity;
    __declspec(align(8)) char localMessages[24];
    BSTArrayBase count;
    Messages() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
  } MessagesA;
  struct QueueLock : BSSpinLock {
    QueueLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } MessagesALock;
  BSActorPathingMessageQueue() : refs(0), MessagesALock() {}
};
static_assert(sizeof(BSActorPathingMessageQueue) == 56, "Queue size");
struct QueuePtr {
  BSActorPathingMessageQueue *ptr;
  void operator=(BSActorPathingMessageQueue *p) {
    BSActorPathingMessageQueue *old = ptr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refs);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refs))
        BSActorPathingMessageQueue_scalar_deleting_dtor(old, 1);
    }
  }
};
class IAIWorldLocation {
public:
  virtual void Method0();
  virtual void Method1();
  virtual void Method2();
  virtual void Method3();
  virtual void Method4();
  virtual void Method5();
  virtual void Method6();
  virtual const NiPoint3 &GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual float GetRadius() const;
  virtual void Method11();
  virtual void Method12();
  virtual void Method13();
  virtual void Method14();
  virtual void Method15();
  virtual void Method16();
  virtual bool IsUnbounded() const;
};

extern void TESObjectREFR_SetTargeted(TESObjectREFR *, bool) throw();
struct SandBoxTarget {
  SandBoxTarget(int procedure)
      : eProcedure(procedure), iBaseScore(1), iFurnitureIndex(~0u),
        iCachedScore(0) {
    NiPointer<TESObjectREFR> ref;
    RefManager::GetSmartPointer(hTarget, ref);
    if (ref)
      TESObjectREFR_SetTargeted(ref, true);
  }
  ObjectRefHandle hTarget;
  int eProcedure;
  int iBaseScore;
  unsigned iFurnitureIndex;
  int iCachedScore;
};

struct PathRequest {
  virtual ~PathRequest();
  long refs;
};
struct SandboxFurnitureInfo {
  unsigned handle;
  PathRequest *request;
  char info[0x40];
  ~SandboxFurnitureInfo() {
    PathRequest *p = request;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
};
template <class T>
class SandboxArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  __forceinline void Clear() {
    if (data) {
      T *p = static_cast<T *>(data);
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  __forceinline void AddUnique(const T &item) {
    unsigned idx = ~0u;
    for (unsigned i = 0; i < size && idx == ~0u; ++i) {
      if ((*this)[i].hTarget.iBits == item.hTarget.iBits &&
          (*this)[i].eProcedure == item.eProcedure)
        idx = i;
    }
    if (idx == ~0u) {
      unsigned cap = capacity;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      unsigned next = AddUninitialized(functor, cap, sizeof(T));
      if (next != ~0u)
        new (static_cast<T *>(data) + next) T(item);
    }
  }
};
class TESQuest;
class BSPathingLocation {
public:
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  char location[0x30];
};
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const NiPoint3 &,
                                        TESObjectCELL *) throw();
  BSPathingLocation MakePathingLocation(const NiPoint3 &,
                                        TESWorldSpace *) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;
extern float fSandBoxSearchRadius_uValue_str, fMinSandboxRescanSeconds_uValue_str, fMaxSandboxRescanSeconds_uValue_str, AITimer_fTimer;
class BGSAIOperationsMeter;
extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_92;
extern bool BGSAIOperationsMeter_CheckPermissionForEnumRefs(BGSAIOperationsMeter *) throw();
extern void BGSAIOperationsMeter_LogEnumRefs(BGSAIOperationsMeter *) throw();
extern float BSRandom_Float(float, float) throw();
class BGSLoadedReferenceCollection;
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
typedef bool (*EnumRef)(TESObjectREFR *, __int64);
extern void BGSLoadedReferenceCollection_EnumIdleMarkersCloseToPoint(BGSLoadedReferenceCollection *, const NiPoint3 &,
                          float, EnumRef, __int64) throw();
extern void BGSLoadedReferenceCollection_EnumFurnitureCloseToPoint(BGSLoadedReferenceCollection *, const NiPoint3 &,
                          float, EnumRef, __int64) throw();
extern void TESObjectREFR_SetTargeted(TESObjectREFR *, bool) throw();
class BGSProcedureSandboxExecState {
public:
  void *vftable;
  int eState;
  SandboxArray<SandBoxTarget> PotentialTargets;
  SandboxArray<SandboxFurnitureInfo> PotentialFurnitures;
  const IAIWorldLocation *pLocation;
  void *pAllowedTargets;
  void *spPathRequest;
  QueuePtr spPathToFurnitureQueue;
  int iNumPendingPathRequests;
  unsigned uiBitFlag;
  bool TestFlag(unsigned bit) const { return ((uiBitFlag >> bit) & 1) != 0; }
  int eProcedure;
  void *pProcedureExecState;
  char TargetWrapper[32];
  float fProcedureDuration, fLastTimeChanged;
  struct AITimeStamp {
    float value;
    AITimeStamp(float v) : value(v) {}
  };
  AITimeStamp NextTimeToChangeLocations, NextTimeToScanWorld,
      AtLocationLongEnough;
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
      bMightHaveNextLocation, bReservationWasStolen, bUseOwnedOnly,
      bSceneFiller;

protected:
  static bool EvaluateReferenceforUse(TESObjectREFR *, __int64);

private:
  void ScanWorld(Actor &, TESQuest *, bool);
};
struct ScanContext {
  Actor *actor;
  TESQuest *quest;
  BGSProcedureSandboxExecState *state;
  void *allowed;
  float radius;
  BSPathingLocation *packageLoc;
  const IAIWorldLocation *filter;
};
// src: PC_PDB_2019 0x1406faa00
void BGSProcedureSandboxExecState::ScanWorld(Actor &arActor, TESQuest *apQuest,
                                             bool abInitializingProcedure) {
  PotentialTargets.Clear();
  PotentialFurnitures.Clear();
  spPathToFurnitureQueue = new BSActorPathingMessageQueue();
  iNumPendingPathRequests = 0;
  bChair = false;
  bBed = false;
  if (eState == 4)
    eState = 1;
  TESObjectCELL *cell = pLocation->GetCell();
  TESWorldSpace *world = pLocation->GetWorldSpace();
  NiPoint3 center = pLocation->GetLocation();
  float radius = pLocation->GetRadius();
  if (!(radius > 0))
    radius = fSandBoxSearchRadius_uValue_str;
  if (!cell || !cell->IsInterior())
    cell = 0;
  BSPathingLocation *path = 0;
  BSPathingLocation packageLoc;
  if (abInitializingProcedure) {
    path = &packageLoc;
    if (cell)
      packageLoc = BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(center, cell);
    else
      packageLoc = BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(center, world);
  }
  const IAIWorldLocation *pfilter = pLocation->IsUnbounded() ? 0 : pLocation;
  ScanContext context;
  context.actor = &arActor;
  context.quest = apQuest;
  context.state = this;
  context.allowed = pAllowedTargets;
  context.radius = radius;
  context.packageLoc = path;
  context.filter = pfilter;
  if (abInitializingProcedure || BGSAIOperationsMeter_CheckPermissionForEnumRefs(BSTSingletonSDMBase_pinstanceS_92)) {
    BGSAIOperationsMeter_LogEnumRefs(BSTSingletonSDMBase_pinstanceS_92);
    float now = AITimer_fTimer;
    NextTimeToScanWorld = now + BSRandom_Float(fMinSandboxRescanSeconds_uValue_str, fMaxSandboxRescanSeconds_uValue_str);
    if (TestFlag(3))
      BGSLoadedReferenceCollection_EnumIdleMarkersCloseToPoint(pLoadedReferenceCollection, center, radius, EvaluateReferenceforUse,
                    reinterpret_cast<__int64>(&context));
    if ((TestFlag(4)) || (TestFlag(1)) || (TestFlag(6)))
      BGSLoadedReferenceCollection_EnumFurnitureCloseToPoint(pLoadedReferenceCollection, center, radius, EvaluateReferenceforUse,
                    reinterpret_cast<__int64>(&context));
  }
  if (uiBitFlag & 1)
    PotentialTargets.AddUnique(SandBoxTarget(2));
  if (TestFlag(5))
    PotentialTargets.AddUnique(SandBoxTarget(4));
}
}   // namespace ns_BGSProcedureSandboxExecState_ScanWorld
