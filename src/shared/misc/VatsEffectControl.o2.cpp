// Functions of shared/misc/VatsEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1401ed020
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_Deallocate

// @f4 0x1401ed030
namespace ns_BSTScatterTableHeapAllocator_Deallocate_VatsEffectControl {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_VatsEffectControl(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_VatsEffectControl

// @f4 0x1401ed100
namespace ns_BSTArray_DestructItems_VatsEffectControl {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            DeleteThis();
        return remaining;
    }
};

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*) throw();
class BSFixedString {
    const char* entry;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};

class SegmentMap;
extern void BSTScatterTableBase_dtor_VatsEffectControl(SegmentMap*) throw();
class SegmentMap {
    unsigned char tableState[40];
public:
    ~SegmentMap() { BSTScatterTableBase_dtor_VatsEffectControl(this); }
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiRefObject> geometry;
        NamedSegment segment;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1401ed100
void BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    VatsEffectTarget::GeometrySegmentState* next = static_cast<VatsEffectTarget::GeometrySegmentState*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~GeometrySegmentState();
}
}   // namespace ns_BSTArray_DestructItems_VatsEffectControl

// @f4 0x1401ed170
namespace ns_BSTArray_DestructItems_VatsEffectControl_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown_Object {
    long refCount;
};

void VatsEffectTarget_dtor(Unknown_Object* object);

// A buffer of references to Unknown_Object.
struct Unknown_Buffer {
    Unknown_Object** entries;
};

