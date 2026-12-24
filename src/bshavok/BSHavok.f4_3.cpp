// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTEventSource.h"

// @f4 0x141dbc260
namespace ns_HavokThreadMemorySink_ProcessEvent {
class BSThread;

class hkMemorySystem {
public:
  enum FlagBits { kAll = 3 };
};
class bhkThreadMemoryRouter : public BSIntrusiveRefCounted {
public:
  char alignThreadMemory[4];
  char ThreadMemory[440];
  hkMemoryRouter Router;
  hkMemorySystem::FlagBits eMemFlags;
  BSFixedString Name;
  unsigned uiStackSize;
  int iThreadID;
  bool bInit;
  bhkThreadMemoryRouter(const BSFixedString &, unsigned, bool, hkMemorySystem::FlagBits);
  ~bhkThreadMemoryRouter();
  void Init();
  __forceinline void destroy() {
    this->~bhkThreadMemoryRouter();
    bhkThreadMemoryRouter::operator delete(this);
  }
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
extern const BSFixedString HavokStackThreadNameSC;
extern __declspec(thread) unsigned etMemContextS_2;
extern unsigned hkThreadNumber_2;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void *);

// BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>: the game's assignment
// is out of line (BSTSmartPointer_operator_assign_BSHavok), the release is inline.
struct RouterPtr {
  bhkThreadMemoryRouter *p;
  RouterPtr() : p(0) {}
  void adopt(bhkThreadMemoryRouter *r) {
    if (r) {
      _InterlockedIncrement(reinterpret_cast<long *>(&r->uiRefCount));
      p = r;
    }
  }
};
// The assignment receives the addresses of the two pointer fields.
extern const RouterPtr &BSTSmartPointer_operator_assign_BSHavok(RouterPtr *, const RouterPtr *);
// BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter>, unsigned>
struct RouterEntry {
  RouterPtr router;
  unsigned worker;
  RouterEntry() : worker(0) {}
  RouterEntry &operator=(const RouterEntry &rhs) {
    if (&rhs != this) {
      BSTSmartPointer_operator_assign_BSHavok(&router, &rhs.router);
      worker = rhs.worker;
    }
    return *this;
  }
};
struct Bucket {
  const BSThread *key;
  RouterEntry value;
  Bucket *next;
};
struct RouterTableStorage {
  unsigned state;
  unsigned maskCapacity;
  unsigned freeCount;
  unsigned lastFree;
  Bucket *sentinel;
  Bucket inlineBuckets[128];
  Bucket *table;
};
extern RouterTableStorage HavokThreadMemorySink_HavokThreadMemoryMap_at_8;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct PreviousValue {};
// The table calls receive the storage and its current bucket array separately.
extern bool BSTScatterTableKernel_SetAt_BSHavok(RouterTableStorage *, Bucket *, unsigned, const BSThread *const &,
                          const RouterEntry &, PreviousValue &);
extern void BSTScatterTableBase_Rehash_BSHavok(void *);
// BSTScatterTableKernel<...>::AlwaysMatchExtractValueFunctor: hands the removed value to the
// caller's pointer.
struct RemovedValue {
  bhkThreadMemoryRouter *router;
  unsigned worker;
  RemovedValue() : router(0) {}
};
struct AlwaysMatchExtractValueFunctor {
  RemovedValue *out;
};
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSHavok(RouterTableStorage *, Bucket *, unsigned, const BSThread *const &,
                          AlwaysMatchExtractValueFunctor &);
// `anonymous namespace'::UpdateDebugColor and bhkVisualDebugger::AddThread
extern void bhkVisualDebugger_RemoveThread();
namespace bhkVisualDebugger {
void AddThread();
}
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

static inline void acquire(BSNonReentrantSpinLock &lock) {
  SpinWait spin;
  while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0) != 0) {
    spin.wait();
  }
  _mm_mfence();
}
static inline void release(BSNonReentrantSpinLock &lock) {
  _mm_mfence();
  _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
}

