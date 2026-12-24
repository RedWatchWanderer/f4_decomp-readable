// Functions of shared/misc/BGSDecalNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"

// @f4 0x14018b0d0
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect

// @f4 0x14018b190
namespace ns_NiAVObject_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiAVObject_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_NiAVObject_operator_delete

// @f4 0x14018b230
namespace ns_RemoveTempDecalFunctor_operator_call {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual __int64 Unk_02();
};

extern unsigned char BSTempEffectGeometryDecal_ms_RTTI[];
void BSTempEffectGeometryDecal_DetachFromWorld(__int64);

int RemoveTempDecalFunctor_operator_call(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    unsigned int value2;
    ptr = *(__int64*)obj2;
    if (ptr != 0) {
        if (((VObject*)ptr)->Unk_02() == (__int64)BSTempEffectGeometryDecal_ms_RTTI) {
            value = *(__int64*)obj;
            ptr2 = *(__int64*)obj2;
            if (value != 0) {
                if (value != *(__int64*)((char*)ptr2 + 0x48)) {
                    value2 = 0;
                    goto done;
                }
            }
            value2 = 1;
            done:
            *(unsigned char*)obj3 = (unsigned char)value2;
            if ((unsigned char)value2 != 0) {
                BSTempEffectGeometryDecal_DetachFromWorld(ptr2);
            }
        }
    }
    return 1;
}
}   // namespace ns_RemoveTempDecalFunctor_operator_call

// @f4 0x14018b2a0
namespace ns_BGSDecalNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDecalNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDecalNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BGSDecalNode_scalar_deleting_dtor

// @f4 0x14018b300
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_BGSDecalNode {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArray::Add(uint32_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(static_cast<uint32_t&&>(item));
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_BGSDecalNode

// @f4 0x14018b370
namespace ns_BGSDecalNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BGSDecalNode_ms_RTTI;

class BGSDecalNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BGSDecalNode::GetRTTI() const
{
    return &BGSDecalNode_ms_RTTI;
}
}   // namespace ns_BGSDecalNode_GetRTTI

// @f4 0x14018b380
namespace ns_BSTempEffectGeometryDecal_IsFading {
// movzx eax, byte ptr [rcx + 0xca]. // src: reasoned name

unsigned char BSTempEffectGeometryDecal_IsFading(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xca);
}
}   // namespace ns_BSTempEffectGeometryDecal_IsFading

// @f4 0x14018b390
namespace ns_NiNode_IsNode_BGSDecalNode {
class BGSDecalNode;

BGSDecalNode* NiNode_IsNode_BGSDecalNode(BGSDecalNode* self)
{
    return self;
}
}   // namespace ns_NiNode_IsNode_BGSDecalNode

// @f4 0x14018b3a0
namespace ns_NiNode_IsNode_BGSDecalNode_2 {
class BGSDecalNode;

BGSDecalNode* NiNode_IsNode_BGSDecalNode_2(BGSDecalNode* self)
{
    return self;
}
}   // namespace ns_NiNode_IsNode_BGSDecalNode_2

// @f4 0x14018b3b0
namespace ns_NiAVObject_IsVisualObjectI {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    unsigned char padb8;
    unsigned char padb9;
    unsigned char padba;
    unsigned char padbb;
    unsigned int unkbc;
};

unsigned int NiAVObject_IsVisualObjectI(C* self)
{
    return self->unkbc;
}
}   // namespace ns_NiAVObject_IsVisualObjectI

// @f4 0x14018b3c0
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_MoveItems {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(uint) */);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_MoveItems

// @f4 0x14018b460
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void UintArray::BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(uint) */);
    size -= count;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x1429ae0c0
namespace ns_init_BGSDecalNode_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BGSDecalNode_ms_RTTI;
extern uint8_t NiNode_ms_RTTI;
}

// src: string BGSDecalNode; registers this Gamebryo type.
void RegisterType_BGSDecalNode()
{
    NiRTTI_ctor(&BGSDecalNode_ms_RTTI, "BGSDecalNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BGSDecalNode_ms_RTTI
