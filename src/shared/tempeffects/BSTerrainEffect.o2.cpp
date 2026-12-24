// Functions of shared/tempeffects/BSTerrainEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14073a900
namespace ns_lambda_3917b636_operator_call_BSTerrainEffect {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BSTerrainEffect(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSTerrainEffect

// @f4 0x14073a950
namespace ns_lambda_4b841932_operator_call_BSTerrainEffect {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BSTerrainEffect(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BSTerrainEffect

// @f4 0x14073aa40
namespace ns_BSTerrainEffect_BoneAdjustment_SampleHeight {
extern "C" void* tes_2;
extern "C" void TES_GetLandHeight(void* a, void* b, float* out);

extern "C" void BSTerrainEffect_BoneAdjustment_SampleHeight(void* self, float value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* rdx = *reinterpret_cast<void**>(p + 0x30);
    float result;
    TES_GetLandHeight(tes_2, reinterpret_cast<uint8_t*>(rdx) + 0xA0, &result);
    *reinterpret_cast<float*>(p + 0x38) = result - value;
}
}   // namespace ns_BSTerrainEffect_BoneAdjustment_SampleHeight

// @f4 0x14073d020
namespace ns_BSPSysHavokUpdateModifier_ICollisionObjectHandler_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPSysHavokUpdateModifier_ICollisionObjectHandler_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSPSysHavokUpdateModifier_ICollisionObjectHandler_scalar_deleting_dtor

// @f4 0x14073d070
namespace ns_PhysicsWorldHandler_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable[];

Object* PhysicsWorldHandler_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = BSPSysHavokUpdateModifier_ICollisionObjectHandler_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_PhysicsWorldHandler_scalar_deleting_dtor

// @f4 0x14073d0e0
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Add

// @f4 0x14073d2c0
namespace ns_BSTArray_AddUninitialized_BSTerrainEffect {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPositionPlayerEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPositionPlayerEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTerrainEffect

// @f4 0x14073d300
namespace ns_BSTArray_AddUninitialized_BSTerrainEffect_2 {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTerrainEffect_BoneAdjustmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTerrainEffect::BoneAdjustment) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTerrainEffect_2

// @f4 0x14073d370
namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Clear {
struct BSTerrainEffect_BoneAdjustment;  // BSTerrainEffect::BoneAdjustment

// BSTArray<BSTerrainEffect::BoneAdjustment, BSTArrayHeapAllocator>
struct BSTerrainEffect_BoneAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTerrainEffect_BoneAdjustmentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTerrainEffect_BoneAdjustment_BSTArrayHeapAllocator_Clear

// @f4 0x14073d3a0
namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_Create {
class MemoryManager;
class BSTerrainEffect;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTerrainEffect* BSTerrainEffect_ctor(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTerrainEffect, static_cast<TEMP_EFFECT_TYPE>(0)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTerrainEffect* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTerrainEffect* ConcreteTempEffectFactory<BSTerrainEffect, static_cast<TEMP_EFFECT_TYPE>(0)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xb8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSTerrainEffect_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTerrainEffect_0_Create

// @f4 0x14073d450
namespace ns_BSTerrainEffect_GetType {
class BSTerrainEffect;

int BSTerrainEffect_GetType(const BSTerrainEffect*)
{
    return 0;
}
}   // namespace ns_BSTerrainEffect_GetType

// @f4 0x14073d460
namespace ns_NiMatrix3_MakeRotation_float_NiPoint3 {
struct Point{float x,y,z;};struct Matrix{void NiMatrix3_MakeRotation_float_float_float_float(float,float,float,float);void NiMatrix3_MakeRotation_float_NiPoint3(float,const Point&);};void Matrix::NiMatrix3_MakeRotation_float_NiPoint3(float angle,const Point& axis){NiMatrix3_MakeRotation_float_float_float_float(angle,axis.x,axis.y,axis.z);}
}   // namespace ns_NiMatrix3_MakeRotation_float_NiPoint3

// @f4 0x14073d490
namespace ns_BSTArray_MoveItems_BSTerrainEffect {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPositionPlayerEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPositionPlayerEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTerrainEffect

// @f4 0x14073d4e0
namespace ns_BSTEventSource_PositionPlayerEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PositionPlayerEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_RegisterSink

// @f4 0x14073d690
namespace ns_BSTArray_RemoveFast_BSTerrainEffect {
void BSTArray_RemoveFast_BSTerrainEffect(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSTerrainEffect

// @f4 0x14073d6f0
namespace ns_PhysicsWorldHandler_RemoveFromWorld {
void bhkWorld_RemoveObjects(void* target, bool flag, void* extra);

// Reasoned: when the object at 0x08 is set, runs bhkWorld_RemoveObjects on the target (flag set).
struct PhysicsWorldHandler_RemoveFromWorld_Owner
{
    void PhysicsWorldHandler_RemoveFromWorld(void* target);

    uint64_t unk00;
    void*    object; // 0x08
};

void PhysicsWorldHandler_RemoveFromWorld_Owner::PhysicsWorldHandler_RemoveFromWorld(void* target)
{
    if (object)
        bhkWorld_RemoveObjects(target, true, NULL);
}
}   // namespace ns_PhysicsWorldHandler_RemoveFromWorld

// @f4 0x14073d710
namespace ns_BSTArray_SetAllocSize_BSTerrainEffect {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSTerrainEffect(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSTerrainEffect(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 64);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTerrainEffect

// @f4 0x14073d750
namespace ns_BSTEventSource_PositionPlayerEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTerrainEffect(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_PositionPlayerEvent_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSTerrainEffect(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_UnregisterSink

// @f4 0x142a64520
namespace ns_init_DEG_15_BSTerrainEffect {
extern float DEG_1_BSTerrainEffect;
extern float DEG_15_BSTerrainEffect;

// Derives one global setting from another at startup.
void init_DEG_15_BSTerrainEffect()
{
    DEG_15_BSTerrainEffect = DEG_1_BSTerrainEffect * 15.0f;
}
}   // namespace ns_init_DEG_15_BSTerrainEffect

// @f4 0x142a64540
namespace ns_init_DEG_1_BSTerrainEffect {
extern float DEG_TO_RAD_BSTerrainEffect;
extern float DEG_1_BSTerrainEffect;

void init_DEG_1_BSTerrainEffect()
{
    DEG_1_BSTerrainEffect = DEG_TO_RAD_BSTerrainEffect;
}
}   // namespace ns_init_DEG_1_BSTerrainEffect

// @f4 0x142a64560
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTerrainEffect {
extern unsigned char EmptyIdentifierSC_BSTerrainEffect[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTerrainEffect()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSTerrainEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTerrainEffect

// @f4 0x142a64570
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSTerrainEffect {
extern float fHk2BSScaleSC_BSTerrainEffect;
extern float fBS2HkScaleSC_BSTerrainEffect;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSTerrainEffect()
{
    fBS2HkScaleSC_BSTerrainEffect = 1.0f / fHk2BSScaleSC_BSTerrainEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSTerrainEffect

// @f4 0x142a64590
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTerrainEffect {
extern float DEG_15_BSTerrainEffect;
extern float fMaxAngleToConsiderForwardC_BSTerrainEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTerrainEffect()
{
    fMaxAngleToConsiderForwardC_BSTerrainEffect = DEG_15_BSTerrainEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSTerrainEffect

// @f4 0x142a645b0
namespace ns_init_Movement_Constants_fSmallAngleS_BSTerrainEffect {
extern float DEG_1_BSTerrainEffect;
extern float fSmallAngleS_BSTerrainEffect;

void init_Movement_Constants_fSmallAngleS_BSTerrainEffect()
{
    fSmallAngleS_BSTerrainEffect = DEG_1_BSTerrainEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSTerrainEffect

// @f4 0x142a645d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSTerrainEffect {
extern float DEG_1_BSTerrainEffect;
extern float fSmallAngleSpeedS_BSTerrainEffect;

void init_Movement_Constants_fSmallAngleSpeedS_BSTerrainEffect()
{
    fSmallAngleSpeedS_BSTerrainEffect = DEG_1_BSTerrainEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSTerrainEffect

// @f4 0x142a645f0
namespace ns_init_sBSTerrainEffectFactory {
extern unsigned char sBSTerrainEffectFactory[];
void ITempEffectFactory_RegisterFactory(int, void*);
void atexit_atonexit(void (*)());
void atexit_sBSTerrainEffectFactory();

void init_sBSTerrainEffectFactory()
{
    ITempEffectFactory_RegisterFactory(0, sBSTerrainEffectFactory);
    atexit_atonexit(atexit_sBSTerrainEffectFactory);
}
}   // namespace ns_init_sBSTerrainEffectFactory

// @f4 0x142a64620
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSTerrainEffect {
extern float fBS2HkScaleSC_BSTerrainEffect;
extern float vBS2HkScaleSC_BSTerrainEffect;
extern float vBS2HkScaleSC_m128_f32_1_BSTerrainEffect;
extern float vBS2HkScaleSC_m128_f32_2_BSTerrainEffect;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSTerrainEffect()
{
    vBS2HkScaleSC_BSTerrainEffect = fBS2HkScaleSC_BSTerrainEffect;
    vBS2HkScaleSC_m128_f32_1_BSTerrainEffect = fBS2HkScaleSC_BSTerrainEffect;
    vBS2HkScaleSC_m128_f32_2_BSTerrainEffect = fBS2HkScaleSC_BSTerrainEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSTerrainEffect

// @f4 0x142a64650
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSTerrainEffect {
extern float fHk2BSScaleSC_BSTerrainEffect;
extern float vHk2BSScaleSC_BSTerrainEffect;
extern float vHk2BSScaleSC_m128_f32_1_BSTerrainEffect;
extern float vHk2BSScaleSC_m128_f32_2_BSTerrainEffect;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSTerrainEffect()
{
    vHk2BSScaleSC_BSTerrainEffect = fHk2BSScaleSC_BSTerrainEffect;
    vHk2BSScaleSC_m128_f32_1_BSTerrainEffect = fHk2BSScaleSC_BSTerrainEffect;
    vHk2BSScaleSC_m128_f32_2_BSTerrainEffect = fHk2BSScaleSC_BSTerrainEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSTerrainEffect

// @f4 0x142bbd6f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTerrainEffect {
struct ReferenceObject {
    virtual ~ReferenceObject();
    virtual void DeleteThis();

    volatile long referenceBits;
};

struct HandleEntry {
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;

    ~HandleEntry() {
        ReferenceObject* held = object;
        if (held) {
            const long remaining = _InterlockedExchangeAdd(&held->referenceBits, -1) - 1;
            if ((remaining & 0x3ff) == 0) {
                held->DeleteThis();
            }
        }
    }
};

const int32_t handleCount = 0x200000;
extern HandleEntry BSTSingletonSDMBase_pinstanceS_3[];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTerrainEffect() {
    // The global end marker follows the last handle entry.
    int32_t index = handleCount - 1;
    HandleEntry* entry = BSTSingletonSDMBase_pinstanceS_3;
    do {
        (--entry)->~HandleEntry();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSTerrainEffect

// @f4 0x142bbd7a0
namespace ns_atexit_sBSTerrainEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTerrainEffect_0_vftable[];
extern void* sBSTerrainEffectFactory;
void ITempEffectFactory_UnregisterFactory(int);

void* atexit_sBSTerrainEffectFactory()
{
    sBSTerrainEffectFactory = ConcreteTempEffectFactory_BSTerrainEffect_0_vftable;
    ITempEffectFactory_UnregisterFactory(0);
    sBSTerrainEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sBSTerrainEffectFactory
