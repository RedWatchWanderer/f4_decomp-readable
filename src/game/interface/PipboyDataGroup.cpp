// Functions of game/interface/PipboyDataGroup in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Part.h"
#include "shared/PipboyValue.h"
#include "types/PipboyThrottleManager.h"
#include "shared/PipboyDataGroup.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0> class BSTEventSink;
struct PipboyValueChangedEvent;

// @f4 0x140c05010  game/interface/PipboyDataGroup.cpp:26
namespace ns_PipboyDataGroup_ctor {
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

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

// A change to a Pipboy value.  src: modding community (Buffout 4 PDB, name)
struct PipboyValueChangedEvent;

// A group of Pipboy values that sends their changes together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value);
    virtual ~PipboyDataGroup();

    BSCriticalSection PipboyDataMutex;
    PipboyThrottleManager* rThrottleManager;
    PipboyValue* rRootValue;
};

// src: modding community (Buffout 4 PDB)
PipboyDataGroup::PipboyDataGroup(PipboyThrottleManager& throttleManager, PipboyValue& value)
    : rThrottleManager(&throttleManager), rRootValue(&value)
{
}
}   // namespace ns_PipboyDataGroup_ctor

// @f4 0x140c050c0  game/interface/PipboyDataGroup.cpp:44
extern void* imp_LeaveCriticalSection;
extern void* imp_EnterCriticalSection;

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void PipboyDataGroup_Clear(char* self)
{
    reinterpret_cast<PipboyDataGroup*>(self)->DoClearSink();
    reinterpret_cast<void (*)(char*)>(imp_EnterCriticalSection)((self + 0x60));
    reinterpret_cast<PipboyDataGroup*>(self)->DoClearData();
    reinterpret_cast<void (*)(char*)>(imp_LeaveCriticalSection)((self + 0x60));
}

// @f4 0x140c05110  game/interface/PipboyDataGroup.cpp:31
namespace ns_PipboyDataGroup_LockDataGroup {
struct PipboyDataGroup;

struct PipboyDataGroup
{
    uint8_t pad0[0x60];
    unsigned char PipboyDataMutex[0x28]; // +0x60
    void LockDataGroup();
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

void PipboyDataGroup::LockDataGroup()
{
    EnterCriticalSection(PipboyDataMutex);
}
}   // namespace ns_PipboyDataGroup_LockDataGroup

// @f4 0x140c05130  game/interface/PipboyDataGroup.cpp:36
namespace ns_PipboyDataGroup_UnlockDataGroup {
struct PipboyDataGroup;

struct PipboyDataGroup
{
    uint8_t pad0[0x60];
    unsigned char PipboyDataMutex[0x28]; // +0x60
    void UnlockDataGroup();
};

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void PipboyDataGroup::UnlockDataGroup()
{
    LeaveCriticalSection(PipboyDataMutex);
}
}   // namespace ns_PipboyDataGroup_UnlockDataGroup

// @f4 0x140c05150  game/interface/PipboyDataGroup.cpp:55
namespace ns_PipboyDataGroup_DispatchChanges {
// src: reasoned name
struct PipboyValue {
    char unknown000[0xc];
    bool IsDirtyToGame;
};

struct PipboyValueChangedEvent {};

struct PipboyDataGroup {
    void* unknown000;
    Part part;
    char unknown009[0x87];
    PipboyValue* rRootValue;

    void PipboyDataGroup_DispatchChanges();
};

void BSTEventSource_PipboyValueChangedEvent_Notify(Part* part, const PipboyValueChangedEvent* tag);

// Updates the part when enabled.
void PipboyDataGroup::PipboyDataGroup_DispatchChanges()
{
    if (rRootValue->IsDirtyToGame)
        BSTEventSource_PipboyValueChangedEvent_Notify(&part, &PipboyValueChangedEvent());
}
}   // namespace ns_PipboyDataGroup_DispatchChanges

// @f4 0x140c051b0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PipboyValueChangedEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex,
    const ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent>*,BSTEventSink<PipboyValueChangedEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140c05200  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PipboyValueChangedEvent {
struct BSTArray_BSTEventSink_PipboyValueChangedEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_PipboyValueChangedEvent(BSTArray_BSTEventSink_PipboyValueChangedEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PipboyValueChangedEvent

// @f4 0x140c05250  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PipboyValueChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PipboyValueChangedEvent>*, BSTEventSink<PipboyValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPipboyValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPipboyValueChangedEvent* a, const BSTEventSinkPipboyValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPipboyValueChangedEventPtrArray& arArray, BSTEventSinkPipboyValueChangedEvent*& arValue, BSTEventSinkPipboyValueChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPipboyValueChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PipboyValueChangedEvent_ArrayEqualFunctor

// @f4 0x140c052b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PipboyValueChangedEvent {
struct BSTEventSinkPipboyValueChangedEvent;  // BSTEventSink<PipboyValueChangedEvent>

// BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPipboyValueChangedEventPtrArray& arArray, BSTEventSinkPipboyValueChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPipboyValueChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PipboyValueChangedEvent

// @f4 0x140c05310  bscore/BSTArray.inl:43
template BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x140c05350  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
template BSTEventSource<PipboyValueChangedEvent>::BSTEventSource();

// @f4 0x140c053c0  bscore/BSTArray.inl:155
template BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140c05420
template BSTEventSource<PipboyValueChangedEvent>::~BSTEventSource();

// @f4 0x140c054c0  game/interface/PipboyDataGroup.h:41
uint64_t BSTEventSource_PipboyValueChangedEvent_dtor(uint64_t);

extern unsigned char PipboyDataGroup_vftable[];

uint64_t PipboyDataGroup_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x60) - 0x60) = reinterpret_cast<uintptr_t>(PipboyDataGroup_vftable);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>((self + 0x60)));
    return BSTEventSource_PipboyValueChangedEvent_dtor(self + 0x8);
}

// @f4 0x140c05540
namespace ns_PipboyDataGroup_scalar_deleting_dtor {
struct PipboyDataGroup;

struct PipboyDataGroup
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char PipboyDataMutex[0x28]; // +0x60
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PipboyDataGroup_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* BSTEventSource_PipboyValueChangedEvent_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyDataGroup_scalar_deleting_dtor(PipboyDataGroup* apArg1, int apArg2)
{
    apArg1->m0 = PipboyDataGroup_vftable;
    DeleteCriticalSection(apArg1->PipboyDataMutex);
    BSTEventSource_PipboyValueChangedEvent_dtor(&apArg1->m8);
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
}   // namespace ns_PipboyDataGroup_scalar_deleting_dtor

// @f4 0x140c055b0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
template unsigned int BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<PipboyValueChangedEvent>* const&);

// @f4 0x140c05610  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140c05650  bscore/BSTArray.inl:1188
template void BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140c05690  bscore/BSTArray.inl:1478
template void BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140c056c0  bscore/bstevent.h:207
template void BSTEventSource<PipboyValueChangedEvent>::Notify(const PipboyValueChangedEvent&);

// @f4 0x140c059c0  bscore/BSTArray.inl:1146
template void BSTArray<BSTEventSink<PipboyValueChangedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
