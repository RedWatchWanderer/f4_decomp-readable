// Functions of bscore/BSThread in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0> class BSTEventSink;
namespace BSThreadEvent { struct ThreadEvent; }

// @f4 0x141b1cfa0  bscore/BSThread.cpp:71
class BSThread;

int BSThread_ThreadProc(const BSThread*)
{
    return 0;
}

// @f4 0x141b1cfb0  bscore/BSThread.cpp:77
namespace ns_BSThread_CallThreadProc {
struct BSThread;

enum OperationPhase
{
    kStarting,
    kFinished
};

struct OperationEvent
{
    BSThread* pThread;
    OperationPhase eInstance;
};

struct OperationEventSource
{
    void BSTEventSource_BSThreadEvent_ThreadEvent_Notify(const OperationEvent& event);
};

struct OperationObserver
{
    void* vtable;
    OperationEventSource events;
};

extern OperationObserver* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;

inline void NotifyOperation(BSThread* operation, OperationPhase phase)
{
    OperationObserver* observer = BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
    if (observer)
    {
        OperationEvent event = { operation, phase };
        observer->events.BSTEventSource_BSThreadEvent_ThreadEvent_Notify(event);
    }
}

struct BSThread
{
    virtual ~BSThread();
    virtual uint32_t Execute();

    uint32_t BSThread_CallThreadProc();
};

uint32_t BSThread::BSThread_CallThreadProc()
{
    NotifyOperation(this, kStarting);
    uint32_t uires = Execute();
    NotifyOperation(this, kFinished);
    return uires;
}
}   // namespace ns_BSThread_CallThreadProc

// @f4 0x141b1d030  bscore/BSThread.cpp:41
namespace ns_BSThreadEvent_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
extern void* BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer;

void* BSThreadEvent_Source_ctor(void** list);

// Thread start and shutdown notifications.  src: modding community (CommonLibF4 BSThreadEvent)
struct BSThreadEvent {
    static void InitSDM();
};

// Sets up the thread event's shared data the first time it is needed.  src: modding community (CommonLibF4 + Address Library)
void BSThreadEvent::InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSThreadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent = BSThreadEvent_Source_ctor(&BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSThreadEvent_InitSDM

// @f4 0x141b1d060  bscore/BSThread.cpp:46
namespace ns_BSThreadEvent_RegisterSink {
struct Service
{
    char pad00[8];
    char sub[8];                // 0x08
};

extern Service* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;

void BSTEventSource_BSThreadEvent_ThreadEvent_RegisterSink(void* sub, void* arg);

void BSThreadEvent_RegisterSink(void* apSink)
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent)
        BSTEventSource_BSThreadEvent_ThreadEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSThreadEvent->sub, apSink);
}
}   // namespace ns_BSThreadEvent_RegisterSink

// @f4 0x141b1d080  bscore/BSThread.cpp:54
namespace ns_BSThreadEvent_UnregisterSink {
// src: reasoned; the global at 0x145b5bd38 keeps a list at +8
struct Registry {
    void* unk00;     // 00
    char list[8];    // 08
};

extern Registry* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;

void BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink(void* list, void* item);

// src: reasoned; BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink on the global registry list with the item, when the registry exists. Name unknown.
void BSThreadEvent_UnregisterSink(void* apSink)
{
    Registry* registry = BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
    if (registry) {
        BSTEventSource_BSThreadEvent_ThreadEvent_UnregisterSink(registry->list, apSink);
    }
}
}   // namespace ns_BSThreadEvent_UnregisterSink

// @f4 0x141b1d0a0  bscore/BSThread.cpp:62
namespace ns_BSThreadEvent_KillSDM {
class Source {
public:
    virtual void Destroy(bool releaseStorage);
};
extern Source* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSThreadEvent_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent) {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent = nullptr;
    }
}
}   // namespace ns_BSThreadEvent_KillSDM

