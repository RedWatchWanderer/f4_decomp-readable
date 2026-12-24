// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x141708f70
namespace ns_BSTArray_Add_BSBoneLODSetting {
// Eight-byte array element: a float, a 16-bit value and a byte.
struct WeightEntry {
    float weight;     // 0x00
    uint16_t index;   // 0x04
    uint8_t flag;     // 0x06

    WeightEntry(float w, uint16_t i, uint8_t f) : weight(w), index(i), flag(f) {}
};

struct WeightArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSBoneLODSetting(float weight, uint16_t index, uint8_t flag);
};

// Appends one element built from the arguments; returns its index.
uint32_t WeightArray::BSTArray_Add_BSBoneLODSetting(float weight, uint16_t index, uint8_t flag)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t slot = AddUninitialized(functor, capacity, sizeof(WeightEntry));
    if (slot != 0xFFFFFFFF)
        new (static_cast<WeightEntry*>(data) + slot) WeightEntry(weight, index, flag);
    return slot;
}
}   // namespace ns_BSTArray_Add_BSBoneLODSetting

// @f4 0x141709000
namespace ns_BSTArray_Add_hkRefPtr_hkbBehaviorGraph {
typedef volatile long hkAtomicCount;

struct hkReferencedObject {
    __forceinline void addReference() {
        if (memSize != 0) {
            long old, next;
            do {
                old = memSizeAndRefCount;
                next = ((old + 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, old) != old);
        }
    }

    uint64_t vtable;
    union {
        hkAtomicCount memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

template<class T> struct hkRefPtr {
    __forceinline hkRefPtr(T* object) {
        if (object) {
            object->addReference();
        }
        this->object = object;
    }

    T* object;
};

struct RefPtrScrapArray {
    uint32_t BSTArray_Add_hkRefPtr_hkbBehaviorGraph(hkReferencedObject* object);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference to object and returns its index (or -1).
uint32_t RefPtrScrapArray::BSTArray_Add_hkRefPtr_hkbBehaviorGraph(hkReferencedObject* object) {
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<hkRefPtr<hkReferencedObject>*>(allocator.data)[index]) hkRefPtr<hkReferencedObject>(object);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_hkRefPtr_hkbBehaviorGraph

// @f4 0x141709090
namespace ns_BSTArray_Add_StateRecursionData {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	char pad16[0x2];
};

unsigned int BSTArray_Add_StateRecursionData(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned short auiArg4)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = auiArg2;
	v1->u14 = (unsigned short)((unsigned short)auiArg4);
	v1->u10 = (unsigned int)auiArg3;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_StateRecursionData

// @f4 0x141709180
namespace ns_AllocateSufficient_BSResource {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_BSResource(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace ns_AllocateSufficient_BSResource

// @f4 0x141709f40
namespace ns_LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8 {
struct State;

struct LoadedBehaviors {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
};

struct ScrapAllocator {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

struct LinkedBehaviorA {
    ScrapAllocator allocator;
    BSTArrayBase base;
};

struct AllocatorFunctor {
    void** vtable;
    ScrapAllocator* allocator;
};

struct RefObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    union {
        uint32_t countWord;
        struct {
            uint16_t refCount;
            uint16_t unk0a;
        };
    };
};

extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[4];

void BSTArrayBase_ctor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, AllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8(State* root, LoadedBehaviors* loaded, uint8_t setIDs, uint8_t prefix, ScrapAllocator* allocator, uint16_t* local, uint8_t assignClips);

static inline bool DecRefCount(RefObject* object)
{
    uint32_t oldCount;
    uint32_t delta;
    uint32_t newCount;
    do {
        oldCount = object->countWord;
        delta = (oldCount - 1) ^ oldCount;
        newCount = oldCount ^ (delta & 0xffffu);
    } while (_InterlockedCompareExchange((long*)&object->countWord, (long)newCount, (long)oldCount) != (long)oldCount);
    return (uint16_t)newCount == 0;
}

// src: PC_PDB_2019 0x141709f40
void LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(State* arRoot, void* arLoadedSubBehaviorA, uint8_t abSetIDs, uint8_t ucNodeIDPrefix, uint8_t abAssignClipGeneratorsAsQuerySingletonC)
{
    uint32_t uscount = ((LoadedBehaviors*)arLoadedSubBehaviorA)->count;

    LinkedBehaviorA linked;
    linked.allocator.unk00 = 0;
    linked.allocator.data = 0;
    linked.allocator.capacity = 0;

    BSTArrayBase_ctor(&linked.base);

    AllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &linked.allocator;
    BSTArrayBase_InitialReserve(&linked.base, &functor, uscount, 8);

    uint16_t nodeId = 0;
    LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8(arRoot, (LoadedBehaviors*)arLoadedSubBehaviorA,abSetIDs, ucNodeIDPrefix, &linked.allocator, &nodeId, abAssignClipGeneratorsAsQuerySingletonC);

    RefObject** elements = (RefObject**)linked.allocator.data;
    if (elements != 0)
    {
        uint32_t count = linked.base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefObject* object = elements[i];
            if (object != 0)
            {
                if (object->unk0a != 0 && DecRefCount(object))
                    object->unk18();
            }
            elements[i] = 0;
        }
        BSScrapArrayAllocator_Deallocate(&linked.allocator);
        linked.base.size = 0;
    }
    BSTArrayBase_dtor(&linked.base);
}
}   // namespace ns_LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8

// @f4 0x14170d330
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_AddUninitialized {
struct BSBoneLODSetting;  // BSBoneLODSetting

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBoneLODSettingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSBoneLODSetting) */);
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14170d370
namespace ns_BSTArray_AddUninitialized_StateRecursionData {
struct BShkbUtils_StateRecursionData;  // BShkbUtils::StateRecursionData
class ScrapHeap;

// BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>
struct BShkbUtils_StateRecursionDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_StateRecursionDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BShkbUtils::StateRecursionData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_StateRecursionData

// @f4 0x14170d3b0
namespace ns_BSTArray_AddUninitialized_hkRefPtr_hkbBehaviorGraph {
struct HkRefPtrHkbBehaviorGraph;  // hkRefPtr<hkbBehaviorGraph>
class ScrapHeap;

// BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>
struct HkRefPtrHkbBehaviorGraphArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHkbBehaviorGraphArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_hkRefPtr_hkbBehaviorGraph

// @f4 0x14170e1f0
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_InitialReserve

// @f4 0x14170ee40
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14170ee80
namespace ns_BSTArray_SetAllocSize_StateRecursionData {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BShkbUtils(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BShkbUtils(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace ns_BSTArray_SetAllocSize_StateRecursionData

// @f4 0x14170eec0
namespace ns_BSTArray_SetAllocSize_BSResource {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSResource(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSResource(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSResource
