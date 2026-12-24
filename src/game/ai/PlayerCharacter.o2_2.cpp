// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x140ed5ed0
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_ctor {
class BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>
class BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray* BSTEventSourceBSTransformDeltaEventPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BSTEventSourceBSTransformDeltaEvent*));
    return this;
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_ctor

// @f4 0x140ed5f40
namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5f60
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x140ed5f90
namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_ctor

// @f4 0x140ed5fb0
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_ctor {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_TESQuestTarget_BSScrapArrayAllocator_ctor(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_ctor

// @f4 0x140ed6020
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_ctor

// @f4 0x140ed6040
namespace ns_BSTArray_ctor_PlayerCharacter_16 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_16(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_16

// @f4 0x140ed6060
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_ctor

// @f4 0x140ed6080
namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_ctor

// @f4 0x140ed60a0
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_void {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_void(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_void

// @f4 0x140ed60d0
namespace ns_BSTArray_ctor_PlayerCharacter_17 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlayerCharacter_17(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCharacter_17

// @f4 0x140ed60f0
namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_ctor

// @f4 0x140ed6860
namespace ns_BSTDefaultScrapScatterTable_ctor_PlayerCharacter {
void BSTScatterTableBase_ctor_PlayerCharacter(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_PlayerCharacter(void* apThis)
{
	BSTScatterTableBase_ctor_PlayerCharacter(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_PlayerCharacter

// @f4 0x140ed68b0
namespace ns_BSTEventSource_BGSActorCellEvent_ctor {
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
struct LockedLists140ED68B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED68B0();
};

// Starts unlocked with empty lists.
LockedLists140ED68B0::LockedLists140ED68B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BGSActorCellEvent_ctor

// @f4 0x140ed6920
namespace ns_BSTEventSource_BGSActorDeathEvent_ctor {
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
struct LockedLists140ED6920 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6920();
};

// Starts unlocked with empty lists.
LockedLists140ED6920::LockedLists140ED6920() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BGSActorDeathEvent_ctor

// @f4 0x140ed6990
namespace ns_BSTEventSource_BobbleheadCollected_Event_ctor {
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
struct LockedLists140ED6990 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6990();
};

// Starts unlocked with empty lists.
LockedLists140ED6990::LockedLists140ED6990() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BobbleheadCollected_Event_ctor

// @f4 0x140ed6a00
namespace ns_BSTEventSource_Bounty_Event_ctor {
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
struct LockedLists140ED6A00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6A00();
};

// Starts unlocked with empty lists.
LockedLists140ED6A00::LockedLists140ED6A00() : flag(false)
{
}
}   // namespace ns_BSTEventSource_Bounty_Event_ctor

// @f4 0x140ed6a70
namespace ns_BSTEventSource_ChestLooted_Event_ctor {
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
struct LockedLists140ED6A70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6A70();
};

// Starts unlocked with empty lists.
LockedLists140ED6A70::LockedLists140ED6A70() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ChestLooted_Event_ctor

// @f4 0x140ed6ae0
namespace ns_BSTEventSource_CorpseEaten_Event_ctor {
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
struct LockedLists140ED6AE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6AE0();
};

// Starts unlocked with empty lists.
LockedLists140ED6AE0::LockedLists140ED6AE0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CorpseEaten_Event_ctor

// @f4 0x140ed6b50
namespace ns_BSTEventSource_CriticalHitEvent_Event_ctor {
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
struct LockedLists140ED6B50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6B50();
};

// Starts unlocked with empty lists.
LockedLists140ED6B50::LockedLists140ED6B50() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CriticalHitEvent_Event_ctor

// @f4 0x140ed6bc0
namespace ns_BSTEventSource_CustomMarkerUpdate_Event_ctor {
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
struct LockedLists140ED6BC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6BC0();
};

// Starts unlocked with empty lists.
LockedLists140ED6BC0::LockedLists140ED6BC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CustomMarkerUpdate_Event_ctor

// @f4 0x140ed6c30
namespace ns_BSTEventSource_DaysJailed_Event_ctor {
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
struct LockedLists140ED6C30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6C30();
};

// Starts unlocked with empty lists.
LockedLists140ED6C30::LockedLists140ED6C30() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DaysJailed_Event_ctor

// @f4 0x140ed6ca0
namespace ns_BSTEventSource_FatmanDeaths_Event_ctor {
// BSTEventSource_FatmanDeaths_Event_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_FatmanDeaths_Event_ctor();

    Lock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_FatmanDeaths_Event_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_FatmanDeaths_Event_ctor

// @f4 0x140ed6d10
namespace ns_BSTEventSource_FinePaid_Event_ctor {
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
struct LockedLists140ED6D10 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6D10();
};

// Starts unlocked with empty lists.
LockedLists140ED6D10::LockedLists140ED6D10() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FinePaid_Event_ctor

// @f4 0x140ed6d80
namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_ctor {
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
struct LockedLists140ED6D80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6D80();
};

// Starts unlocked with empty lists.
LockedLists140ED6D80::LockedLists140ED6D80() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_ctor

// @f4 0x140ed6df0
namespace ns_BSTEventSource_FusionCoreConsumed_Event_ctor {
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
struct LockedLists140ED6DF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6DF0();
};

// Starts unlocked with empty lists.
LockedLists140ED6DF0::LockedLists140ED6DF0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FusionCoreConsumed_Event_ctor

// @f4 0x140ed6e60
namespace ns_BSTEventSource_FusionCoreEjected_Event_ctor {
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
struct LockedLists140ED6E60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6E60();
};

// Starts unlocked with empty lists.
LockedLists140ED6E60::LockedLists140ED6E60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_FusionCoreEjected_Event_ctor

// @f4 0x140ed6ed0
namespace ns_BSTEventSource_HolotapeStateChanged_Event_ctor {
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
struct LockedLists140ED6ED0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6ED0();
};

// Starts unlocked with empty lists.
LockedLists140ED6ED0::LockedLists140ED6ED0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HolotapeStateChanged_Event_ctor

// @f4 0x140ed6f40
namespace ns_BSTEventSource_InvestmentMade_Event_ctor {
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
struct LockedLists140ED6F40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6F40();
};

// Starts unlocked with empty lists.
LockedLists140ED6F40::LockedLists140ED6F40() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InvestmentMade_Event_ctor

// @f4 0x140ed6fb0
namespace ns_BSTEventSource_ItemCrafted_Event_ctor {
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
struct LockedLists140ED6FB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6FB0();
};

// Starts unlocked with empty lists.
LockedLists140ED6FB0::LockedLists140ED6FB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ItemCrafted_Event_ctor

// @f4 0x140ed7020
namespace ns_BSTEventSource_ItemPickpocketed_Event_ctor {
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
struct LockedLists140ED7020 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7020();
};

// Starts unlocked with empty lists.
LockedLists140ED7020::LockedLists140ED7020() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ItemPickpocketed_Event_ctor

// @f4 0x140ed7090
namespace ns_BSTEventSource_ItemSteal_Event_ctor {
// BSTEventSource_ItemSteal_Event_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_ItemSteal_Event_ctor();

    Lock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_ItemSteal_Event_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_ItemSteal_Event_ctor

// @f4 0x140ed7100
namespace ns_BSTEventSource_JailEscape_Event_ctor {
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
struct LockedLists140ED7100 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7100();
};

// Starts unlocked with empty lists.
LockedLists140ED7100::LockedLists140ED7100() : flag(false)
{
}
}   // namespace ns_BSTEventSource_JailEscape_Event_ctor

// @f4 0x140ed7170
namespace ns_BSTEventSource_Jailing_Event_ctor {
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
struct LockedLists140ED7170 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7170();
};

// Starts unlocked with empty lists.
LockedLists140ED7170::LockedLists140ED7170() : flag(false)
{
}
}   // namespace ns_BSTEventSource_Jailing_Event_ctor

// @f4 0x140ed71e0
namespace ns_BSTEventSource_JunkItemFound_Event_ctor {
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
struct LockedLists140ED71E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED71E0();
};

// Starts unlocked with empty lists.
LockedLists140ED71E0::LockedLists140ED71E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_JunkItemFound_Event_ctor

// @f4 0x140ed7250
namespace ns_BSTEventSource_LevelIncrease_Event_ctor {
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
struct LockedLists140ED7250 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7250();
};

// Starts unlocked with empty lists.
LockedLists140ED7250::LockedLists140ED7250() : flag(false)
{
}
}   // namespace ns_BSTEventSource_LevelIncrease_Event_ctor

// @f4 0x140ed72c0
namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_ctor {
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
struct LockedLists140ED72C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED72C0();
};

// Starts unlocked with empty lists.
LockedLists140ED72C0::LockedLists140ED72C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_ctor

// @f4 0x140ed7330
namespace ns_BSTEventSource_MineDisarmed_Event_ctor {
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
struct LockedLists140ED7330 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7330();
};

// Starts unlocked with empty lists.
LockedLists140ED7330::LockedLists140ED7330() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MineDisarmed_Event_ctor

// @f4 0x140ed73a0
namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_ctor {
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
struct LockedLists140ED73A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED73A0();
};

// Starts unlocked with empty lists.
LockedLists140ED73A0::LockedLists140ED73A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_ctor

// @f4 0x140ed7410
namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_ctor {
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
struct LockedLists140ED7410 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7410();
};

// Starts unlocked with empty lists.
LockedLists140ED7410::LockedLists140ED7410() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_ctor

// @f4 0x140ed7480
namespace ns_BSTEventSource_PlayerAddicted_Event_ctor {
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
struct LockedLists140ED7480 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7480();
};

// Starts unlocked with empty lists.
LockedLists140ED7480::LockedLists140ED7480() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerAddicted_Event_ctor

// @f4 0x140ed74f0
namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_ctor {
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
struct LockedLists140ED74F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED74F0();
};

// Starts unlocked with empty lists.
LockedLists140ED74F0::LockedLists140ED74F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_ctor

// @f4 0x140ed7560
namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_ctor {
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
struct LockedLists140ED7560 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7560();
};

// Starts unlocked with empty lists.
LockedLists140ED7560::LockedLists140ED7560() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_ctor

// @f4 0x140ed75d0
namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_ctor {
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
struct LockedLists140ED75D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED75D0();
};

// Starts unlocked with empty lists.
LockedLists140ED75D0::LockedLists140ED75D0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_ctor

// @f4 0x140ed7640
namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_ctor {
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
struct LockedLists140ED7640 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7640();
};

// Starts unlocked with empty lists.
LockedLists140ED7640::LockedLists140ED7640() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_ctor

// @f4 0x140ed76b0
namespace ns_BSTEventSource_PoisonedWeapon_Event_ctor {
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
struct LockedLists140ED76B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED76B0();
};

// Starts unlocked with empty lists.
LockedLists140ED76B0::LockedLists140ED76B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PoisonedWeapon_Event_ctor

// @f4 0x140ed7720
namespace ns_BSTEventSource_RelationshipChange_Event_ctor {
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
struct LockedLists140ED7720 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7720();
};

// Starts unlocked with empty lists.
LockedLists140ED7720::LockedLists140ED7720() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RelationshipChange_Event_ctor

// @f4 0x140ed7790
namespace ns_BSTEventSource_RicochetHit_Event_ctor {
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
struct LockedLists140ED7790 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7790();
};

// Starts unlocked with empty lists.
LockedLists140ED7790::LockedLists140ED7790() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RicochetHit_Event_ctor

// @f4 0x140ed7800
namespace ns_BSTEventSource_SandmanKill_Event_ctor {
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
struct LockedLists140ED7800 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7800();
};

// Starts unlocked with empty lists.
LockedLists140ED7800::LockedLists140ED7800() : flag(false)
{
}
}   // namespace ns_BSTEventSource_SandmanKill_Event_ctor

// @f4 0x140ed7870
namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_ctor {
// BSTEventSource_SpeechChallengeSucceeded_Event_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_SpeechChallengeSucceeded_Event_ctor();

    Lock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_SpeechChallengeSucceeded_Event_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_ctor

// @f4 0x140ed78e0
namespace ns_BSTEventSource_TerminalHacked_Event_ctor {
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
struct LockedLists140ED78E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED78E0();
};

// Starts unlocked with empty lists.
LockedLists140ED78E0::LockedLists140ED78E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TerminalHacked_Event_ctor

// @f4 0x140ed7950
namespace ns_BSTEventSource_TravelMarkerStateChange_Event_ctor {
// BSTEventSource_TravelMarkerStateChange_Event_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_TravelMarkerStateChange_Event_ctor();

    Lock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_TravelMarkerStateChange_Event_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_TravelMarkerStateChange_Event_ctor

// @f4 0x140ed79c0
namespace ns_BSTEventSource_WeaponAttack_Event_ctor {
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
struct LockedLists140ED79C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED79C0();
};

// Starts unlocked with empty lists.
LockedLists140ED79C0::LockedLists140ED79C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_WeaponAttack_Event_ctor

// @f4 0x140ed7a30
namespace ns_BSTEventSource_PositionPlayerEvent_ctor {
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
struct LockedLists140ED7A30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7A30();
};

// Starts unlocked with empty lists.
LockedLists140ED7A30::LockedLists140ED7A30() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_ctor

// @f4 0x140ed7c20
namespace ns_BSTHashMapBase_ctor_PlayerCharacter {
void BSTScatterTableBase_ctor_PlayerCharacter(void*);

void* BSTHashMapBase_ctor_PlayerCharacter(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_PlayerCharacter(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_PlayerCharacter

// @f4 0x140ed7de0
namespace ns_BSTScatterTableBase_ctor_PlayerCharacter {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_239;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_239),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_PlayerCharacter

// @f4 0x140ed8210
namespace ns_BSTScatterTableScrapAllocator_ctor_PlayerCharacter {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_PlayerCharacter(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_PlayerCharacter

// @f4 0x140ed8250
namespace ns_BSTScrapHashMap_ctor_PlayerCharacter {
void BSTScatterTableBase_ctor_PlayerCharacter(void*);

void* BSTScrapHashMap_ctor_PlayerCharacter(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_PlayerCharacter(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_PlayerCharacter

// @f4 0x140ed8270
namespace ns_BSTSmallArray_MagicItem_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_MagicItem_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_MagicItem_4_ctor

// @f4 0x140ed8380
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ctor {
// addr: 0x140ed8400
// src: public symbol PC_PDB_2019 0x140ed8400
// BSTValueEventSource<PlayerCommandTypeEvent>::BSTValueEventSource<PlayerCommandTypeEvent>(arValue)

struct EventSource_140ed8400;

extern "C" {
extern EventSource_140ed8400* BSTSingletonSDMBase_pinstanceS_178;
extern char* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_77[];
extern void* BSTValueEventSource_PlayerAutoAimActorEvent_vftable[];
}

// BSTGlobalEvent::EventSource ctor, BSTEventSource::RegisterSink, BSTValueEventSource::BroadcastEvent
extern EventSource_140ed8400* BSTGlobalEvent_EventSource_ctor_HUDDataModel_3(void* self, void* arg);
extern void BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink(void* source, void* sink);
extern void BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(void* self);

enum COMMAND_TYPE {
    COMMAND_TYPE_NONE = 0
};

template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

struct BSTValueEventSource_140ed8400 {
    void** vtable;
    BSTOptional<COMMAND_TYPE> Option;
    BSSpinLock DataLock;
};

BSTValueEventSource_140ed8400* BSTValueEventSource_PlayerAutoAimActorEvent_ctor(BSTValueEventSource_140ed8400* self, const COMMAND_TYPE& arValue) {
    self->vtable = BSTValueEventSource_PlayerAutoAimActorEvent_vftable;
    BSTOptional<COMMAND_TYPE>& option = self->Option;
    option.hasValue = false;
    option.value = arValue;
    option.hasValue = true;
    self->DataLock.owningThread = 0;
    self->DataLock.lockCount = 0;
    self->DataLock;
    EventSource_140ed8400* source = BSTSingletonSDMBase_pinstanceS_178;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_HUDDataModel_3(BSTSingletonSDMOpStaticBuffer_cBuffer_77, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_178 = source;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink((char*)source + 0x10, self);
    BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(self);
    return self;
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ctor

// @f4 0x140ed8400
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ctor {
// addr: 0x140ed8400
// src: public symbol PC_PDB_2019 0x140ed8400
// BSTValueEventSource<PlayerCommandTypeEvent>::BSTValueEventSource<PlayerCommandTypeEvent>(arValue)

struct EventSource_140ed8400;

extern "C" {
extern EventSource_140ed8400* BSTSingletonSDMBase_pinstanceS_239;
extern char* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_137[];
extern void* BSTValueEventSource_PlayerCommandTypeEvent_vftable[];
}

// BSTGlobalEvent::EventSource ctor, BSTEventSource::RegisterSink, BSTValueEventSource::BroadcastEvent
extern EventSource_140ed8400* BSTGlobalEvent_EventSource_ctor_HUDRolloverModel_7(void* self, void* arg);
extern void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink(void* source, void* sink);
extern void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(void* self);

enum COMMAND_TYPE {
    COMMAND_TYPE_NONE = 0
};

template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

struct BSTValueEventSource_140ed8400 {
    void** vtable;
    BSTOptional<COMMAND_TYPE> Option;
    BSSpinLock DataLock;
};

BSTValueEventSource_140ed8400* BSTValueEventSource_PlayerCommandTypeEvent_ctor(BSTValueEventSource_140ed8400* self, const COMMAND_TYPE& arValue) {
    self->vtable = BSTValueEventSource_PlayerCommandTypeEvent_vftable;
    BSTOptional<COMMAND_TYPE>& option = self->Option;
    option.hasValue = false;
    option.value = arValue;
    option.hasValue = true;
    self->DataLock.owningThread = 0;
    self->DataLock.lockCount = 0;
    self->DataLock;
    EventSource_140ed8400* source = BSTSingletonSDMBase_pinstanceS_239;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_HUDRolloverModel_7(BSTSingletonSDMOpStaticBuffer_cBuffer_137, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_239 = source;
    }
    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink((char*)source + 0x10, self);
    BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(self);
    return self;
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ctor

// @f4 0x140ed84f0
namespace ns_NiTMap_unsigned_int_unsigned_char_ctor {
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_u_int64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_u_int64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@IE@@6B@)
template <>
NiTMap<unsigned int, unsigned char>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char> >, unsigned int, unsigned char>(hashSize)
{
}
}   // namespace ns_NiTMap_unsigned_int_unsigned_char_ctor

// @f4 0x140ed8550
namespace ns_NiTMapBase_ctor_PlayerCharacter {
extern "C" void *NiMalloc_u_int64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_PlayerCharacter(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_PlayerCharacter(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &NiTMapBase_vftable_8;
    this->size = 0;

    void *table = NiMalloc_u_int64(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_PlayerCharacter

// @f4 0x140ed8660
namespace ns_CheckForQuestTargetsUpdateFunctor_ctor {
void ConditionCheckParams_ctor_void(void* self) throw();

struct Holder
{
    void* object;       // 0x00
    uint32_t valid;     // 0x08
    uint32_t pad0c;
    char member[0x20];  // 0x10
};

Holder* CheckForQuestTargetsUpdateFunctor_ctor(Holder* self, void* object)
{
    self->object = object;
    ConditionCheckParams_ctor_void(&self->member);
    self->valid = self->object != 0;
    return self;
}
}   // namespace ns_CheckForQuestTargetsUpdateFunctor_ctor

// @f4 0x140ed8d00
namespace ns_HandleDetail_AsKeyStorage_dtor_PlayerCharacter {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct RefCountedData {
    volatile long refCount;
};

void VatsEffectTarget_dtor(RefCountedData* data);

struct RefHolder {
    uint64_t unk00;
    RefCountedData* data;
};

void HandleDetail_AsKeyStorage_dtor_PlayerCharacter(RefHolder* holder)
{
    RefCountedData* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        VatsEffectTarget_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_PlayerCharacter

// @f4 0x140ed8d60
namespace ns_BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSMovementDataChangedEvent_dtor

// @f4 0x140ed8d90
namespace ns_BSScrapArray_BSTEventSource_BSTransformDeltaEvent_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTEventSource_BSTransformDeltaEvent_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTEventSource_BSTransformDeltaEvent_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSTransformDeltaEvent_dtor

// @f4 0x140ed8dc0
namespace ns_BSScrapArray_TESQuestTarget_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_TESQuestTarget_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_TESQuestTarget_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_TESQuestTarget_dtor

// @f4 0x140ed8e10
namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerCharacter {
extern "C" {
    void PlayerControllerXSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_dtor_PlayerCharacter(void* param) {
    PlayerControllerXSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerCharacter

// @f4 0x140ed8e80
namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerCharacter_2 {
extern "C" {
    void PlayerControllerYSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_dtor_PlayerCharacter_2(void* param) {
    PlayerControllerYSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerCharacter_2

// @f4 0x140ed8ef0
namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerCharacter_3 {
extern "C" {
    void PlayerFirstSpeedSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_dtor_PlayerCharacter_3(void* param) {
    PlayerFirstSpeedSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerCharacter_3

// @f4 0x140ed8f20
namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerCharacter_4 {
extern const unsigned char BSAnimationGraphChannel_vftable[];

extern "C" void PlayerPitchDeltaSmoothedChannel_Actor_float_dtor(void* pChannel);
extern "C" void BSFixedString_dtor(void* pString);

struct BSFixedString {
	const void* pData;
};

struct PlayerPitchDeltaChannel {
	char data[8];
};

struct AnimGraphDataChannel {
	void* vftable;
	char reserved08[8];
	BSFixedString channelName;
	char reserved18[8];
	PlayerPitchDeltaChannel pitchDelta;
};

// BSTAnimationGraphDataChannel<Actor,float,PlayerPitchDeltaSmoothedChannel>::~BSTAnimationGraphDataChannel
// src: PDB 1.10.155
void BSTAnimationGraphDataChannel_dtor_PlayerCharacter_4(AnimGraphDataChannel* thisChannel)
{
	PlayerPitchDeltaSmoothedChannel_Actor_float_dtor(&thisChannel->pitchDelta);
	thisChannel->vftable = (void*)BSAnimationGraphChannel_vftable;
	BSFixedString_dtor(&thisChannel->channelName);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_PlayerCharacter_4

// @f4 0x140ed8f50
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSActorCellEventPtrArray::BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ed8f90
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSActorDeathEventPtrArray::BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ed8fd0
namespace ns_BSTArray_dtor_PlayerCharacter {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBobbleheadCollected_EventPtrArray::BSTArray_dtor_PlayerCharacter()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter

// @f4 0x140ed9010
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBounty_EventPtrArray::BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9050
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkChestLooted_EventPtrArray::BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9090
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCorpseEaten_EventPtrArray::BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed90d0
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCriticalHitEvent_EventPtrArray::BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9110
namespace ns_BSTArray_dtor_PlayerCharacter_2 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCustomMarkerUpdate_EventPtrArray::BSTArray_dtor_PlayerCharacter_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_2

// @f4 0x140ed9150
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDaysJailed_EventPtrArray::BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9190
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFatmanDeaths_EventPtrArray::BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed91d0
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFinePaid_EventPtrArray::BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9210
namespace ns_BSTArray_dtor_PlayerCharacter_3 {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::BSTArray_dtor_PlayerCharacter_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_3

// @f4 0x140ed9250
namespace ns_BSTArray_dtor_PlayerCharacter_4 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFusionCoreConsumed_EventPtrArray::BSTArray_dtor_PlayerCharacter_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_4

// @f4 0x140ed9290
namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkFusionCoreEjected_EventPtrArray::BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed92d0
namespace ns_BSTArray_dtor_PlayerCharacter_5 {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHolotapeStateChanged_EventPtrArray::BSTArray_dtor_PlayerCharacter_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_5

// @f4 0x140ed9310
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInvestmentMade_EventPtrArray::BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9350
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkItemCrafted_EventPtrArray::BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9390
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkItemPickpocketed_EventPtrArray::BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed93d0
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkItemSteal_EventPtrArray::BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9410
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkJailEscape_EventPtrArray::BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9450
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkJailing_EventPtrArray::BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9490
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkJunkItemFound_EventPtrArray::BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed94d0
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLevelIncrease_EventPtrArray::BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9510
namespace ns_BSTArray_dtor_PlayerCharacter_6 {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::BSTArray_dtor_PlayerCharacter_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_6

// @f4 0x140ed9550
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMineDisarmed_EventPtrArray::BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9590
namespace ns_BSTArray_dtor_PlayerCharacter_7 {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMysteriousStrangerVisits_EventPtrArray::BSTArray_dtor_PlayerCharacter_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_7

// @f4 0x140ed95d0
namespace ns_BSTArray_dtor_PlayerCharacter_8 {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::BSTArray_dtor_PlayerCharacter_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_8

// @f4 0x140ed9610
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerAddicted_EventPtrArray::BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9650
namespace ns_BSTArray_dtor_PlayerCharacter_9 {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::BSTArray_dtor_PlayerCharacter_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_9

// @f4 0x140ed9690
namespace ns_BSTArray_dtor_PlayerCharacter_10 {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::BSTArray_dtor_PlayerCharacter_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_10

// @f4 0x140ed96d0
namespace ns_BSTArray_dtor_PlayerCharacter_11 {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_11();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerInDialogueChanged_EventPtrArray::BSTArray_dtor_PlayerCharacter_11()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_11

// @f4 0x140ed9710
namespace ns_BSTArray_dtor_PlayerCharacter_12 {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerLifeStateChanged_EventPtrArray::BSTArray_dtor_PlayerCharacter_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_12

// @f4 0x140ed9750
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPoisonedWeapon_EventPtrArray::BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9790
namespace ns_BSTArray_dtor_PlayerCharacter_13 {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_13();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRelationshipChange_EventPtrArray::BSTArray_dtor_PlayerCharacter_13()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_13

// @f4 0x140ed97d0
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRicochetHit_EventPtrArray::BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9810
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSandmanKill_EventPtrArray::BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9850
namespace ns_BSTArray_dtor_PlayerCharacter_14 {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_14();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::BSTArray_dtor_PlayerCharacter_14()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_14

// @f4 0x140ed9890
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTerminalHacked_EventPtrArray::BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed98d0
namespace ns_BSTArray_dtor_PlayerCharacter_15 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_15();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTravelMarkerStateChange_EventPtrArray::BSTArray_dtor_PlayerCharacter_15()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_15

// @f4 0x140ed9910
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWeaponAttack_EventPtrArray::BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9950
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPositionPlayerEventPtrArray::BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9990
namespace ns_BSTArray_dtor_PlayerCharacter_16 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_PlayerCharacter_16();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_PlayerCharacter_16()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_16

// @f4 0x140ed99c0
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator_dtor

// @f4 0x140ed99f0
namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_dtor {
struct ImageSpaceModifierInstanceForm;  // ImageSpaceModifierInstanceForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ImageSpaceModifierInstanceForm*, BSTArrayHeapAllocator>
struct ImageSpaceModifierInstanceFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ImageSpaceModifierInstanceFormPtrArray::BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9a30
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor {
// BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x140ed9a70
namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_dtor {
struct TESImageSpaceModifier;  // TESImageSpaceModifier
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESImageSpaceModifier*, BSTArrayHeapAllocator>
struct TESImageSpaceModifierPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESImageSpaceModifierPtrArray::BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9ab0
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESQuestTarget_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESQuestTarget_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_dtor

// @f4 0x140ed9ae0
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleIntInt;  // BSTTuple<int,int>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleIntIntArray::BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9b20
namespace ns_BSTArray_dtor_PlayerCharacter_17 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_17();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray::BSTArray_dtor_PlayerCharacter_17()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_17

// @f4 0x140ed9b60
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; uint64_t unk08; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9bd0
namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_dtor {
struct BSTTupleNiPoint3AITimeStamp;  // BSTTuple<NiPoint3,AITimeStamp>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<NiPoint3,AITimeStamp>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleNiPoint3AITimeStampArray::BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9c10
namespace ns_BSTArray_dtor_PlayerCharacter_18 {
struct BSPointerHandleProjectileBSUntypedPointerHandle215;  // BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleProjectileBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlayerCharacter_18();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleProjectileBSUntypedPointerHandle215Array::BSTArray_dtor_PlayerCharacter_18()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlayerCharacter_18

// @f4 0x140ed9c50
namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_dtor {
void BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_dtor

// @f4 0x140ed9c80
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_dtor {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBezierCurve_SampleArray::BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_dtor

// @f4 0x140eda3a0
namespace ns_BSTEventSource_BGSActorCellEvent_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// A heap array whose elements need no destruction.
struct Array
{
    // Destructor body: frees the storage.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Lists
{
    void BSTEventSource_BGSActorCellEvent_dtor();

    uint64_t        unk00;
    Array first;  // 0x08
    Array second; // 0x20
    Array third;  // 0x38
};

// Destructor: frees the three arrays.
void Lists::BSTEventSource_BGSActorCellEvent_dtor()
{
    third.Destroy();
    second.Destroy();
    first.Destroy();
}
}   // namespace ns_BSTEventSource_BGSActorCellEvent_dtor

// @f4 0x140eda440
namespace ns_BSTEventSource_BGSActorDeathEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BGSActorDeathEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BGSActorDeathEvent_dtor

// @f4 0x140eda4e0
namespace ns_BSTEventSource_BobbleheadCollected_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BobbleheadCollected_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BobbleheadCollected_Event_dtor

// @f4 0x140eda580
namespace ns_BSTEventSource_Bounty_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_Bounty_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_Bounty_Event_dtor

// @f4 0x140eda620
namespace ns_BSTEventSource_ChestLooted_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ChestLooted_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ChestLooted_Event_dtor

// @f4 0x140eda6c0
namespace ns_BSTEventSource_CorpseEaten_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CorpseEaten_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_CorpseEaten_Event_dtor

// @f4 0x140eda760
namespace ns_BSTEventSource_CriticalHitEvent_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CriticalHitEvent_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_CriticalHitEvent_Event_dtor

// @f4 0x140eda800
namespace ns_BSTEventSource_CustomMarkerUpdate_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CustomMarkerUpdate_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_CustomMarkerUpdate_Event_dtor

// @f4 0x140eda8a0
namespace ns_BSTEventSource_DaysJailed_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_DaysJailed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_DaysJailed_Event_dtor

// @f4 0x140eda940
namespace ns_BSTEventSource_FatmanDeaths_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FatmanDeaths_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FatmanDeaths_Event_dtor

// @f4 0x140eda9e0
namespace ns_BSTEventSource_FinePaid_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FinePaid_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FinePaid_Event_dtor

// @f4 0x140edaa80
namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FirstThirdPersonSwitch_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_dtor

// @f4 0x140edab20
namespace ns_BSTEventSource_FusionCoreConsumed_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FusionCoreConsumed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_FusionCoreConsumed_Event_dtor

// @f4 0x140edabc0
namespace ns_BSTEventSource_FusionCoreEjected_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_FusionCoreEjected_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_FusionCoreEjected_Event_dtor

// @f4 0x140edac60
namespace ns_BSTEventSource_HolotapeStateChanged_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HolotapeStateChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_HolotapeStateChanged_Event_dtor

// @f4 0x140edad00
namespace ns_BSTEventSource_InvestmentMade_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InvestmentMade_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_InvestmentMade_Event_dtor

// @f4 0x140edada0
namespace ns_BSTEventSource_ItemCrafted_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ItemCrafted_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_ItemCrafted_Event_dtor

// @f4 0x140edae40
namespace ns_BSTEventSource_ItemPickpocketed_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ItemPickpocketed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_ItemPickpocketed_Event_dtor

// @f4 0x140edaee0
namespace ns_BSTEventSource_ItemSteal_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ItemSteal_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_ItemSteal_Event_dtor

// @f4 0x140edaf80
namespace ns_BSTEventSource_JailEscape_Event_dtor {

struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_JailEscape_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}

}   // namespace ns_BSTEventSource_JailEscape_Event_dtor

// @f4 0x140edb020
namespace ns_BSTEventSource_Jailing_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_Jailing_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_Jailing_Event_dtor

// @f4 0x140edb0c0
namespace ns_BSTEventSource_JunkItemFound_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_JunkItemFound_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_JunkItemFound_Event_dtor

// @f4 0x140edb160
namespace ns_BSTEventSource_LevelIncrease_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_LevelIncrease_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_LevelIncrease_Event_dtor

// @f4 0x140edb200
namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_LocationMarkerArrayUpdate_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_dtor

// @f4 0x140edb2a0
namespace ns_BSTEventSource_MineDisarmed_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MineDisarmed_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MineDisarmed_Event_dtor

// @f4 0x140edb340
namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MysteriousStrangerVisits_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_dtor

// @f4 0x140edb3e0
namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerActiveEffectChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_dtor

// @f4 0x140edb480
namespace ns_BSTEventSource_PlayerAddicted_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerAddicted_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerAddicted_Event_dtor

// @f4 0x140edb520
namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerCharacterQuestEvent_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_dtor

// @f4 0x140edb5c0
namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerDifficultySettingChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_dtor

// @f4 0x140edb660
namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerInDialogueChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_dtor

// @f4 0x140edb700
namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PlayerLifeStateChanged_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_dtor

// @f4 0x140edb7a0
namespace ns_BSTEventSource_PoisonedWeapon_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PoisonedWeapon_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PoisonedWeapon_Event_dtor

// @f4 0x140edb840
namespace ns_BSTEventSource_RelationshipChange_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_RelationshipChange_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_RelationshipChange_Event_dtor

// @f4 0x140edb8e0
namespace ns_BSTEventSource_RicochetHit_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_RicochetHit_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_RicochetHit_Event_dtor

// @f4 0x140edb980
namespace ns_BSTEventSource_SandmanKill_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_SandmanKill_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_SandmanKill_Event_dtor

// @f4 0x140edba20
namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_SpeechChallengeSucceeded_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_dtor

// @f4 0x140edbac0
namespace ns_BSTEventSource_TerminalHacked_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_TerminalHacked_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_TerminalHacked_Event_dtor

// @f4 0x140edbb60
namespace ns_BSTEventSource_TravelMarkerStateChange_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_TravelMarkerStateChange_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_TravelMarkerStateChange_Event_dtor

// @f4 0x140edbc00
namespace ns_BSTEventSource_WeaponAttack_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_WeaponAttack_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_WeaponAttack_Event_dtor

// @f4 0x140edbca0
namespace ns_BSTEventSource_PositionPlayerEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PositionPlayerEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_dtor

// @f4 0x140edbea0
namespace ns_BSTScatterTableBase_dtor_PlayerCharacter {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_u_int_SayOnceTimeStampStruct(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_PlayerCharacter(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_u_int_SayOnceTimeStampStruct(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PlayerCharacter

// @f4 0x140edbf60
namespace ns_BSTScatterTableBase_dtor_PlayerCharacter_2 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESQuest_QuestTargetArray(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_PlayerCharacter_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESQuest_QuestTargetArray(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_PlayerCharacter_2

// @f4 0x140edc020
namespace ns_BSTScatterTableBase_dtor_PlayerCharacter_3 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_TESFaction_CrimeGoldStruct(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_PlayerCharacter_3(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_TESFaction_CrimeGoldStruct(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PlayerCharacter_3

// @f4 0x140edc0e0
namespace ns_BSTScatterTableBase_dtor_PlayerCharacter_4 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESFaction_FriendshipFactionsStruct(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_PlayerCharacter_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESFaction_FriendshipFactionsStruct(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_PlayerCharacter_4

// @f4 0x140edc1a0
namespace ns_BSTScatterTableBase_dtor_PlayerCharacter_5 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESFaction_StolenItemValueStruct(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_PlayerCharacter_5(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESFaction_StolenItemValueStruct(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_PlayerCharacter_5

// @f4 0x140edc290
namespace ns_BSTScatterTableDefaultKVStorage_dtor_PlayerCharacter {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct RefCountedData_140edc290 {
    volatile long refCount;
};

void VatsEffectTarget_dtor(RefCountedData_140edc290* data);

struct RefHolder_140edc290 {
    uint64_t unk00;
    RefCountedData_140edc290* data;
};

void BSTScatterTableDefaultKVStorage_dtor_PlayerCharacter(RefHolder_140edc290* holder)
{
    RefCountedData_140edc290* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        VatsEffectTarget_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_PlayerCharacter

// @f4 0x140edc340
namespace ns_BSTScatterTableEntry_dtor_PlayerCharacter {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

extern "C" long _InterlockedDecrement(long* addend);

void VatsEffectTarget_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor_PlayerCharacter(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            VatsEffectTarget_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_PlayerCharacter

// @f4 0x140edc450
namespace ns_BSTScatterTableKernel_dtor_PlayerCharacter {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_PlayerCharacter()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_PlayerCharacter

// @f4 0x140edc460
namespace ns_BSTScatterTableKernel_dtor_PlayerCharacter_2 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_PlayerCharacter_2()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_PlayerCharacter_2

// @f4 0x140edc470
namespace ns_BSTScatterTableScrapAllocator_dtor_PlayerCharacter {
// Does nothing (an empty override or callback).
void BSTScatterTableScrapAllocator_dtor_PlayerCharacter()
{
}
}   // namespace ns_BSTScatterTableScrapAllocator_dtor_PlayerCharacter

// @f4 0x140edc480
namespace ns_BSTScrapHashMap_dtor_PlayerCharacter {
struct List
{
    void BSTScatterTableBase_KillTable_PlayerCharacter_2(void (*function)(), bool flag);
};

void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2();

struct Owner
{
    void BSTScrapHashMap_dtor_PlayerCharacter();

    uint64_t       unk00;
    List items; // 0x08
};

// Runs the handler over the owner's items.
void Owner::BSTScrapHashMap_dtor_PlayerCharacter()
{
    items.BSTScatterTableBase_KillTable_PlayerCharacter_2(BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2, true);
}
}   // namespace ns_BSTScrapHashMap_dtor_PlayerCharacter

// @f4 0x140edc4a0
namespace ns_BSTSmallArray_MagicItem_4_dtor {
// The storage of a small array: inline while the top capacity bit is set, otherwise on the heap.
struct SmallArrayAllocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[0x20];
    };

    void* GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct SmallArray {
    SmallArrayAllocator allocator;
    BSTArrayBase count;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);

// src: reasoned name (destroys a small array of trivially destructible items)
void BSTSmallArray_MagicItem_4_dtor(SmallArray* array)
{
    if (array->allocator.GetData()) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->allocator);
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
}
}   // namespace ns_BSTSmallArray_MagicItem_4_dtor

// @f4 0x140edc520
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_dtor {
extern "C" void* BSTValueEventSource_PlayerAutoAimActorEvent_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_178;
extern "C" void BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x4];
    FlagWrap flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VPlayerAutoAimActorEvent value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_PlayerAutoAimActorEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_178) {
        BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerAutoAimActorEvent(BSTSingletonSDMBase_pinstanceS_178 + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_dtor

// @f4 0x140edc5b0
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_dtor {
extern "C" void* BSTValueEventSource_PlayerCommandTypeEvent_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_239;
extern "C" void BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x4];
    FlagWrap flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VPlayerCommandTypeEvent value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_PlayerCommandTypeEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_239) {
        BSTEventSource_UnregisterSink_BSTEventSink_BSTValueRequestEvent_PlayerCommandTypeEvent(BSTSingletonSDMBase_pinstanceS_239 + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_dtor

// @f4 0x140edc680
namespace ns_NiTMap_unsigned_int_unsigned_char_dtor {
// NiTMap<unsigned int, unsigned char> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_unsignedint_unsignedchar {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_unsigned_int_unsigned_char_vftable[];
extern const void* const NiTMapBase_vftable_8[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_PlayerCharacter(NiTMap_unsignedint_unsignedchar* map);
// NiFree
void NiFree_void(void* memory);

// src: RTTI: destructor of NiTMap<unsigned int, unsigned char> (NiTMapBase destructor inlined)
void DestroyNiTMap_unsignedint_unsignedchar(NiTMap_unsignedint_unsignedchar* map)
{
    map->vtable = NiTMap_unsigned_int_unsigned_char_vftable;
    NiTMapBase_RemoveAll_PlayerCharacter(map);
    map->vtable = NiTMapBase_vftable_8;
    NiTMapBase_RemoveAll_PlayerCharacter(map);
    NiFree_void(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_unsigned_int_unsigned_char_dtor

// @f4 0x140edc6c0
namespace ns_NiTMapBase_dtor_PlayerCharacter {
void NiFree(void* p);
void NiTMapBase_RemoveAll_PlayerCharacter(void* self);

template <class T> class DFALL {};
template <class K, class V> class NiTMapItem {};

template <class Alloc, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();


    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

template <class Alloc, class K, class V>
NiTMapBase<Alloc, K, V>::~NiTMapBase()
{
    NiTMapBase_RemoveAll_PlayerCharacter(this);
    NiFree(m_ppkHashTable);
}

template class NiTMapBase<DFALL<NiTMapItem<uint32_t, unsigned char> >, uint32_t, unsigned char>;
}   // namespace ns_NiTMapBase_dtor_PlayerCharacter

// @f4 0x140edc6f0
namespace ns_hkRefPtr_hknpBSMouseSpringAction_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBSMouseSpringAction_dtor

// @f4 0x140edc750
namespace ns_BSStreamer_BGSFormStreamer_dtor {
// BSStreamer_BGSFormStreamer_dtor: runs TESFileCollection_dtor on its part at +0x20, then BSStreamer_ScrapAllocator_Free on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void TESFileCollection_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner part;  // 20

    void BSStreamer_ScrapAllocator_Free();
    void BSStreamer_BGSFormStreamer_dtor();
};

void Object::BSStreamer_BGSFormStreamer_dtor()
{
    part.TESFileCollection_dtor();
    BSStreamer_ScrapAllocator_Free();
}
}   // namespace ns_BSStreamer_BGSFormStreamer_dtor

// @f4 0x140edc770
namespace ns_BSBezierCurve_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct BSBezierCurve_dtor_Array_140edc770 {
    ~BSBezierCurve_dtor_Array_140edc770()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct BSBezierCurve_dtor_ArrayPair_140edc770 {
    BSBezierCurve_dtor_Array_140edc770 first;
    BSBezierCurve_dtor_Array_140edc770 second;
};

void BSBezierCurve_dtor(BSBezierCurve_dtor_ArrayPair_140edc770* pair)
{
    pair->second.~BSBezierCurve_dtor_Array_140edc770();
    pair->first.~BSBezierCurve_dtor_Array_140edc770();
}
}   // namespace ns_BSBezierCurve_dtor

// @f4 0x140edc8c0
namespace ns_QuestTargetArray_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void QuestTargetArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_QuestTargetArray_dtor

// @f4 0x140edc920
namespace ns_hknpBSMouseSpringAction_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSMouseSpringAction_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSMouseSpringAction_operator_new

// @f4 0x140edc960
namespace ns_PlayerCharacter_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void PlayerCharacter_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_PlayerCharacter_operator_delete

// @f4 0x140edc9f0
namespace ns_NiPointer_ShaderReferenceEffect_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_ShaderReferenceEffect_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_ShaderReferenceEffect_operator_assign

// @f4 0x140edcac0
namespace ns_PLAYER_TARGET_LOC_operator_assign {
struct Data
{
    uint64_t a0, a8, a10;
    uint32_t d18, d1c, d20, d24, d28, d2c;
    uint64_t q30, q38, q40;
    uint32_t d48, d4c, d50;
    uint8_t b54, b55, b56, b57, b58;

    Data& PLAYER_TARGET_LOC_operator_assign(const Data& o);
};

Data& Data::PLAYER_TARGET_LOC_operator_assign(const Data& o)
{
    a0 = o.a0;
    a8 = o.a8;
    a10 = o.a10;
    d18 = o.d18;
    d1c = o.d1c;
    d20 = o.d20;
    d24 = o.d24;
    d28 = o.d28;
    d2c = o.d2c;
    q30 = o.q30;
    q38 = o.q38;
    q40 = o.q40;
    d48 = o.d48;
    d4c = o.d4c;
    d50 = o.d50;
    b54 = o.b54;
    b55 = o.b55;
    b56 = o.b56;
    b57 = o.b57;
    b58 = o.b58;
    return *this;
}
}   // namespace ns_PLAYER_TARGET_LOC_operator_assign

// @f4 0x140edcb50
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_eq {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

class BSStringT_260
{
public:
    char buffer[0x108];
    char* pString;

    const char* c_str() const { return pString ? pString : ""; }
    int Compare(const char* apString) const
    {
        if (!apString)
            return pString ? 1 : 0;
        return _stricmp(c_str(), apString);
    }

    bool operator==(const BSStringT_260& arString) const;
};

bool BSStringT_260::operator==(const BSStringT_260& arString) const
{
    const char* pOther = arString.c_str();
    const char* pMine = c_str();
    int iResult;
    if (pOther)
        iResult = _stricmp(pMine, pOther);
    else
        iResult = (pString != 0);
    return iResult == 0;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_eq

// @f4 0x140edcbe0
namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_ne {
extern const char string_2[];
template<class T,int Limit>class FixedLengthMemoryManagementPol {public:T pMemberString[Limit];};
template<class T,int Limit,template<class,int>class Policy>class BSStringT:public Policy<T,Limit> {
public:
 T* pString;unsigned short sLen,sMaxLen;
 const T* c_str()const{return pString?pString:string_2;}
  static int CompareValues(const T* safe,const T* text,const T* current) {
  int result=0;if(text)result=_stricmp(safe,text);else result=current!=0;return result;
 }
 int Compare(const T* text)const {return CompareValues(c_str(),text,pString);}
 bool operator!=(const BSStringT&)const;
};
// src: PC_PDB_2019 0x140edcbe0
template<>
bool BSStringT<char,260,FixedLengthMemoryManagementPol>::operator!=(const BSStringT& arString)const {
 return Compare(arString.c_str())!=0;
}
}   // namespace ns_BSStringT_char_260_FixedLengthMemoryManagementPol_operator_ne

// @f4 0x140eddd80
namespace ns_BSTHashMapBase_CopyKV_operator_call_PlayerCharacter {
void BSTScatterTableBase_SetAtImpl_PlayerCharacter_9(void*);

int BSTHashMapBase_CopyKV_operator_call_PlayerCharacter(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_PlayerCharacter_9(v1);
    return 1;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_PlayerCharacter

// @f4 0x140eddda0
namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_PlayerCharacter {
// The object that owns the scrap array and the dirty flag.  src: reasoned name
struct ScrapOwner
{
    void* m_pScrapArray;  // 0x00
    uint8_t m_bDirty;     // 0x08
};

// The scrap entry being added.  src: reasoned name
struct ScrapEntry;

extern "C" void BSTArray_Add_PlayerCharacter_10(void* scrapArray, ScrapEntry* entry);

// Adds the entry to the owner's scrap array when one was given.
// src: reasoned name
int32_t AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_PlayerCharacter(ScrapOwner* self, ScrapEntry** entry)
{
    ScrapEntry* value = *entry;

    if (value != NULL)
    {
        BSTArray_Add_PlayerCharacter_10(self->m_pScrapArray, value);
        self->m_bDirty = 1;
    }

    return 1;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_PlayerCharacter

// @f4 0x140edddd0
namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_PlayerCharacter_2 {
uint64_t BSTArray_Add_PlayerCharacter_11(uint64_t, uint64_t);

uint32_t AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_PlayerCharacter_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BSTArray_Add_PlayerCharacter_11(value2, value1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
    return 1;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_PlayerCharacter_2

// @f4 0x140edde00
namespace ns_BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_operator_call {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_operator_call(Alloc* self, void* unused, Alloc* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_TESQuest_QuestTargetArray_operator_call

// @f4 0x140edde70
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_PlayerCharacter {
extern "C" void* ResetJigglerWSModifiersFunctor_vftable;
extern "C" void* BShkbAnimationGraph_GraphTypeName;
extern "C" void* BShkbAnimationGraph_GetGraphTypeImpl(void* obj);
extern "C" void BShkbUtils_GraphInspection(void* a, void* b, void* functor);

struct Cls {
    void* unk00;
};

extern "C" int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_PlayerCharacter(Cls* self, void** other)
{
    void* p = *other;
    if (p != nullptr) {
        void* r = BShkbAnimationGraph_GetGraphTypeImpl(p);
        if (*static_cast<void**>(r) == BShkbAnimationGraph_GraphTypeName) {
            void* a = *other;
            void* b = self->unk00;
            struct {
                void* vtable;
            } functor;
            functor.vtable = &ResetJigglerWSModifiersFunctor_vftable;
            BShkbUtils_GraphInspection(b, static_cast<uint8_t*>(a) + 0x1C8, &functor);
        }
    }
    return 1;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_PlayerCharacter

// @f4 0x140edded0
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_PlayerCharacter_2 {
class hkBool {
public:
    hkBool(bool value) { m_bool = static_cast<char>(value); }
    char m_bool;
};

class hkbFootIkDriver {
public:
    void setDisabled(hkBool disable);
};

struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

struct BShkbAnimationGraph {
    char pad0[0x220];
    hkbFootIkDriver* footIkDriver;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct FootIkDisableFunctor {
    bool* disable;
};

extern BSFixedString BShkbAnimationGraph_GraphTypeName;
const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* graph);

BSContainer::ForEachResult AnimationSystemUtils_VisithkbGraphFunctor_operator_call_PlayerCharacter_2(FootIkDisableFunctor* functor, BShkbAnimationGraph** graph)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (*graph && BShkbAnimationGraph_GetGraphTypeImpl(*graph) == BShkbAnimationGraph_GraphTypeName) {
        if ((*graph)->footIkDriver)
            (*graph)->footIkDriver->setDisabled(*functor->disable);
        result = BSContainer::kStop;
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_PlayerCharacter_2

// @f4 0x140eddf40
namespace ns_AdjustFirstPersonLightMagicCasterVisitor_operator_call {
void ActorMagicCaster_AdjustLight(void*, void*);

bool AdjustFirstPersonLightMagicCasterVisitor_operator_call(void* object, void* object2)
{
    if (object2 != 0) {
        ActorMagicCaster_AdjustLight(object2, object);
    }
    return true;
}
}   // namespace ns_AdjustFirstPersonLightMagicCasterVisitor_operator_call

// @f4 0x140eddfa0
namespace ns_CheckForQuestTargetsUpdateFunctor_operator_call {
struct Item_TESQuestTarget_UpdateTargetRef {
    uint8_t unk00[8];
};

struct ItemArray_CheckForQuestTargetsUpdateFunctor_operator_call {
    Item_TESQuestTarget_UpdateTargetRef** begin() { return size == 0 ? 0 : data; }
    Item_TESQuestTarget_UpdateTargetRef** end() { return size == 0 ? 0 : data + size; }

    Item_TESQuestTarget_UpdateTargetRef** data;  // +0x00
    uint64_t capacity;
    uint32_t size;              // +0x10
};

struct Owner_CheckForQuestTargetsUpdateFunctor_operator_call {
    void* context;     // +0x00
    uint32_t result;   // +0x08
    uint32_t pad0c;
    uint8_t part[8];   // +0x10
};

void ConditionCheckParams_InitFromForm(void* part);
void TESQuestTarget_UpdateTargetRef(Item_TESQuestTarget_UpdateTargetRef* item, void* context);

uint32_t CheckForQuestTargetsUpdateFunctor_operator_call(Owner_CheckForQuestTargetsUpdateFunctor_operator_call* owner, void* unused, ItemArray_CheckForQuestTargetsUpdateFunctor_operator_call* items)
{
    ConditionCheckParams_InitFromForm(owner->part);
    Item_TESQuestTarget_UpdateTargetRef** it = items->begin();
    Item_TESQuestTarget_UpdateTargetRef** last = items->end();
    for (; it != last; ++it) {
        Item_TESQuestTarget_UpdateTargetRef* item = *it;
        if (item)
            TESQuestTarget_UpdateTargetRef(item, owner->context);
    }
    return owner->result;
}
}   // namespace ns_CheckForQuestTargetsUpdateFunctor_operator_call

// @f4 0x140ede020
namespace ns_CheckGetMatchesPCLevelVisitor_operator_call {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

// src: reasoned
struct Extra
{
    bool NeedsUpdate() const { return (flags >> 7) & 1; }

    uint8_t  unk00[0x70];
    uint32_t flags; // 0x70
};

// src: reasoned
struct Reference
{
    Extra* Actor_GetNPC();
    void             Actor_HandleUpdatePlayerLevel();

    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, Reference** reference); // looks a handle up

// src: reasoned
struct Visitor
{
    int32_t CheckGetMatchesPCLevelVisitor_operator_call(const uint32_t* handle);
};

// Updates the handle's reference when its flag 0x80 is set. Always continues.
int32_t Visitor::CheckGetMatchesPCLevelVisitor_operator_call(const uint32_t* handle)
{
    Reference* found = NULL;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &found);
    Reference* reference = found;
    if (reference)
    {
        Extra* extra = reference->Actor_GetNPC();
        if (extra && extra->NeedsUpdate())
        {
            reference->Actor_HandleUpdatePlayerLevel();
        }
        BSHandleRefObject* counted = &reference->handleRef;
        if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
        {
            counted->DeleteThis();
        }
    }
    return 1;
}
}   // namespace ns_CheckGetMatchesPCLevelVisitor_operator_call

// @f4 0x140ede090
namespace ns_CombatingAGuardFunctor_operator_call {
class HandleManager;
class TESObjectCELL;
class CombatTarget;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    // src: reasoned name (bit 30 of the actor's flags, the one this file's guard search tests)
    bool IsGuard() const { return (m_uFlags >> 30) & 1; }
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CombatMember, the element of CombatGroup::MemberArray)
// src: reasoned layout (0x18 bytes by the stride of the array, the member's actor handle first)
class CombatMember
{
public:
    // src: reasoned name (the handle of the member actor, handed out as a copy)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;          // 00
    uint32_t unk04;                         // 04
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members before and after MemberArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
    BSTArray<CombatMember> MemberArray;     // 20
};

namespace
{
    // src: PC_PDB_2019 (a for-each callback over combat groups in Game/AI/PlayerCharacter.cpp)
    struct CombatingAGuardFunctor
    {
        bool bCombatingAGuard;              // 00

        BSContainer::ForEachResult operator()(CombatGroup* apGroup);
    };

    // src: PC_PDB_2019 0x140ede090
    BSContainer::ForEachResult CombatingAGuardFunctor::operator()(CombatGroup* apGroup)
    {
        // Go on with the next group unless a guard is found in this one.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        // Look at every member of the group; stop at the first one that is a guard.
        for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i) {
            // Q14: the member is bound to a reference first; looking the handle up straight from the indexed
            // element compiles to different code (the pointer is zeroed after the handle is read, not before).
            const CombatMember& member = apGroup->MemberArray[i];
            // Look up the member's actor; the reference is dropped at the end of the pass.
            // Q14: the handle is handed over as a copy from the getter; passing the member itself compiles to
            // different code (a pointer to the element is passed instead of a copy on the stack).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(member.GetActorHandle()));
            if (spactor && spactor->IsGuard()) {
                // Note the guard, end the loop and stop the walk over the groups.
                // Q14: the loop is ended by moving the index to the end; a break, or returning kStop here,
                // compiles to different code (longer, with its own exit).
                bCombatingAGuard = true;
                i = apGroup->MemberArray.GetSize();
                eResult = BSContainer::kStop;
            }
        }
        return eResult;
    }
}
}   // namespace ns_CombatingAGuardFunctor_operator_call

// @f4 0x140ede1d0
namespace ns_ResetGraphJigglerModifiersFunctor_operator_call {
// `anonymous namespace'::ResetGraphJigglerModifiersFunctor::operator()
// src: PC_PDB_2019 0x140ede1d0
extern void* ResetJigglerWSModifiersFunctor_vftable;
struct hkbAnimationGraph { char beforeModifiers[0x1c8]; char jigglerModifiers; };
struct WSJigglerFunctor { void* vptr; };
extern bool BShkbUtils_GraphInspection(void* self, void* modifiers, void* functor);
struct ResetGraphJigglerModifiersFunctor { int ResetGraphJigglerModifiersFunctor_operator_call(hkbAnimationGraph& graph); };
struct Holder { void* value; };
int ResetGraphJigglerModifiersFunctor::ResetGraphJigglerModifiersFunctor_operator_call(hkbAnimationGraph& graph)
{
    Holder h;
    h.value = this;
    WSJigglerFunctor f;
    f.vptr = &ResetJigglerWSModifiersFunctor_vftable;
    BShkbUtils_GraphInspection(h.value, &graph.jigglerModifiers, &f);
    return 1;
}
}   // namespace ns_ResetGraphJigglerModifiersFunctor_operator_call

// @f4 0x140ede200
namespace ns_ResetJigglerWSModifiersFunctor_operator_call {
// `anonymous namespace'::ResetJigglerWSModifiersFunctor, virtual slot 2.
// Clears a pending modifier flag when the workspace is in the expected state.
struct JigglerWSModifiers {
    char unk00[0x43];
    char unk43;
    char unk44[0x68 - 0x44];
    char unk68;
    char unk69[0x94 - 0x69];
    char unk94;
};

bool ResetJigglerWSModifiersFunctor_Invoke(void* a1, void* a2, JigglerWSModifiers* ws)  // src: RTTI virtual slot 2
{
    if (ws->unk43 == 0x60 && ws->unk68 == 0)
        ws->unk94 = true;
    return true;
}
}   // namespace ns_ResetJigglerWSModifiersFunctor_operator_call

// @f4 0x140ede220
namespace ns_SetIsFirstPersonActiveVarFunctor_operator_call {
uint64_t hkbFootIkDriver_setDisabled(uint64_t, uint32_t);

uint32_t SetIsFirstPersonActiveVarFunctor_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x220);
    if (value1 == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1);
    hkbFootIkDriver_setDisabled(value1, static_cast<uint32_t>(value2));
    return 0;
}
}   // namespace ns_SetIsFirstPersonActiveVarFunctor_operator_call

// @f4 0x140ede250
namespace ns_Show1stPersonMagicCasterVisitor_operator_call {
void ActorMagicCaster_SwitchCastingNode(void*);

bool Show1stPersonMagicCasterVisitor_operator_call(void*, void* object)
{
    if (object != 0) {
        ActorMagicCaster_SwitchCastingNode(object);
    }
    return true;
}
}   // namespace ns_Show1stPersonMagicCasterVisitor_operator_call

// @f4 0x140ede270
namespace ns_StatInventoryVisitor_operator_call {
uint64_t InventoryInterface_Handle_ctor_BGSInventoryInterface(uint64_t, uint64_t, uint64_t);
uint64_t BGSInventoryItem_SumStackCounts(uint64_t);
uint64_t BSTEventSource_InventoryInterface_CountChangedEvent_Notify(uint64_t, uint64_t);
uint64_t InventoryInterface_Handle_dtor(uint64_t);

extern uint32_t hPlayer_2;
extern uint64_t pPlayer_2;
extern uint64_t BSTSingletonSDMBase_pinstanceS_49;

uint32_t StatInventoryVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
        uint32_t value4;
    };
    LocalHelperState1 localState1;
    uint32_t localState2;
    uint32_t localState3;
    const uint32_t value1 = hPlayer_2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    localState3 = value1;
    InventoryInterface_Handle_ctor_BGSInventoryInterface(reinterpret_cast<uintptr_t>(&localState2), reinterpret_cast<uintptr_t>(&localState3), value2);
    const uint64_t value5 = pPlayer_2;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x14);
    const uint64_t callResult2 = BGSInventoryItem_SumStackCounts(arg2);
    const uint32_t value8 = localState2;
    localState1.value2 = value8;
    const uint64_t value10 = BSTSingletonSDMBase_pinstanceS_49;
    localState1.value1 = value6;
    localState1.value3 = static_cast<uint32_t>(callResult2);
    localState1.value4 = 0;
    BSTEventSource_InventoryInterface_CountChangedEvent_Notify((value10 + 8), reinterpret_cast<uintptr_t>(&localState1));
    InventoryInterface_Handle_dtor(reinterpret_cast<uintptr_t>(&localState2));
    return 1;
}
}   // namespace ns_StatInventoryVisitor_operator_call

// @f4 0x140ede440
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter

// @f4 0x140ede4b0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_2 {
extern "C" void PlayerControllerXSmoothedChannel_Actor_float_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSAnimationGraphChannel_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct BSAnimationGraphChannel {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_2(BSAnimationGraphChannel* self, uint32_t flags)
{
    PlayerControllerXSmoothedChannel_Actor_float_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_2

// @f4 0x140ede520
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_3(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_3

// @f4 0x140ede590
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_4(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_4

// @f4 0x140ede600
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_5 {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The vtable of BSAnimationGraphChannel, the base this object is left as.
extern const void* BSAnimationGraphChannel_vftable;

// The member at +0x20 (torn down by its own routine).
struct ChannelMember20
{
	void* m_unk00;
};

void PlayerControllerYSmoothedChannel_Actor_float_dtor(ChannelMember20* a_member);

// An animation graph channel: BSAnimationGraphChannel (vtable, a field at +8, its name at +0x10) and a member at
// +0x20 of the derived channel.
struct AnimationGraphChannelLayout
{
	const void* m_vtable;
	void* m_unk08;
	BSFixedString m_name;
	void* m_unk18;
	ChannelMember20 m_member20;

	AnimationGraphChannelLayout* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_5(unsigned int a_flags);
};

// The channel's deleting destructor, written out because the target must carry the FUN_ name: tears down the
// derived member, then the BSAnimationGraphChannel part (its name), and with bit 0 of the flags the object goes back
// to the game's memory manager, set up first if needed.
AnimationGraphChannelLayout* AnimationGraphChannelLayout::BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_5(unsigned int a_flags)
{
	PlayerControllerYSmoothedChannel_Actor_float_dtor(&m_member20);
	m_vtable = &BSAnimationGraphChannel_vftable;
	m_name.~BSFixedString();
	if (a_flags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_5

// @f4 0x140ede670
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_6 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSAnimationGraphChannel_vftable[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_6(void** self, uint32_t flags) {
    self[0] = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_6

// @f4 0x140ede6e0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_7 {
// DECLS (from DECLS.txt)
extern const unsigned char BSAnimationGraphChannel_vftable[]; // BSAnimationGraphChannel::vftable
extern unsigned char MemoryManager_Instance_cbuffer[];       // MemoryManager heap state
extern unsigned MemoryManager_Instance_uiinitFence;              // memory-system init fence

 // src: PDB 1.10.155

// BSTAnimationGraphDataChannel<Actor,float,PlayerDirectionSmoothedChannel>
// Layout: base vtable (+0x00), padding (+0x08), BSFixedString ChannelName (+0x10).
class BSTAnimationGraphDataChannel {
public:
  void* vfptr;
  void* unk8;               // 0x08
  BSFixedString ChannelName; // src: PDB 1.10.155
};

// Callees
extern "C" void BSFixedString_dtor(BSFixedString* s);                         // BSFixedString::~BSFixedString
extern "C" void MemoryManager_UpdateInitState(unsigned char* heap, unsigned* fence);     // MemoryManager::UpdateInitState
extern "C" void MemoryManager_Deallocate(unsigned char* heap, void* mem, unsigned zero); // MemoryManager::Deallocate

void* __fastcall BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_7(BSTAnimationGraphDataChannel* aThis, unsigned int aFlags)
{
  BSFixedString* p_ChannelName = &aThis->ChannelName;
  aThis->vfptr = (void*)BSAnimationGraphChannel_vftable;
  BSFixedString_dtor(p_ChannelName);
  if ((aFlags & 1u) != 0u) {
    if (MemoryManager_Instance_uiinitFence != 2u)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, aThis, 0u);
  }
  return aThis;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_7

// @f4 0x140ede750
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_8 {
extern "C" void PlayerFirstSpeedSmoothedChannel_Actor_float_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSAnimationGraphChannel_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct BSAnimationGraphChannel {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_8(BSAnimationGraphChannel* self, uint32_t flags)
{
    PlayerFirstSpeedSmoothedChannel_Actor_float_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_8

// @f4 0x140ede7c0
namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_9 {
extern "C" void PlayerPitchDeltaSmoothedChannel_Actor_float_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSAnimationGraphChannel_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct BSAnimationGraphChannel {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void* BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_9(BSAnimationGraphChannel* self, uint32_t flags)
{
    PlayerPitchDeltaSmoothedChannel_Actor_float_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BSAnimationGraphChannel_vftable;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTAnimationGraphDataChannel_scalar_deleting_dtor_PlayerCharacter_9

// @f4 0x140ede830
namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerCharacter {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerAutoAimActorEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VPlayerAutoAimActorEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerCharacter

// @f4 0x140ede880
namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerCharacter_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerCommandTypeEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VPlayerCommandTypeEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerCharacter_2

// @f4 0x140ede8d0
namespace ns_BSTEventSink_OtherEventEnabledEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class OtherEventEnabledEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VOtherEventEnabledEvent@@@@)
template <>
class BSTEventSink<OtherEventEnabledEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<OtherEventEnabledEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<OtherEventEnabledEvent>* object, unsigned int flags)
{
    object->BSTEventSink<OtherEventEnabledEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_OtherEventEnabledEvent_scalar_deleting_dtor

// @f4 0x140ede920
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter

// @f4 0x140ede970
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_2 {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_2

// @f4 0x140ede9c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_3(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_3

// @f4 0x140edea10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_4 {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_4(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_4

// @f4 0x140edea60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_5 {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_5(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_5

// @f4 0x140edeab0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_6 {
class MemoryManager;

struct SharedScriptStorage {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner {
    void* unknown00;
    SharedScriptStorage* storage;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void VatsEffectTarget_dtor(SharedScriptStorage* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner* DestroySharedScriptStorageOwner(SharedScriptStorageOwner* owner, uint32_t flags)
{
    SharedScriptStorage* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        VatsEffectTarget_dtor(storage);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PlayerCharacter_6

// @f4 0x140edeb60
namespace ns_BSTTuple_NiPointer_NiLight_bool_scalar_deleting_dtor {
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

void* BSTTuple_NiPointer_NiLight_bool_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTTuple_NiPointer_NiLight_bool_scalar_deleting_dtor

// @f4 0x140edebd0
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerAutoAimActorEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_PlayerAutoAimActorEvent_dtor(BSTValueEventSource<PlayerAutoAimActorEvent>* object);  // BSTValueEventSource<PlayerAutoAimActorEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<PlayerAutoAimActorEvent>'s vtable, .?AV?$BSTValueEventSource@VPlayerAutoAimActorEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<PlayerAutoAimActorEvent>* object, unsigned int flags)
{
    BSTValueEventSource_PlayerAutoAimActorEvent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_scalar_deleting_dtor

// @f4 0x140edec30
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerCommandTypeEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_PlayerCommandTypeEvent_dtor(BSTValueEventSource<PlayerCommandTypeEvent>* object);  // BSTValueEventSource<PlayerCommandTypeEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<PlayerCommandTypeEvent>'s vtable, .?AV?$BSTValueEventSource@VPlayerCommandTypeEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<PlayerCommandTypeEvent>* object, unsigned int flags)
{
    BSTValueEventSource_PlayerCommandTypeEvent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_scalar_deleting_dtor

// @f4 0x140edec90
namespace ns_NiTMap_unsigned_int_unsigned_char_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_PlayerCharacter(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMap_unsigned_int_unsigned_char_vftable[];
extern const void* const NiTMapBase_vftable_8[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapUnsignedIntUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapUnsignedIntUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_unsigned_int_unsigned_char_vftable;
    NiTMapBase_RemoveAll_PlayerCharacter(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_8;
    NiTMapBase_RemoveAll_PlayerCharacter(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_unsigned_int_unsigned_char_scalar_deleting_dtor

// @f4 0x140eded10
namespace ns_NiTMapBase_scalar_deleting_dtor_PlayerCharacter {
void NiTMapBase_RemoveAll_PlayerCharacter(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMapBase_vftable_8[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemUnsignedIntUnsignedCharUnsignedIntUnsignedChar; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemUnsignedIntUnsignedCharUnsignedIntUnsignedChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_8;
    NiTMapBase_RemoveAll_PlayerCharacter(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_PlayerCharacter

// @f4 0x140eded80
namespace ns_hkRefPtr_hknpBSMouseSpringAction_scalar_deleting_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_140eded80 {
    hkRefPtr_140eded80& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_140eded80& hkRefPtr_140eded80::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hknpBSMouseSpringAction_scalar_deleting_dtor

// @f4 0x140ededf0
namespace ns_BShkbUtils_GraphInspectionFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}

        void* ScalarDeletingDestructor(unsigned int flags);
    };
}

// src: RTTI (slot 0 of BShkbUtils::GraphInspectionFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BShkbUtils::GraphInspectionFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->BShkbUtils::GraphInspectionFunctor::~GraphInspectionFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_scalar_deleting_dtor

// @f4 0x140edee40
namespace ns_IMovementPlayerControlsFilter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct IMovementPlayerControlsFilter;

void IMovementInterface_dtor(IMovementPlayerControlsFilter* object);  // IMovementPlayerControlsFilter's destructor

// src: RTTI (slot 0 of IMovementPlayerControlsFilter's vtable, .?AUIMovementPlayerControlsFilter@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementPlayerControlsFilter* object, unsigned int flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IMovementPlayerControlsFilter_scalar_deleting_dtor

// @f4 0x140edeea0
namespace ns_PlayerCharacter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerCharacter;

void PlayerCharacter_dtor(PlayerCharacter* object);  // PlayerCharacter's destructor

// src: RTTI (slot 0 of PlayerCharacter's vtable, .?AVPlayerCharacter@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerCharacter* object, unsigned int flags)
{
    PlayerCharacter_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_PlayerCharacter_scalar_deleting_dtor

// @f4 0x140edef00
namespace ns_QuestTargetArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* QuestTargetArray_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_QuestTargetArray_scalar_deleting_dtor

// @f4 0x140edef80
namespace ns_ResetJigglerWSModifiersFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVResetJigglerWSModifiersFunctor@?A0x29092335@@; in an anonymous namespace in the original)
class ResetJigglerWSModifiersFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~ResetJigglerWSModifiersFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ResetJigglerWSModifiersFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ResetJigglerWSModifiersFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->ResetJigglerWSModifiersFunctor::~ResetJigglerWSModifiersFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_ResetJigglerWSModifiersFunctor_scalar_deleting_dtor

// @f4 0x140edefd0
namespace ns_TeleportPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TeleportPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TeleportPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TeleportPath_dtor(apArg1, apArg2);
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
}   // namespace ns_TeleportPath_scalar_deleting_dtor

// @f4 0x140edf030
namespace ns_ViewCaster_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ViewCaster_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ViewCaster_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ViewCaster_dtor(apArg1, apArg2);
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
}   // namespace ns_ViewCaster_scalar_deleting_dtor

// @f4 0x140edf130
namespace ns_BSTArray_Add_BSTEventSink_BobbleheadCollected_Event {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_BobbleheadCollected_Event(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_BobbleheadCollected_Event

// @f4 0x140edf190
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf1f0
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf250
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCorpseEaten_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCorpseEaten_EventPtrArray::Add(BSTEventSinkCorpseEaten_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCorpseEaten_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCorpseEaten_Event**>(data)[index]) BSTEventSinkCorpseEaten_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf2b0
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCriticalHitEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCriticalHitEvent_EventPtrArray::Add(BSTEventSinkCriticalHitEvent_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCriticalHitEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCriticalHitEvent_Event**>(data)[index]) BSTEventSinkCriticalHitEvent_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf310
namespace ns_BSTArray_BSTEventSink_CustomMarkerUpdate_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkCustomMarkerUpdate_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCustomMarkerUpdate_EventPtrArray::Add(BSTEventSinkCustomMarkerUpdate_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCustomMarkerUpdate_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(data)[index]) BSTEventSinkCustomMarkerUpdate_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_CustomMarkerUpdate_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf370
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkDaysJailed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkDaysJailed_EventPtrArray::Add(BSTEventSinkDaysJailed_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkDaysJailed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkDaysJailed_Event**>(data)[index]) BSTEventSinkDaysJailed_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf3d0
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFatmanDeaths_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFatmanDeaths_EventPtrArray::Add(BSTEventSinkFatmanDeaths_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFatmanDeaths_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFatmanDeaths_Event**>(data)[index]) BSTEventSinkFatmanDeaths_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf430
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFinePaid_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFinePaid_EventPtrArray::Add(BSTEventSinkFinePaid_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFinePaid_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFinePaid_Event**>(data)[index]) BSTEventSinkFinePaid_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf490
namespace ns_BSTArray_Add_BSTEventSink_FirstThirdPersonSwitch_Event {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFirstThirdPersonSwitch_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::Add(BSTEventSinkFirstThirdPersonSwitch_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFirstThirdPersonSwitch_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFirstThirdPersonSwitch_Event**>(data)[index]) BSTEventSinkFirstThirdPersonSwitch_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_FirstThirdPersonSwitch_Event

// @f4 0x140edf4f0
namespace ns_BSTArray_BSTEventSink_FusionCoreConsumed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFusionCoreConsumed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFusionCoreConsumed_EventPtrArray::Add(BSTEventSinkFusionCoreConsumed_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFusionCoreConsumed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFusionCoreConsumed_Event**>(data)[index]) BSTEventSinkFusionCoreConsumed_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreConsumed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf550
namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkFusionCoreEjected_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkFusionCoreEjected_EventPtrArray::Add(BSTEventSinkFusionCoreEjected_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkFusionCoreEjected_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkFusionCoreEjected_Event**>(data)[index]) BSTEventSinkFusionCoreEjected_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf5b0
namespace ns_BSTArray_Add_BSTEventSink_HolotapeStateChanged_Event {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkHolotapeStateChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkHolotapeStateChanged_EventPtrArray::Add(BSTEventSinkHolotapeStateChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkHolotapeStateChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkHolotapeStateChanged_Event**>(data)[index]) BSTEventSinkHolotapeStateChanged_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_HolotapeStateChanged_Event

// @f4 0x140edf610
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkInvestmentMade_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInvestmentMade_EventPtrArray::Add(BSTEventSinkInvestmentMade_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInvestmentMade_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInvestmentMade_Event**>(data)[index]) BSTEventSinkInvestmentMade_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf670
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemCrafted_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemCrafted_EventPtrArray::Add(BSTEventSinkItemCrafted_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemCrafted_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemCrafted_Event**>(data)[index]) BSTEventSinkItemCrafted_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf6d0
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemPickpocketed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemPickpocketed_EventPtrArray::Add(BSTEventSinkItemPickpocketed_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemPickpocketed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemPickpocketed_Event**>(data)[index]) BSTEventSinkItemPickpocketed_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf730
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkItemSteal_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkItemSteal_EventPtrArray::Add(BSTEventSinkItemSteal_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkItemSteal_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkItemSteal_Event**>(data)[index]) BSTEventSinkItemSteal_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf790
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJailEscape_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJailEscape_EventPtrArray::Add(BSTEventSinkJailEscape_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJailEscape_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJailEscape_Event**>(data)[index]) BSTEventSinkJailEscape_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf7f0
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJailing_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJailing_EventPtrArray::Add(BSTEventSinkJailing_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJailing_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJailing_Event**>(data)[index]) BSTEventSinkJailing_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf850
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkJunkItemFound_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkJunkItemFound_EventPtrArray::Add(BSTEventSinkJunkItemFound_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkJunkItemFound_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkJunkItemFound_Event**>(data)[index]) BSTEventSinkJunkItemFound_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf8b0
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkLevelIncrease_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLevelIncrease_EventPtrArray::Add(BSTEventSinkLevelIncrease_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLevelIncrease_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLevelIncrease_Event**>(data)[index]) BSTEventSinkLevelIncrease_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf910
namespace ns_BSTArray_Add_BSTEventSink_LocationMarkerArrayUpdate_Event {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkLocationMarkerArrayUpdate_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::Add(BSTEventSinkLocationMarkerArrayUpdate_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLocationMarkerArrayUpdate_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLocationMarkerArrayUpdate_Event**>(data)[index]) BSTEventSinkLocationMarkerArrayUpdate_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_LocationMarkerArrayUpdate_Event

// @f4 0x140edf970
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMineDisarmed_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMineDisarmed_EventPtrArray::Add(BSTEventSinkMineDisarmed_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMineDisarmed_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMineDisarmed_Event**>(data)[index]) BSTEventSinkMineDisarmed_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edf9d0
namespace ns_BSTArray_Add_BSTEventSink_MysteriousStrangerVisits_Event {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMysteriousStrangerVisits_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMysteriousStrangerVisits_EventPtrArray::Add(BSTEventSinkMysteriousStrangerVisits_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMysteriousStrangerVisits_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMysteriousStrangerVisits_Event**>(data)[index]) BSTEventSinkMysteriousStrangerVisits_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_MysteriousStrangerVisits_Event

// @f4 0x140edfa30
namespace ns_BSTArray_Add_BSTEventSink_PlayerActiveEffectChanged_Event {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerActiveEffectChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::Add(BSTEventSinkPlayerActiveEffectChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerActiveEffectChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerActiveEffectChanged_Event**>(data)[index]) BSTEventSinkPlayerActiveEffectChanged_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_PlayerActiveEffectChanged_Event

// @f4 0x140edfa90
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerAddicted_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerAddicted_EventPtrArray::Add(BSTEventSinkPlayerAddicted_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerAddicted_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerAddicted_Event**>(data)[index]) BSTEventSinkPlayerAddicted_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfaf0
namespace ns_BSTArray_Add_BSTEventSink_PlayerCharacterQuestEvent_Event {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerCharacterQuestEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::Add(BSTEventSinkPlayerCharacterQuestEvent_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerCharacterQuestEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerCharacterQuestEvent_Event**>(data)[index]) BSTEventSinkPlayerCharacterQuestEvent_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_PlayerCharacterQuestEvent_Event

// @f4 0x140edfb50
namespace ns_BSTArray_Add_BSTEventSink_PlayerDifficultySettingChanged_Event {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerDifficultySettingChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::Add(BSTEventSinkPlayerDifficultySettingChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerDifficultySettingChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerDifficultySettingChanged_Event**>(data)[index]) BSTEventSinkPlayerDifficultySettingChanged_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_PlayerDifficultySettingChanged_Event

// @f4 0x140edfbb0
namespace ns_BSTArray_Add_BSTEventSink_PlayerInDialogueChanged_Event {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerInDialogueChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerInDialogueChanged_EventPtrArray::Add(BSTEventSinkPlayerInDialogueChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerInDialogueChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerInDialogueChanged_Event**>(data)[index]) BSTEventSinkPlayerInDialogueChanged_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_PlayerInDialogueChanged_Event

// @f4 0x140edfc10
namespace ns_BSTArray_Add_BSTEventSink_PlayerLifeStateChanged_Event {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPlayerLifeStateChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPlayerLifeStateChanged_EventPtrArray::Add(BSTEventSinkPlayerLifeStateChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPlayerLifeStateChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPlayerLifeStateChanged_Event**>(data)[index]) BSTEventSinkPlayerLifeStateChanged_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_PlayerLifeStateChanged_Event

// @f4 0x140edfc70
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPoisonedWeapon_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPoisonedWeapon_EventPtrArray::Add(BSTEventSinkPoisonedWeapon_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPoisonedWeapon_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPoisonedWeapon_Event**>(data)[index]) BSTEventSinkPoisonedWeapon_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfcd0
namespace ns_BSTArray_BSTEventSink_RelationshipChange_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRelationshipChange_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRelationshipChange_EventPtrArray::Add(BSTEventSinkRelationshipChange_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRelationshipChange_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRelationshipChange_Event**>(data)[index]) BSTEventSinkRelationshipChange_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_RelationshipChange_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfd30
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRicochetHit_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRicochetHit_EventPtrArray::Add(BSTEventSinkRicochetHit_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRicochetHit_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRicochetHit_Event**>(data)[index]) BSTEventSinkRicochetHit_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfd90
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkSandmanKill_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkSandmanKill_EventPtrArray::Add(BSTEventSinkSandmanKill_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkSandmanKill_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkSandmanKill_Event**>(data)[index]) BSTEventSinkSandmanKill_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfdf0
namespace ns_BSTArray_Add_BSTEventSink_SpeechChallengeSucceeded_Event {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkSpeechChallengeSucceeded_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::Add(BSTEventSinkSpeechChallengeSucceeded_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkSpeechChallengeSucceeded_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkSpeechChallengeSucceeded_Event**>(data)[index]) BSTEventSinkSpeechChallengeSucceeded_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_SpeechChallengeSucceeded_Event

// @f4 0x140edfe50
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkTerminalHacked_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTerminalHacked_EventPtrArray::Add(BSTEventSinkTerminalHacked_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTerminalHacked_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTerminalHacked_Event**>(data)[index]) BSTEventSinkTerminalHacked_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edfeb0
namespace ns_BSTArray_Add_BSTEventSink_TravelMarkerStateChange_Event {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkTravelMarkerStateChange_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTravelMarkerStateChange_EventPtrArray::Add(BSTEventSinkTravelMarkerStateChange_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTravelMarkerStateChange_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(data)[index]) BSTEventSinkTravelMarkerStateChange_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_TravelMarkerStateChange_Event

// @f4 0x140edff10
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkWeaponAttack_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWeaponAttack_EventPtrArray::Add(BSTEventSinkWeaponAttack_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWeaponAttack_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWeaponAttack_Event**>(data)[index]) BSTEventSinkWeaponAttack_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_Add

// @f4 0x140edff70
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x140edfff0
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_Add {
// BSTTuple<int,int>
struct BSTTupleIntInt {
    BSTTupleIntInt(const BSTTupleIntInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleIntInt&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleIntIntArray::Add(BSTTupleIntInt&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleIntInt));
    new (&static_cast<BSTTupleIntInt*>(data)[index]) BSTTupleIntInt(static_cast<BSTTupleIntInt&&>(item));
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_Add

// @f4 0x140ee0050
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned char u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned char u8;
	char pad09[0x7];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned char)apArg1->u8;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Add

// @f4 0x140ee00d0
namespace ns_BSTArray_Add_PlayerCharacter_13 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_PlayerCharacter_13(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace ns_BSTArray_Add_PlayerCharacter_13

// @f4 0x140ee0130
namespace ns_BSTArray_AddUninitialized_PlayerCharacter {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBobbleheadCollected_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBobbleheadCollected_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter

// @f4 0x140ee0170
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_2 {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBounty_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBounty_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_2

// @f4 0x140ee01b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_3 {
// Element type of the array; only its pointer is ever stored.
struct ArrayEntry;

// A BSTArray of element pointers: the heap block followed by the element count.
struct ArrayEntryPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_PlayerCharacter(ArrayEntryPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(ArrayEntry*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_3

// @f4 0x140ee01f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_4 {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCorpseEaten_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCorpseEaten_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_4

// @f4 0x140ee0230
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_5 {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCriticalHitEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCriticalHitEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_5

// @f4 0x140ee0270
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_6 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCustomMarkerUpdate_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCustomMarkerUpdate_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_6

// @f4 0x140ee02b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_7 {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDaysJailed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDaysJailed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_7

// @f4 0x140ee02f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_8 {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFatmanDeaths_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFatmanDeaths_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_8

// @f4 0x140ee0330
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_9 {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFinePaid_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFinePaid_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_9

// @f4 0x140ee0370
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_10 {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFirstThirdPersonSwitch_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_10

// @f4 0x140ee03b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_11 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFusionCoreConsumed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFusionCoreConsumed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_11

// @f4 0x140ee03f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_12 {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFusionCoreEjected_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFusionCoreEjected_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_12

// @f4 0x140ee0430
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_13 {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHolotapeStateChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHolotapeStateChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_13

// @f4 0x140ee0470
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_14 {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInvestmentMade_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInvestmentMade_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_14

// @f4 0x140ee04b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_15 {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkItemCrafted_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkItemCrafted_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_15

// @f4 0x140ee04f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_16 {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkItemPickpocketed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkItemPickpocketed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_16

// @f4 0x140ee0530
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_17 {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkItemSteal_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkItemSteal_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_17

// @f4 0x140ee0570
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_18 {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkJailEscape_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkJailEscape_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_18

// @f4 0x140ee05b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_19 {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkJailing_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkJailing_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_19

// @f4 0x140ee05f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_20 {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkJunkItemFound_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkJunkItemFound_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_20

// @f4 0x140ee0630
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_21 {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLevelIncrease_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLevelIncrease_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_21

// @f4 0x140ee0670
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_22 {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocationMarkerArrayUpdate_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_22

// @f4 0x140ee06b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_23 {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMineDisarmed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMineDisarmed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_23

// @f4 0x140ee06f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_24 {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMysteriousStrangerVisits_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMysteriousStrangerVisits_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_24

// @f4 0x140ee0730
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_25 {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerActiveEffectChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_25

// @f4 0x140ee0770
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_26 {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerAddicted_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerAddicted_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_26

// @f4 0x140ee07b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_27 {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerCharacterQuestEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_27

// @f4 0x140ee07f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_28 {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerDifficultySettingChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_28

// @f4 0x140ee0830
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_29 {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerInDialogueChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerInDialogueChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_29

// @f4 0x140ee0870
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_30 {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerLifeStateChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerLifeStateChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_30

// @f4 0x140ee08b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_31 {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPoisonedWeapon_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPoisonedWeapon_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_31

// @f4 0x140ee08f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_32 {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRelationshipChange_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRelationshipChange_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_32

// @f4 0x140ee0930
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_33 {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRicochetHit_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRicochetHit_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_33

// @f4 0x140ee0970
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_34 {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSandmanKill_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSandmanKill_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_34

// @f4 0x140ee09b0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_35 {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSpeechChallengeSucceeded_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_35

// @f4 0x140ee09f0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_36 {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTerminalHacked_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTerminalHacked_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_36

// @f4 0x140ee0a30
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_37 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTravelMarkerStateChange_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTravelMarkerStateChange_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_37

// @f4 0x140ee0a70
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_38 {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWeaponAttack_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWeaponAttack_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_38

// @f4 0x140ee0ab0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_39 {
struct BSTEventSourceBSMovementDataChangedEvent;  // BSTEventSource<BSMovementDataChangedEvent>
class ScrapHeap;

// BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSMovementDataChangedEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSourceBSMovementDataChangedEventPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSourceBSMovementDataChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_39

// @f4 0x140ee0af0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_40 {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
class ScrapHeap;

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSourceBSTransformDeltaEventPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSourceBSTransformDeltaEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_40

// @f4 0x140ee0b30
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_AddUninitialized

// @f4 0x140ee0b70
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_AddUninitialized {
struct BSTTupleIntInt;  // BSTTuple<int,int>

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIntIntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<int,int>) */);
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140ee0bb0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_41 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_41

// @f4 0x140ee0bf0
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_42 {
struct BSTTupleNiPointerNiLightBool;  // BSTTuple<NiPointer<NiLight>,bool>

// BSTArray<BSTTuple<NiPointer<NiLight>,bool>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNiLightBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerNiLightBoolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiPointer<NiLight>,bool>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_42

// @f4 0x140ee0c30
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_43 {
struct BSPointerHandleProjectileBSUntypedPointerHandle215;  // BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleProjectileBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleProjectileBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_43

// @f4 0x140ee0c70
namespace ns_BSTArray_AddUninitialized_PlayerCharacter_44 {
struct HkRefPtrHknpBSMouseSpringAction;  // hkRefPtr<hknpBSMouseSpringAction>

// BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator>
struct HkRefPtrHknpBSMouseSpringActionArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHknpBSMouseSpringActionArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hknpBSMouseSpringAction>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter_44

// @f4 0x140ee0cb0
namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PlayerCharacter(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter

// @f4 0x140ee0d00
namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_2

// @f4 0x140ee0d50
namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_3

// @f4 0x140ee0da0
namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_4 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_4(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_4

// @f4 0x140ee0df0
namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_5 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_5(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_5

// @f4 0x140ee0e40
namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_6 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_6(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PlayerCharacter_6

// @f4 0x140ee0eb0
namespace ns_DFALL_NiTMapItem_unsigned_int_unsigned_char_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_unsigned_int_unsigned_char_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 16, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_unsigned_int_unsigned_char_Allocate

// @f4 0x140ee1240
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSActorCellEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1270
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSActorDeathEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140ee12a0
namespace ns_BSTArray_Clear_PlayerCharacter {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBobbleheadCollected_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter

// @f4 0x140ee12d0
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBounty_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1300
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkChestLooted_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1330
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCorpseEaten_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1360
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCriticalHitEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1390
namespace ns_BSTArray_Clear_PlayerCharacter_2 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCustomMarkerUpdate_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_2

// @f4 0x140ee13c0
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDaysJailed_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee13f0
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFatmanDeaths_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1420
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFinePaid_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1450
namespace ns_BSTArray_Clear_PlayerCharacter_3 {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_3

// @f4 0x140ee1480
namespace ns_BSTArray_Clear_PlayerCharacter_4 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFusionCoreConsumed_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_4

// @f4 0x140ee14b0
namespace ns_BSTArray_Clear_PlayerCharacter_5 {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFusionCoreEjected_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_5

// @f4 0x140ee14e0
namespace ns_BSTArray_Clear_PlayerCharacter_6 {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHolotapeStateChanged_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_6

// @f4 0x140ee1510
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInvestmentMade_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1540
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkItemCrafted_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1570
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkItemPickpocketed_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee15a0
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkItemSteal_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee15d0
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkJailEscape_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1600
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkJailing_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1630
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkJunkItemFound_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1660
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLevelIncrease_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1690
namespace ns_BSTArray_Clear_PlayerCharacter_7 {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_7

// @f4 0x140ee16c0
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMineDisarmed_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee16f0
namespace ns_BSTArray_Clear_PlayerCharacter_8 {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMysteriousStrangerVisits_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_8

// @f4 0x140ee1720
namespace ns_BSTArray_Clear_PlayerCharacter_9 {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_9

// @f4 0x140ee1750
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerAddicted_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1780
namespace ns_BSTArray_Clear_PlayerCharacter_10 {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_10

// @f4 0x140ee17b0
namespace ns_BSTArray_Clear_PlayerCharacter_11 {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_11

// @f4 0x140ee17e0
namespace ns_BSTArray_Clear_PlayerCharacter_12 {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerInDialogueChanged_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_12

// @f4 0x140ee1810
namespace ns_BSTArray_Clear_PlayerCharacter_13 {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerLifeStateChanged_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_13

// @f4 0x140ee1840
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPoisonedWeapon_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1870
namespace ns_BSTArray_Clear_PlayerCharacter_14 {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRelationshipChange_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_14

// @f4 0x140ee18a0
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRicochetHit_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee18d0
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSandmanKill_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1900
namespace ns_BSTArray_Clear_PlayerCharacter_15 {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_15

// @f4 0x140ee1930
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTerminalHacked_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1960
namespace ns_BSTArray_Clear_PlayerCharacter_16 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTravelMarkerStateChange_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_16

// @f4 0x140ee1990
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWeaponAttack_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee19c0
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPositionPlayerEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140ee19f0
namespace ns_BSTArray_Clear_PlayerCharacter_17 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_PlayerCharacter(bool enable);
};

void NiCamera::BSTArray_Clear_PlayerCharacter(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_17

// @f4 0x140ee1a20
namespace ns_BSTArray_Clear_PlayerCharacter_18 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_PlayerCharacter_2(bool enable);
};

void NiCamera::BSTArray_Clear_PlayerCharacter_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_18

// @f4 0x140ee1a50
namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_Clear {
struct ImageSpaceModifierInstanceForm;  // ImageSpaceModifierInstanceForm

// BSTArray<ImageSpaceModifierInstanceForm*, BSTArrayHeapAllocator>
struct ImageSpaceModifierInstanceFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ImageSpaceModifierInstanceFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1a80
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Clear {
// BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray {
    void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x140ee1ac0
namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_Clear {
struct TESImageSpaceModifier;  // TESImageSpaceModifier

// BSTArray<TESImageSpaceModifier*, BSTArrayHeapAllocator>
struct TESImageSpaceModifierPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESImageSpaceModifierPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1af0
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleIntInt;  // BSTTuple<int,int>

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleIntIntArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1b20
namespace ns_BSTArray_Clear_PlayerCharacter_19 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_19

// @f4 0x140ee1b50
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem16* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem16* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1bd0
namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_Clear {
struct BSTTupleNiPoint3AITimeStamp;  // BSTTuple<NiPoint3,AITimeStamp>

// BSTArray<BSTTuple<NiPoint3,AITimeStamp>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleNiPoint3AITimeStampArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1c00
namespace ns_BSTArray_Clear_PlayerCharacter_20 {
struct BSPointerHandleProjectileBSUntypedPointerHandle215;  // BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleProjectileBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleProjectileBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter_20

// @f4 0x140ee1c30
namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_Clear {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_Clear(RefCountedArray* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1ce0
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Clear {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBezierCurve_SampleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1ee0
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_PlayerAutoAimActorEvent_ClearValue(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ClearValue

// @f4 0x140ee1f40
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_PlayerCommandTypeEvent_ClearValue(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ClearValue

// @f4 0x140ee1fa0
namespace ns_NiTMapBase_ClearValue_NiTMapItem_u_int_u_char {
template <class T> class DFALL;

template <class T0, class T1, class T2> class NiTMapBase;

template <class T0, class T1> class NiTMapItem;

// src: RTTI (slot 4 of NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>'s vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiTMapBase_ClearValue_NiTMapItem_u_int_u_char(NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>* object)
{
}
}   // namespace ns_NiTMapBase_ClearValue_NiTMapItem_u_int_u_char

// @f4 0x140ee1fb0
namespace ns_BSTArray_ConstructDefaultItems_PlayerCharacter {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_PlayerCharacter()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_PlayerCharacter

// @f4 0x140ee1fc0
namespace ns_BSTArray_ConstructDefaultItems_PlayerCharacter_2 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_PlayerCharacter_2()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_PlayerCharacter_2

// @f4 0x140ee1fd0
namespace ns_BSTArray_ConstructDefaultItems_PlayerCharacter_3 {
struct Element
{
    uint8_t unknown000[0xc];
    float unknown00c;
};

void BSTArray_ConstructDefaultItems_PlayerCharacter_3(Element** elements, uint32_t index, uint32_t count)
{
    Element* current = *elements + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            if (current != nullptr)
                current->unknown00c = -3.402823466e+38f;
            ++current;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_PlayerCharacter_3

// @f4 0x140ee2000
namespace ns_BSTArray_ConstructDefaultItems_PlayerCharacter_4 {
struct Entry
{
    uint64_t value0;
    uint64_t value1;
};

struct EntryArray
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_PlayerCharacter_4(EntryArray* object, uint32_t index, uint32_t count)
{
    Entry* entry = &object->entries[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t zero = 0;
        do
        {
            if (entry != nullptr)
            {
                entry->value0 = zero;
                entry->value1 = zero;
            }
            ++entry;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_PlayerCharacter_4

// @f4 0x140ee2030
namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter {
void BSTScatterTableKernel_ConstructEntry_PlayerCharacter(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>(arg1) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x4) = value3;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter

// @f4 0x140ee2050
namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_2 {
void BSTScatterTableKernel_ConstructEntry_PlayerCharacter_2(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_2

// @f4 0x140ee2070
namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_3 {
void BSTScatterTableKernel_ConstructEntry_PlayerCharacter_3(uint64_t *argument1,uint64_t argument2,uint64_t *argument3,uint32_t *argument4)

{

  if (argument1 != (uint64_t *)0x0) {

    *argument1 = *argument3;

    *(uint32_t *)(argument1 + 1) = *argument4;

    *(uint32_t *)((int64_t)argument1 + 0xc) = argument4[1];

    *(uint32_t *)(argument1 + 2) = argument4[2];

    *(uint32_t *)((int64_t)argument1 + 0x14) = argument4[3];

    argument1[3] = argument2;

  }

  return;

}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_3

// @f4 0x140ee20a0
namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_4 {
struct SourceData
{
    uint16_t values[4];
};

struct DestinationData
{
    uint64_t unknown000;
    uint16_t values[4];
    uint64_t handle;
};

void BSTScatterTableKernel_ConstructEntry_PlayerCharacter_4(DestinationData* object, uint64_t handle, const uint64_t* source, const SourceData* extra)
{
    if (object == nullptr)
        return;

    object->unknown000 = *source;
    object->values[0] = extra->values[0];
    object->values[1] = extra->values[1];
    object->values[2] = extra->values[2];
    object->values[3] = extra->values[3];
    object->handle = handle;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_4

// @f4 0x140ee20e0
namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5 {
struct BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Pair
{
    BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Pair(const BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Pair& o) : a(o.a), b(o.b) {}
    uint32_t a;
    uint32_t b;
};

// Reasoned: an entry (key, pair, owner) constructed in place.
struct BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Entry
{
    BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Entry(void* o, const uint64_t& k, const BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Pair& p) : key(k), pair(p), owner(o) {}

    uint64_t           key;   // 0x00
    BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Pair pair;  // 0x08
    void*              owner; // 0x10
};

void BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5(BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Entry* entry, void* owner, const uint64_t* key, const BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Pair* pair)
{
    new (entry) BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5_Entry(owner, *key, *pair);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_5

// @f4 0x140ee2100
namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_6 {
struct RefCounted {
    long refCount;
};

struct Entry {
    uint32_t type;
    RefCounted* object;
    void* data;
};

void BSTScatterTableKernel_ConstructEntry_PlayerCharacter_6(Entry* entry, void* data, const uint32_t* type, RefCounted** object) {
    if (!entry)
        return;

    entry->type = *type;
    entry->object = *object;

    if (*object)
        _InterlockedIncrement(&(*object)->refCount);

    entry->data = data;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_6
