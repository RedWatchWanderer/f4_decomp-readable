// Functions of gamebryo/corelibs/nimain/NiObjectGarbage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <stddef.h>
#include <float.h>
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include "NiObject.h"

// @f4 0x141ba5830  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:56
namespace ns_NiObjectGarbage_Add {
extern "C" {
extern uint8_t NiObjectGarbage_bClearing;
extern uint32_t NiObjectGarbage_CritSec;
extern uint32_t NiObjectGarbage_CritSec_uiLockCount;
extern uint8_t NiObjectGarbage_ObjectGarbageA;
extern uint32_t (*imp_GetCurrentThreadId)();
extern void (*imp_Sleep)(uint32_t);
}

void* BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve(void* allocator);


struct NiPointer_NiRefObject {
    NiRefObject* m_pObject;
};

struct Slot {
    NiRefObject* object;
};

bool NiObjectGarbage_Add(NiPointer_NiRefObject* apObject)
{
    bool added = false;
    uint32_t threadId = imp_GetCurrentThreadId();

    if (NiObjectGarbage_CritSec == threadId) {
        _InterlockedIncrement((long*)&NiObjectGarbage_CritSec_uiLockCount);
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&NiObjectGarbage_CritSec_uiLockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                imp_Sleep(0);
            } else {
                imp_Sleep(1);
            }
        }
        NiObjectGarbage_CritSec = threadId;
        _mm_mfence();
    }

    if (NiObjectGarbage_bClearing == 0) {
        NiRefObject* checked = apObject->m_pObject;
        if (checked != 0 && checked->m_uiRefCount <= 2) {
            added = true;
            Slot* slot = (Slot*)BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve(&NiObjectGarbage_ObjectGarbageA);
            if (slot != 0) {
                slot->object = apObject->m_pObject;
                NiRefObject* tracked = apObject->m_pObject;
                if (tracked != 0)
                    _InterlockedIncrement((long*)&tracked->m_uiRefCount);
                slot->object = tracked;
            }
        }
    }

    uint32_t previous = NiObjectGarbage_CritSec_uiLockCount;
    uint32_t remaining = previous - 1;
    if (remaining == 0) {
        NiObjectGarbage_CritSec = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&NiObjectGarbage_CritSec_uiLockCount, 0, (long)previous);
    } else {
        _InterlockedDecrement((long*)&NiObjectGarbage_CritSec_uiLockCount);
    }

    return added;
}
}   // namespace ns_NiObjectGarbage_Add

// @f4 0x141ba5950  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:77
namespace ns_NiObjectGarbage_Update {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// NiRefObject  // src: F4SE
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount; // 08
};

// BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Page  // src: PDB 1.10.155
struct BSTObjectArenaPage
{
    NiRefObject* pEntries[256];  // 000
    BSTObjectArenaPage* pNext;   // 800
};

// NiObjectGarbage state  // src: PDB 1.10.155
extern bool NiObjectGarbage_bClearing;                 // bClearing
extern __int64 udTimer;              // udTimer.iStartTime
extern __int64 udTimer_iTargetTime;              // udTimer.iTargetTime
extern unsigned int S1_NiObjectGarbage;         // udTimer initialization guard
extern unsigned int NiObjectGarbage_CritSec;         // CritSec owning thread id
extern volatile long NiObjectGarbage_CritSec_uiLockCount;        // CritSec lock count
extern BSTObjectArenaPage* NiObjectGarbage_ObjectGarbageA;  // ObjectGarbageA.pHead
extern BSTObjectArenaPage** NiObjectGarbage_ObjectGarbageA_ppTail; // ObjectGarbageA.ppTail
extern BSTObjectArenaPage* NiObjectGarbage_ObjectGarbageA_pCurr;  // ObjectGarbageA.pCurr
extern NiRefObject** NiObjectGarbage_ObjectGarbageA_pCurrAddPos;        // ObjectGarbageA.pCurrAddPos
extern NiRefObject** NiObjectGarbage_ObjectGarbageA_pCurrHeadPos;        // ObjectGarbageA.pCurrHeadPos
extern unsigned int NiObjectGarbage_ObjectGarbageA_Size;         // ObjectGarbageA.Size
extern float NiObjectGarbage_fMaxTime;                // fMaxTime
extern float BSPrecisionTimer_fFrequencyMS;                // BSPrecisionTimer::fFrequencyMS

