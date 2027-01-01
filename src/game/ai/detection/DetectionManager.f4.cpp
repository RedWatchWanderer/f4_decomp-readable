// Functions of game/ai/detection/DetectionManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "shared/BSTArrayConstIterator.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/DetectionLevels.h"
#include "types/ScrapHeap.h"
#include "types/BSTempEffect.h"
#include "types/ActorKnowledge.h"

// @f4 0x140f5fba0  game/ai/detection/DetectionManager.cpp:101
namespace ns_DetectionManager_RunDetection {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern float BSPrecisionTimer_fFrequencyMS, BSPrecisionTimer_fFrequencyMSRecip, AITimer_fTimer;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *);
extern void ScrapHeap_SetKeepPages(ScrapHeap *);
extern void ScrapHeap_ClearKeepPages(ScrapHeap *);
extern __int64 BSPrecisionTimer_GetTimer();
static inline ScrapHeap *GetThreadScrapHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_GetThreadScrapHeap(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer));
}

typedef volatile long InterlockedCount;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  InterlockedCount refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if (_InterlockedDecrement(&refCount) == 0)
      DeleteThis();
  }
};
class DetectionState : public NiRefObject {};
class AITimeStamp {
public:
  float fTimeStamp;
  float GetTime() const { return fTimeStamp; }
};
class ActorKnowledge : public NiRefObject {
public:
  char knowledgeState[0x18];
  DetectionState *spDetectionState;
  char listenerState[0x1c];
  AITimeStamp fDetectionQueuedTimeStamp;
  AITimeStamp GetQueuedTime() const { return fDetectionQueuedTimeStamp; }
  mutable BSSpinLock Lock;
};
class DetectionManager;
extern bool BSTArray_AppendTo_DetectionState(void *, void *);
extern unsigned BSTBinaryHeap_MoveDown_NiPointer(void *, unsigned);
extern bool ActorKnowledge_CheckUpdateDetectionState(const ActorKnowledge *);
extern void DetectionManager_RunDetection_ActorKnowledge(DetectionManager *, ActorKnowledge *);
extern void ActorKnowledge_UpdateDetectionState(ActorKnowledge *, DetectionState *);

template <class T> struct DetectionArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned RemoveCount(unsigned index, unsigned count) const {
    unsigned n = size - index - count;
    return n < count ? n : count;
  }
  T **elements() { return static_cast<T **>(data); }
  void clear() {
    T **p = elements();
    if (p) {
      if (size) {
        size_t remaining = size;
        do {
          if (*p)
            (*p)->DecRefCount();
          ++p;
        } while (--remaining);
      }
      size = 0;
    }
  }
};
struct KnowledgeQueue : DetectionArray<ActorKnowledge> {};
static inline void Acquire(BSSpinLock &lock) {
  unsigned me = GetCurrentThreadId();

  if (lock.owningThread == me) {
    _InterlockedIncrement(
        reinterpret_cast<InterlockedCount *>(&lock.lockCount));
  } else {
    unsigned attempts = 0;
    while (_InterlockedCompareExchange(
        reinterpret_cast<InterlockedCount *>(&lock.lockCount), 1, 0)) {
      if (attempts < 10000) {
        ++attempts;
        Sleep(0);
      } else
        Sleep(1);
    }
    lock.owningThread = me;
    _mm_mfence();
  }
}
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
  void Acquire(T *other) {
    if (other != ptr) {
      T *old = ptr;
      ptr = other;
      if (ptr)
        ptr->IncRefCount();
      if (old)
        old->DecRefCount();
    }
  }
};
class DetectionManager {
  KnowledgeQueue DetectionQueue;
  BSSpinLock DetectionQueueLock;
  DetectionArray<DetectionState> UpdatedDetectionStates, DetectionStateCache;

public:
  void RunDetection();
};