extern BSNonReentrantSpinLock HavokThreadMemorySink_MapLock;
struct BSThreadHash {
  static unsigned compute(const BSThread *const &key) {
    unsigned result;
    BSCRC32::GenerateCRC(result, reinterpret_cast<size_t>(key), 0);
    return result;
  }
};
struct RouterMap {
  static void remove(const BSThread *const &key, RemovedValue &removed) {
    const unsigned keyHash = BSThreadHash::compute(key);
    AlwaysMatchExtractValueFunctor extract;
    extract.out = &removed;
    BSTScatterTableKernel_ConditionalRemoveAt_BSHavok(&HavokThreadMemorySink_HavokThreadMemoryMap_at_8, HavokThreadMemorySink_HavokThreadMemoryMap_at_8.table, keyHash, key, extract);
  }
};
struct ScopedContext {
  unsigned previous;
  ScopedContext(unsigned category) : previous(etMemContextS_2) { etMemContextS_2 = category; }
  ~ScopedContext() { etMemContextS_2 = previous; }
};

namespace BSThreadEvent {
struct ThreadEvent {
  const BSThread *pThread;
  unsigned eType; // 0: a thread started, 1: a thread ended
};
} // namespace BSThreadEvent
enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
class HavokThreadMemorySink : public BSTEventSink<BSThreadEvent::ThreadEvent> {
public:
  virtual BSEventNotifyControl ProcessEvent(const BSThreadEvent::ThreadEvent &aEvent,
                                            BSTEventSource<BSThreadEvent::ThreadEvent> *);
};

// src: PC_PDB_2019 0x141dbc260
BSEventNotifyControl
HavokThreadMemorySink::ProcessEvent(const BSThreadEvent::ThreadEvent &aEvent,
                                    BSTEventSource<BSThreadEvent::ThreadEvent> *) {
  ScopedContext scope(50);
  switch (aEvent.eType) {
  case 1: {
    bhkVisualDebugger_RemoveThread();
    RemovedValue removed;
    acquire(HavokThreadMemorySink_MapLock);
    RouterMap::remove(aEvent.pThread, removed);
    release(HavokThreadMemorySink_MapLock);
    bhkThreadMemoryRouter *released = removed.router;
    if (released && _InterlockedDecrement(reinterpret_cast<long *>(&released->uiRefCount)) == 0)
      released->destroy();
    break;
  }
  case 0: {
    _mm_setcsr(_mm_getcsr() | 0x8000);
    RouterEntry entry;
    acquire(HavokThreadMemorySink_MapLock);
    unsigned hash = BSThreadHash::compute(aEvent.pThread);
    Bucket *found = 0;
    if (HavokThreadMemorySink_HavokThreadMemoryMap_at_8.table) {
      Bucket *b = HavokThreadMemorySink_HavokThreadMemoryMap_at_8.table + (hash & (HavokThreadMemorySink_HavokThreadMemoryMap_at_8.maskCapacity - 1));
      if (b && b->next)
        do {
          if (b->key == aEvent.pThread) {
            found = b;
            break;
          }
          b = b->next;
        } while (b && b != HavokThreadMemorySink_HavokThreadMemoryMap_at_8.sentinel);
    }
    const bool hasValue = found != 0;
    if (hasValue)
      entry = found->value;
    if (!hasValue) {
      bhkThreadMemoryRouter *router =
          new bhkThreadMemoryRouter(HavokStackThreadNameSC, 0x5000, true, hkMemorySystem::kAll);
      entry.router.adopt(router);
      const unsigned keyHash = BSThreadHash::compute(aEvent.pThread);
      PreviousValue previousValue;
      while (!BSTScatterTableKernel_SetAt_BSHavok(&HavokThreadMemorySink_HavokThreadMemoryMap_at_8, HavokThreadMemorySink_HavokThreadMemoryMap_at_8.table, keyHash, aEvent.pThread, entry,
                            previousValue))
        BSTScatterTableBase_Rehash_BSHavok(&HavokThreadMemorySink_HavokThreadMemoryMap_at_8);
    }
    release(HavokThreadMemorySink_MapLock);
    bhkThreadMemoryRouter *router = entry.router.p;
    router->Init();
    if (entry.worker)
      TlsSetValue(hkThreadNumber_2,
                  reinterpret_cast<void *>(static_cast<__int64>(static_cast<int>(entry.worker))));
    bhkVisualDebugger::AddThread();
    // The decrement uses the pointer saved before Init. Destruction reads the entry again.
    if (router && _InterlockedDecrement(reinterpret_cast<long *>(&router->uiRefCount)) == 0)
      entry.router.p->destroy();
    break;
  }
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace ns_HavokThreadMemorySink_ProcessEvent