__int64 BSPrecisionTimer_GetTimer(void);                   // BSPrecisionTimer::GetTimer
void BSTObjectArenaHeapAlloc_Deallocate(void* pAlloc, void* pPage); // BSTObjectArenaHeapAlloc::Deallocate

// Drops one reference to an object queued for deletion.  src: reasoned
inline void ReleaseGarbageObject(NiRefObject* pObject)
{
    long uiRefCount = _InterlockedDecrement(&pObject->m_uiRefCount);
    if (uiRefCount == 0)
        pObject->DeleteThis();
}

// NiObjectGarbage  // src: PDB 1.10.155
class NiObjectGarbage
{
public:
    static void Update();
};

// src: PC_PDB_2019 0x141ba5950
void NiObjectGarbage::Update()
{
    unsigned long currentThread = GetCurrentThreadId();
    if (NiObjectGarbage_CritSec == currentThread)
    {
        _InterlockedIncrement(&NiObjectGarbage_CritSec_uiLockCount);
    }
    else
    {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange(&NiObjectGarbage_CritSec_uiLockCount, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        NiObjectGarbage_CritSec = currentThread;
        _mm_mfence();
    }

    // udTimer is a function-local static; its one-time initialization zeroes it.
    int timerGuard = S1_NiObjectGarbage;
    if ((timerGuard & 1) == 0)
    {
        S1_NiObjectGarbage = timerGuard | 1;
        udTimer = 0;
        udTimer_iTargetTime = 0;
    }

    float ftime = NiObjectGarbage_fMaxTime;
    if (NiObjectGarbage_ObjectGarbageA_Size > 0x4E20)
    {
        ftime += 0.1f;
    }
    else if (NiObjectGarbage_ObjectGarbageA_Size > 0xC8)
    {
        ftime += 0.02f;
    }

    udTimer = BSPrecisionTimer_GetTimer();
    NiObjectGarbage_bClearing = true;
    for (udTimer_iTargetTime = (__int64)(BSPrecisionTimer_fFrequencyMS * ftime); NiObjectGarbage_ObjectGarbageA_Size != 0; --NiObjectGarbage_ObjectGarbageA_Size)
    {
        if (BSPrecisionTimer_GetTimer() - udTimer > udTimer_iTargetTime)
            break;

        NiRefObject** pCurrHeadPos = NiObjectGarbage_ObjectGarbageA_pCurrHeadPos;
        NiRefObject* pObject = *pCurrHeadPos;
        if (pObject != nullptr)
        {
            ReleaseGarbageObject(pObject);
            pCurrHeadPos = NiObjectGarbage_ObjectGarbageA_pCurrHeadPos;
        }
        NiObjectGarbage_ObjectGarbageA_pCurrHeadPos = ++pCurrHeadPos;

        BSTObjectArenaPage* pPage = NiObjectGarbage_ObjectGarbageA;
        if (pCurrHeadPos >= (NiRefObject**)&pPage->pNext)
        {
            BSTObjectArenaPage* pNextPage = pPage->pNext;
            if (pPage == NiObjectGarbage_ObjectGarbageA_pCurr)
            {
                NiObjectGarbage_ObjectGarbageA_pCurrAddPos = nullptr;
                NiObjectGarbage_ObjectGarbageA_pCurrHeadPos = nullptr;
                NiObjectGarbage_ObjectGarbageA_ppTail = &NiObjectGarbage_ObjectGarbageA;
                NiObjectGarbage_ObjectGarbageA_pCurr = nullptr;
            }
            else
            {
                NiObjectGarbage_ObjectGarbageA_pCurrHeadPos = (NiRefObject**)pNextPage;
            }
            BSTObjectArenaHeapAlloc_Deallocate(&NiObjectGarbage_ObjectGarbageA, pPage);
            NiObjectGarbage_ObjectGarbageA = pNextPage;
        }
    }
    NiObjectGarbage_bClearing = false;

    long lockCount = NiObjectGarbage_CritSec_uiLockCount;
    if (lockCount - 1 == 0)
    {
        NiObjectGarbage_CritSec = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&NiObjectGarbage_CritSec_uiLockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement(&NiObjectGarbage_CritSec_uiLockCount);
    }
}
}   // namespace ns_NiObjectGarbage_Update