// src: PC_PDB_2019 0x140f5fba0
void DetectionManager::RunDetection() {
  MemoryContext context(112);
  ScrapHeap_SetKeepPages(GetThreadScrapHeap());
  __int64 start = BSPrecisionTimer_GetTimer();
  __int64 budget = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * 2.0f);
  if (DetectionStateCache.size < 128)
    BSTArray_AppendTo_DetectionState(&UpdatedDetectionStates, &DetectionStateCache);
  UpdatedDetectionStates.clear();
  bool bdone = DetectionQueue.size == 0;
  while (!bdone) {
    Acquire(DetectionQueueLock);
    NiPointer<ActorKnowledge> knowledge;
    if (DetectionQueue.size) {
      knowledge.Acquire(DetectionQueue.elements()[0]);
      float fremainingTime = knowledge->GetQueuedTime().GetTime() - AITimer_fTimer;
      if (fremainingTime > 0 &&
          (BSPrecisionTimer_GetTimer() - start) * BSPrecisionTimer_fFrequencyMSRecip > 0.5f - fremainingTime)
        bdone = true;
      else {
        if (DetectionQueue.size) {
          if (DetectionQueue.size == 1) {
            unsigned moved = DetectionQueue.RemoveCount(0, 1);
            if (DetectionQueue.elements()[0])
              DetectionQueue.elements()[0]->DecRefCount();
            DetectionQueue.MoveItems(DetectionQueue.data, 0,
                                     DetectionQueue.size - moved, moved,
                                     sizeof(ActorKnowledge *));
            --DetectionQueue.size;
          } else {
            ActorKnowledge **p = DetectionQueue.elements();
            unsigned last = DetectionQueue.size - 1;
            ActorKnowledge *&tail = p[last];
            ActorKnowledge *&first = p[0];
            ActorKnowledge *head = first;
            first = tail;
            tail = head;
            if (DetectionQueue.elements()[DetectionQueue.size - 1])
              DetectionQueue.elements()[DetectionQueue.size - 1]->DecRefCount();
            --DetectionQueue.size;
            BSTBinaryHeap_MoveDown_NiPointer(&DetectionQueue, 0);
          }
        }
      }
    } else
      bdone = true;
    DetectionQueueLock.Unlock();
    if (!bdone) {
      if (ActorKnowledge_CheckUpdateDetectionState(knowledge))
        DetectionManager_RunDetection_ActorKnowledge(this, knowledge);
      else
        ActorKnowledge_UpdateDetectionState(knowledge, knowledge->spDetectionState);
      bdone = BSPrecisionTimer_GetTimer() - start > budget;
    }
  }
  ScrapHeap_ClearKeepPages(GetThreadScrapHeap());
}
}   // namespace ns_DetectionManager_RunDetection

// @f4 0x140f60320  game/ai/detection/DetectionManager.cpp:151
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_DetectionManager_RunDetection_ActorKnowledge {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspSmartPointerOut)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspSmartPointerOut = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge
                || (aspSmartPointerOut->BSHandleRefObject::m_uiRefCount >> 11) != uiIndex)
                aspSmartPointerOut = 0;
        } else {
            aspSmartPointerOut = 0;
        }
        return aspSmartPointerOut != 0;
    }
};

class ProcessLists
{
public:
    unsigned char pad_0000[0x30];
    bool bRunDetection;   // 0x30
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstanceS
extern const NiPoint3 NiPoint3_ZERO;

enum DETECTION_TYPE {};
enum ACTOR_LOS_LOCATION {};


struct DetectionData
{
    DetectionData();

    ACTOR_LOS_LOCATION eLOSLocation;   // 0x00
    unsigned char pad_0004[0x60];
    bool bLOS;                      // 0x64
    bool b360LOS;                 // 0x65
    unsigned char pad_0066[0xe];
    NiPoint3 DetectedLocation;             // 0x74
    DetectionLevels DetectionLevel;           // 0x80
    DETECTION_TYPE eDetectionType;              // 0x84
};

class Actor : public TESObjectREFR
{
public:
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual199();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual201();
    virtual void UnknownVirtual202();
    virtual void UnknownVirtual203();
    virtual void UnknownVirtual204();
    virtual void UnknownVirtual205();
    virtual void UnknownVirtual206();
    virtual void UnknownVirtual207();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual209();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual211();
    virtual void UnknownVirtual212();
    virtual void UnknownVirtual213();
    virtual void UnknownVirtual214();
    virtual void UnknownVirtual215();
    virtual void UnknownVirtual216();
    virtual void UnknownVirtual217();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual219();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual221();
    virtual void UnknownVirtual222();
    virtual void UnknownVirtual223();
    virtual void UnknownVirtual224();
    virtual void UnknownVirtual225();
    virtual void UnknownVirtual226();
    virtual void UnknownVirtual227();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual229();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual231();
    virtual void UnknownVirtual232();
    virtual void UnknownVirtual233();
    virtual void UnknownVirtual234();
    virtual void UnknownVirtual235();
    virtual void UnknownVirtual236();
    virtual void UnknownVirtual237();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual239();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual241();
    virtual void UnknownVirtual242();
    virtual void UnknownVirtual243();
    virtual void UnknownVirtual244();
    virtual void UnknownVirtual245();
    virtual void UnknownVirtual246();
    virtual void UnknownVirtual247();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual249();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual251();
    virtual void UnknownVirtual252();
    virtual void UnknownVirtual253();
    virtual void UnknownVirtual254();
    virtual void UnknownVirtual255();
    virtual void UnknownVirtual256();
    virtual void UnknownVirtual257();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual259();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual261();
    virtual void UnknownVirtual262();
    virtual void UnknownVirtual263();
    virtual void UnknownVirtual264();
    virtual void UnknownVirtual265();
    virtual void UnknownVirtual266();
    virtual void UnknownVirtual267();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual269();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual271();
    virtual void UnknownVirtual272();
    virtual void UnknownVirtual273();
    virtual void UnknownVirtual274();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;   // slot 275 (+0x898)

