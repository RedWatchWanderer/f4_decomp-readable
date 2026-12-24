// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14252f020
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor {
// BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f020 {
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
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14252f020 {
    void BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor();

    SmallArrayAllocator_14252f020 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f020::BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor

// @f4 0x14252f070
namespace ns_BSTSmallArray_BSPathingAvoidNode_1_dtor {
// BSTSmallArray_BSPathingAvoidNode_1_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f070 {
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
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14252f070 {
    void BSTSmallArray_BSPathingAvoidNode_1_dtor();

    SmallArrayAllocator_14252f070 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f070::BSTSmallArray_BSPathingAvoidNode_1_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSPathingAvoidNode_1_dtor

// @f4 0x14252f110
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPathManagerAgentStaticAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f160
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f1b0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f200
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPathManagerAgentStaticAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f250
namespace ns_IMovementQueryStaticAvoider_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryStaticAvoider, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryStaticAvoider
{
public:
	virtual ~IMovementQueryStaticAvoider() { IMovementInterface_dtor(this); }

	void* IMovementQueryStaticAvoider_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryStaticAvoider::IMovementQueryStaticAvoider_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryStaticAvoider::~IMovementQueryStaticAvoider();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryStaticAvoider_scalar_deleting_dtor

// @f4 0x14252f2b0
namespace ns_IMovementSetStaticAvoider_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetStaticAvoider, vtable slot 0 is its scalar deleting destructor)
class IMovementSetStaticAvoider
{
public:
	virtual ~IMovementSetStaticAvoider() { IMovementInterface_dtor(this); }

	void* IMovementSetStaticAvoider_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetStaticAvoider::IMovementSetStaticAvoider_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetStaticAvoider::~IMovementSetStaticAvoider();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetStaticAvoider_scalar_deleting_dtor

// @f4 0x14252f310
namespace ns_MovementPathManagerAgentStaticAvoider_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPathManagerAgentStaticAvoider_dtor(void*, int);

void* MovementPathManagerAgentStaticAvoider_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementPathManagerAgentStaticAvoider_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementPathManagerAgentStaticAvoider_scalar_deleting_dtor

// @f4 0x14252f370
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add {
template <unsigned int N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

struct NineFloatEntry {
    float values[9];
};

struct NineFloatEntryArray : BSTSmallArrayHeapAllocator<0x24>, BSTArrayBase {
    NineFloatEntry* GetData() {
        return (capacity & 0x80000000) ? reinterpret_cast<NineFloatEntry*>(local) : static_cast<NineFloatEntry*>(heap);
    }

    uint32_t BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add(const NineFloatEntry& entry);
};

// Appends a copy of the entry and returns its index.
uint32_t NineFloatEntryArray::BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add(const NineFloatEntry& entry) {
    uint32_t currentCapacity = capacity & 0x7FFFFFFF;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x24> > functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(NineFloatEntry));
    new (GetData() + index) NineFloatEntry(entry);
    return index;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Add

// @f4 0x14252f420
namespace ns_BSTArray_AddUninitialized_MovementPathManagerAgentStaticAvoider {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize24(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x30)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x24);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f460
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Clear {
// BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f460 {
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
    uint64_t buffer28;  // 28
};

struct SmallArray_14252f460 {
    void BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Clear(bool a_freeMemory);

    SmallArrayAllocator_14252f460 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f460::BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Clear

// @f4 0x14252f4b0
namespace ns_BSTDerivedCreator_Create_MovementPathManagerAgentStaticAvoider {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPathManagerAgentStaticAvoider;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementPathManagerAgentStaticAvoider_ctor(void* memory);  // MovementPathManagerAgentStaticAvoider's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementPathManagerAgentStaticAvoider on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc8, 0, false);
    if (memory) {
        return MovementPathManagerAgentStaticAvoider_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f500
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_MovementPathManagerAgentStaticAvoider {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_MovementPathManagerAgentStaticAvoider(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementPathManagerAgentStaticAvoider
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14252f520
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_DestructItems()
{
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_DestructItems

// @f4 0x14252f530
namespace ns_MovementErrorTracker_QBuffering {
struct Getter14252f530 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    int f30;
    unsigned char value34;
};

unsigned char MovementErrorTracker_QBuffering(Getter14252f530* self) {
    return self->value34;
}
}   // namespace ns_MovementErrorTracker_QBuffering

// @f4 0x14252f540
namespace ns_MovementErrorTracker_QError {
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float MovementErrorTracker_QError(Obj* self) { return self->m_value; }
}   // namespace ns_MovementErrorTracker_QError

// @f4 0x14252f550
namespace ns_MovementErrorTracker_QPredictedDisplacement {
struct Obj {
    char m_pad[0x28];
    float m_value;
};

float MovementErrorTracker_QPredictedDisplacement(Obj* self) { return self->m_value; }
}   // namespace ns_MovementErrorTracker_QPredictedDisplacement

// @f4 0x14252f560
namespace ns_BSPathingStream_Trait_Read_MovementPathManagerAgentStaticAvoider {
struct RecordReader
{
    virtual void Reset();
    virtual void ReadFloat(float* value);
    virtual void ReadFlags(uint32_t* value);
    virtual void ReadIndex(uint32_t* value);
    virtual void ReadCount(uint32_t* count);
};

struct Sample
{
    float values[9];
};

struct SampleBuffer
{
    uint32_t storageFlags;
    union
    {
        Sample* heap;
        Sample inlineSamples[1];
    };

    Sample* Data()
    {
        return (storageFlags & 0x80000000) ? inlineSamples : heap;
    }

    Sample& operator[](uint32_t index)
    {
        return Data()[index];
    }
};

bool BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_SetSize(SampleBuffer* samples, uint32_t count);
void BSPathingAvoidNode_Read(Sample* sample, RecordReader* reader);

bool BSPathingStream_Trait_Read_MovementPathManagerAgentStaticAvoider(RecordReader* reader, SampleBuffer* samples)
{
    uint32_t count;
    reader->ReadCount(&count);
    BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_SetSize(samples, count);
    for (uint32_t index = 0; index < count; ++index)
        BSPathingAvoidNode_Read(&(*samples)[index], reader);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f600
namespace ns_BSPathingStream_Trait_BSPathingAvoidNode_Read {
void BSPathingAvoidNode_Read(void *value, void *object);

bool BSPathingStream_Trait_BSPathingAvoidNode_Read(void *object, void *value) {
  BSPathingAvoidNode_Read(value, object);
  return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingAvoidNode_Read

// @f4 0x14252f620
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_SetSize {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>
struct BSPathingAvoidNodeArraySmall36 : BSTSmallArrayHeapAllocator<36>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingAvoidNodeArraySmall36::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 36  /* sizeof(BSPathingAvoidNode) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 36  /* sizeof(BSPathingAvoidNode) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_SetSize

// @f4 0x14252f6d0
namespace ns_BSPathingStream_Trait_Write_MovementPathManagerAgentStaticAvoider {
struct Element_14252f6d0
{
    char data[0x24];
};

class Stream_14252f6d0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Reserve(uint32_t count);   // 0x20

    bool BSPathingStream_Trait_Write_MovementPathManagerAgentStaticAvoider(void* array);
};

struct SmallArray_14252f6d0
{
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad04;
    void* external;             // 0x08 (or inline storage)
    char inlineRest[0x30 - 0x10];
    uint32_t size;              // 0x30

};

void BSPathingAvoidNode_Write(Element_14252f6d0* element, Stream_14252f6d0* stream) throw();

bool Stream_14252f6d0::BSPathingStream_Trait_Write_MovementPathManagerAgentStaticAvoider(void* arrayPtr)
{
    SmallArray_14252f6d0* array = (SmallArray_14252f6d0*)arrayPtr;
    uint32_t count = array->size;
    Reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        void* base = array->isLocal ? (void*)&array->external : array->external;
        BSPathingAvoidNode_Write(&((Element_14252f6d0*)base)[i], this);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f760
namespace ns_BSPathingStream_Trait_BSPathingAvoidNode_Write {
// src: reasoned name

void BSPathingAvoidNode_Write(void*, void*);

bool BSPathingStream_Trait_BSPathingAvoidNode_Write(char* rcx, char* rdx)
{
    BSPathingAvoidNode_Write(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingAvoidNode_Write

// @f4 0x142b3bbf0
namespace ns_init_IMovementQueryStaticAvoider_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryStaticAvoider_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryStaticAvoider_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryStaticAvoiderFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryStaticAvoider_TypeString, "IMovementQueryStaticAvoider");
    atexit_atonexit(atexit_IMovementQueryStaticAvoider_TypeString);
}
}   // namespace ns_init_IMovementQueryStaticAvoider_TypeString

// @f4 0x142b3bc20
namespace ns_init_IMovementSetStaticAvoider_TypeString {
class BSFixedString;

extern BSFixedString IMovementSetStaticAvoider_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementSetStaticAvoider_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementSetStaticAvoider_TypeString()
{
    BSFixedString_ctor_char(&IMovementSetStaticAvoider_TypeString, "IMovementSetStaticAvoider");
    atexit_atonexit(atexit_IMovementSetStaticAvoider_TypeString);
}
}   // namespace ns_init_IMovementSetStaticAvoider_TypeString

// @f4 0x142b3bc50
namespace ns_init_DEG_15_MovementPathManagerAgentStaticAvoider {
extern float DEG_1_MovementPathManagerAgentStaticAvoider;
extern float real_41700000;
extern float DEG_15_MovementPathManagerAgentStaticAvoider;

void init_DEG_15_MovementPathManagerAgentStaticAvoider()
{
	DEG_15_MovementPathManagerAgentStaticAvoider = real_41700000 * DEG_1_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_DEG_15_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3bc70
namespace ns_init_DEG_1_MovementPathManagerAgentStaticAvoider {
extern float DEG_TO_RAD_MovementPathManagerAgentStaticAvoider;
extern float DEG_1_MovementPathManagerAgentStaticAvoider;

void init_DEG_1_MovementPathManagerAgentStaticAvoider()
{
    DEG_1_MovementPathManagerAgentStaticAvoider = DEG_TO_RAD_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_DEG_1_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3bc90
namespace ns_init_DEG_360_MovementPathManagerAgentStaticAvoider {
extern float DEG_1_MovementPathManagerAgentStaticAvoider;
extern float real_43b40000;
extern float DEG_360_MovementPathManagerAgentStaticAvoider;

void init_DEG_360_MovementPathManagerAgentStaticAvoider()
{
	DEG_360_MovementPathManagerAgentStaticAvoider = real_43b40000 * DEG_1_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_DEG_360_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3bdd0
namespace ns_init_bStaticAvoidanceTriggerMovementBlockedSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bStaticAvoidanceTriggerMovementBlockedSC;   // INISetting "bStaticAvoidanceTriggerMovementBlocked:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bStaticAvoidanceTriggerMovementBlockedSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bStaticAvoidanceTriggerMovementBlocked:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bStaticAvoidanceTriggerMovementBlocked:Pathfinding" (the key of the setting at bStaticAvoidanceTriggerMovementBlockedSC)
void InitINISetting_bStaticAvoidanceTriggerMovementBlocked_Pathfinding()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bStaticAvoidanceTriggerMovementBlockedSC);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bStaticAvoidanceTriggerMovementBlockedSC);
}
}   // namespace ns_init_bStaticAvoidanceTriggerMovementBlockedSC

// @f4 0x142b3bf80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerAgentStaticAvoider {
extern float DEG_15_MovementPathManagerAgentStaticAvoider;
extern float fMaxAngleToConsiderForwardC_MovementPathManagerAgentStaticAvoider;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerAgentStaticAvoider()
{
    fMaxAngleToConsiderForwardC_MovementPathManagerAgentStaticAvoider = DEG_15_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3bfa0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentStaticAvoider {
extern float DEG_1_MovementPathManagerAgentStaticAvoider;
extern float fSmallAngleS_MovementPathManagerAgentStaticAvoider;

void init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentStaticAvoider()
{
    fSmallAngleS_MovementPathManagerAgentStaticAvoider = DEG_1_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3bfc0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider {
extern float DEG_1_MovementPathManagerAgentStaticAvoider;
extern float fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider()
{
    fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider = DEG_1_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3c050
namespace ns_init_fTotalTimePaddingC {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fTotalTimePaddingC;
void DestroyINISetting_fTotalTimePadding_Pathfinding();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fTotalTimePadding:Pathfinding"
void InitINISetting_fTotalTimePadding_Pathfinding()
{
    INISettingCollection::Register(&fTotalTimePaddingC, 0.5f);
    atexit_atonexit(DestroyINISetting_fTotalTimePadding_Pathfinding);
}
}   // namespace ns_init_fTotalTimePaddingC

// @f4 0x142c02e40
namespace ns_atexit_IMovementQueryStaticAvoider_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryStaticAvoider_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryStaticAvoider_TypeString() { BSFixedString_dtor(&IMovementQueryStaticAvoider_TypeString); }
}   // namespace ns_atexit_IMovementQueryStaticAvoider_TypeString

// @f4 0x142c02e50
namespace ns_atexit_IMovementSetStaticAvoider_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetStaticAvoider_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetStaticAvoider_TypeString() { BSFixedString_dtor(&IMovementSetStaticAvoider_TypeString); }
}   // namespace ns_atexit_IMovementSetStaticAvoider_TypeString

// @f4 0x142c02e60
namespace ns_atexit_autoRegisterMovementPathManagerAgentStaticAvoider {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPathManagerAgentStaticAvoider;

void atexit_autoRegisterMovementPathManagerAgentStaticAvoider()
{
    autoRegisterMovementPathManagerAgentStaticAvoider = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementPathManagerAgentStaticAvoider

// @f4 0x142c02e70
namespace ns_atexit_bStaticAvoidanceTriggerMovementBlockedSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bStaticAvoidanceTriggerMovementBlockedSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bStaticAvoidanceTriggerMovementBlocked:Pathfinding" (the key of the setting at bStaticAvoidanceTriggerMovementBlockedSC)
void DestroyINISetting_bStaticAvoidanceTriggerMovementBlocked_Pathfinding()
{
	bStaticAvoidanceTriggerMovementBlockedSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bStaticAvoidanceTriggerMovementBlockedSC));
	Setting_dtor(&bStaticAvoidanceTriggerMovementBlockedSC);
}
}   // namespace ns_atexit_bStaticAvoidanceTriggerMovementBlockedSC

// @f4 0x142c02eb0
namespace ns_atexit_fAcceptableErrorRatioC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAcceptableErrorRatioC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAcceptableErrorRatio:Pathfinding" (the key of the setting at fAcceptableErrorRatioC)
void DestroyINISetting_fAcceptableErrorRatio_Pathfinding()
{
	fAcceptableErrorRatioC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAcceptableErrorRatioC));
	Setting_dtor(&fAcceptableErrorRatioC);
}
}   // namespace ns_atexit_fAcceptableErrorRatioC

// @f4 0x142c02ef0
namespace ns_atexit_fDefaultAvoidNodeCostC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDefaultAvoidNodeCostC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultAvoidNodeCost:Pathfinding" (the key of the setting at fDefaultAvoidNodeCostC)
void DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding()
{
	fDefaultAvoidNodeCostC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDefaultAvoidNodeCostC));
	Setting_dtor(&fDefaultAvoidNodeCostC);
}
}   // namespace ns_atexit_fDefaultAvoidNodeCostC

// @f4 0x142c02f30
namespace ns_atexit_fDefaultStaticAvoidNodeRadiusSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDefaultStaticAvoidNodeRadiusSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultStaticAvoidNodeRadius:Pathfinding" (the key of the setting at fDefaultStaticAvoidNodeRadiusSC)
void DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding()
{
	fDefaultStaticAvoidNodeRadiusSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDefaultStaticAvoidNodeRadiusSC));
	Setting_dtor(&fDefaultStaticAvoidNodeRadiusSC);
}
}   // namespace ns_atexit_fDefaultStaticAvoidNodeRadiusSC

// @f4 0x142c02f70
namespace ns_atexit_fTotalDisplacementThresholdRadiusMultC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fTotalDisplacementThresholdRadiusMultC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalDisplacementThresholdRadiusMult:Pathfinding" (the key of the setting at fTotalDisplacementThresholdRadiusMultC)
void DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding()
{
	fTotalDisplacementThresholdRadiusMultC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fTotalDisplacementThresholdRadiusMultC));
	Setting_dtor(&fTotalDisplacementThresholdRadiusMultC);
}
}   // namespace ns_atexit_fTotalDisplacementThresholdRadiusMultC

// @f4 0x142c02fb0
namespace ns_atexit_fTotalTimePaddingC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fTotalTimePaddingC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalTimePadding:Pathfinding" (the key of the setting at fTotalTimePaddingC)
void DestroyINISetting_fTotalTimePadding_Pathfinding()
{
	fTotalTimePaddingC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fTotalTimePaddingC));
	Setting_dtor(&fTotalTimePaddingC);
}
}   // namespace ns_atexit_fTotalTimePaddingC

// @f4 0x142c02ff0
namespace ns_atexit_fTotalTimeThresholdC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fTotalTimeThresholdC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalTimeThreshold:Pathfinding" (the key of the setting at fTotalTimeThresholdC)
void DestroyINISetting_fTotalTimeThreshold_Pathfinding()
{
	fTotalTimeThresholdC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fTotalTimeThresholdC));
	Setting_dtor(&fTotalTimeThresholdC);
}
}   // namespace ns_atexit_fTotalTimeThresholdC

// @f4 0x142c03030
namespace ns_atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPathManagerAgentStaticAvoider;
void BSFixedString_dtor(void *object);

void atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementPathManagerAgentStaticAvoider); }
}   // namespace ns_atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString
