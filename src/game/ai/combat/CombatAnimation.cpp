// Functions of game/ai/combat/CombatAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140ffb070
namespace ns_Shuffle_TESIdleForm_BSScrapArrayAllocator {
class TESIdleForm;
class ScrapHeap;

// The scrap-heap allocator a BSScrapArray draws its block from.  src: CommonLibF4
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;      // 00
    void* pBuffer;         // 08
    uint32_t uiCapacity;   // 10
    uint32_t uiReserved;   // 14
};

// The engine's dynamic array.  src: CommonLibF4
template <class T, class Allocator>
class BSTArray
{
public:
    Allocator _allocator;   // 00
    uint32_t uiSize;        // 18
};

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiRange);
}

// Draws the array's items into a random order: every item from the top down trades places
// with one drawn from the items at or below it.
// src: PC_PDB_2019 0x140ffb070
template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray)
{
    uint32_t uiSize = arArray.uiSize;
    if (uiSize > 1)
    {
        for (uint32_t i = uiSize - 1; i > 0; --i)
        {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            T* pBuffer = static_cast<T*>(arArray._allocator.pBuffer);
            T* pItem = pBuffer + i;
            T* pOther = pBuffer + j;
            T tTemp = *pItem;
            *pItem = *pOther;
            *pOther = tTemp;
        }
    }
}

template void Shuffle<const TESIdleForm*, BSScrapArrayAllocator>(
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arArray);
}   // namespace ns_Shuffle_TESIdleForm_BSScrapArrayAllocator