// @f4 0x141b1d100  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSThreadEvent_ThreadEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex,
    const ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent>*,BSTEventSink<BSThreadEvent::ThreadEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b1d150  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSThreadEvent_ThreadEvent {
struct BSTArray_BSTEventSink_BSThreadEvent_ThreadEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSThreadEvent_ThreadEvent(BSTArray_BSTEventSink_BSThreadEvent_ThreadEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSThreadEvent_ThreadEvent

// @f4 0x141b1d1a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSThreadEvent_ThreadEvent_ArrayEqualFunctor {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTEventSink<BSThreadEvent::ThreadEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSThreadEvent_ThreadEventEqualFunctor {
    bool operator()(const BSTEventSinkBSThreadEvent_ThreadEvent* a, const BSTEventSinkBSThreadEvent_ThreadEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSThreadEvent_ThreadEventPtrArray& arArray, BSTEventSinkBSThreadEvent_ThreadEvent*& arValue, BSTEventSinkBSThreadEvent_ThreadEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSThreadEvent_ThreadEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSThreadEvent_ThreadEvent_ArrayEqualFunctor

// @f4 0x141b1d200  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSThreadEvent_ThreadEvent {
struct BSTEventSinkBSThreadEvent_ThreadEvent;  // BSTEventSink<BSThreadEvent::ThreadEvent>

// BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSThreadEvent_ThreadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSThreadEvent_ThreadEventPtrArray& arArray, BSTEventSinkBSThreadEvent_ThreadEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSThreadEvent_ThreadEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSThreadEvent_ThreadEvent

// @f4 0x141b1d260  bscore/BSTArray.inl:43
namespace BSThreadEvent { struct ThreadEvent; }
template BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x141b1d2a0  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
namespace BSThreadEvent { struct ThreadEvent; }
template BSTEventSource<BSThreadEvent::ThreadEvent>::BSTEventSource();

// @f4 0x141b1d380  bscore/BSThread.cpp:35
namespace ns_BSThreadEvent_Source_ctor {
// plain data here: this function runs the constructors or destructors itself
struct BSTArrayBase { uint32_t size; };
class BSTArrayHeapAllocator { public: void* data; uint32_t capacity; };
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
extern const void* const BSThreadEvent_Source_vftable[];

namespace BSThreadEvent {
namespace {

struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Source {
    Source();

    const void* const* vftable;
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
    uint8_t pad59[7];
};

// src: PC_PDB_2019 0x141b1d380
Source::Source() : notifying(false)
{
    void* storage = reinterpret_cast<uint8_t*>(this) + 0x60;
    BSTSingletonSDMBase_pinstanceS_BSThreadEvent = storage ? reinterpret_cast<uint8_t*>(storage) - 0x60 : nullptr;
    vftable = BSThreadEvent_Source_vftable;
}

}
}
}   // namespace ns_BSThreadEvent_Source_ctor

// @f4 0x141b1d430  bscore/BSTArray.inl:155
namespace BSThreadEvent { struct ThreadEvent; }
template BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x141b1d490
namespace BSThreadEvent { struct ThreadEvent; }
template BSTEventSource<BSThreadEvent::ThreadEvent>::~BSTEventSource();

// @f4 0x141b1d5d0
namespace ns_BSThreadEvent_Source_scalar_deleting_dtor {
struct Source;

struct Source
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSThreadEvent_Source_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTEventSource_BSThreadEvent_ThreadEvent_dtor(void*, int);

void* BSThreadEvent_Source_scalar_deleting_dtor(Source* apArg1, int apArg2)
{
    apArg1->m0 = BSThreadEvent_Source_vftable;
    BSTSingletonSDMBase_pinstanceS_BSThreadEvent = 0;
    BSTEventSource_BSThreadEvent_ThreadEvent_dtor(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSThreadEvent_Source_scalar_deleting_dtor

// @f4 0x141b1d640  bscore/BSTArray.inl:584
template<class T0> class BSTEventSink;
namespace BSThreadEvent { struct ThreadEvent; }
template unsigned int BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BSThreadEvent::ThreadEvent>* const&);

// @f4 0x141b1d6a0  bscore/BSTArray.inl:731
template<class T0> class BSTEventSink;
namespace BSThreadEvent { struct ThreadEvent; }
template unsigned int BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x141b1d6e0  bscore/BSTArray.inl:1188
template<class T0> class BSTEventSink;
namespace BSThreadEvent { struct ThreadEvent; }
template void BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x141b1d740  bscore/bstsingleton.h:184
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
void* BSThreadEvent_Source_ctor(void*);

void BSTSingletonSDM_InitSDM_BSThreadEvent()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent = BSThreadEvent_Source_ctor(BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer);
    }
}

// @f4 0x141b1d770  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSThreadEvent;
void* BSThreadEvent_Source_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSThreadEvent()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent = BSThreadEvent_Source_ctor(BSTSingletonSDMOpStaticBuffer_BSThreadEvent_Source_QBuffer_cBuffer);
    }
}

// @f4 0x141b1d7a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSThreadEvent {
// BSThreadEvent::`anonymous_namespace'::Source: the singleton object (destroyed through its virtual destructor).
class Source {
public:
    virtual ~Source();
};

extern Source* BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSThreadEvent::`anonymous_namespace'::Source,BSTSingletonSDMOpStaticBuffer>
struct BSThreadEvent_Anonymous_namespace_SourceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSThreadEvent_Anonymous_namespace_SourceSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global->~Source();
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSThreadEvent

// @f4 0x141b1d7d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSThreadEvent {
// BSThreadEvent::`anonymous_namespace'::Source: the singleton object (destroyed through its virtual destructor).
class Source {
public:
    virtual ~Source();
};

extern Source* BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSThreadEvent::`anonymous_namespace'::Source,BSTSingletonSDMOpStaticBuffer<BSThreadEvent::`anonymous_namespace'::Source>>>
struct BSThreadEvent_Anonymous_namespace_SourceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSThreadEvent_Anonymous_namespace_SourceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global->~Source();
        BSTSingletonSDMBase_pinstanceS_BSThreadEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSThreadEvent

// @f4 0x141b1d800  bscore/BSTArray.inl:1478
template<class T0> class BSTEventSink;
namespace BSThreadEvent { struct ThreadEvent; }
template void BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x141b1d830  bscore/bstevent.h:207
namespace BSThreadEvent { struct ThreadEvent; }
template void BSTEventSource<BSThreadEvent::ThreadEvent>::Notify(const BSThreadEvent::ThreadEvent&);

// @f4 0x141b1db80  bscore/bstevent.h:131
namespace BSThreadEvent { struct ThreadEvent; }
template void BSTEventSource<BSThreadEvent::ThreadEvent>::RegisterSink(BSTEventSink<BSThreadEvent::ThreadEvent>*);

// @f4 0x141b1dd30  bscore/BSTArray.inl:1146
template<class T0> class BSTEventSink;
namespace BSThreadEvent { struct ThreadEvent; }
template void BSTArray<BSTEventSink<BSThreadEvent::ThreadEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x141b1dd90  bscore/bstevent.h:166
namespace BSThreadEvent { struct ThreadEvent; }
template void BSTEventSource<BSThreadEvent::ThreadEvent>::UnregisterSink(BSTEventSink<BSThreadEvent::ThreadEvent>*);