// @f4 0x141ba5b50  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:112
namespace ns_NiObjectGarbage_ClearAll {
extern void BSTObjectArenaHeapAlloc_Deallocate(void *queue, void *block);
template <class Element, unsigned Capacity> struct PageQueue {
  struct Page {
    Element items[Capacity];
    Page *next;
  };
  Page *first;
  Page **appendLink;
  Page *last;
  Page *spare;
  Element *write;
  Element *read;
  unsigned count;

  void reset() {
    appendLink = &first;
    last = 0;
    write = 0;
    read = 0;
  }
  void releaseFirst(Page *page) {
    Page *next = page->next;
    if (page == last) {
      write = 0;
      read = 0;
      appendLink = &first;
      last = 0;
    } else
      read = next->items;
    BSTObjectArenaHeapAlloc_Deallocate(this, page);
    first = next;
  }
};

inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = lock.lockCount;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct DeferredReference {
  NiObject *object;
  ~DeferredReference() {
    NiObject *held = object;
    if (held)
      held->DecRefCount();
  }
};
extern PageQueue<DeferredReference, 256> NiObjectGarbage_ObjectGarbageA;
extern bool NiObjectGarbage_bClearing;
extern BSSpinLock NiObjectGarbage_CritSec;

inline bool tryLock(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  bool acquired;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
    acquired = true;
  } else {
    acquired = _InterlockedCompareExchange(count, 1, 0) == 0;
    if (acquired) {
      lock.owningThread = thread;
      _mm_mfence();
    }
  }
  return acquired;
}

void NiObjectGarbage_ClearAll(bool abTryLock) {
  if (abTryLock) {
    if (!tryLock(NiObjectGarbage_CritSec))
      return;
  } else {
    BSSpinLock &lock = NiObjectGarbage_CritSec;
    unsigned thread = GetCurrentThreadId();
    long *count = (long*)&lock.lockCount;
    if (lock.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      unsigned spins = 0;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        if (spins < 10000) {
          ++spins;
          Sleep(0);
        } else
          Sleep(1);
      }
      lock.owningThread = thread;
      _mm_mfence();
    }
  }
  NiObjectGarbage_bClearing = true;
  PageQueue<DeferredReference, 256> &queue = NiObjectGarbage_ObjectGarbageA;

  while (queue.count) {
    queue.read->~DeferredReference();
    ++queue.read;
    if (queue.read >= queue.first->items + 256)
      queue.releaseFirst(queue.first);
    --queue.count;
  }
  while (queue.first)
    queue.releaseFirst(queue.first);
  queue.reset();
  while (queue.spare) {
    PageQueue<DeferredReference, 256>::Page *next = queue.spare->next;
    BSTObjectArenaHeapAlloc_Deallocate(&queue, queue.spare);
    queue.spare = next;
  }

  NiObjectGarbage_bClearing = false;
  unlock(NiObjectGarbage_CritSec);
}
}   // namespace ns_NiObjectGarbage_ClearAll

// @f4 0x141ba5dd0  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:133
namespace ns_NiObjectGarbage_IsEmpty {
extern uint32_t NiObjectGarbage_ObjectGarbageA_Size;

bool NiObjectGarbage_IsEmpty()
{
    return NiObjectGarbage_ObjectGarbageA_Size == 0;
}
}   // namespace ns_NiObjectGarbage_IsEmpty

