// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stddef.h>
#include <string.h>

// @f4 0x14163a640
namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph {
__int64 BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph

// @f4 0x14163a650
namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_2 {
__int64 BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_2(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_2

// @f4 0x14163a660
namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_3 {
__int64 BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_3(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_3

// @f4 0x14163a670
namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_4 {
__int64 BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_4(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_4

// @f4 0x14163a680
namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_5 {
__int64 BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_5(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_5

// @f4 0x14163a690
namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_6 {
__int64 BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_6(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_BShkbAnimationGraph_6

// @f4 0x14163a6a0
namespace ns_BSTArrayConstIterator_operator_inc_BShkbAnimationGraph {
struct Object
{
    Object& BSTArrayConstIterator_operator_inc_BShkbAnimationGraph();

    uint64_t value; // 0x00
};

// Advances the value by 0xfc and returns the object.
Object& Object::BSTArrayConstIterator_operator_inc_BShkbAnimationGraph()
{
    value += 0xfc;
    return *this;
}
}   // namespace ns_BSTArrayConstIterator_operator_inc_BShkbAnimationGraph

// @f4 0x14163a6b0
namespace ns_BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_inc

// @f4 0x14163a6c0
namespace ns_BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_inc

// @f4 0x14163a6d0
namespace ns_BSTArrayIterator_BShkNonTransformController_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BShkNonTransformController_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BShkNonTransformController_operator_inc

// @f4 0x14163a6e0
namespace ns_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_inc(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace ns_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_inc

// @f4 0x14163a6f0
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_BShkbAnimationGraph {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_operator_inc_BShkbAnimationGraph(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_BShkbAnimationGraph

// @f4 0x14163a710
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy10ToBoundary200(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x10;
    const uintptr_t end = chunk + 0x200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph

// @f4 0x14163a740
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2 {
// BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph: advances a chunked-list iterator by one 24-byte entry, moving to the next
// chunk (32 entries each, link at the end) when the current one is used up.

struct EntryChunk
{
    char entries[0x300];
    EntryChunk* next;
};

struct ChunkIterator
{
    ChunkIterator* BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph();

    char* current;
    EntryChunk* chunk;
};

ChunkIterator* ChunkIterator::BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph()
{
    current += 0x18;
    EntryChunk** link = &chunk->next;
    if (current >= reinterpret_cast<char*>(link)) {
        chunk = *link;
        if (chunk) {
            current = chunk->entries;
        }
    }
    return this;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2

// @f4 0x14163a770
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_3 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy90ToBoundary1200(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x90;
    const uintptr_t end = chunk + 0x1200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_3

// @f4 0x14163a7a0
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_4 {
struct BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct* BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2(BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);


    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }


    void* loaded_val = *reinterpret_cast<void**>(search_addr);


    self->unk08 = loaded_val;

    if (loaded_val == nullptr)
    {
        return self;
    }


    self->unk00 = loaded_val;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_4

// @f4 0x14163a7d0
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_5 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy58ToBoundaryB00(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x58;
    const uintptr_t end = chunk + 0xb00;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_5

// @f4 0x14163a800
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_6 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy18ToBoundary300(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x18;
    const uintptr_t end = chunk + 0x300;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_6

// @f4 0x14163a830
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_7 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy20ToBoundary400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x20;
    const uintptr_t end = chunk + 0x400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_7

// @f4 0x14163a860
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_8 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy28ToBoundary500(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x28;
    const uintptr_t end = chunk + 0x500;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_8

// @f4 0x14163a890
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_9 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorByA0ToBoundary1400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0xa0;
    const uintptr_t end = chunk + 0x1400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_9

// @f4 0x14163a8c0
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_10 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy70ToBoundaryE00(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x70;
    const uintptr_t end = chunk + 0xe00;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_10

// @f4 0x14163a8f0
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_11 {
struct BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct* BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_3(BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);


    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }


    void* loaded_val = *reinterpret_cast<void**>(search_addr);


    self->unk08 = loaded_val;

    if (loaded_val == nullptr)
    {
        return self;
    }


    self->unk00 = loaded_val;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_11

// @f4 0x14163a920
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_12 {
struct BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct* BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_4(BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);


    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }


    void* loaded_val = *reinterpret_cast<void**>(search_addr);


    self->unk08 = loaded_val;

    if (loaded_val == nullptr)
    {
        return self;
    }


    self->unk00 = loaded_val;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_12

// @f4 0x14163a950
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_13 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary100(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x100;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_13

// @f4 0x14163a980
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_14 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy48ToBoundary900(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x48;
    const uintptr_t end = chunk + 0x900;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_14

// @f4 0x14163a9b0
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_15 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy18ToBoundary300(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x18;
    const uintptr_t end = chunk + 0x300;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_15

// @f4 0x14163a9e0
namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_16 {
struct BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct* BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_5(BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_2_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);


    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }


    void* loaded_val = *reinterpret_cast<void**>(search_addr);


    self->unk08 = loaded_val;

    if (loaded_val == nullptr)
    {
        return self;
    }


    self->unk00 = loaded_val;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BShkbAnimationGraph_16

// @f4 0x14163aa10
namespace ns_ArrayEqualFunctor_operator_call_BShkbAnimationGraph {
// src: reasoned; a two-word key
struct Key {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned; true when both words of the two keys are equal (an equality functor). Name unknown.
bool ArrayEqualFunctor_operator_call_BShkbAnimationGraph(void* unused, const Key* a, const Key* b)
{
    return a->first == b->first && a->second == b->second;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_BShkbAnimationGraph

// @f4 0x14163aa30
namespace ns_ArrayEqualFunctor_operator_call_BShkbAnimationGraph_2 {
bool ArrayEqualFunctor_operator_call_BShkbAnimationGraph_2(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_BShkbAnimationGraph_2

// @f4 0x14163aa40
namespace ns_BSTBTreePolicy_NoOpFunctor_operator_call_hkbNode_hkbNode {
// src: reasoned - constant getter
int BSTBTreePolicy_NoOpFunctor_operator_call_hkbNode_hkbNode()
{
    return 1;
}
}   // namespace ns_BSTBTreePolicy_NoOpFunctor_operator_call_hkbNode_hkbNode

// @f4 0x14163aa50
namespace ns_NonTransControllerSyncFunctor_operator_call {
class Visitor {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* value);
};

// src: reasoned; passes the held value to slot 2 of the visitor when there is one; returns 1. Name unknown.
int NonTransControllerSyncFunctor_operator_call(void* const* value, Visitor* visitor)
{
    if (visitor) {
        visitor->Slot02(*value);
    }
    return 1;
}
}   // namespace ns_NonTransControllerSyncFunctor_operator_call

// @f4 0x14163aa80
namespace ns_NonTransControllerTargetFinder_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkaSkeleton
{
public:
    char pad00[0x58];
    hkStringPtr* m_floatSlots;          // 0x58 (hkArray<hkStringPtr> data)
};

template <class T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }
    T* m_pntr;
};

class NiAVObject;

class BShkNonTransformController
{
public:
    class ConstructionInfo
    {
    public:
        explicit ConstructionInfo(const hkStringPtr& arName) : pName(&arName)
        {
            ParseName();
        }

        const hkStringPtr* pName;       // 0x00
        NiAVObject* pRoot;              // 0x08
        char pad10[0x44];
        char Params[0x4c];              // 0x54

    protected:
        void ParseName();
    };

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Init(char* apParams, NiAVObject* apRoot);

    unsigned int uiSource;              // 0x08
    void* spTarget;                     // 0x10
};

class NonTransControllerTargetFinder
{
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController);

    hkRefPtr<const hkaSkeleton> pSkeleton;  // 0x00
    NiAVObject* pRoot;                      // 0x08
    unsigned int uiFloatSlots;              // 0x10
};

// src: PC_PDB_2019 0x14163aa80
BSContainer::ForEachResult NonTransControllerTargetFinder::operator()(BShkNonTransformController* apController)
{
    if (apController && (unsigned int)(int)apController->uiSource < uiFloatSlots)
    {
        BShkNonTransformController::ConstructionInfo cinfo(pSkeleton->m_floatSlots[(int)apController->uiSource]);
        cinfo.pRoot = pRoot;
        apController->Init(cinfo.Params, cinfo.pRoot);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_NonTransControllerTargetFinder_operator_call

// @f4 0x14163aaf0
namespace ns_BShkbAnimationGraphInternal_PublishChannelsFunctor_operator_call {
uint64_t BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(uint64_t);
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint32_t BShkbAnimationGraphInternal_PublishChannelsFunctor_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(value1);
    if (callResult1 == 0) {
        return 1;
    }
    BSFixedString_ctor_BSFixedString(callResult1, arg2);
    return 1;
}
}   // namespace ns_BShkbAnimationGraphInternal_PublishChannelsFunctor_operator_call

// @f4 0x14163ace0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BShkbAnimationGraph {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BShkbAnimationGraph(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::AutoRegisterFactory_scalar_deleting_dtor_BShkbAnimationGraph(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BShkbAnimationGraph

// @f4 0x14163ad30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph

// @f4 0x14163ad80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_2

// @f4 0x14163ade0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_3 {
// Stand-in for the class this method belongs to; field10 sits at offset 0x10.
struct SomeClass {
    uint64_t unk00;    // 0x00
    uint64_t unk08;    // 0x08
    uint64_t field10;  // 0x10

    SomeClass* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_3(int arg2);
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(SomeClass* self);
void MemoryManager_UpdateInitState(uint32_t* a, uint32_t* b);
void MemoryManager_Deallocate(uint32_t* a, SomeClass* self, int c);

// Resets field10, runs a base init, then - when arg2 is odd - refreshes the global
// state and notifies the global object, returning this.
SomeClass* SomeClass::BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_3(int arg2) {
    this->field10 = 0;
    BSFixedString_dtor(this);
    if (arg2 & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_3

// @f4 0x14163ae40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_4 {
struct MemoryManager;

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(void* str);  // BSFixedString::~BSFixedString
void MemoryManager_UpdateInitState(void* mgr, unsigned int* pFence);  // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void* mgr, void* ptr, int zero);  // MemoryManager::Deallocate

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_4(void* entry, int flags)  // src: PDB 1.10.155
{
    *(void**)((uintptr_t)entry + 0x18) = nullptr;
    BSFixedString_dtor((void*)((uintptr_t)entry + 8));
    BSFixedString_dtor(entry);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, 0);
    }
    return entry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_4

// @f4 0x14163aeb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_5 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x90];
    void* ptr90;
};

extern "C" Cls* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_5(Cls* self, uint32_t flags)
{
    self->ptr90 = nullptr;
    BSFixedString_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_5

// @f4 0x14163af10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_6(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_6

// @f4 0x14163af70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_7 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_BShkbAnimationGraph_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_7(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_BShkbAnimationGraph_2(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_7

// @f4 0x14163afd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_8(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    BSFixedString_dtor(&apArg1->m8);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_8

// @f4 0x14163d020
namespace ns_GraphPhysicsStepListener_BeforeWholePhysicsUpdate_GenerateGraphImpl {
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
void BShkbAnimationGraph_BeforeWholePhysicsUpdate(void*, void*);
extern unsigned long hkMonitorStream_m_instance;
}

struct MonitorEntry {
    const char* name;
    uint32_t time;
    uint32_t pad;
};

struct MonitorStream {
    void* pad0;
    MonitorEntry* cur;
    void* pad10;
    MonitorEntry* end;
};

struct PhysicsStepListener {
    uint8_t pad0[0x10];
    uint32_t inlineCount;
    uint32_t pad14;
    void* inlineArr[30];
    void** extraArr;
    uint32_t extraCap;
    uint32_t pad114;
    uint32_t extraCount;
};

extern "C" void GraphPhysicsStepListener_BeforeWholePhysicsUpdate_GenerateGraphImpl(PhysicsStepListener* self, int aiNumThreads, void* apTaskGraphOut) {
    (void)aiNumThreads; (void)apTaskGraphOut;
    MonitorStream* stream = (MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    if (stream->cur < stream->end) {
        MonitorEntry* e = stream->cur;
        e->name = "TtGraphPhysicsStepListener-BeforeWholePhysicsUpdate";
        e->time = (uint32_t)__rdtsc();
        stream->cur = e + 1;
    }

    if (self->inlineCount != 0) {
        char buf[0x8000];
        void* aligned = (void*)(((uintptr_t)buf + 15) & ~(uintptr_t)15);
        for (uint32_t i = 0; i < self->inlineCount; ++i) {
            BShkbAnimationGraph_BeforeWholePhysicsUpdate(self->inlineArr[i], aligned);
        }
        uint32_t extra = self->extraCount;
        for (uint32_t i = 0; i < extra; ++i) {
            BShkbAnimationGraph_BeforeWholePhysicsUpdate(self->extraArr[i], aligned);
        }
    }

    if (stream->cur < stream->end) {
        MonitorEntry* e = stream->cur;
        e->name = "Et";
        e->time = (uint32_t)__rdtsc();
        stream->cur = e + 1;
    }
}
}   // namespace ns_GraphPhysicsStepListener_BeforeWholePhysicsUpdate_GenerateGraphImpl

// @f4 0x14163d140
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_BShkbAnimationGraph();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_BShkbAnimationGraph() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph

// @f4 0x14163d1b0
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_2 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_2

// @f4 0x14163d220
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_3 {
struct Page
{
    unsigned char data[0x1200];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1200 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin_BShkbAnimationGraph_2(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin_BShkbAnimationGraph_2(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_3

// @f4 0x14163d290
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_4 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_BShkbAnimationGraph_3();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_BShkbAnimationGraph_3() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_4

// @f4 0x14163d300
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_5 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryB00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xb00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xb00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_5

// @f4 0x14163d370
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_6 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_6

// @f4 0x14163d3e0
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_7 {
struct StreamChunk
{
    uint8_t payload[1024];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator BSTObjectArena_Begin_BShkbAnimationGraph_4() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::BSTObjectArena_Begin_BShkbAnimationGraph_4() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_7

// @f4 0x14163d450
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_8 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_8

// @f4 0x14163d4c0
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_9 {
struct _Page_14163d4c0 {
    uint64_t items[0x280];
    _Page_14163d4c0* next;
};

struct _Iter_14163d4c0 {
    uint64_t* cur;
    _Page_14163d4c0* page;
    _Iter_14163d4c0(uint64_t* c, _Page_14163d4c0* p) : cur(c), page(p) {}
};

struct _ChunkQ_14163d4c0 {
    uint64_t alloc;
    _Page_14163d4c0* head;
    _Page_14163d4c0** tailNext;
    _Page_14163d4c0* tail;
    _Page_14163d4c0* freeList;
    uint64_t* tailEnd;
    uint64_t* headPtr;

    uint64_t* EndPtr() const {
        uint64_t* e = tailEnd;
        if (tail && e >= tail->items + 0x280 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _Iter_14163d4c0 Begin() const;
};

// Returns the start iterator of a chunked pointer queue, stepping across full pages.
// src: reasoned name
_Iter_14163d4c0 _ChunkQ_14163d4c0::Begin() const {
    return (headPtr == tailEnd)
        ? _Iter_14163d4c0(EndPtr(), NULL)
        : _Iter_14163d4c0(head ? headPtr : NULL, head);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_9

// @f4 0x14163d530
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_10 {
struct Page
{
    uint8_t unk000[0xE00];
    void**  overflow; // 0xE00
};

struct Position
{
    Position(void** item, void* owner) : item(item), owner(owner) {}

    void** item;  // 0x00
    void*  owner; // 0x08
};

struct Container
{
    Position BSTObjectArena_Begin_BShkbAnimationGraph_5();
    void** Start()
    {
        void** item = first;
        if (page && item >= reinterpret_cast<void**>(&page->overflow) && page->overflow)
        {
            item = page->overflow;
        }
        return item;
    }

    uint64_t        unk00;
    void*           owner;  // 0x08
    uint64_t        unk10;
    Page* page;   // 0x18
    uint64_t        unk20;
    void**          first;  // 0x28
    void**          last;   // 0x30
};

// Returns the position after the last item; for an empty container that is the start of the storage in use.
Position Container::BSTObjectArena_Begin_BShkbAnimationGraph_5()
{
    return last == first ? Position(Start(), NULL) : Position(owner ? last : NULL, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_10

// @f4 0x14163d5a0
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_11 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_BShkbAnimationGraph_6();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_BShkbAnimationGraph_6() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_11

// @f4 0x14163d610
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_12 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_BShkbAnimationGraph_7();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_BShkbAnimationGraph_7() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_12

// @f4 0x14163d680
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Begin_void {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Begin_void(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x14163d6f0
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_13 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary900(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x900) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x900);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_13

// @f4 0x14163d760
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_14 {
struct Entry;
struct EntryPage
{
    unsigned char payload[0x300];
    Entry* next;
};

struct EntryIterator
{
    Entry* entry;
    const void* owner;

    EntryIterator(Entry* current, const void* container)
        : entry(current), owner(container)
    {}
};

struct EntryRange
{
    void* pagePool;
    const void* owner;
    EntryPage* firstPage;
    EntryPage* lastPage;
    Entry* firstEntry;
    Entry* boundary;
    Entry* current;
};

inline Entry* NormalizeBoundary(Entry* entry, const EntryPage* page)
{
    if (page && entry >= static_cast<const void*>(&page->next))
    {
        Entry* continuation = page->next;
        if (continuation)
            entry = continuation;
    }
    return entry;
}

struct EntryCursor
{
    EntryRange range;

    EntryIterator BSTObjectArena_Begin_BShkbAnimationGraph_8() const;
};

EntryIterator EntryCursor::BSTObjectArena_Begin_BShkbAnimationGraph_8() const
{
    Entry* current = range.current;
    Entry* boundary = range.boundary;
    return current == boundary
        ? EntryIterator(NormalizeBoundary(boundary, range.lastPage), 0)
        : EntryIterator(range.owner ? current : 0, range.owner);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_14

// @f4 0x14163d7d0
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_15 {
struct ChunkOwner;

// A 0x200-byte chunk followed by the link to the next chunk.
struct Chunk
{
    uint8_t bytes[0x200];
    uint8_t* next;  // 0x200
};

// Position in a chunked buffer: the byte pointer and the owner it walks.
struct ChunkPosition
{
    uint8_t* pointer;
    ChunkOwner* owner;  // 0x08

    ChunkPosition(uint8_t* p, ChunkOwner* o) : pointer(p), owner(o) {}
};

// Reader over a chunked buffer.
struct ChunkReader
{
    void* vtable;
    ChunkOwner* owner;  // 0x08
    uint8_t pad10[8];
    Chunk* chunk;       // 0x18
    uint8_t pad20[8];
    uint8_t* cursor;    // 0x28
    uint8_t* end;       // 0x30

    // The cursor, moved on to the next chunk when it sits at the end of a full one.
    uint8_t* ReadPointer() const
    {
        uint8_t* pointer = cursor;
        if (chunk && pointer >= reinterpret_cast<uint8_t*>(&chunk->next) && chunk->next)
            pointer = chunk->next;
        return pointer;
    }

    ChunkPosition BSTObjectArena_Begin_BShkbAnimationGraph_9() const;
};

// Current read position: at the end of a full chunk it moves on to the next chunk.
ChunkPosition ChunkReader::BSTObjectArena_Begin_BShkbAnimationGraph_9() const
{
    return end == cursor ? ChunkPosition(ReadPointer(), 0) : ChunkPosition(owner ? end : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph_15

// @f4 0x14163d880
namespace ns_BSTArray_Clear_BShkbAnimationGraph {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSMovementDataChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph

// @f4 0x14163d8b0
namespace ns_BSTArray_Clear_BShkbAnimationGraph_2 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph_2

// @f4 0x14163d8e0
namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSTransformDeltaEvent;  // BSTEventSink<BSTransformDeltaEvent>

// BSTArray<BSTEventSink<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTransformDeltaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14163d910
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_Clear {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BShkNonTransformControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_Clear

// @f4 0x14163d940
namespace ns_BSTArray_Clear_BShkbAnimationGraph_3 {
// BSTArray_Clear_BShkbAnimationGraph: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
};

struct SmallArray {
    void BSTArray_Clear_BShkbAnimationGraph(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_Clear_BShkbAnimationGraph(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph_3

// @f4 0x14163d980
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_Clear {
struct BSBoneLODSetting;  // BSBoneLODSetting

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBoneLODSettingArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_Clear

// @f4 0x14163d9b0
namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_Clear {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BShkbAnimationGraph_DeferredMoveArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_Clear

// @f4 0x14163d9e0
namespace ns_BSTArray_Clear_BShkbAnimationGraph_4 {
class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();
    const char* data;
};

struct Elem
{
    uint64_t pad00;
    BSFixedString_dtor_ name;
    uint64_t pad10;
};

struct SmallArray
{
    uint32_t flags;
    uint32_t pad04;
    Elem* storage;
    char pad10[0x20 - 0x10];
    uint32_t size;

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_Clear_BShkbAnimationGraph_2(bool freeMemory) throw();
};

void SmallArray::BSTArray_Clear_BShkbAnimationGraph_2(bool freeMemory) throw()
{
    uint32_t local = flags >> 31;
    Elem* first = local ? (Elem*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        Elem* it = local ? (Elem*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].name.~BSFixedString_dtor_();
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph_4

// @f4 0x14163da70
namespace ns_BSTArray_Clear_BShkbAnimationGraph_5 {
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_BShkbAnimationGraph_3(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 0x28;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -0x10));
        BSFixedString_dtor((uint64_t)(value1 + -0x20));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph_5

// @f4 0x14163db00
namespace ns_BSTArray_Clear_BShkbAnimationGraph_6 {
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_BShkbAnimationGraph_4(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x18;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph_6

// @f4 0x14163db80
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Clear {
struct ScrapHeap;

struct FixedString
{
    const char* text;
};

struct NamedEntry
{
    FixedString name;
    void* value;
};

struct NamedEntryArray;
void BSFixedString_dtor(FixedString* string);
void BSScrapArrayAllocator_Deallocate(NamedEntryArray* array);

struct NamedEntryArray
{
    ScrapHeap* heap;
    NamedEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Clear(bool releaseStorage);
};

void NamedEntryArray::BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Clear(bool releaseStorage)
{
    NamedEntry* entry = entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Clear

// @f4 0x14163dbf0
namespace ns_BSTArray_Clear_BShkbAnimationGraph_7 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BShkbAnimationGraph_5(bool enable);
};

void NiCamera::BSTArray_Clear_BShkbAnimationGraph_5(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph_7

// @f4 0x14163dc20
namespace ns_BSTArray_Clear_BShkbAnimationGraph_8 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_BShkbAnimationGraph_6(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph_8

// @f4 0x14163dca0
namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear {
// hkRefPtr base: Havok ref-counted pointer wrapper  // src: PDB 1.10.155
struct hkRefPtrBase
{
    void* pPtr;                             // 0x00
    union
    {
        long m_memSizeAndRefCount;  // 0x08
        struct
        {
            unsigned short m_referenceCount; // 0x08
            unsigned short m_memSize;        // 0x0a
        };
    };
};

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArrayHeapAllocator<8>  // src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator_8
{
    SmallArrayCore Core;
};

// BSTArray<hkRefPtr<hkbEventPayload>,BSTSmallArrayHeapAllocator<8>>  // src: PDB 1.10.155
struct BSTArray_hkRefPtr_hkbEventPayload : BSTSmallArrayHeapAllocator_8, BSTArrayBase
{
};

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

// BSTArray<hkRefPtr<hkbEventPayload>,BSTSmallArrayHeapAllocator<8> >::Clear  // src: PDB 1.10.155
void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(BSTArray_hkRefPtr_hkbEventPayload* this_, bool abFreeMemory)
{
    SmallArrayBuffer* p_Buffer = &this_->Core.Buffer;
    unsigned int uiUsingInternalBuffer = this_->Core.uiUsingInternalBuffer;
    void* pExternal = &this_->Core.Buffer;
    if (this_->Core.uiUsingInternalBuffer == 0)
        pExternal = p_Buffer->pExternal;
    if (pExternal != nullptr)
    {
        unsigned int iSize = this_->size;
        if (uiUsingInternalBuffer == 0)
            p_Buffer = (SmallArrayBuffer*)p_Buffer->pExternal;
        if (iSize != 0)
        {
            __int64 i = iSize;
            do
            {
                hkRefPtrBase* pRef = (hkRefPtrBase*)p_Buffer->pExternal;
                if (pRef != nullptr && pRef->m_memSize != 0)
                {
                    long previous;
                    long updated;
                    do
                    {
                        previous = pRef->m_memSizeAndRefCount;
                        updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                    } while (_InterlockedCompareExchange(&pRef->m_memSizeAndRefCount, updated, previous) != previous);
                    if ((unsigned short)updated == 0)
                        ((void(__fastcall**)(hkRefPtrBase*))pRef->pPtr)[3](pRef);
                }
                p_Buffer->pExternal = nullptr;
                ++p_Buffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this_);
        this_->size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x14163dd70
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_Clear {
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
    void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_Clear(bool freeMem) {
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
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_Clear

// @f4 0x14163ddf0
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Clear {
struct QueueBlock {
    void* items[32];
    QueueBlock* next;
};

struct BlockQueue {
    void* allocator;
    QueueBlock* head;
    QueueBlock** tail;
    QueueBlock* writeBlock;
    QueueBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);

    void RecycleBlock(QueueBlock*& block, bool freeMemory)
    {
        if (freeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(block);
        } else {
            block->next = freeBlocks;
            freeBlocks = block;
        }
    }

    void PopHeadBlock(bool freeMemory)
    {
        QueueBlock* next = head->next;
        if (head == writeBlock) {
            writeCursor = 0;
            readCursor = 0;
            tail = &head;
            writeBlock = 0;
        } else {
            readCursor = reinterpret_cast<void**>(next);
        }
        RecycleBlock(head, freeMemory);
        head = next;
    }

    void PopFront(bool freeMemory)
    {
        QueueBlock* block = head;
        ++readCursor;
        if (readCursor >= block->items + 32)
            PopHeadBlock(freeMemory);
        --count;
    }

    void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Clear(bool freeMemory);
};

// Empties the queue: pops every queued item, releases the remaining blocks, resets the cursors and, when asked,
// returns the spare blocks to the allocator.
void BlockQueue::BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Clear(bool freeMemory)
{
    while (count)
        PopFront(freeMemory);
    while (head)
        PopHeadBlock(freeMemory);
    writeBlock = 0;
    writeCursor = 0;
    readCursor = 0;
    tail = &head;
    if (freeMemory) {
        while (freeBlocks) {
            QueueBlock* next = freeBlocks->next;
            BSTObjectArenaScrapAlloc_Deallocate(freeBlocks);
            freeBlocks = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x14163df40
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string entries and optionally releases active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph

// @f4 0x14163e090
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_2 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    uint64_t pad10;

    ~Item() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string pairs and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_2

// @f4 0x14163e1f0
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_3 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint8_t unk08[0x88];

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 144-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_3

// @f4 0x14163e340
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_4 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint64_t unk08;

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 16-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_4

// @f4 0x14163e490
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_5 {
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>,
//                BSTObjectArenaScrapAlloc, 32>  // src: PDB 1.10.155

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
    void BSTObjectArenaScrapAlloc_Deallocate(void* pPage);
};

struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    struct Page
    {
        char cBuffer[0xB00];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void Clear(bool abFreeMemory);
};

void BSTObjectArena_ClearFront_BShkbAnimationGraph_4(BSTObjectArena* pArena, bool abFreeMemory);

// Drops the live elements, then walks the used pages and the free list,
// returning the pages to the free list or to the scrap allocator.
void BSTObjectArena::Clear(bool abFreeMemory)
{
    while (this->Size != 0)
        BSTObjectArena_ClearFront_BShkbAnimationGraph_4(this, abFreeMemory);

    while (this->pHead != nullptr)
    {
        Page* next = this->pHead->pNext;
        if (this->pHead == this->pCurr)
        {
            this->pCurrAddPos = nullptr;
            this->pCurrHeadPos = nullptr;
            this->ppTail = &this->pHead;
            this->pCurr = nullptr;
        }
        else
        {
            this->pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory)
        {
            this->BSTObjectArenaScrapAlloc_Deallocate(this->pHead);
        }
        else
        {
            this->pHead->pNext = this->pAvail;
            this->pAvail = this->pHead;
        }
        this->pHead = next;
    }

    this->pCurr = nullptr;
    this->pCurrAddPos = nullptr;
    this->pCurrHeadPos = nullptr;
    this->ppTail = &this->pHead;

    if (abFreeMemory && this->pAvail != nullptr)
    {
        do
        {
            Page* pNext = this->pAvail->pNext;
            this->BSTObjectArenaScrapAlloc_Deallocate(this->pAvail);
            this->pAvail = pNext;
        } while (this->pAvail != nullptr);
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_5

// @f4 0x14163e590
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_6 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_6

// @f4 0x14163e6f0
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_7 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t str[2];
    uint64_t pad10[2];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued 32-byte string entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_7

// @f4 0x14163e840
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_8 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    uint8_t pad10[0x18];

    ~Item() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued 40-byte string pairs and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_8

// @f4 0x14163e9a0
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_9 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint8_t unk08[0x98];

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 160-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_9

// @f4 0x14163eaf0
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_10 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint8_t unk08[0x68];

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 112-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_10

// @f4 0x14163ec40
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_11 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Str {
    void* ptr;

    ~Str() {
        BSFixedString_dtor(this);
    }
};

struct Item {
    Str s00;
    Str s08;
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining string-pair items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_11

// @f4 0x14163eda0
namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_12 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr str; uint8_t pad[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbAnimationGraph_12

// @f4 0x14163eef0
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void ReleaseThis() = 0;
    union {
        long refPair;
        struct {
            uint16_t lowRef;
            uint16_t highRef;
        };
    };
    void DecRef() {
        if (highRef == 0) return;
        long oldVal;
        long newVal;
        do {
            oldVal = refPair;
            newVal = (oldVal & ~0xffffL) | ((oldVal - 1) & 0xffffL);
        } while (_InterlockedCompareExchange(&refPair, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ReleaseThis();
        }
    }
};

struct SmartPtr {
    RefObj* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};

struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Releases queued reference-counted pointers and frees or recycles pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x141640030
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_5 {
uint64_t BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData(uint64_t, uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_5(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData(arg1, arg3, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = arg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_5

// @f4 0x141640070
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_6 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_6(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_6

// @f4 0x1416400d0
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_7 {
// src: PC_PDB_2019 0x1416400d0
class BSFixedString
{
public:
	void* pData;
};

namespace BShkbUtils
{
	// src: PC_PDB_2019 0x1416400d0
	struct SavedManualSelectorGeneratorData
	{
		BSFixedString CurrentGeneratorName;
		short CurrentGeneratorIndex;
		unsigned short ActiveTransitionInfoArrayIndex;
		unsigned short NumActiveTransitions;
	};
}

void BSFixedString_ctor_BSFixedString(BSFixedString* apDest, const BSFixedString& arSource);

// src: PC_PDB_2019 0x1416400d0
struct BSTScatterTableDefaultKVStorage
{
};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry : public TStorage
{
	TKey Key;
	TValue Value;
	BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableScrapAllocator
{
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TScrapAllocator>
struct BSTScatterTableTraits
{
};

template <class TTraits, int N>
struct BSTScatterTableKernel
{
	typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> EntryType;

	static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const BSFixedString& aKey, const BShkbUtils::SavedManualSelectorGeneratorData& aValue)
	{
		if (!apEntry)
			return;

		BShkbUtils::SavedManualSelectorGeneratorData& rValue = apEntry->Value;
		BSFixedString_ctor_BSFixedString(&apEntry->Key, aKey);
		BSFixedString_ctor_BSFixedString(&rValue.CurrentGeneratorName, aValue.CurrentGeneratorName);
		rValue.CurrentGeneratorIndex = aValue.CurrentGeneratorIndex;
		rValue.ActiveTransitionInfoArrayIndex = aValue.ActiveTransitionInfoArrayIndex;
		rValue.NumActiveTransitions = aValue.NumActiveTransitions;
		apEntry->pNext = apNext;
	}
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> > > BShkbManualSelectorTraits;

template struct BSTScatterTableKernel<BShkbManualSelectorTraits, 8>;
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_7

// @f4 0x1416401b0
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_9 {
struct ConfiguredObject
{
    uint8_t unk00[0xa0];
    void* unkA0;
};

void BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedSyncClipGenData(ConfiguredObject* object, void* a, void* b);

void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_9(ConfiguredObject* object, void* first, void* second, void* third)
{
    if (object == 0)
        return;
    BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedSyncClipGenData(object, second, third);
    object->unkA0 = first;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_9

// @f4 0x1416401f0
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_10 {
uint64_t BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(uint64_t, uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BShkbUtils_SavedTweenerModifierData(arg1, arg3, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = arg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_10

// @f4 0x141640230
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_11 {
// Assigns a source value into a holder's payload slot after releasing its
// previous contents.
extern "C" void BSFixedString_ctor_BSFixedString(void* destination, const void* source);

// A holder whose payload pointer sits at offset 0x10 and whose discriminator
// byte sits at offset 8.
struct ValueHolder {
    void* unk00;
    uint8_t kind;
    uint8_t pad09[7];
    void* value;
};

void BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_11(ValueHolder* self, void* value, const void* source, const uint8_t* kindSource) {
    if (!self)
        return;

    BSFixedString_ctor_BSFixedString(self, source);
    uint8_t kind = *kindSource;
    self->value = value;
    self->kind = kind;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbAnimationGraph_11

// @f4 0x141640340
namespace ns_BSTBTreePolicy_DeleteNode_BShkbAnimationGraph {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BShkbAnimationGraph(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BShkbAnimationGraph

// @f4 0x1416403b0
namespace ns_BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph

// @f4 0x141640410
namespace ns_BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph_2 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph_2(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph_2

// @f4 0x141640450
namespace ns_BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph_3 {
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph_3(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
    BSFixedString_dtor((arg1 + 8));
    return BSFixedString_dtor(arg1);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BShkbAnimationGraph_3

// @f4 0x1416404f0
namespace ns_BSTArray_DestructItems_BShkbAnimationGraph {
struct Item {
    void* field_0;
    void* field_8;
    void* field_10;
};

// An array with room for its first elements inside itself: the top bit of the capacity word says the elements
// live in the inline storage; otherwise the storage holds a pointer to a heap block.
struct ItemArray {
    uint32_t capacityAndFlags;
    uint32_t field_4;
    union {
        Item* heapItems;
        Item inlineItems[1];
    };

    Item* GetItems() { return (capacityAndFlags & 0x80000000) ? inlineItems : heapItems; }
};

void BSFixedString_dtor(void* object);

// Releases the member at +8 of each element in [index, index + count).
void BSTArray_DestructItems_BShkbAnimationGraph(ItemArray* array, uint32_t index, uint32_t count)
{
    Item* item = &array->GetItems()[index];
    if (count != 0) {
        size_t remaining = count;
        do {
            BSFixedString_dtor(&item->field_8);
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_BShkbAnimationGraph

// @f4 0x141640550
namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_2 {
// src: PDB 1.10.155

extern "C" void BSFixedString_dtor(void* p);

struct FixedStr {
    const char* data;
    ~FixedStr() { BSFixedString_dtor(this); }
};

struct Elem {
    uint64_t f00;
    FixedStr s08;
    uint64_t f10;
    FixedStr s18;
    uint64_t f20;
    FixedStr s28;
    FixedStr s30;
    uint64_t f38;
    uint64_t f40;
};

struct ScrapArr {
    void* scrapHeap;
    Elem* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;

    void DestructItems(uint32_t start, uint32_t count);
};

void ScrapArr::DestructItems(uint32_t start, uint32_t count) {
    Elem* p = &pData[start];
    for (uint32_t i = 0; i < count; ++i) {
        p[i].~Elem();
    }
}
}   // namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_2

// @f4 0x1416405c0
namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_3 {
extern "C" void BSFixedString_dtor(void* apStr);

struct StrWrap {
    uint64_t data;
    ~StrWrap() { BSFixedString_dtor(this); }
};

struct Elem {
    StrWrap s0;
    StrWrap s1;
    uint64_t f10;
};

struct ScrapArr {
    void* heap;
    Elem* data;
    uint32_t cap;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x1416405c0
void ScrapArr::DestructItems(uint32_t idx, uint32_t count) {
    Elem* p = &data[idx];
    for (uint32_t i = 0; i < count; ++i) {
        p->~Elem();
        ++p;
    }
}
}   // namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_3

// @f4 0x141640610
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_DestructItems {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedValue {
    BSFixedString name;
    uint64_t value;
};

struct NamedValueArray {
    uint64_t unk00;
    NamedValue* data;
};

// Destroys count entries starting at index.
void BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_DestructItems(NamedValueArray* array, uint32_t index, uint32_t count) {
    NamedValue* entry = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        entry[i].~NamedValue();
    }
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_DestructItems

// @f4 0x141640660
namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_4 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_BShkbAnimationGraph_2(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_4

// @f4 0x1416406b0
namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_5 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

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

// An array of hkRefPtr<T> whose elements live inline at +8 while bit 31 of the first word is set, else behind the
// pointer at +8.  src: reasoned
struct HavokReferenceSmallArray {
    hkReferencedObject** Data()
    {
        return (sizeAndFlags & 0x80000000) ? inlineData : data;
    }

    uint32_t sizeAndFlags;
    union {
        hkReferencedObject** data;
        hkReferencedObject* inlineData[1];
    };
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(HavokReferenceSmallArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->Data() + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_5

// @f4 0x141640740
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_DestructItems {
// BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_DestructItems: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count)
{
    ObjectEntry* first = data + index;
    for (uint32_t i = 0; i < count; ++i)
        first[i].~ObjectEntry();
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_DestructItems

// @f4 0x141640c00
namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_ClipGeneratorSaveData {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BShkbAnimationGraph(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_ClipGeneratorSaveData(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_ClipGeneratorSaveData

// @f4 0x141640c60
namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedDirectAtModifierData {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_2(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BShkbAnimationGraph_2(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedDirectAtModifierData(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedDirectAtModifierData

// @f4 0x141640cc0
namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedLookAtModifierData {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BShkbAnimationGraph_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedLookAtModifierData(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedLookAtModifierData

// @f4 0x141640d20
namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedPoseMatchingGenData {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_4(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BShkbAnimationGraph_4(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedPoseMatchingGenData

// @f4 0x141640d80
namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedStateMachineData {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_5(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BShkbAnimationGraph_5(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedStateMachineData(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedStateMachineData

// @f4 0x141640de0
namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedSyncClipGenData {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_6(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BShkbAnimationGraph_6(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedSyncClipGenData(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedSyncClipGenData

// @f4 0x141640e40
namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedTweenerModifierData {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedTweenerModifierData(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_BShkbUtils_SavedTweenerModifierData

// @f4 0x141640f00
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_9 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BShkbAnimationGraph_9(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_9

// @f4 0x141641000
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_10 {
struct HashEntry {
    void* key;
    uint8_t unk08[0x50];
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint8_t unk08[0x08];
    HashEntry* end;
};

HashEntry* BSTScatterTableKernel_GetAt_BShkbAnimationGraph_10(HashTable* table, HashEntry* buckets, uint32_t hash, void** key)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_10

// @f4 0x141641060
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_11 {
namespace BShkbUtils {
    struct SavedPoseMatchingGenData;
}

struct BSTScatterTableDefaultKVStorage;

struct BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData {
    BSFixedString key;
    char pad08[0x18];
    BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData* pNext;
};

struct BSTScatterTableDefaultHashPolicy_BSFixedString;

struct BSTScatterTableScrapAllocator_BSTScatterTableEntry;

struct BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData;

template <typename Traits>
class BSTScatterTableKernel;

template <>
class BSTScatterTableKernel<BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData> {
public:
    typedef BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData Entry;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue, BSFixedString const& aKey) const;
};

// src: PC_PDB_2019 0x141641060
BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData const* BSTScatterTableKernel<BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData>::GetAt(BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData const* apTable, unsigned int aHashValue, BSFixedString const& aKey) const
{
    Entry const* result = 0;
    if (apTable) {
        unsigned int mask = *(unsigned int*)((uint8_t*)this + 4) - 1;
        Entry const* entry = &apTable[mask & aHashValue];
        if (entry && entry->pNext) {
            void const* wanted = aKey.pData;
            do {
                if (entry->key.pData == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != *(Entry**)((uint8_t*)this + 0x10));
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_11

// @f4 0x1416410c0
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_12 {
struct WideScatterLookupEntry {
    uintptr_t key;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    WideScatterLookupEntry* next;
};

struct WideScatterLookupTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t unknown08;
    uint32_t unknown0c;
    WideScatterLookupEntry* chainEnd;
};

// src: reasoned name from looking up a wide scatter-table bucket by its hashed key.
const WideScatterLookupEntry* FindWideScatterEntry(const WideScatterLookupTable* table,
                                                    const WideScatterLookupEntry* entries,
                                                    uint32_t hash, const uintptr_t& key)
{
    const WideScatterLookupEntry* match = nullptr;
    if (entries) {
        const WideScatterLookupEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            const uintptr_t searchKey = key;
            do {
                if (entry->key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return match;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_12

// @f4 0x1416411c0
namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_13 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BShkbAnimationGraph_11(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbAnimationGraph_13

// @f4 0x141641220
namespace ns_BSTScatterTableBase_GetAtImpl_short_short_BShkbAnimationGraph {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BShkbAnimationGraph(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_short_short_BShkbAnimationGraph

// @f4 0x1416412b0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_float_BShkbAnimationGraph {
struct BSTScatterTableEntry_Float {
    void* Key;
    float Value;
    uint8_t pad0C[4];
    BSTScatterTableEntry_Float* pNext;
};

struct BSTScatterTableBase_Float {
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[8];
    BSTScatterTableEntry_Float* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_Float* pTable;
};

extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1416412b0
bool BSTScatterTableBase_Float_GetAtImpl(const BSTScatterTableBase_Float* table, const BSFixedString& aKey, float& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)aKey.pData, 0);

    BSTScatterTableEntry_Float* entry = table->pTable;
    BSTScatterTableEntry_Float* found = 0;
    if (entry) {
        uint32_t index = hash & (table->uiSize - 1);
        entry = &entry[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == aKey.pData) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        aValue = found->Value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_float_BShkbAnimationGraph

// @f4 0x141641350
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_ClipGeneratorSaveData {
// BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_ClipGeneratorSaveData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BShkbAnimationGraph(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_ClipGeneratorSaveData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_ClipGeneratorSaveData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BShkbAnimationGraph(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_ClipGeneratorSaveData

// @f4 0x1416413b0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedDirectAtModifierData {
// BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedDirectAtModifierData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BShkbAnimationGraph_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedDirectAtModifierData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedDirectAtModifierData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BShkbAnimationGraph_2(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedDirectAtModifierData

// @f4 0x141641410
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedLookAtModifierData {
// BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedLookAtModifierData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BShkbAnimationGraph_3(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedLookAtModifierData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedLookAtModifierData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BShkbAnimationGraph_3(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedLookAtModifierData

// @f4 0x141641470
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedPoseMatchingGenData {
// BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedPoseMatchingGenData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BShkbAnimationGraph_4(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BShkbAnimationGraph_4(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedPoseMatchingGenData

// @f4 0x1416414d0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedStateMachineData {
// BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedStateMachineData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BShkbAnimationGraph_5(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedStateMachineData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedStateMachineData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BShkbAnimationGraph_5(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedStateMachineData

// @f4 0x141641530
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedSyncClipGenData {
// BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedSyncClipGenData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BShkbAnimationGraph_6(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedSyncClipGenData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedSyncClipGenData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BShkbAnimationGraph_6(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedSyncClipGenData

// @f4 0x141641590
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedTweenerModifierData {
// BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedTweenerModifierData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedTweenerModifierData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedTweenerModifierData(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BShkbUtils_SavedTweenerModifierData

// @f4 0x1416415f0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_bool {
// BSTScatterTableBase_GetAtImpl_BSFixedString_bool: looks a 64-bit key up in a scatter table of one-byte values; when it is there, copies its value out.
// Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint8_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_BSFixedString_bool(const uint64_t& key, uint8_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_BSFixedString_bool(const uint64_t& key, uint8_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_bool

// @f4 0x141641730
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph

// @f4 0x141641780
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_2 {
// BSTScatterTableEntry<BSFixedString, short>: one slot of the hash table.
struct BSFixedStringShortEntry {
    void* key;
    uint16_t value;
    BSFixedStringShortEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values short: the counts of a hash table.
struct BSFixedStringShortEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringShortEntry* GetNewEntry(BSFixedStringShortEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringShortEntry* BSFixedStringShortEntryKernel::GetNewEntry(BSFixedStringShortEntry* entries)
{
    BSFixedStringShortEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_2

// @f4 0x1416417e0
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_3 {
// BSTScatterTableEntry<BSFixedString, float>: one slot of the hash table.
struct BSFixedStringFloatEntry {
    void* key;
    float value;
    BSFixedStringFloatEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values float: the counts of a hash table.
struct BSFixedStringFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringFloatEntry* GetNewEntry(BSFixedStringFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringFloatEntry* BSFixedStringFloatEntryKernel::GetNewEntry(BSFixedStringFloatEntry* entries)
{
    BSFixedStringFloatEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_3

// @f4 0x141641840
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_4 {
// BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper*>: one slot of the hash table.
struct BSFixedStringBSAnimationGraphLoadScrapperEntry {
    void* key;
    void* value;
    BSFixedStringBSAnimationGraphLoadScrapperEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSAnimationGraphLoadScrapper*: the counts of a hash table.
struct BSFixedStringBSAnimationGraphLoadScrapperEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSAnimationGraphLoadScrapperEntry* GetNewEntry(BSFixedStringBSAnimationGraphLoadScrapperEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSAnimationGraphLoadScrapperEntry* BSFixedStringBSAnimationGraphLoadScrapperEntryKernel::GetNewEntry(BSFixedStringBSAnimationGraphLoadScrapperEntry* entries)
{
    BSFixedStringBSAnimationGraphLoadScrapperEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_4

// @f4 0x1416418a0
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_5 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_5(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_5

// @f4 0x1416418f0
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_6 {
struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
};

Entry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_6(Table* table, Entry* entries)
{
    uint32_t count = table->count;
    Entry* entry = 0;
    if (count != 0)
    {
        uint32_t mask = table->capacity - 1;
        do
        {
            table->freeIndex = (table->freeIndex - 1) & mask;
            Entry* candidate = &entries[table->freeIndex];
            if (candidate->unknown090 == 0)
                entry = candidate;
        } while (entry == 0);
        table->count = count - 1;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_6

// @f4 0x141641950
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_7 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_7(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_7(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_7

// @f4 0x1416419b0
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_8 {
namespace BSStringPool { class Entry; }
class BSFixedString {
    BSStringPool::Entry* pData;
};

class ScrapHeap;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

namespace BShkbUtils {
struct SavedLookAtModifierBoneData;
struct SavedLookAtModifierData {
    bool flags[3];
    float weight;
    bool targetInsideLimits;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> bones;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> eyeBones;
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> class BSTScatterTableScrapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLookAtModifierData,
                             BSTScatterTableDefaultKVStorage> LookAtEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedLookAtModifierData,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<LookAtEntry>, 8> LookAtTraits;

// src: PC_PDB_2019 0x1416419b0
template <> LookAtEntry* BSTScatterTableKernel<LookAtTraits>::GetNewEntry(LookAtEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_8

// @f4 0x141641a10
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_9 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_9(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_9

// @f4 0x141641a60
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_10 {
struct ScatterEntry {
    uint64_t keyLow;
    uint64_t keyHigh;
    uint64_t valueLow;
    uint64_t valueHigh;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_10(ScatterTable* table, ScatterEntry* entries)
{
    const uint32_t freeCount = table->freeCount;
    ScatterEntry* freeEntry = nullptr;
    if (freeCount != 0) {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            ScatterEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        } while (freeEntry == nullptr);

        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_10

// @f4 0x141641ac0
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_11 {
namespace BSStringPool { class Entry; }
class BSFixedString {
    BSStringPool::Entry* pData;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString stateName;
    uint64_t transitionState;
    uint32_t stateTime;
    uint16_t stateIDs[4];
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> class BSTScatterTableScrapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
                             BSTScatterTableDefaultKVStorage> SavedStateEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedStateMachineData,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<SavedStateEntry>, 8> SavedStateTraits;

// src: PC_PDB_2019 0x141641ac0
template <> SavedStateEntry* BSTScatterTableKernel<SavedStateTraits>::GetNewEntry(SavedStateEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_11

// @f4 0x141641b20
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_12 {
class ScatterTable
{
public:
    struct Entry
    {
        uint8_t unknown000[0xa0];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_12(Entry* entries);

    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_12(Entry* entries)
{
    uint32_t index = freeIndex;
    Entry* entry = 0;
    if (count != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --count;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_12

// @f4 0x141641b80
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_13 {
// A slot of the table: 0x70 bytes of key and value, then the chain link (null while the slot is free).
struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_13(TableEntry* entries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
};

// Takes a free slot: walks the last-good index backwards (wrapping at the capacity) until it finds a slot with
// no chain link. Returns null when no slot is free.
TableEntry* ScatterTableState::BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_13(TableEntry* entries)
{
    TableEntry* entry = 0;
    if (free) {
        uint32_t mask = capacity - 1;
        do {
            good = (good - 1) & mask;
            TableEntry* candidate = entries + good;
            if (!candidate->next) {
                entry = candidate;
            }
        } while (!entry);
        --free;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_13

// @f4 0x141641bd0
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_14 {
// BSTScatterTableEntry<BSFixedString, bool>: one slot of the hash table.
struct BSFixedStringBoolEntry {
    void* key;
    bool value;
    BSFixedStringBoolEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values bool: the counts of a hash table.
struct BSFixedStringBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBoolEntry* GetNewEntry(BSFixedStringBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBoolEntry* BSFixedStringBoolEntryKernel::GetNewEntry(BSFixedStringBoolEntry* entries)
{
    BSFixedStringBoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_14

// @f4 0x1416420b0
namespace ns_BSTArray_InitialReserve_BShkbAnimationGraph {
// BSTArray_InitialReserve_BShkbAnimationGraph: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 72-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BShkbAnimationGraph(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_BShkbAnimationGraph(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 72);
}
}   // namespace ns_BSTArray_InitialReserve_BShkbAnimationGraph

// @f4 0x1416420f0
namespace ns_BSTArray_InitialReserve_BShkbAnimationGraph_2 {
// BSTArray_InitialReserve_BShkbAnimationGraph_2: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 24-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BShkbAnimationGraph_2(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_BShkbAnimationGraph_2(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 24);
}
}   // namespace ns_BSTArray_InitialReserve_BShkbAnimationGraph_2

// @f4 0x141642130
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 16);
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve

// @f4 0x141642170
namespace ns_BSTArray_InitialReserve_BShkbAnimationGraph_3 {
// BSTArray_InitialReserve_BShkbAnimationGraph_3: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 252-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BShkbAnimationGraph_3(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_BShkbAnimationGraph_3(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 252);
}
}   // namespace ns_BSTArray_InitialReserve_BShkbAnimationGraph_3

// @f4 0x1416421b0
namespace ns_BSTArray_InitialSetup_BShkbAnimationGraph {
class BSScrapArrayAllocator {};

// Reserves storage for a scrap array and initialises its elements.
extern bool BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
extern void BSTArray_ConstructDefaultItems_BShkbAnimationGraph_2(void* array, uint32_t first, uint32_t count);

struct ScrapArray : BSScrapArrayAllocator {
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase entries; // size at +0x18

    bool BSTArray_InitialSetup_BShkbAnimationGraph(uint32_t capacityHint, uint32_t count);
};

bool ScrapArray::BSTArray_InitialSetup_BShkbAnimationGraph(uint32_t capacityHint, uint32_t count)
{
    entries.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(&entries, &functor, capacityHint > count ? capacityHint : count, 0x48u);
    if (ok && count) {
        BSTArray_ConstructDefaultItems_BShkbAnimationGraph_2(this, 0, count);
        entries.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_InitialSetup_BShkbAnimationGraph

// @f4 0x141642240
namespace ns_BSTArray_InitialSetup_BShkbAnimationGraph_2 {
class BSFixedString_ctor_void_
{
public:
    BSFixedString_ctor_void_() throw();

    const char* data;
};

struct Element
{
    Element() throw() {}

    BSFixedString_ctor_void_ first;      // 0x00
    BSFixedString_ctor_void_ second;     // 0x08
    void* unknown10;                        // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    bool BSTArray_InitialSetup_BShkbAnimationGraph_2(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

bool ScrapArray::BSTArray_InitialSetup_BShkbAnimationGraph_2(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t reserve = minCount > count ? minCount : count;
    bool ok = BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(Element));
    if (ok && count)
    {
        Element* items = (Element*)data;
        for (uint32_t i = 0; i < count; ++i)
            new (&items[i]) Element();
        base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_InitialSetup_BShkbAnimationGraph_2

// @f4 0x1416424d0
namespace ns_BSTArray_Insert_u_int_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo {
// src: PC_PDB_2019 0x1416424d0
struct PushediStateInfo {
    unsigned __int64 a;
    unsigned __int64 b;
};
struct BSTTuple_PSI {
    int First;
    PushediStateInfo Second;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* data;
        char local[N];
    };
    void* Items() { return (capacity & 0x80000000) ? (void*)local : data; }
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arAllocator, void* apItems, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

class BSTArray_PSI : public BSTSmallArrayHeapAllocator<24>, public BSTArrayBase {
public:
    bool Insert(unsigned int aiIndex, const BSTTuple_PSI& aValue);
};

bool BSTArray_PSI::Insert(unsigned int aiIndex, const BSTTuple_PSI& aValue)
{
    uint32_t uiCapacity = capacity & 0x7fffffff;
    void* pData = Items();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > kFunctor(this);
    bool bResult = BSTArrayBase_InsertUninitialized(this, kFunctor, pData, uiCapacity, aiIndex, sizeof(BSTTuple_PSI));
    if (bResult) {
        BSTTuple_PSI* pItems = (BSTTuple_PSI*)Items();
        BSTTuple_PSI* pDst = &pItems[aiIndex];
        if (pDst) {
            pDst->First = aValue.First;
            pDst->Second = aValue.Second;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_Insert_u_int_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo

// @f4 0x141642710
namespace ns_BSTArray_InsertUninitialized_BShkbAnimationGraph {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[24];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<24> allocator;
    BSTArrayBase                   base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void BSTArray_InsertUninitialized_BShkbAnimationGraph(InlineArray* array, uint32_t index)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&array->allocator);

    BSTArrayBase_InsertUninitialized(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace ns_BSTArray_InsertUninitialized_BShkbAnimationGraph

// @f4 0x141642760
namespace ns_BSTArray_InsertUninitialized_BShkbAnimationGraph_2 {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[24];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<24> allocator;
    BSTArrayBase                   base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void BSTArray_InsertUninitialized_BShkbAnimationGraph(InlineArray* array, uint32_t index)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&array->allocator);

    BSTArrayBase_InsertUninitialized(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace ns_BSTArray_InsertUninitialized_BShkbAnimationGraph_2

// @f4 0x1416427b0
namespace ns_BSTArray_MoveItems_BShkbAnimationGraph {
struct BSTTupleIntBShkbAnimationGraph_PushediStateInfo;  // BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>, BSTSmallArrayHeapAllocator<24>>
struct BSTTupleIntBShkbAnimationGraph_PushediStateInfoArraySmall24 : BSTSmallArrayHeapAllocator<24>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleIntBShkbAnimationGraph_PushediStateInfoArraySmall24::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 24  /* sizeof(BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>) */);
}
}   // namespace ns_BSTArray_MoveItems_BShkbAnimationGraph

// @f4 0x1416427f0
namespace ns_BSTArray_MoveItems_BShkbAnimationGraph_2 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems_BShkbAnimationGraph(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_BShkbAnimationGraph_2

// @f4 0x141642820
namespace ns_BSTArray_MoveItems_BShkbAnimationGraph_3 {
struct BShkbAnimationGraph_PushedSpeedContourInfo;  // BShkbAnimationGraph::PushedSpeedContourInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24>>
struct BShkbAnimationGraph_PushedSpeedContourInfoArraySmall24 : BSTSmallArrayHeapAllocator<24>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BShkbAnimationGraph_PushedSpeedContourInfoArraySmall24::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 24  /* sizeof(BShkbAnimationGraph::PushedSpeedContourInfo) */);
}
}   // namespace ns_BSTArray_MoveItems_BShkbAnimationGraph_3

// @f4 0x141642860
namespace ns_BSTScatterTableKernel_NoOpFunctor_short_short_BShkbAnimationGraph {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_short_short_BShkbAnimationGraph()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_short_short_BShkbAnimationGraph

// @f4 0x141642870
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_short {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_short()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_short

// @f4 0x141642880
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_float_BShkbAnimationGraph {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_float_BShkbAnimationGraph()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_float_BShkbAnimationGraph

// @f4 0x141642890
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_ClipGeneratorSaveData

// @f4 0x1416428a0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedDirectAtModifierData

// @f4 0x1416428b0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLayerGeneratorData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLayerGeneratorData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLayerGeneratorData

// @f4 0x1416428c0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLookAtModifierData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLookAtModifierData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLookAtModifierData

// @f4 0x1416428d0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData

// @f4 0x1416428e0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedPoseMatchingGenData

// @f4 0x1416428f0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedStateMachineData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedStateMachineData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedStateMachineData

// @f4 0x141642900
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedSyncClipGenData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedSyncClipGenData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedSyncClipGenData

// @f4 0x141642910
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedTweenerModifierData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedTweenerModifierData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedTweenerModifierData

// @f4 0x141642920
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool

// @f4 0x141642930
namespace ns_BSTEventSource_BSMovementDataChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSMovementDataChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSMovementDataChangedEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_Notify

// @f4 0x141642c30
namespace ns_BSTEventSource_BSTransformDeltaEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTransformDeltaEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTransformDeltaEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_Notify

// @f4 0x1416432a0
namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_QIsValid {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

unsigned int BSFixedString_QLength(void*);

unsigned char BShkbAnimationGraph_PushedSpeedContourInfo_QIsValid(Object* apThis)
{
	if (apThis->u0)
	{
	unsigned int r0 = BSFixedString_QLength(&apThis->k8);
	unsigned __int64 v0 = r0;
	if ((unsigned int)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_QIsValid

// @f4 0x141643850
namespace ns_BSTFactoryManager_RegisterFactory_BSFixedString_BSAnimationGraphLoadScrapper {
void BSTScatterTableBase_SetAtImpl_BSFixedString_BSAnimationGraphLoadScrapper(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory_BSFixedString_BSAnimationGraphLoadScrapper(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl_BSFixedString_BSAnimationGraphLoadScrapper(object + 1, source, &count);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSFixedString_BSAnimationGraphLoadScrapper

// @f4 0x141643870
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph {
class ScrapHeap;

struct ShortKeyScatterBucket {
    uint16_t key;
    uint16_t unknown02;
    uint32_t value;
    ShortKeyScatterBucket* next;
};

struct ShortKeyScrapScatterTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ShortKeyScatterBucket* chainEnd;
    ScrapHeap* heap;
    ShortKeyScatterBucket* buckets;
};

void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, size_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* storage);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint16_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_15(ShortKeyScrapScatterTable* table, ShortKeyScatterBucket* buckets,
                   uint32_t hash, const ShortKeyScatterBucket* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable(ShortKeyScrapScatterTable* table)
{
    const uint32_t oldCapacity = table->capacity;
    ShortKeyScatterBucket* oldBuckets = table->buckets;
    const uint32_t capacity = oldCapacity != 0 ? 2 * oldCapacity : 8;

    ShortKeyScatterBucket* buckets = static_cast<ShortKeyScatterBucket*>(
        ScrapHeap_Allocate_u_int64_u_int64(table->heap, size_t(capacity) * sizeof(ShortKeyScatterBucket), 16));
    table->capacity = capacity;
    table->freeCount = capacity;
    table->buckets = buckets;
    table->nextFree = capacity;

    if (buckets) {
        for (uint32_t remaining = capacity; remaining != 0; --remaining, ++buckets) {
            buckets->next = nullptr;
        }
    }

    if (oldBuckets) {
        ShortKeyScatterBucket* entry = oldBuckets;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_15(table, table->buckets, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->heap, oldBuckets);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph

// @f4 0x141643940
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_2 {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_2();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_16(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BShkbAnimationGraph_2()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_16(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_2

// @f4 0x141643a10
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_3 {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_3();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_17(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BShkbAnimationGraph_3()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_17(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_3

// @f4 0x141643ae0
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_4 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed); // CRC-32 of an 8-byte key

// One 0x18-byte entry; next is NULL while the entry is unused.
struct Entry
{
    uint64_t         key;   // 0x00
    uint64_t         value; // 0x08
    Entry* next;  // 0x10
};

// A hash table whose entries live in a fixed buffer inside the table.
struct Table
{
    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_4();
    void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_18(Entry* entries, uint32_t hash, Entry* entry); // inserts an entry

    uint32_t         unk00;
    uint32_t         capacity;   // 0x04
    uint32_t         freeCount;  // 0x08
    uint32_t         unk0C;      // 0x0C
    uint64_t         unk10;
    Entry  buffer[8];  // 0x18
    Entry* entries;    // 0xD8
};

// Grows the table (or sets it up with eight entries) and inserts the old entries again.
void Table::BSTScatterTableBase_Rehash_BShkbAnimationGraph_4()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry* newEntries = buffer;
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    unk0C = newCapacity;
    if (newEntries && newCapacity)
    {
        Entry* entry = newEntries;
        uint32_t count = newCapacity;
        do
        {
            entry->next = NULL;
            ++entry;
        } while (--count);
    }
    if (oldEntries && oldCapacity)
    {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        do
        {
            --count;
            if (entry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_18(entries, hash, entry);
            }
            ++entry;
        } while (count);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_4

// @f4 0x141643b90
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_5 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_19(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_5();
};

void HashTable::BSTScatterTableBase_Rehash_BShkbAnimationGraph_5()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate_u_int64_u_int64(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_19(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_5

// @f4 0x141643c60
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_6 {
// Grows a scrap-heap scatter table to twice its size and moves every used entry into the new block.

// A per-thread bump allocator for short-lived blocks.  src: PC_PDB_2019
class ScrapHeap {
public:
    // src: PC_PDB_2019 0x141b13f70
    void* Allocate(size_t size, size_t alignment);
    // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// A pooled, case-insensitive string; equal strings share one buffer.  src: PC_PDB_2019
class BSFixedString {
public:
    const char* data;
};

// src: PC_PDB_2019
namespace BShkbUtils {

// src: PC_PDB_2019
struct SavedDirectAtModifierData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const BSFixedString& key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the scrap heap.  src: PC_PDB_2019
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* heap;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = static_cast<Entry*>(allocator.heap->Allocate(newCapacity * sizeof(Entry), 16));
    this->capacity = newCapacity;
    this->free = newCapacity;
    this->lastFree = newCapacity;
    allocator.entries = newEntries;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.heap->Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage> SavedDirectAtEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<SavedDirectAtEntry>, 8> SavedDirectAtTraits;

// src: PC_PDB_2019 0x141643c60
template void BSTScatterTableBase<SavedDirectAtTraits>::Rehash();

}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_6

// @f4 0x141643d40
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_7 {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_7();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_20(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BShkbAnimationGraph_7()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_20(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_7

// @f4 0x141643e10
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_8 {
struct Entry {
    uint64_t key;
    uint8_t pad_key[80];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate_u_int64_u_int64(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_21(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate_u_int64_u_int64(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_21(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_8

// @f4 0x141643ee0
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_9 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_22(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_9();
};

void HashTable::BSTScatterTableBase_Rehash_BShkbAnimationGraph_9()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate_u_int64_u_int64(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_22(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_9

// @f4 0x141643fb0
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_10 {
struct Entry {
    uint64_t key;
    uint8_t pad_key[24];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate_u_int64_u_int64(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_23(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate_u_int64_u_int64(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_23(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_10

// @f4 0x141644080
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_11 {
struct Entry {
    uint64_t key;
    uint8_t pad_key[32];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate_u_int64_u_int64(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_24(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate_u_int64_u_int64(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_24(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_11

// @f4 0x141644150
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_12 {
struct ScrapHeap;
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, uint64_t size, uint64_t alignment) throw();
void ScrapHeap_Deallocate(ScrapHeap* heap, void* ptr) throw();
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t data, uint32_t seed) throw();

struct Entry
{
    const char* key;            // 0x00
    char value[0x98];           // 0x08
    Entry* next;      // 0xa0
};

struct Table
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    uint32_t freeCount;         // 0x08
    uint32_t freeIdx;           // 0x0c
    char pad10[8];
    ScrapHeap* heap;  // 0x18
    Entry* entries;   // 0x20
};

bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_25(Table* table, Entry* entries, uint32_t hash, Entry* entry) throw();

// src: PC_PDB_2019 0x141644150
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_12(Table* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry* newEntries = (Entry*)ScrapHeap_Allocate_u_int64_u_int64(table->heap, (uint64_t)newCapacity * sizeof(Entry), 16);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->freeIdx = newCapacity;
    table->entries = newEntries;
    if (newEntries)
    {
        Entry* p = newEntries;
        for (uint32_t n = newCapacity; n != 0; n--, p++)
            p->next = 0;
    }
    if (oldEntries)
    {
        Entry* it = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0)
        {
            remaining--;
            if (it->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)it->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_25(table, table->entries, hash, it);
            }
            it++;
        }
        ScrapHeap_Deallocate(table->heap, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_12

// @f4 0x141644230
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_13 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);  // CRC32 of the key

struct TableEntry
{
	void*       key;          // 00
	uint8_t     value[0x68];  // 08
	TableEntry* next;         // 70 (nullptr = empty slot)
};

struct TableAllocator
{
	void* ScrapHeap_Allocate_u_int64_u_int64(uint64_t a_size, uint32_t a_alignment);  // allocate
	void ScrapHeap_Deallocate(void* a_block);                           // free
};

// src: reasoned - doubles the scatter table (8 slots when empty) and re-inserts every entry.
struct GrowableTable
{
	void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_26(TableEntry* a_entries, uint32_t a_hash, TableEntry* a_entry);  // insert during rehash
	void BSTScatterTableBase_Rehash_BShkbAnimationGraph_13();

	uint32_t        unk00;      // 00
	uint32_t        capacity;   // 04
	uint32_t        freeCount;  // 08
	uint32_t        goodSize;   // 0C
	uint64_t        unk10;      // 10
	TableAllocator* allocator;  // 18
	TableEntry*     entries;    // 20
};

void GrowableTable::BSTScatterTableBase_Rehash_BShkbAnimationGraph_13()
{
	uint32_t oldCapacity = capacity;
	TableEntry* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	TableEntry* fresh = static_cast<TableEntry*>(allocator->ScrapHeap_Allocate_u_int64_u_int64(static_cast<uint64_t>(newCapacity) * sizeof(TableEntry), 0x10));
	capacity = newCapacity;
	freeCount = newCapacity;
	goodSize = newCapacity;
	entries = fresh;
	if (fresh) {
		TableEntry* entry = fresh;
		for (uint32_t n = newCapacity; n; --n, ++entry)
			entry->next = 0;
	}
	if (oldEntries) {
		TableEntry* entry = oldEntries;
		for (uint32_t n = oldCapacity; n; ++entry) {
			--n;
			if (entry->next) {
				uint32_t hash;
				BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
				BSTScatterTableKernel_SetAt_BShkbAnimationGraph_26(entries, hash, entry);
			}
		}
		allocator->ScrapHeap_Deallocate(oldEntries);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_13

// @f4 0x141644300
namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_14 {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_14();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_27(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BShkbAnimationGraph_14()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_27(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbAnimationGraph_14

// @f4 0x1416443d0
namespace ns_BSTArray_Remove_BShkbAnimationGraph {
// src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;     // 0x00
    uint32_t isLocal : 1;       // bit 31: elements stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct BSTTuple_int_PushediStateInfo
{
    char data[24];
};

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSTTuple_int_PushediStateInfo, BSTSmallArrayHeapAllocator<24> > : public BSTSmallArrayHeapAllocator<24>
{
public:
    void Remove(uint32_t aiIndex, uint32_t aiHowMany);
    void* Data() { return isLocal ? (void*)local : heap; }

    BSTArrayBase base;          // 0x20
};

// src: PC_PDB_2019 0x1416443d0
void BSTArray<BSTTuple_int_PushediStateInfo, BSTSmallArrayHeapAllocator<24> >::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (Data())
            base.size = 0;
        return;
    }
    uint32_t count = base.size - aiIndex - aiHowMany;
    base.MoveItems(Data(), aiIndex, aiIndex + aiHowMany, count, sizeof(BSTTuple_int_PushediStateInfo));
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_BShkbAnimationGraph

// @f4 0x141644450
namespace ns_BSTArray_Remove_BShkbAnimationGraph_2 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct StringPair {
    BSFixedString first;
    BSFixedString second;
    ~StringPair() throw() {}
};

struct PairArray {
    BSScrapArrayAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x18

    // src: PC_PDB_2019 0x141644450
    void Remove(uint32_t aiIndex, uint32_t aiHowMany);
};

void PairArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        StringPair* item = (StringPair*)allocator.data;
        if (item)
        {
            uint32_t n = base.size;
            if (n != 0)
            {
                uint64_t i = n;
                do
                {
                    item->~StringPair();
                    ++item;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
    }
    else
    {
        StringPair* item = (StringPair*)allocator.data + aiIndex;
        if (aiHowMany != 0)
        {
            uint64_t i = aiHowMany;
            do
            {
                item->~StringPair();
                ++item;
                --i;
            } while (i != 0);
        }
        base.MoveItems(allocator.data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(StringPair));
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BShkbAnimationGraph_2

// @f4 0x141644530
namespace ns_BSTArray_Remove_BShkbAnimationGraph_3 {
// A fixed string is one pointer, with an out-of-line destructor.  src: PC_PDB_2019
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BShkbAnimationGraph {

// A pushed speed contour entry: the fixed string lies at offset 0x08.  src: PC_PDB_2019
struct PushedSpeedContourInfo {
    uint64_t contourId;
    BSFixedString contourName;
    uint64_t speed;
};

}  // namespace BShkbAnimationGraph

// The small-array allocator keeps one element inline when the high bit of flags is set.  src: RTTI
template <unsigned int ITEM_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;
    uint32_t reserved;
    union {
        void* heapData;
        uint8_t inlineStorage[ITEM_SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x141644530
template <>
void BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,
              BSTSmallArrayHeapAllocator<24> >::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BShkbAnimationGraph::PushedSpeedContourInfo T;
    uint32_t* pSize = &this->BSTArrayBase::size;
    const uint32_t count = *pSize;

    if (aiHowMany == count)
    {
        T* elements = (flags >> 31) ? reinterpret_cast<T*>(inlineStorage)
                                    : reinterpret_cast<T*>(heapData);
        if (elements)
        {
            T* cursor = (flags >> 31) ? reinterpret_cast<T*>(inlineStorage)
                                      : reinterpret_cast<T*>(heapData);
            for (uint32_t i = 0; i < count; ++i)
                cursor[i].contourName.~BSFixedString();
            *pSize = 0;
        }
    }
    else
    {
        T* elements = (flags & 0x80000000u) ? reinterpret_cast<T*>(inlineStorage)
                                            : reinterpret_cast<T*>(heapData);
        T* first = elements + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i)
            first[i].contourName.~BSFixedString();

        const uint32_t remaining = *pSize - aiIndex - aiHowMany;
        T* moved = (flags & 0x80000000u) ? reinterpret_cast<T*>(inlineStorage)
                                         : reinterpret_cast<T*>(heapData);
        reinterpret_cast<BSTArrayBase*>(pSize)->MoveItems(moved, aiIndex, aiIndex + aiHowMany,
                                                          remaining, sizeof(T));
        *pSize -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BShkbAnimationGraph_3

// @f4 0x141644640
namespace ns_BSTArray_RemoveAt_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo {
// One stored element; 0x18 bytes each.  src: reasoned name
struct Element {
    char data[0x18];
};

// A cursor that points at one element of a SmallArray.  src: reasoned name
struct Iterator {
    Element* item;
};

// A small array that keeps one element inline until it grows.  src: reasoned name
struct SmallArray {
    uint32_t flags;          // +0x00, bit 31 set while the element is inline
    uint32_t pad04;          // +0x04
    union {
        void* heap;          // +0x08
        char inlineData[0x18];
    } storage;
    uint32_t count;          // +0x20
};

// src: reasoned name
inline Element* Begin(SmallArray* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return (Element*)&self->storage;
    return (Element*)self->storage.heap;
}

extern "C" void BSTArray_Remove_BShkbAnimationGraph_3(SmallArray* self, uint32_t index, uint32_t count);

// Removes the element at the cursor's position and reports the new element at
// that index, or NULL when the array is now empty.  src: reasoned name
extern "C" Element** BSTArray_RemoveAt_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo(SmallArray* self, Element** result, Iterator* position)
{
    Iterator item = *position;
    uint32_t index = (uint32_t)(item.item - Begin(self));
    BSTArray_Remove_BShkbAnimationGraph_3(self, index, 1);
    if (self->count == 0)
        *result = NULL;
    else
        *result = Begin(self) + index;
    return result;
}
}   // namespace ns_BSTArray_RemoveAt_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo

// @f4 0x1416446e0
namespace ns_BSTArray_RemoveFast_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo {
// One stored element; 0x18 bytes each.  src: reasoned name
struct Element {
    char data[0x18];
};

// A cursor that points at one element of a SmallArray.  src: reasoned name
struct Iterator {
    Element* item;
};

// A small array that keeps one element inline until it grows.  src: reasoned name
struct SmallArray {
    uint32_t flags;          // +0x00, bit 31 set while the element is inline
    uint32_t pad04;          // +0x04
    union {
        void* heap;          // +0x08
        char inlineData[0x18];
    } storage;
    uint32_t count;          // +0x20
};

// src: reasoned name
inline Element* Begin(SmallArray* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return (Element*)&self->storage;
    return (Element*)self->storage.heap;
}

extern "C" void BSTArray_RemoveFast_BShkbAnimationGraph(SmallArray* self, uint32_t index, uint32_t count);

// Removes the element at the cursor's position and reports the new element at
// that index, or NULL when the array is now empty.  src: reasoned name
extern "C" Element** BSTArray_RemoveFast_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo(SmallArray* self, Element** result, Iterator* position)
{
    Iterator item = *position;
    uint32_t index = (uint32_t)(item.item - Begin(self));
    BSTArray_RemoveFast_BShkbAnimationGraph(self, index, 1);
    if (self->count == 0)
        *result = NULL;
    else
        *result = Begin(self) + index;
    return result;
}
}   // namespace ns_BSTArray_RemoveFast_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo

// @f4 0x141644780
namespace ns_BSTArray_RemoveFast_BShkbAnimationGraph {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        unsigned char prefix[8];
        BSFixedString name;
        unsigned char suffix[8];
    };
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* buffer() { return (capacity & 0x80000000U) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x141644780
template <>
void BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::RemoveFast(
    unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BShkbAnimationGraph::PushedSpeedContourInfo Element;
    const unsigned int remaining = size - aiIndex - aiHowMany;
    const unsigned int moved = remaining < aiHowMany ? remaining : aiHowMany;
    Element* item = static_cast<Element*>(buffer()) + aiIndex;
    if (aiHowMany) {
        size_t count = aiHowMany;
        do {
            item->~Element();
            ++item;
        } while (--count);
    }
    const unsigned int source = size - moved;
    MoveItems(buffer(), aiIndex, source, moved, sizeof(Element));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BShkbAnimationGraph

// @f4 0x141644850
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x1416448d0
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph

// @f4 0x141644950
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_2 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_2(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_2

// @f4 0x1416449d0
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_3 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0x1200];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool freePages) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_3

// @f4 0x141644a50
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_4 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_4(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_4

// @f4 0x141644ad0
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_5 {
// Released when the current link is dropped: src: shared symbol map (callee of the target).
void BSTObjectArenaScrapAlloc_Deallocate(void* obj);

// An element of the intrusive list.  Its link pointer sits at offset 0xb00; the
// preceding storage is a stand-in field until the real type joins the headers.
struct ListNode {
    uint64_t unk000[0x160];   // storage ahead of the link
    ListNode* link;           // +0xb00
};

// The list header embedded in the owning object.  Stand-in fields are named at
// their offsets until the real header is added to the shared headers.
struct ListHeader {
    void*       unk00;   // +0x00
    ListNode*   cur;     // +0x08
    ListNode**  unk10;   // +0x10, points back at &cur
    ListNode*   unk18;   // +0x18
    ListNode*   unk20;   // +0x20
    ListNode*   unk28;   // +0x28
    ListNode*   unk30;   // +0x30
};

// Advances the current link, releasing the previous owner when requested.
void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_5(ListHeader* self, bool release)
{
    int flag = release;
    ListNode** slot = &self->cur;
    ListNode* node = *slot;
    ListNode* prev = node->link;
    if (node == self->unk18) {
        self->unk10 = slot;
        self->unk28 = nullptr;
        self->unk30 = nullptr;
        self->unk18 = nullptr;
    } else {
        self->unk30 = prev;
    }
    if ((unsigned char)flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        *slot = prev;
    } else {
        ListNode* saved = self->unk20;
        node->link = saved;
        ListNode* old = *slot;
        *slot = prev;
        self->unk20 = old;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_5

// @f4 0x141644b50
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_6 {
// Queue node; the link to the next node is at 0x300.
struct QueueNode
{
    uint8_t data[0x300];
    QueueNode* next;  // 0x300
};

// Intrusive queue with a free list of recycled nodes.
struct NodeQueue
{
    uint64_t unk00;
    QueueNode* head;       // 0x08
    QueueNode** tailLink;  // 0x10
    QueueNode* tail;       // 0x18
    QueueNode* freeList;   // 0x20
    QueueNode* unk28;      // 0x28
    QueueNode* cursor;     // 0x30

    void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_6(bool release);
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node, either releasing it or putting it on the free list.
void NodeQueue::BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_6(bool release)
{
    QueueNode* node = head;
    QueueNode* next = node->next;
    if (node == tail)
    {
        tailLink = &head;
        unk28 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (release)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, node);
        head = next;
    }
    else
    {
        node->next = freeList;
        freeList = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_6

// @f4 0x141644bd0
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_7 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_7(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_7

// @f4 0x141644c50
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_8 {
struct Node
{
    uint8_t unknown000[0x500];
    Node* unknown500;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_8(Object* object, bool flag)
{
    Node** headLink = &object->unknown008;
    Node* node = *headLink;
    Node* next = node->unknown500;
    if (node == object->unknown018)
    {
        object->unknown010 = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        *headLink = next;
        return;
    }
    node->unknown500 = object->unknown020;
    Node* previousHead = *headLink;
    *headLink = next;
    object->unknown020 = previousHead;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_8

// @f4 0x141644cd0
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_9 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0x1400];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool freePages) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_9

// @f4 0x141644d50
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_10 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0xe00];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool freePages) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_10

// @f4 0x141644dd0
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_11 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_11(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_11

// @f4 0x141644e50
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_12 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_12(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_12

// @f4 0x141644ed0
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x141644f50
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_13 {
// A 0x900-byte block of pooled items followed by the link to the next block.
struct PoolBlock
{
    uint8_t items[0x900];
    PoolBlock* next;  // 0x900
};

// Pool of chained blocks with a list of free blocks for reuse.
struct BlockPool
{
    void* owner;              // 0x00
    PoolBlock* head;          // 0x08
    PoolBlock** tailLink;     // 0x10
    PoolBlock* currentBlock;  // 0x18
    PoolBlock* freeBlocks;    // 0x20
    void* cursor;             // 0x28
    PoolBlock* readBlock;     // 0x30

    void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_13(bool release);
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

// Removes the first block from the chain, releasing it or keeping it on the free list.
void BlockPool::BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_13(bool release)
{
    PoolBlock* block = head;
    PoolBlock* next = block->next;
    if (block == currentBlock)
    {
        tailLink = &head;
        cursor = 0;
        readBlock = 0;
        currentBlock = 0;
    }
    else
    {
        readBlock = next;
    }
    if (release)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }
    else
    {
        block->next = freeBlocks;
        PoolBlock* removed = head;
        head = next;
        freeBlocks = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_13

// @f4 0x141644fd0
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_14 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_14(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_14

// @f4 0x141645050
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_15 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_15(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbAnimationGraph_15

// @f4 0x1416450d0
namespace ns_BSTObjectArena_Reserve_BShkbAnimationGraph {
struct Chunk
{
    char items[0x200];
    Chunk* next;      // 0x200
};

void* BSTObjectArenaScrapAlloc_Allocate(void* self, size_t size);

class Queue
{
public:
    char* BSTObjectArena_Reserve_BShkbAnimationGraph();

    char pad00[0x10];
    Chunk** tailLink;     // 0x10
    Chunk* current;       // 0x18
    Chunk* freeList;      // 0x20
    char* writePtr;                 // 0x28
    Chunk* first;         // 0x30
    uint32_t count;                 // 0x38
};

char* Queue::BSTObjectArena_Reserve_BShkbAnimationGraph()
{
    if (!current || writePtr == (char*)current + 0x200)
    {
        Chunk* chunk = freeList;
        if (chunk)
            freeList = chunk->next;
        else
            chunk = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk));
        if (chunk)
        {
            chunk->next = 0;
            *tailLink = chunk;
            tailLink = &chunk->next;
        }
        current = chunk;
        writePtr = (char*)chunk;
        if (!first)
            first = chunk;
    }
    char* item = writePtr;
    ++count;
    writePtr = item + 0x10;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbAnimationGraph

// @f4 0x1416453a0
namespace ns_BShkbAnimationGraphLoadScrapper_ScrapLoadDataImpl {
struct Localm3d8;

struct Localm3d8
{
	char pad00[0x3d0];
};

void BShkbAnimationGraph_ctor(void*, unsigned int, unsigned int);
void BShkbAnimationGraph_LoadImpl(void*, unsigned __int64);
void BShkbAnimationGraph_dtor(void*);

void BShkbAnimationGraphLoadScrapper_ScrapLoadDataImpl(void*, unsigned __int64 auiArg1)
{
	Localm3d8 kLocalm3d8;
	BShkbAnimationGraph_ctor(&kLocalm3d8, 0, 0);
	BShkbAnimationGraph_LoadImpl(&kLocalm3d8, auiArg1);
	BShkbAnimationGraph_dtor(&kLocalm3d8);
}
}   // namespace ns_BShkbAnimationGraphLoadScrapper_ScrapLoadDataImpl

// @f4 0x1416453e0
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_SetAllocSize {
struct BShkNonTransformController;  // BShkNonTransformController
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BShkNonTransformControllerPtrArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(BShkNonTransformController*));
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141645420
namespace ns_BSTArray_SetAllocSize_BShkbAnimationGraph {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BShkbAnimationGraph_DeferredMoveArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 48  /* sizeof(BShkbAnimationGraph::DeferredMove) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BShkbAnimationGraph

// @f4 0x141645460
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_SetAllocSize {
struct LoadedBehavior;  // LoadedBehavior

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>
struct LoadedBehaviorArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void LoadedBehaviorArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(LoadedBehavior) */);
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x1416454a0
namespace ns_BSTArray_SetAllocSize_BShkbAnimationGraph_2 {
struct BShkbUtils_SavedLookAtModifierBoneData;  // BShkbUtils::SavedLookAtModifierBoneData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLookAtModifierBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BShkbUtils_SavedLookAtModifierBoneDataArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BShkbAnimationGraph_2

// @f4 0x1416455e0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_15 {
struct SetEntry
{
    uint16_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_15(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_15

// @f4 0x141645780
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_16 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_16(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_16

// @f4 0x1416458d0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_17 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_17(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_17

// @f4 0x141645a20
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_18 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_4(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_18(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_18

// @f4 0x141645b70
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_19 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_19(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_19

// @f4 0x141645d10
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_20 {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[136];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141645d10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_20

// @f4 0x141645ed0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_21 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_7(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_20(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_7(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_21

// @f4 0x141646020
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_22 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _141646020_Entry {
    uint64_t key;
    uint8_t data[0x50];
    _141646020_Entry* next;
};


class _141646020_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _141646020_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_141646020_Entry* entries, uint32_t hash, const _141646020_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _141646020_Table::InsertEntry(_141646020_Entry* entries, uint32_t hash, const _141646020_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _141646020_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _141646020_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _141646020_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&bh, slot->key, 0);
        _141646020_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _141646020_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_22

// @f4 0x1416461c0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_23 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_22(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_23

// @f4 0x141646360
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_24 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_10(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_23(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_10(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_24

// @f4 0x1416464b0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_25 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _1416464b0_Entry {
    uint64_t key;
    uint8_t data[0x20];
    _1416464b0_Entry* next;
};


class _1416464b0_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _1416464b0_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_1416464b0_Entry* entries, uint32_t hash, const _1416464b0_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _1416464b0_Table::InsertEntry(_1416464b0_Entry* entries, uint32_t hash, const _1416464b0_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _1416464b0_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _1416464b0_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _1416464b0_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&bh, slot->key, 0);
        _1416464b0_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _1416464b0_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_25

// @f4 0x141646650
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_26 {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[152];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141646650
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_26

// @f4 0x141646810
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_27 {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[104];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141646810
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_27

// @f4 0x1416469b0
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_28 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_14(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_27(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbAnimationGraph_14(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_28

// @f4 0x141646b00
namespace ns_BSTScatterTableBase_SetAtImpl_short_short_BShkbAnimationGraph {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt_BShkbAnimationGraph(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph(void*);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

void BSTScatterTableBase_SetAtImpl_short_short(Object2* apArg1, Object* apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp, apArg2->m0, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_BShkbAnimationGraph(apArg1, apArg1->m20, tmp, apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_BShkbAnimationGraph(apArg1);
        } while ((BSTScatterTableKernel_SetAt_BShkbAnimationGraph(apArg1, apArg1->m20, value, apArg2, apArg3, &tmp2)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_short_short_BShkbAnimationGraph

// @f4 0x141646b90
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_short {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_BShkbAnimationGraph_2();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSFixedString_short(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSFixedString_short(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_2();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_short

// @f4 0x141646c20
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_float_BShkbAnimationGraph {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_float_BShkbAnimationGraph(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_float_BShkbAnimationGraph

// @f4 0x141646cb0
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSAnimationGraphLoadScrapper {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Hash* out, void* value, int flag);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_4(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool BSTScatterTableBase_SetAtImpl_BSFixedString_BSAnimationGraphLoadScrapper(Container* self, void** key, void* extra)
{
    Hash hashed;
    Result result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashed, *key, 0);
    unsigned int hash = hashed.value;
    bool found = BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(self, self->field_d8, hash, key, extra, &result);
    while (!found) {
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_4(self);
        found = BSTScatterTableKernel_SetAt_BShkbAnimationGraph_4(self, self->field_d8, hash, key, extra, &result);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSAnimationGraphLoadScrapper

// @f4 0x141646d40
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_ClipGeneratorSaveData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_5(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_5(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_ClipGeneratorSaveData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_5(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_ClipGeneratorSaveData

// @f4 0x141646dd0
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedDirectAtModifierData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_6(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_6(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedDirectAtModifierData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_6(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedDirectAtModifierData

// @f4 0x141646e60
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedLayerGeneratorData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_7(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedLayerGeneratorData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_7(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedLayerGeneratorData

// @f4 0x141646ef0
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedLookAtModifierData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_8(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedLookAtModifierData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_8(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedLookAtModifierData

// @f4 0x141646f80
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_9(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_9(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData

// @f4 0x141647010
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedPoseMatchingGenData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_10(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_10(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedPoseMatchingGenData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_10(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_10(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedPoseMatchingGenData

// @f4 0x1416470a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedStateMachineData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_11(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedStateMachineData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_11(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedStateMachineData

// @f4 0x141647130
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedSyncClipGenData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_12(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_12(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedSyncClipGenData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_12(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_12(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedSyncClipGenData

// @f4 0x1416471c0
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedTweenerModifierData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_13(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_13(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedTweenerModifierData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_13(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_13(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BShkbUtils_SavedTweenerModifierData

// @f4 0x141647250
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_bool {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_14(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbAnimationGraph_14(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_bool(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_14(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbAnimationGraph_14(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_bool

// @f4 0x141647310
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_SetSize {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_BShkbAnimationGraph(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_DestructItems(void* arr, uint32_t startIndex, uint32_t count);

class SmallAlloc {
public:
    void* GetData() {
        return local ? static_cast<void*>(localBuf) : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Allocate(this, count, itemSize, 8u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize, 8u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[8];
    };
};


struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem {
    hkRefObj* ptr;
    ~Elem() {
        if (ptr) {
            ptr->removeReference();
        }
    }
};

class BSTArraySetSize : public SmallAlloc, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141647310
bool BSTArraySetSize::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem* p = static_cast<Elem*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_BShkbAnimationGraph(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_BShkbAnimationGraph(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_SetSize

// @f4 0x141647460
namespace ns_BSTArray_SetSize_BShkbAnimationGraph {
// src: reasoned name. BSTArray<T, BSScrapArrayAllocator>::resize for a 0xfc-byte element type (the allocator layout
// {scrap heap, data, capacity} and its functor come from RTTI): grows the block when needed (first allocation or
// reallocation keeping the current items), default-constructs any added items and sets the new size.

class ScrapHeap;

struct Item0FC;

struct Item0FCScrapArray : BSScrapArrayAllocator
{
    bool resize(uint32_t newSize);
    void BSTArray_ConstructDefaultItems_BShkbAnimationGraph_4(uint32_t index, uint32_t count);   // default-constructs items [index, index + count)

    uint32_t size;       // 18
};

bool Item0FCScrapArray::resize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (data)
            size = 0;
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0)
            ok = Allocate(newSize, 0xfc);
        else
            ok = Reallocate(newSize, size, 0, 0, 0xfc);
        if (ok)
            BSTArray_ConstructDefaultItems_BShkbAnimationGraph_4(size, newSize - size);
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_BShkbAnimationGraph_4(size, newSize - size);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BShkbAnimationGraph

// @f4 0x141647640
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_ClipGeneratorSaveData {
struct Inner
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Inner inner;
};

void BSFixedString_operator_assign_BSFixedString(Inner* inner);

void BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_ClipGeneratorSaveData(Object* object, const Inner* source)
{
    Inner* nested = &object->inner;
    BSFixedString_operator_assign_BSFixedString(nested);
    nested->value = source->value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_ClipGeneratorSaveData

// @f4 0x141647700
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedLookAtModifierData {
struct SettingsRecord;

struct SettingsRecordArray
{
    void* allocator;
    SettingsRecord* records;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArray_CopyTo_BShkbAnimationGraph(const SettingsRecordArray* source, SettingsRecordArray* destination);

struct Settings
{
    uint8_t enabled;
    uint8_t mode;
    uint8_t quality;
    uint32_t options;
    uint8_t filter;
    SettingsRecordArray primaryRecords;
    SettingsRecordArray secondaryRecords;
};

struct SettingsObject
{
    virtual ~SettingsObject();
    Settings settings;
    void BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedLookAtModifierData(const Settings& source);
};

void SettingsObject::BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedLookAtModifierData(const Settings& source)
{
    settings.enabled = source.enabled;
    settings.mode = source.mode;
    settings.quality = source.quality;
    settings.options = source.options;
    settings.filter = source.filter;
    BSTArray_CopyTo_BShkbAnimationGraph(&source.primaryRecords, &settings.primaryRecords);
    return BSTArray_CopyTo_BShkbAnimationGraph(&source.secondaryRecords, &settings.secondaryRecords);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedLookAtModifierData

// @f4 0x141647760
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedManualSelectorGeneratorData {
// Copies the shared base part of the record.  src: reasoned name
extern "C" void BSFixedString_operator_assign_BSFixedString(void* aDestination, const void* aSource);

// The record body: an 8-byte base followed by three 16-bit fields.
// src: reasoned name
struct RecordBody
{
    char m_base[0x08];           // +0x00
    unsigned short m_usField08;  // +0x08
    unsigned short m_usField0A;  // +0x0A
    unsigned short m_usField0C;  // +0x0C
};

// The destination record: an 8-byte pad then the body.
// src: reasoned name
struct RecordDestination
{
    char pad0[0x08];
    RecordBody m_body;  // +0x08
};

// Copies the record body into the destination.
// src: reasoned name
void BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedManualSelectorGeneratorData(RecordDestination* self, const RecordBody* src)
{
    RecordBody* body = &self->m_body;
    BSFixedString_operator_assign_BSFixedString(body, src);
    body->m_usField08 = src->m_usField08;
    body->m_usField0A = src->m_usField0A;
    body->m_usField0C = src->m_usField0C;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedManualSelectorGeneratorData

// @f4 0x1416477c0
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedStateMachineData {
struct Object
{
    uint8_t unknown000[8];
    uint64_t field008;
    uint32_t field010;
    uint16_t field014;
    uint16_t field016;
    uint16_t field018;
    uint16_t field01a;
};

struct Container
{
    uint8_t unknown000[8];
    Object object;
};

void BSFixedString_operator_assign_BSFixedString(Object* object);

void BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedStateMachineData(Container* container, const Object* source)
{
    Object* target = &container->object;
    BSFixedString_operator_assign_BSFixedString(target);
    target->field008 = source->field008;
    target->field010 = source->field010;
    target->field014 = source->field014;
    target->field016 = source->field016;
    target->field018 = source->field018;
    target->field01a = source->field01a;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BShkbUtils_SavedStateMachineData

// @f4 0x141647990
namespace ns_BSTScatterTableEntry_SetValue_BShkbUtils_ClipGeneratorSaveData {
struct Inner
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Inner inner;
};

void BSFixedString_operator_assign_BSFixedString(Inner* inner);

void BSTScatterTableEntry_SetValue_BShkbUtils_ClipGeneratorSaveData(Object* object, const Inner* source)
{
    Inner* nested = &object->inner;
    BSFixedString_operator_assign_BSFixedString(nested);
    nested->value = source->value;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BShkbUtils_ClipGeneratorSaveData

// @f4 0x141647a50
namespace ns_BSTScatterTableEntry_SetValue_BShkbUtils_SavedLookAtModifierData {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member18_Object
{
	char data[0x20];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x1];
	unsigned int uc;
	unsigned char u10;
	char pad11[0x7];
	Member18_Object k18;
	Member38_Object k38;
};

void BSTArray_CopyTo_BShkbAnimationGraph(void*, void*);

void BSTScatterTableEntry_SetValue_BShkbUtils_SavedLookAtModifierData(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = (unsigned char)apArg1->u0;
	apThis->u9 = (unsigned char)apArg1->u1;
	apThis->ua = (unsigned char)apArg1->u2;
	apThis->uc = apArg1->u4;
	apThis->u10 = (unsigned char)apArg1->u8;
	BSTArray_CopyTo_BShkbAnimationGraph(&apArg1->k10, &apThis->k18);
	BSTArray_CopyTo_BShkbAnimationGraph(&apArg1->k30, &apThis->k38);
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BShkbUtils_SavedLookAtModifierData

// @f4 0x141647ab0
namespace ns_BSTScatterTableEntry_SetValue_BShkbUtils_SavedManualSelectorGeneratorData {
struct NameHandle {
    const char* data;
};

struct Settings {
    NameHandle name;      // 0x00
    uint16_t first;                 // 0x08
    uint16_t second;                // 0x0a
    uint16_t third;                 // 0x0c
};

struct Owner {
    char pad00[8];
    Settings settings;    // 0x08
};

NameHandle* BSFixedString_operator_assign_BSFixedString(NameHandle* dst, const NameHandle* src) throw();

void BSTScatterTableEntry_SetValue_BShkbUtils_SavedManualSelectorGeneratorData(Owner* self, const Settings* src)
{
    Settings* dst = &self->settings;
    BSFixedString_operator_assign_BSFixedString(&dst->name, &src->name);
    dst->first = src->first;
    dst->second = src->second;
    dst->third = src->third;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BShkbUtils_SavedManualSelectorGeneratorData

// @f4 0x141647b10
namespace ns_BSTScatterTableEntry_SetValue_BShkbUtils_SavedStateMachineData {
struct Object
{
    uint8_t unknown000[8];
    uint64_t field008;
    uint32_t field010;
    uint16_t field014;
    uint16_t field016;
    uint16_t field018;
    uint16_t field01a;
};

struct Container
{
    uint8_t unknown000[8];
    Object object;
};

void BSFixedString_operator_assign_BSFixedString(Object* object);

void BSTScatterTableEntry_SetValue_BShkbUtils_SavedStateMachineData(Container* container, const Object* source)
{
    Object* target = &container->object;
    BSFixedString_operator_assign_BSFixedString(target);
    target->field008 = source->field008;
    target->field010 = source->field010;
    target->field014 = source->field014;
    target->field016 = source->field016;
    target->field018 = source->field018;
    target->field01a = source->field01a;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BShkbUtils_SavedStateMachineData

// @f4 0x141647ce0
namespace ns_SynchronizedClipNameVisitor_Visit {
class hkbNode;
namespace BShkbUtils {
class GraphTraverser;
}
uint64_t SynchronizedClipNameVisitor_Visit(int64_t a1,uint8_t *a2);
namespace BShkbUtils {
class GraphTraverser {
public:
    hkbNode * Next();
};
}

bool BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_TESScriptFunctions_Console(uint8_t *, uint8_t *, uint8_t *);
void BSTBTreePolicy_dtor_BShkbAnimationGraph(uint8_t *);
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(uint8_t *);
uint8_t BShkbUtils_GraphTraverser_ctor(uint8_t *, int, uint8_t *);

uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

uint64_t SynchronizedClipNameVisitor_Visit(int64_t a1,uint8_t *a2)
{
    uint32_t v1;
    int64_t *v2;
    int64_t *v3;
    int64_t v4;
    uint8_t *v5;
    uint8_t *v6;
    char *v7;
    int64_t v8;
    uint64_t v9;
    uint8_t home_8[8];
    uint8_t s78[0x70];

    if ((((*(uint32_t *)(a1 + 0x10) & 1) == 0) || (*(int64_t *)(a1 + 8) == 0)) || (v8 = *(int64_t *)(*(int64_t *)(a1 + 8) + 0x80), v8 == 0)) {
        BShkbUtils_GraphTraverser_ctor(s78,*(uint32_t *)(a1 + 0x10),a2);
        v6 = ((uint8_t *)(((BShkbUtils::GraphTraverser *)(s78))->Next()));
        while (v6 != (uint8_t *)0x0) {
            if ((v6[0x43] == (uint8_t)0x13) && ((char *)(*(uint64_t *)(v6 + 0x38) & 0xfffffffffffffffe) != (char *)0x0)) {
                v5 = (uint8_t *) BSFixedString_ctor_char(home_8, (char *)(*(uint64_t *)(v6 + 0x38) & 0xfffffffffffffffe));
                BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_TESScriptFunctions_Console((uint8_t *)(*(int64_t *)(a1 + 0x18) + 8),v5,v5);
                BSFixedString_dtor(home_8);
            }
            v6 = ((uint8_t *)(((BShkbUtils::GraphTraverser *)(s78))->Next()));
        }
        BSTBTreePolicy_dtor_BShkbAnimationGraph(s78 + 0x40);
        BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor ((uint8_t *)s78);
    }
    else {
        v2 = *(int64_t **)(v8 + 0xe0);
        v1 = *(uint32_t *)(v2 + 1);
        if (v1 != 0) {
            v9 = (uint64_t)v1;
            v8 = 0;
            do {
                v3 = *(int64_t **)(v8 + *v2);
                if (((v3 != (int64_t *)0x0) && (v4 = *v3, v4 != 0)) && ((*(char *)(v4 + 0x43) == '\x13' && (v7 = (char *)(*(uint64_t *)(v4 + 0x38) & 0xfffffffffffffffe), v7 != (char *)0x0)))) {
                    v5 = (uint8_t *)BSFixedString_ctor_char(home_8,v7);
                    BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_TESScriptFunctions_Console((uint8_t *)(*(int64_t *)(a1 + 0x18) + 8),v5,v5);
                    BSFixedString_dtor(home_8);
                }
                v8 = v8 + 8;
                v9 = v9 - 1;
            } while (v9 != 0);
        }
    }
    return 1;
}
}   // namespace ns_SynchronizedClipNameVisitor_Visit

// @f4 0x141647e40
namespace ns_hkArrayBase_float_clearAndDeallocate_BShkbAnimationGraph {
class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

template <class T>
struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void hkArrayBase_float_clearAndDeallocate_BShkbAnimationGraph(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0C
};

template struct hkArray<int>;
}   // namespace ns_hkArrayBase_float_clearAndDeallocate_BShkbAnimationGraph

// @f4 0x141647ea0
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_clearAndDeallocate {
// The allocator that owns the array's block; slot 4 frees a block of a given byte size.
struct ArrayBlockAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t bytes);
};

// An array of pointers whose block comes from an external allocator.
// The top bit of capacity marks "no block owned"; the low 30 bits are the element count.
struct ExternalPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    uint32_t capacity;  // 0C

    void hkArrayBase_hkbAnimationBindingWithTriggers_clearAndDeallocate(ArrayBlockAllocator& allocator);
};

// Empty the array and give its block back to `allocator`.
void ExternalPointerArray::hkArrayBase_hkbAnimationBindingWithTriggers_clearAndDeallocate(ArrayBlockAllocator& allocator)
{
    size = 0;
    if (static_cast<int32_t>(capacity) >= 0)
    {
        allocator.Free(data, (capacity & 0x3fffffff) * sizeof(void*));
    }
    data = NULL;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_clearAndDeallocate

// @f4 0x141647f00
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_clearAndDeallocate {
// _clearAndDeallocate: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_clearAndDeallocate

// @f4 0x141647fd0
namespace ns_hkArrayBase_hkaSkeleton_Partition_clearAndDeallocate {
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkaSkeleton
{
	struct Partition
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};
}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkaSkeleton::Partition>;
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_clearAndDeallocate

// @f4 0x141648060
namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_clearAndDeallocate {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkbAssetBundle : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hkbAssetBundle>>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    hkRefPtr<hkbAssetBundle>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hkbAssetBundle>();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkRefPtr<hkbAssetBundle>)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_clearAndDeallocate

// @f4 0x141648130
namespace ns_hkArrayBase_hkQsTransformf_clearAndDeallocate {
// The allocator-like interface whose release slot frees a block.
struct BlockReleaseTarget {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void release(void* data, uint32_t bytes) = 0;
};

// A block with a data pointer and a count whose high bit marks it released.
struct OwnedBlock {
    void* data;
    int field08;
    int count;
};

void hkArrayBase_hkQsTransformf_clearAndDeallocate(OwnedBlock* block, BlockReleaseTarget* target)
{
    block->field08 = 0;
    int count = block->count;
    if (count >= 0) {
        target->release(block->data, (count & 0x3fffffff) * 48);
    }
    block->data = nullptr;
    block->count = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkQsTransformf_clearAndDeallocate

// @f4 0x141648180
namespace ns_hkArrayBase_hkStringPtr_clearAndDeallocate {
extern "C" void hkStringPtr_dtor(void* element);

// The allocator interface used to free the block.  src: reasoned name
struct AllocatorVtable
{
    void* m_auSlots00[4];                                     // 0x00..0x1f
    void (*m_vfunc20)(void* self, void* data, uint32_t bytes);  // 0x20
};

// src: reasoned name
struct Allocator
{
    AllocatorVtable* m_pVtable;  // 0x00
};

// One 8-byte element.  src: reasoned name
struct Element
{
    uint64_t m_uField00;
};

// src: reasoned name — an array that owns its elements and block.
struct Container
{
    Element* m_pData;      // 0x00
    int32_t m_iSize;       // 0x08
    uint32_t m_uCapacity;  // 0x0c
};

// src: reasoned name — destroys every element and frees the block.
void hkArrayBase_hkStringPtr_clearAndDeallocate(Container* self, Allocator* allocator)
{
    Element* data = self->m_pData;
    for (int32_t i = self->m_iSize - 1; i >= 0; --i)
        hkStringPtr_dtor(&data[i]);

    uint32_t capacity = self->m_uCapacity;
    self->m_iSize = 0;
    if ((int32_t)capacity >= 0)
    {
        uint32_t bytes = (capacity & 0x3fffffff) * 8;
        allocator->m_pVtable->m_vfunc20(allocator, self->m_pData, bytes);
    }

    self->m_pData = NULL;
    self->m_uCapacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkStringPtr_clearAndDeallocate

// @f4 0x141648210
namespace ns_hkArrayBase_hkaBone_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkaBone
{
public:
    hkStringPtr m_name;
    bool m_lockTranslation;
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141648210
template <>
void hkArrayBase<hkaBone>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkaBone* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkaBone();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkaBone));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkaBone_clearAndDeallocate

// @f4 0x1416482a0
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_reserve {
// src: reasoned (a growth result: the new block, or empty)
struct Block
{
    Block() : data(0) {}
    uint32_t data;
};

Block hkArrayUtil_reserve(void* allocator, void* array, int32_t capacity, int32_t itemSize);

// src: reasoned (a small array with a 30-bit capacity at 0x0C)
struct Array
{
    Block hkArrayBase_hkaSkeleton_LocalFrameOnBone_reserve(void* allocator, int32_t wanted);

    void*    data;
    uint32_t size;
    uint32_t capacityAndFlags; // 0x0C
};

// Grows the 16-byte-element array to at least the wanted capacity (doubling where that is more); empty when it is big enough.
Block Array::hkArrayBase_hkaSkeleton_LocalFrameOnBone_reserve(void* allocator, int32_t wanted)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < wanted)
    {
        int32_t doubled = capacity * 2;
        if (wanted < doubled)
            wanted = doubled;
        return hkArrayUtil_reserve(allocator, this, wanted, 0x10);
    }
    return Block();
}
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_reserve

// @f4 0x1416482f0
namespace ns_hkArrayBase_hkaSkeleton_Partition_reserve {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray16 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray16::reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return hkArrayUtil_reserve(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_reserve

// @f4 0x141648340
namespace ns_hkArrayBase_hkStringPtr_reserve {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t hkArrayBase_hkStringPtr_reserve(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        hkArrayUtil_reserve(arg2, arg3, arg1, (static_cast<int32_t>(static_cast<uint32_t>(arg4)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(arg4), 8);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArrayBase_hkStringPtr_reserve

// @f4 0x141648390
namespace ns_hkArrayBase_hkaBone_reserve {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray16 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray16::reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return hkArrayUtil_reserve(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_hkaBone_reserve

// @f4 0x1416486a0
namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_16 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_BShkbAnimationGraph_10();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_BShkbAnimationGraph_10() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_16

// @f4 0x141648710
namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_17 {
struct Page
{
    unsigned char data[0x1200];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1200 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin_BShkbAnimationGraph_11(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin_BShkbAnimationGraph_11(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_17

// @f4 0x141648780
namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_18 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_BShkbAnimationGraph_12();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_BShkbAnimationGraph_12() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_18

// @f4 0x1416487f0
namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_19 {
struct _Page_1416487f0 {
    uint64_t items[0x60];
    _Page_1416487f0* next;
};

struct _Iter_1416487f0 {
    uint64_t* cur;
    _Page_1416487f0* page;
    _Iter_1416487f0(uint64_t* c, _Page_1416487f0* p) : cur(c), page(p) {}
};

struct _ChunkQ_1416487f0 {
    uint64_t alloc;
    _Page_1416487f0* head;
    _Page_1416487f0** tailNext;
    _Page_1416487f0* tail;
    _Page_1416487f0* freeList;
    uint64_t* tailEnd;
    uint64_t* headPtr;

    uint64_t* EndPtr() const {
        uint64_t* e = tailEnd;
        if (tail && e >= tail->items + 0x60 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _Iter_1416487f0 Begin() const;
};

// Returns the start iterator of a chunked pointer queue, stepping across full pages.
// src: reasoned name
_Iter_1416487f0 _ChunkQ_1416487f0::Begin() const {
    return (headPtr == tailEnd)
        ? _Iter_1416487f0(EndPtr(), NULL)
        : _Iter_1416487f0(head ? headPtr : NULL, head);
}
}   // namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_19

// @f4 0x141648860
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_begin_BShkbAnimationGraph {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_begin_BShkbAnimationGraph(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_begin_BShkbAnimationGraph

// @f4 0x1416488d0
namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_20 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_BShkbAnimationGraph_13();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_BShkbAnimationGraph_13() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_begin_BShkbAnimationGraph_20

// @f4 0x141648ae0
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_clear {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkaSkeleton {
public:
    // class key unknown (no RTTI)
    struct LocalFrameOnBone {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkaSkeleton::LocalFrameOnBone>::clear()
{
    hkaSkeleton::LocalFrameOnBone* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~LocalFrameOnBone();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_clear

// @f4 0x141648b90
namespace ns_hkArrayBase_hkaSkeleton_Partition_clear {
struct hkStringPtr {
    unsigned char m_storage[16];
    ~hkStringPtr();
};

struct hkArrayBasePartition {
    hkStringPtr* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_hkaSkeleton_Partition_clear(hkArrayBasePartition* self) {
    hkStringPtr* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i) {
        data[i].~hkStringPtr();
    }
    self->m_size = 0;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_clear

// @f4 0x141648be0
namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_clear {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hkbAssetBundle : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hkbAssetBundle>>::clear()
{
    hkRefPtr<hkbAssetBundle>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hkbAssetBundle>();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_clear

// @f4 0x141648ca0
namespace ns_hkArrayBase_hkStringPtr_clear {
void hkStringPtr_dtor(void* p) throw();

struct PtrArr {
    void** data;
    int count;
    void hkArrayBase_hkStringPtr_clear() throw();
};

void PtrArr::hkArrayBase_hkStringPtr_clear() throw()
{
    void** base = data;
    for (int i = count - 1; i >= 0; --i)
        hkStringPtr_dtor(&base[i]);
    count = 0;
}
}   // namespace ns_hkArrayBase_hkStringPtr_clear

// @f4 0x141648cf0
namespace ns_hkArrayBase_hkaBone_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141648cf0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaBone
{
public:
    hkStringPtr m_name;
    uint64_t unk08;
};


template void hkArrayBase<hkaBone>::clear();
}   // namespace ns_hkArrayBase_hkaBone_clear

// @f4 0x141648d60
namespace ns_hkArray_short_hkContainerHeapAllocator_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_short_hkContainerHeapAllocator_clearAndDeallocate(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141648dc0
namespace ns_hkArray_float_hkContainerHeapAllocator_clearAndDeallocate_BShkbAnimationGraph {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_float_hkContainerHeapAllocator_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_clearAndDeallocate_BShkbAnimationGraph

// @f4 0x141648e20
namespace ns_hkArray_clearAndDeallocate_BShkbAnimationGraph {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_BShkbAnimationGraph();
};

void BufferStub::hkArray_clearAndDeallocate_BShkbAnimationGraph()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_BShkbAnimationGraph

// @f4 0x141648e80
namespace ns_hkArray_clearAndDeallocate_BShkbAnimationGraph_2 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0)
        {
            unsigned int newValue;
            long oldValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((unsigned short)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_refCount;
            unsigned short m_memSize;
        };
    };
};

struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_BShkbAnimationGraph_2(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_BShkbAnimationGraph_2

// @f4 0x141648fd0
namespace ns_hkArray_clearAndDeallocate_BShkbAnimationGraph_4 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_141648fd0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_141648fd0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_141648fd0 hkContainerHeapAllocator_s_alloc;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_141648fd0 {
    RefCountedObject_141648fd0** data;
    int32_t size;
    int32_t capacity;
};

void hkArray_clearAndDeallocate_BShkbAnimationGraph_3(PointerArray_141648fd0* array)
{
    RefCountedObject_141648fd0** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_141648fd0*& slot = items[i];
        RefCountedObject_141648fd0* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        Allocator_141648fd0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_BShkbAnimationGraph_4
