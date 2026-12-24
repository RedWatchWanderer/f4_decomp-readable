// Functions of game/ai/detection/DetectionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140f5fba0
namespace ns_DetectionManager_RunDetection_void {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) unsigned etMemContextS_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern float BSPrecisionTimer_fFrequencyMS, BSPrecisionTimer_fFrequencyMSRecip, AITimer_fTimer;
class MemoryManager;
class ScrapHeap;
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
extern bool BSTArray_AppendTo_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator(void *, void *);
extern unsigned BSTBinaryHeap_MoveDown_DetectionManager(void *, unsigned);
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
  MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = previous; }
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
    BSTArray_AppendTo_BSTArray_NiPointer_DetectionState_BSTArrayHeapAllocator(&UpdatedDetectionStates, &DetectionStateCache);
  UpdatedDetectionStates.clear();
  bool done = DetectionQueue.size == 0;
  while (!done) {
    Acquire(DetectionQueueLock);
    NiPointer<ActorKnowledge> knowledge;
    if (DetectionQueue.size) {
      knowledge.Acquire(DetectionQueue.elements()[0]);
      float interval = knowledge->GetQueuedTime().GetTime() - AITimer_fTimer;
      if (interval > 0 &&
          (BSPrecisionTimer_GetTimer() - start) * BSPrecisionTimer_fFrequencyMSRecip > 0.5f - interval)
        done = true;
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
            BSTBinaryHeap_MoveDown_DetectionManager(&DetectionQueue, 0);
          }
        }
      }
    } else
      done = true;
    DetectionQueueLock.Unlock();
    if (!done) {
      if (ActorKnowledge_CheckUpdateDetectionState(knowledge))
        DetectionManager_RunDetection_ActorKnowledge(this, knowledge);
      else
        ActorKnowledge_UpdateDetectionState(knowledge, knowledge->spDetectionState);
      done = BSPrecisionTimer_GetTimer() - start > budget;
    }
  }
  ScrapHeap_ClearKeepPages(GetThreadScrapHeap());
}
}   // namespace ns_DetectionManager_RunDetection_void