// @f4 0x141ba5df0  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:141
// mov eax, dword ptr [rip -> NiObjectGarbage_ObjectGarbageA_Size]. // src: reasoned name

extern "C" { extern int NiObjectGarbage_ObjectGarbageA_Size; }

int NiObjectGarbage_GetCount(void)
{
    return NiObjectGarbage_ObjectGarbageA_Size;
}

// @f4 0x141ba5e00  bscore/BSTObjectArena.h:145
struct Object;

struct Object
{
	unsigned __int64 pHead;
	Object* p8;
	unsigned __int64 pCurr;
	unsigned __int64 pAvail;
	char* pCurrAddPos;
	char* pCurrHeadPos;
	unsigned int Size;
};

Object* BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_ctor(Object* apThis)
{
	apThis->p8 = apThis;
	apThis->pHead = 0;
	apThis->pCurr = 0;
	apThis->pAvail = 0;
	apThis->pCurrAddPos = 0;
	apThis->pCurrHeadPos = 0;
	apThis->Size = 0;
	return apThis;
}

// @f4 0x141ba5e20  gamebryo/corelibs/nimain/nismartpointer.h:113
class Obj
{
public:
    virtual void v0();
    volatile long m_uiRefCount;     // 0x08
};

struct Ptr
{
    Ptr* NiPointer_NiRefObject_ctor(Ptr* arPtr);
    Obj* m_pObject;
};

Ptr* Ptr::NiPointer_NiRefObject_ctor(Ptr* arPtr)
{
    m_pObject = arPtr->m_pObject;
    Obj* p = arPtr->m_pObject;
    if (p)
        _InterlockedIncrement(&p->m_uiRefCount);
    m_pObject = p;
    return this;
}

// @f4 0x141ba5e40  bscore/BSTObjectArena.h:55
struct UnknownObject {
    uint8_t unk00[0x800];
    uint64_t pNext;
};

void* BSTObjectArena_Page_ctor_NiPointer(UnknownObject* self, void* appTail, void* unused) {
    UnknownObject* sub_obj = (UnknownObject*)((uint8_t*)self + 0x800);
    *(uint64_t*)sub_obj = 0;
    void* val = *(void**)appTail;
    *(void**)val = self;
    *(void**)appTail = sub_obj;
    return self;
}