// @f4 0x140ffb0d0
namespace ns_BSScrapArray_TESIdleForm_ctor_void {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_TESIdleForm_ctor_void(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_TESIdleForm_ctor_void

// @f4 0x140ffb100
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_void {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_void(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_void

// @f4 0x140ffb130
namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void AnimationSystemUtils_UtilsClipData_ctor_AnimationSystemUtils_UtilsClipData(void* a_elem, const void* a_src);

struct Functor {
    void* vftable;
    void* m_allocator;
};

struct Array {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Add(Array* a_this, const void* a_src) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->m_o10, 0x20);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) << 5);
        if (elem) {
            AnimationSystemUtils_UtilsClipData_ctor_AnimationSystemUtils_UtilsClipData(elem, a_src);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Add

// @f4 0x140ffb1c0
namespace ns_CombatAnimation_SetEvent {
void BSFixedString_operator_assign_BSFixedString(BSSpinLock* lock);
void AnimationSystemUtils_UtilsClipData_dtor(void* element);

struct CombatAnimation_SetEvent_Object {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	BSSpinLock lock;	// 0x28
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	uint64_t unk58;
	uint64_t unk60;
	uint8_t* data;		// 0x68
	uint64_t unk70;
	uint32_t count;		// 0x78
	uint32_t unk7C;
	uint32_t capacity;	// 0x80
};

void CombatAnimation_SetEvent(CombatAnimation_SetEvent_Object* self)
{
	BSFixedString_operator_assign_BSFixedString(&self->lock);

	uint8_t* element = self->data;
	if (element != NULL) {
		uint32_t count = self->count;
		if (count != 0) {
			uintptr_t remaining = count;
			do {
				AnimationSystemUtils_UtilsClipData_dtor(element);
				element += 0x20;
				--remaining;
			} while (remaining != 0);
		}
		self->count = 0;
		self->capacity = 0;
	} else {
		self->capacity = 0;
	}
}
}   // namespace ns_CombatAnimation_SetEvent

// @f4 0x142ab7650
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation

// @f4 0x142ab7680
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAnimation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAnimation()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAnimation

// @f4 0x142ab7690
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation

// @f4 0x142ab76a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_2

// @f4 0x142ab76b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_3

// @f4 0x142ab76c0
namespace ns_init_DEG_15_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float DEG_15_CombatAnimation;

// Derives one global setting from another at startup.
void init_DEG_15_CombatAnimation()
{
    DEG_15_CombatAnimation = DEG_1_CombatAnimation * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatAnimation

// @f4 0x142ab76e0
namespace ns_init_DEG_180_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float DEG_180_CombatAnimation;

// Derives one global setting from another at startup.
void init_DEG_180_CombatAnimation()
{
    DEG_180_CombatAnimation = DEG_1_CombatAnimation * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatAnimation

// @f4 0x142ab7700
namespace ns_init_DEG_1_CombatAnimation {
extern float DEG_TO_RAD_CombatAnimation;
extern float DEG_1_CombatAnimation;

void init_DEG_1_CombatAnimation()
{
    DEG_1_CombatAnimation = DEG_TO_RAD_CombatAnimation;
}
}   // namespace ns_init_DEG_1_CombatAnimation

// @f4 0x142ab7720
namespace ns_init_DEG_360_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float DEG_360_CombatAnimation;

// Derives one global setting from another at startup.
void init_DEG_360_CombatAnimation()
{
    DEG_360_CombatAnimation = DEG_1_CombatAnimation * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatAnimation

// @f4 0x142ab7740
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatAnimation {
extern unsigned char EmptyIdentifierSC_CombatAnimation[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAnimation()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatAnimation, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatAnimation

// @f4 0x142ab7750
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAnimation {
extern float fHk2BSScaleSC_CombatAnimation;
extern float fBS2HkScaleSC_CombatAnimation;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatAnimation()
{
    fBS2HkScaleSC_CombatAnimation = 1.0f / fHk2BSScaleSC_CombatAnimation;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAnimation

// @f4 0x142ab7770
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAnimation {
extern float DEG_15_CombatAnimation;
extern float fMaxAngleToConsiderForwardC_CombatAnimation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAnimation()
{
    fMaxAngleToConsiderForwardC_CombatAnimation = DEG_15_CombatAnimation;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAnimation

// @f4 0x142ab7790
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float fSmallAngleS_CombatAnimation;

void init_Movement_Constants_fSmallAngleS_CombatAnimation()
{
    fSmallAngleS_CombatAnimation = DEG_1_CombatAnimation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAnimation

// @f4 0x142ab77b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAnimation {
extern float DEG_1_CombatAnimation;
extern float fSmallAngleSpeedS_CombatAnimation;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAnimation()
{
    fSmallAngleSpeedS_CombatAnimation = DEG_1_CombatAnimation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAnimation

// @f4 0x142ab77d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAnimation {
extern float fBS2HkScaleSC_CombatAnimation;
extern float vBS2HkScaleSC_CombatAnimation;
extern float vBS2HkScaleSC_m128_f32_1_CombatAnimation;
extern float vBS2HkScaleSC_m128_f32_2_CombatAnimation;

void init_bhkConvert_vBS2HkScaleSC_CombatAnimation()
{
	vBS2HkScaleSC_CombatAnimation = fBS2HkScaleSC_CombatAnimation;
	vBS2HkScaleSC_m128_f32_1_CombatAnimation = fBS2HkScaleSC_CombatAnimation;
	vBS2HkScaleSC_m128_f32_2_CombatAnimation = fBS2HkScaleSC_CombatAnimation;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAnimation

// @f4 0x142ab7800
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAnimation {
extern float fHk2BSScaleSC_CombatAnimation;
extern float vHk2BSScaleSC_CombatAnimation;
extern float vHk2BSScaleSC_m128_f32_1_CombatAnimation;
extern float vHk2BSScaleSC_m128_f32_2_CombatAnimation;

void init_bhkConvert_vHk2BSScaleSC_CombatAnimation()
{
	vHk2BSScaleSC_CombatAnimation = fHk2BSScaleSC_CombatAnimation;
	vHk2BSScaleSC_m128_f32_1_CombatAnimation = fHk2BSScaleSC_CombatAnimation;
	vHk2BSScaleSC_m128_f32_2_CombatAnimation = fHk2BSScaleSC_CombatAnimation;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAnimation

// @f4 0x142be9df0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAnimation

// @f4 0x142be9e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation

// @f4 0x142be9e60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_2

// @f4 0x142be9e70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAnimation_3
