// Functions of bscore/BSCore in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSTGlobalEvent.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

// @f4 0x141b1afc0  bscore/bscore.cpp:19
extern unsigned char bCoreInitialized;
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
void* BSTGlobalEvent_ctor(void*);

void BSCore_InitSDM()
{
    if (bCoreInitialized == 0)
    {
        bCoreInitialized = 1;
        if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer == 0)
        {
            BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = BSTGlobalEvent_ctor(BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer);
        }
    }
}

// @f4 0x141b1b000  bscore/bscore.cpp:31
namespace ns_BSCore_KillSDM {
class BSTGlobalEvent {
public:
    virtual void Slot00(unsigned int flags);
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern bool bCoreInitialized;

// src: reasoned; destroys the global heap (slot 0 with 0) and clears it, once it was created. Name unknown.
void BSCore_KillSDM()
{
    if (bCoreInitialized) {
        if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) {
            BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->Slot00(0);
            BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = 0;
        }
        bCoreInitialized = false;
    }
}
}   // namespace ns_BSCore_KillSDM

// @f4 0x141b1b040  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTGlobalEvent { struct KillSDMEvent; }   // BSTGlobalEvent::KillSDMEvent
template BSTArray<BSTEventSink<ns_BSTArray_ctor_BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x141b1b080  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_ctor { struct KillSDMEvent; }   // BSTGlobalEvent::KillSDMEvent
template BSTEventSource<ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_ctor::KillSDMEvent>::BSTEventSource();

// @f4 0x141b1b160
namespace ns_BSTGlobalEvent_ctor {
// plain data here: this function runs the constructors or destructors itself
struct BSTArrayBase { uint32_t size; };
class BSTArrayHeapAllocator { public: void* data; uint32_t capacity; };
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }

    uint64_t unknown00;
};

class BSTGlobalEvent;
// The one BSTGlobalEvent.  src: reasoned (.data)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct KillSDMEventSource {
    KillSDMEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray pSinksA;
    BSTArray pPendingRegistersA;
    BSTArray pPendingUnregistersA;
    bool notifying;
};

// Keeps the event sources that anyone can reach.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer> {
public:
    BSTGlobalEvent();

    virtual ~BSTGlobalEvent();
    KillSDMEventSource sources;
};

// src: modding community (Buffout 4 PDB)
BSTGlobalEvent::BSTGlobalEvent()
{
}
}   // namespace ns_BSTGlobalEvent_ctor

// @f4 0x141b1b1f0
namespace ns_BSTGlobalEvent_KillSDMEventSource_ctor {
// plain data here: this function runs the constructors or destructors itself
struct BSTArrayBase { uint32_t size; };
class BSTArrayHeapAllocator { public: void* data; uint32_t capacity; };
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTGlobalEvent_KillSDMEventSource {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTGlobalEvent_KillSDMEventSource();
};

// Starts unlocked with empty lists.
BSTGlobalEvent_KillSDMEventSource::BSTGlobalEvent_KillSDMEventSource() : cNotifying(false)
{
}
}   // namespace ns_BSTGlobalEvent_KillSDMEventSource_ctor

// @f4 0x141b1b260  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTGlobalEvent { struct KillSDMEvent; }   // BSTGlobalEvent::KillSDMEvent
template BSTArray<BSTEventSink<ns_BSTArray_dtor_BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x141b1b2c0
namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor { struct KillSDMEvent; }   // BSTGlobalEvent::KillSDMEvent
template BSTEventSource<ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor::KillSDMEvent>::~BSTEventSource();

// @f4 0x141b1b390  bscore/BSTGlobalEvent.h:48
namespace ns_BSTGlobalEvent_dtor {
extern void* BSTGlobalEvent_vftable[]; // ??_7BSTGlobalEvent@@6B@
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer; // the singleton

// A flag passed by address.
struct Flag
{
    bool value;
};

void BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(void* sinks, Flag* flag);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(void* sinks);

// src: RTTI
struct BSTGlobalEvent
{
    void BSTGlobalEvent_dtor(); // destructor

    void**  vtable; // 0x00
    void*   unk08;
    uint8_t EventSourceSDMKiller_mLock[8]; // 0x10
};

void BSTGlobalEvent::BSTGlobalEvent_dtor()
{
    vtable = BSTGlobalEvent_vftable;
    Flag flag = Flag();
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(EventSourceSDMKiller_mLock, &flag);
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(EventSourceSDMKiller_mLock);
    BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = NULL;
}
}   // namespace ns_BSTGlobalEvent_dtor

// @f4 0x141b1b410
namespace ns_BSTGlobalEvent_scalar_deleting_dtor {
extern const void* const BSTGlobalEvent_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct KillSDMEvent
{
    uint8_t state;
};

struct KillSDMEventSource
{
    uint64_t mLock;
};

struct BSTGlobalEvent
{
    const void* const* vtable;
    uint64_t unk08;
    KillSDMEventSource EventSourceSDMKiller;
};

extern "C" void BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(KillSDMEventSource* source, const KillSDMEvent* event);
extern "C" void BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(KillSDMEventSource* source);
extern "C" void MemoryManager_UpdateInitState(char* heap, int* state);
extern "C" void MemoryManager_Deallocate(char* heap, void* object, bool aligned);

// src: PC_PDB_2019 0x141b1b410
BSTGlobalEvent* BSTGlobalEvent_scalar_deleting_dtor(BSTGlobalEvent* event, uint32_t flags)
{
    event->vtable = BSTGlobalEvent_vftable;

    KillSDMEvent killEvent = KillSDMEvent();
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify(&event->EventSourceSDMKiller, &killEvent);
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_dtor(&event->EventSourceSDMKiller);

    BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, event, false);
    }

    return event;
}
}   // namespace ns_BSTGlobalEvent_scalar_deleting_dtor

// @f4 0x141b1b4a0  bscore/BSTArray.inl:1188
template<class T0> class BSTEventSink;
namespace ns_BSTArray_Clear_BSTGlobalEvent { struct KillSDMEvent; }   // BSTGlobalEvent::KillSDMEvent
template void BSTArray<BSTEventSink<ns_BSTArray_Clear_BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x141b1b4f0  bscore/bstsingleton.h:184
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
void* BSTGlobalEvent_ctor(void*);

void BSTSingletonSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = BSTGlobalEvent_ctor(BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer);
    }
}

// @f4 0x141b1b520  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
void* BSTGlobalEvent_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer = BSTGlobalEvent_ctor(BSTSingletonSDMOpStaticBuffer_BSTGlobalEvent_QBuffer_cBuffer);
    }
}

// @f4 0x141b1b550  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_KillSDM {

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global) {
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global->~BSTGlobalEvent();
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141b1b580  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer {

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>
struct BSTGlobalEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global) {
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global->~BSTGlobalEvent();
        BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer

// @f4 0x141b1b5b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify { struct KillSDMEvent; }   // BSTGlobalEvent::KillSDMEvent
template void BSTEventSource<ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify::KillSDMEvent>::Notify(const ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_Notify::KillSDMEvent&);