// @f4 0x141ba5e60  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[256];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256::ReleaseHeadPage(bool freeMem) {
    BSTObjectArena_Page* next = pHead->pNext;
    if (pHead == pCurr) {
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        pCurr = 0;
    } else {
        pCurrHeadPos = next->cBuffer;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
    } else {
        pHead->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256* q) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(true);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    while (q->pAvail != 0) {
        BSTObjectArena_Page* next = q->pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
        q->pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x141ba5f90
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_NiRefObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141ba6000  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add {
struct BSTObjectArena { char pad00[0x30]; unsigned int Size; };   // the members used here
struct NiPointer_NiRefObject { NiRefObject* m_pObject; };   // the members used here

uint64_t BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add(BSTObjectArena* self, NiPointer_NiRefObject* arElem)
{
    const uint64_t callResult161 = BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve();
    if (!(callResult161 == 0)) {
        NiRefObject* value261 = arElem->m_pObject;
        *reinterpret_cast<uint64_t*>(callResult161) = reinterpret_cast<uint64_t>(value261);
        NiRefObject* value321 = arElem->m_pObject;
        if (!(value321 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult161) = reinterpret_cast<uint64_t>(value321);
    }
    const uint32_t value471 = self->Size;
    return (value471 - 1);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x141ba6040  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Clear {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_141ba6040 {
    NiRefObject* ptr;
    ~QueueElem_141ba6040() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct BSTObjectArena_Page {
    QueueElem_141ba6040 cBuffer[256];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem_141ba6040* pCurrAddPos;
    QueueElem_141ba6040* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256::ReleaseHeadPage(bool freeMem) {
    BSTObjectArena_Page* next = pHead->pNext;
    if (pHead == pCurr) {
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        pCurr = 0;
    } else {
        pCurrHeadPos = next->cBuffer;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
    } else {
        pHead->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_141ba6040(BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256* q, bool abFreeMemory) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem_141ba6040();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 256) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    if (abFreeMemory) {
        while (q->pAvail != 0) {
            BSTObjectArena_Page* pnext = q->pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
            q->pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x141ba6190  bscore/BSTObjectArena.h:346

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> cBuffer[256];  // 000
	PointerQueuePageEA10*  pNext;        // 800
};

struct PointerQueueEA10_141ba6190;

void BSTObjectArena_RemoveHeadPage_NiRefObject(PointerQueueEA10_141ba6190* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_NiRefObject drops the front entry.
struct PointerQueueEA10_141ba6190
{
	PointerQueuePageEA10*   pHead;  // 00
	void*                   ppTail;        // 08
	void*                   pCurr;        // 10
	void*                   pAvail;        // 18
	void*                   pCurrAddPos;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     Size;      // 30

	void BSTObjectArena_ClearFront_NiRefObject(bool a_arg);
};

void PointerQueueEA10_141ba6190::BSTObjectArena_ClearFront_NiRefObject(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= pHead->cBuffer + 256) {
		BSTObjectArena_RemoveHeadPage_NiRefObject(this, a_arg);
	}
	--Size;
}

// @f4 0x141ba6220  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiRefObject {
struct QueuePage2048141ba6220 {
    void* entries[256];
    QueuePage2048141ba6220* next;
};

struct BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256 {
    QueuePage2048141ba6220* pHead;
    QueuePage2048141ba6220** ppTail;
    QueuePage2048141ba6220* pCurr;
    QueuePage2048141ba6220* pAvail;
    void** pCurrAddPos;
    QueuePage2048141ba6220* pCurrHeadPos;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256* queue, QueuePage2048141ba6220* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_141ba6220(BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256* queue, bool abFreeMemory)
{
    QueuePage2048141ba6220* page = queue->pHead;
    QueuePage2048141ba6220* pnext = page->next;
    if (page == queue->pCurr) {
        queue->ppTail = &queue->pHead;
        queue->pCurrAddPos = nullptr;
        queue->pCurrHeadPos = nullptr;
        queue->pCurr = nullptr;
    } else {
        queue->pCurrHeadPos = pnext;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->pHead = pnext;
    } else {
        page->next = queue->pAvail;
        QueuePage2048141ba6220* recycledPage = queue->pHead;
        queue->pHead = pnext;
        queue->pAvail = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiRefObject

// @f4 0x141ba62a0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x800];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve(BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x800) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x142aeed20  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:34
namespace ns_init_NiObjectGarbage_CritSec {
extern uint32_t NiObjectGarbage_CritSec_uiLockCount;

void init_NiObjectGarbage_CritSec()
{
    NiObjectGarbage_CritSec_uiLockCount = 0;
}
}   // namespace ns_init_NiObjectGarbage_CritSec

// @f4 0x142aeed30  gamebryo/corelibs/nimain/NiObjectGarbage.cpp:32
void atexit_NiObjectGarbage_ObjectGarbageA();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NiObjectGarbage_ObjectGarbageA()
{
    atexit_atonexit(atexit_NiObjectGarbage_ObjectGarbageA);
}

// @f4 0x142bfe040
namespace ns_atexit_NiObjectGarbage_ObjectGarbageA {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'NiObjectGarbage::ObjectGarbageA'

extern char NiObjectGarbage_ObjectGarbageA;
void BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor(void *object);

void atexit_NiObjectGarbage_ObjectGarbageA() { BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor(&NiObjectGarbage_ObjectGarbageA); }
}   // namespace ns_atexit_NiObjectGarbage_ObjectGarbageA