    void CalculateDetectionFormula(Actor& arTarget, DetectionData& arData);
};

class DetectionState : public NiRefObject
{
public:
    DetectionState();
    void Clear();
    void Copy(const DetectionState* apSource);
    void SetDetectionData(DetectionLevels aLevels, DETECTION_TYPE aeType, bool abUseLOS, bool abHasLOSPoint, ACTOR_LOS_LOCATION aeLOS, const NiPoint3& arTargetPos, const NiPoint3& arDetectPoint, const NiPoint3& arLOSPoint);
    void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    unsigned char pad_0010[0x48];
};

namespace detection
{
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& GetLast() { return static_cast<T*>(this->data)[size - 1]; }
    void RemoveLast()
    {
        static_cast<T*>(this->data)[size - 1].~T();
        --size;
    }
    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        return uiIndex;
    }
};
}

class ActorKnowledge : public NiRefObject
{
public:
    void UpdateDetectionState(DetectionState* apState);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;    // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x14
    int eFactionFightReaction;   // 0x18
    float fShouldAttackTargetTimeStamp;   // 0x1c
    float fDamagePerSecond;   // 0x20
    NiPointer<DetectionState> spDetectionState;   // 0x28
    unsigned char ListenerArray[0x18];   // 0x30
    int iFlags;   // 0x48
    float fDetectionQueuedTimeStamp;   // 0x4c
    unsigned char Lock[8];   // 0x50
};

class DetectionManager
{
protected:
    void RunDetection(ActorKnowledge* apActorKnowledge);
    bool CanRunDetection(Actor& arOwner, Actor& arTarget) const;
public:
    unsigned char DetectionQueue[0x18];
    unsigned char DetectionQueueLock[8];
    detection::BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator> UpdatedDetectionStates;   // 0x20
    detection::BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator> DetectionStateCache;      // 0x38
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

// src: PC_PDB_2019 0x140f60320
void DetectionManager::RunDetection(ActorKnowledge* apActorKnowledge)
{
    NiPointer<Actor> spowner;
    ActorHandleManager::GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(apActorKnowledge->hOwner), spowner);
    NiPointer<Actor> sptarget;
    ActorHandleManager::GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(apActorKnowledge->hTarget), sptarget);

    bool bRunDetection = BSTSingletonSDMBase_pinstanceS_ProcessLists->bRunDetection;
    if (apActorKnowledge->GetRefCount() > 1 && spowner && sptarget
        && !static_cast<bool>((spowner->iFormFlags >> 11) & 1) && !static_cast<bool>((spowner->iFormFlags >> 5) & 1)) {
        if (!CanRunDetection(*spowner, *sptarget))
            bRunDetection = false;
    } else {
        bRunDetection = false;
        apActorKnowledge->iFlags |= ::ActorKnowledge::INVALID;
    }

    NiPointer<DetectionState> spstate;
    if (DetectionStateCache.size > 0) {
        spstate = DetectionStateCache.GetLast();
        spstate->Clear();
        DetectionStateCache.RemoveLast();
    } else {
        spstate = new DetectionState;
    }

    NiPointer<DetectionState> spoldDetectionState = apActorKnowledge->spDetectionState;
    if (spoldDetectionState) {
        UpdatedDetectionStates.Add(spoldDetectionState);
        spstate->Copy(spoldDetectionState);
    }

    DetectionData detectionData;
    if (bRunDetection)
        spowner->CalculateDetectionFormula(*sptarget, detectionData);

    spstate->SetDetectionData(detectionData.DetectionLevel, detectionData.eDetectionType, detectionData.bLOS, detectionData.b360LOS,
        detectionData.eLOSLocation, sptarget ? sptarget->data.Location : NiPoint3_ZERO, detectionData.DetectedLocation,
        detectionData.b360LOS ? sptarget->CalculateLOSLocation(detectionData.eLOSLocation) : NiPoint3_ZERO);
    apActorKnowledge->UpdateDetectionState(spstate);
}
}   // namespace ns_DetectionManager_RunDetection_ActorKnowledge
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140f60dc0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_DetectionState {
// src: PC_PDB_2019 0x140f60dc0
#define BSTARRAY_SPECIAL_MEMBERS
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)



typedef NiPointer<BSTempEffect> TempEffectPointer;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<TempEffectPointer, BSTArrayHeapAllocator>::AppendTo<TempEffectPointer, BSTArrayHeapAllocator>(
    BSTArray<TempEffectPointer, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_DetectionState
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