void BSTArray_DestructItems_VatsEffectControl(Unknown_Buffer* buffer, uint32_t index, uint32_t count)
{
    Unknown_Object** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown_Object* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            VatsEffectTarget_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(object, false);
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_VatsEffectControl_2

// @f4 0x1401ed1f0
namespace ns_BSTArray_DestructItems_VatsEffectControl_3 {
class RefCounted { public: virtual ~RefCounted(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray { void* owner; RefCounted** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray::ReleaseRange(uint32_t index, uint32_t count) { RefCounted** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace ns_BSTArray_DestructItems_VatsEffectControl_3

// @f4 0x1401ed240
namespace ns_BSTArray_DestructItems_VatsEffectControl_4 {
// BSTArray_DestructItems_VatsEffectControl_2: releases a_count reference-counted entries of a small-buffer array, starting
// at a_index. Bit 31 of the header says the entries are stored inline instead of on the heap.

class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmallRefArray
{
    unsigned int header;
    union
    {
        RefCountedObject* inlineEntries[1];
        RefCountedObject** heapEntries;
    };
};

void BSTArray_DestructItems_VatsEffectControl_2(SmallRefArray* a_array, unsigned int a_index, unsigned int a_count)
{
    RefCountedObject** entries = (a_array->header & 0x80000000) ? a_array->inlineEntries : a_array->heapEntries;
    RefCountedObject** entry = entries + a_index;
    for (unsigned int i = 0; i < a_count; ++i) {
        RefCountedObject* object = entry[i];
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_VatsEffectControl_4

// @f4 0x1401ed2c0
namespace ns_BSGeometrySegmentFlagData_GetEnabled {
extern unsigned char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];

void operator_ne_BSFixedString_char(void*, void*);
void* BSGeometrySegmentFlagData_GetSegmentBoneName();

void BSGeometrySegmentFlagData_GetEnabled()
{
    operator_ne_BSFixedString_char(BSGeometrySegmentFlagData_SegmentBoneDisabledC, BSGeometrySegmentFlagData_GetSegmentBoneName());
}
}   // namespace ns_BSGeometrySegmentFlagData_GetEnabled

// @f4 0x1401ed300
namespace ns_VatsEffectTarget_HighlightPart_u_int_u_int {
struct Object;

struct Member38_Object
{
	char data[0x68];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	unsigned char ua0;
};

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
extern char BSGeometrySegmentFlagData_SegmentBoneDefaultC[];
void BSGeometrySegmentFlagData_SetAllSegmentBoneNames(void*, void*);
unsigned __int64 BSGeometrySegmentFlagData_SetSegmentBoneName(void*, unsigned int, void*);

void VatsEffectTarget_HighlightPart_u_int_u_int(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	if (!apThis->ua0)
	{
	BSGeometrySegmentFlagData_SetAllSegmentBoneNames(&apThis->k38, BSGeometrySegmentFlagData_SegmentBoneDisabledC);
	}
	unsigned __int64 r1 = BSGeometrySegmentFlagData_SetSegmentBoneName(&apThis->k38, (((unsigned char)((unsigned int)auiArg1) << 8) | (unsigned char)((unsigned int)auiArg2)) << 8, BSGeometrySegmentFlagData_SegmentBoneDefaultC);
	unsigned __int64 v0 = r1;
	apThis->ua0 = 1;
}
}   // namespace ns_VatsEffectTarget_HighlightPart_u_int_u_int

// @f4 0x1401ed370
namespace ns_BSTArray_InitialReserve_VatsEffectControl {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_VatsEffectControl(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_VatsEffectControl(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_VatsEffectControl

// @f4 0x1401ed3b0
namespace ns_BSTArray_MoveItems_VatsEffectControl {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_VatsEffectControl

// @f4 0x1401ed3e0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSFixedString {
void BSTScatterTableKernel_NoOpFunctor_u_int_BSFixedString()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSFixedString

// @f4 0x1401ed3f0
namespace ns_BSTArray_QAllocSize_VatsEffectControl {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize_VatsEffectControl(Owner* p) { return p->value; }
}   // namespace ns_BSTArray_QAllocSize_VatsEffectControl

// @f4 0x1401ed400
namespace ns_BSTSmallArrayHeapAllocator_32_QAllocSize {
unsigned int BSTSmallArrayHeapAllocator_32_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_32_QAllocSize

// @f4 0x1401ed410
namespace ns_BSShaderAccumulator_QBatchRenderer {
struct Obj { char m_pad[1]; };
Obj* BSShaderAccumulator_QBatchRenderer(Obj* self) { return (Obj*)((char*)self + 0xc8); }
}   // namespace ns_BSShaderAccumulator_QBatchRenderer

// @f4 0x1401ed420
namespace ns_OldScreenEffectControl_QBrightness {
// OldScreenEffectControl_QBrightness: float getter at offset 0xc.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00;
    int f08;
    float value;
};
float OldScreenEffectControl_QBrightness(Self* self) { return self->value; }
}   // namespace ns_OldScreenEffectControl_QBrightness

// @f4 0x1401ed430
namespace ns_BSTSmallArrayHeapAllocator_32_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_32_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_32_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_32_QBuffer

// @f4 0x1401ed450
namespace ns_OldScreenEffectControl_QBurstAmount {
// OldScreenEffectControl_QBurstAmount: float getter at offset 8.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00;
    float value;
};
float OldScreenEffectControl_QBurstAmount(Self* self) { return self->value; }
}   // namespace ns_OldScreenEffectControl_QBurstAmount

// @f4 0x1401ed460
namespace ns_VatsEffectTarget_QEnabledParts {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* VatsEffectTarget_QEnabledParts(UnkObject* self) {
    return &self->unk38;
}
}   // namespace ns_VatsEffectTarget_QEnabledParts

// @f4 0x1401ed470
namespace ns_VatsEffectTarget_QHasOcclusionQueries {
struct Object
{
    uint8_t unknown000[0x88];
    uint64_t unknown088;
    uint64_t unknown090;
};

bool VatsEffectTarget_QHasOcclusionQueries(Object* object)
{
    if (object->unknown088 == 0 && object->unknown090 == 0)
        return false;
    return true;
}
}   // namespace ns_VatsEffectTarget_QHasOcclusionQueries

// @f4 0x1401ed490
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedString_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedString_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedString_QKey

// @f4 0x1401ed4a0
namespace ns_BSTScatterTableEntry_QKey_VatsEffectControl {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_VatsEffectControl(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_VatsEffectControl

// @f4 0x1401ed4b0
namespace ns_BSGeometrySegmentData_QNumDraws {
uint32_t BSGeometrySegmentData_QNumDraws(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3d);
    if (value1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
        return value2;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
    if (value2 > 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    return value3;
}
}   // namespace ns_BSGeometrySegmentData_QNumDraws

// @f4 0x1401ed4d0
namespace ns_VatsEffectTarget_QObjects {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* VatsEffectTarget_QObjects(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_VatsEffectTarget_QObjects

// @f4 0x1401ed4e0
namespace ns_VatsEffectTarget_QOcclusionQuery {
unsigned __int64 VatsEffectTarget_QOcclusionQuery(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) + 17];
}
}   // namespace ns_VatsEffectTarget_QOcclusionQuery

// @f4 0x1401ed4f0
namespace ns_VatsEffectTarget_QPartLit {
extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
unsigned __int64 BSGeometrySegmentFlagData_GetSegmentBoneName(unsigned __int64, unsigned int);
void operator_ne_BSFixedString_char(void*, unsigned __int64);

void VatsEffectTarget_QPartLit(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	unsigned __int64 r0 = BSGeometrySegmentFlagData_GetSegmentBoneName(auiArg0 + 0x38, ((unsigned char)auiArg1 << 0x10) | 0xff00);
	operator_ne_BSFixedString_char(BSGeometrySegmentFlagData_SegmentBoneDisabledC, r0);
}
}   // namespace ns_VatsEffectTarget_QPartLit

// @f4 0x1401ed5f0
namespace ns_BSTSmartPointerIntrusiveRefCount_VatsEffectTarget_Release {
class MemoryManager;

struct ReferencedResourceStorage {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void VatsEffectTarget_dtor(ReferencedResourceStorage* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorage* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        VatsEffectTarget_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_VatsEffectTarget_Release

// @f4 0x1401ed660
namespace ns_BSTArray_Remove_VatsEffectControl {
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* a_mem, bool a_alignment);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_mgr, uint32_t* a_state);

inline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class VatsEffectTarget;
void VatsEffectTarget_dtor(VatsEffectTarget* a_target);

class VatsEffectTarget {
public:
    long refCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* a_ptr) {
        if (_InterlockedDecrement(&a_ptr->refCount) == 0) {
            VatsEffectTarget_dtor(a_ptr);
            MemoryManager::GetSingleton()->Deallocate(a_ptr, false);
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (ptr) {
            RefManager<T>::Release(ptr);
        }
    }

    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void BSTArray_DestructItems_VatsEffectControl(uint32_t a_index, uint32_t a_count);
    void RemoveRange(uint32_t a_index, uint32_t a_count);
};

// src: reasoned
template <class T, class Allocator>
void BSTArray<T, Allocator>::RemoveRange(uint32_t a_index, uint32_t a_count) {
    if (a_count == size) {
        if (data) {
            uint32_t count = size;
            T* it = static_cast<T*>(data);
            for (uint32_t i = 0; i < count; ++i) {
                it[i].~T();
            }
            size = 0;
        }
    } else {
        BSTArray_DestructItems_VatsEffectControl(a_index, a_count);
        MoveItems(data, a_index, a_index + a_count, size - a_index - a_count, sizeof(T));
        size -= a_count;
    }
}

template void BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveRange(uint32_t, uint32_t);
}   // namespace ns_BSTArray_Remove_VatsEffectControl

// @f4 0x1401ed740
namespace ns_BSTArray_RemoveAt_VatsEffectControl {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_Remove_VatsEffectControl(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveAt_VatsEffectControl(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveAt_VatsEffectControl(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Remove_VatsEffectControl(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveAt_VatsEffectControl

// @f4 0x1401ed7b0
namespace ns_BSTArray_RemoveFast_VatsEffectControl {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_u_int_u_int_VatsEffectControl(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_VatsEffectControl(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_VatsEffectControl(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_u_int_u_int_VatsEffectControl(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_VatsEffectControl

// @f4 0x1401ed820
namespace ns_BSTArray_RemoveFast_u_int_u_int_VatsEffectControl {
struct Arr {
    void* data;
    uint8_t unknown8[8];
    BSTArrayBase base;
};

void BSTArray_DestructItems_VatsEffectControl(Arr* arr);

// Erases len items at start, compacting the tail with MoveItems.
void BSTArray_RemoveFast_u_int_u_int_VatsEffectControl(Arr* arr, uint32_t start, uint32_t len)
{
    uint32_t remaining = arr->base.size - start - len;
    uint32_t n = len;
    if (remaining < len)
        n = remaining;
    BSTArray_DestructItems_VatsEffectControl(arr);
    arr->base.MoveItems(arr->data, start, arr->base.size - n, n, 8);
    arr->base.size -= len;
}
}   // namespace ns_BSTArray_RemoveFast_u_int_u_int_VatsEffectControl

// @f4 0x1401ed8b0
namespace ns_BSGeometrySegmentFlagData_SetAllSegmentBoneNames {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* pData;
};

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

typedef BSTScatterTableEntry<uint32_t, BSFixedString, BSTScatterTableDefaultKVStorage> SegmentEntryT;
typedef BSTScatterTableTraits<uint32_t, BSFixedString, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<SegmentEntryT>, 8> SegmentTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    static void NoOpFunctor(const uint32_t& key, const BSFixedString& value) throw();
};

struct SegmentEntry
{
    uint32_t key;
    BSFixedString value;
    SegmentEntry* next;
};

class BSGeometrySegmentFlagData
{
public:
    void SetAllSegmentBoneNames(const BSFixedString& arBoneName);

    char pad00[0xc];
    uint32_t count;             // 0x0c
    uint32_t freeIndex;         // 0x10
    uint32_t freeCount;         // 0x14
    char pad18[0x10];
    SegmentEntry* entries;      // 0x28
    BSFixedString BaseBoneName; // 0x30
};

// src: PC_PDB_2019 0x1401ed8b0
void BSGeometrySegmentFlagData::SetAllSegmentBoneNames(const BSFixedString& arBoneName)
{
    BaseBoneName = arBoneName;
    SegmentEntry* e = entries;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->next)
                {
                    BSTScatterTableKernel<SegmentTraits>::NoOpFunctor(e->key, e->value);
                    e->next = 0;
                    e->value.~BSFixedString();
                }
                ++e;
            } while (n);
        }
    }
    else
        count = 0;
    freeIndex = count;
    freeCount = count;
}
}   // namespace ns_BSGeometrySegmentFlagData_SetAllSegmentBoneNames

// @f4 0x1401ed950
namespace ns_BSTArray_SetAllocSize_VatsEffectControl {
struct VatsEffectTarget_GeometrySegmentState;  // VatsEffectTarget::GeometrySegmentState
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>
struct VatsEffectTarget_GeometrySegmentStateArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void VatsEffectTarget_GeometrySegmentStateArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 64  /* sizeof(VatsEffectTarget::GeometrySegmentState) */);
}
}   // namespace ns_BSTArray_SetAllocSize_VatsEffectControl

// @f4 0x1401ed990
namespace ns_BSTArray_SetAllocSize_VatsEffectControl_2 {
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_VatsEffectControl_2

// @f4 0x1401eda80
namespace ns_VatsEffectTarget_UnhighlightAll {
struct Object;

struct Member38_Object
{
	char data[0x68];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	unsigned char ua0;
};

extern char BSGeometrySegmentFlagData_SegmentBoneDisabledC[];
unsigned __int64 BSGeometrySegmentFlagData_SetAllSegmentBoneNames(void*, void*);

void VatsEffectTarget_UnhighlightAll(Object* apThis)
{
	unsigned __int64 r0 = BSGeometrySegmentFlagData_SetAllSegmentBoneNames(&apThis->k38, BSGeometrySegmentFlagData_SegmentBoneDisabledC);
	unsigned __int64 v0 = r0;
	apThis->ua0 = 0;
}
}   // namespace ns_VatsEffectTarget_UnhighlightAll
