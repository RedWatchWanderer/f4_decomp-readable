// Functions of shared/havok/CellHfCollision in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14005e020
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_dtor {
// Empties an hkArray of 4-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}


// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_unsigned_int_hkContainerHeapAllocator_dtor();

    uint32_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_unsigned_int_hkContainerHeapAllocator_dtor()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint32_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_dtor

// @f4 0x14005e080
namespace ns_hkArray_hknpMinMaxQuadTree_MinMaxLevel_hkContainerHeapAllocator_dtor {
struct HavokAllocator
{
    virtual void AllocateBlock();
    virtual void FreeBlock();
    virtual void AllocateBuffer();
    virtual void ReallocateBuffer();
    virtual void FreeBuffer(void* memory, uint32_t bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct HavokArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    void ClearAndFree()
    {
        int32_t capacity = capacityAndFlags;
        size = 0;
        if (capacity >= 0)
        {
            HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->FreeBuffer(data, (capacity & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct ArrayEntry : HavokArray<uint32_t>
{
    uint64_t metadata;
};

void hkArray_hknpMinMaxQuadTree_MinMaxLevel_hkContainerHeapAllocator_dtor(HavokArray<ArrayEntry>* array)
{
    ArrayEntry* entries = array->data;
    for (ptrdiff_t index = array->size - 1; index >= 0; --index)
        entries[index].ClearAndFree();

    array->ClearAndFree();
}
}   // namespace ns_hkArray_hknpMinMaxQuadTree_MinMaxLevel_hkContainerHeapAllocator_dtor

// @f4 0x14005e220
namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_dtor {
extern "C" void* hkContainerHeapAllocator_s_alloc;
typedef void (*Fn)(void*, void*, uint32_t);

struct Arr {
    void* data;
    uint32_t f8;
    uint32_t flags;
};

void hkArray_hknpMotionCinfo_hkContainerHeapAllocator_dtor(Arr* self)
{
    uint32_t n = self->flags;
    self->f8 = 0;
    if ((int)n >= 0) {
        ((Fn*)hkContainerHeapAllocator_s_alloc)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->data, (n & 0x3fffffffu) * 0x70);
    }
    self->data = nullptr;
    self->flags = 0x80000000u;
}
}   // namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_dtor

// @f4 0x14005e280
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor_CellHfCollision {
// A reference-counted object: the low 16 bits of the counter word count references.
struct Referenced
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Destroy(); // slot 3

    void RemoveReference()
    {
        if (memSize != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = counter;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(&counter, newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0)
            {
                Destroy();
            }
        }
    }

    union
    {
        volatile long counter; // 0x08
        struct
        {
            uint16_t references; // 0x08
            uint16_t memSize;    // 0x0A, zero for objects that are never freed
        };
    };
};

struct Allocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern Allocator hkContainerHeapAllocator_s_alloc;

inline Allocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A counted pointer to such an object.
struct RefPtr
{
    void Release()
    {
        if (object)
        {
            object->RemoveReference();
        }
        object = NULL;
    }

    Referenced* object;
};

struct Array
{
    void hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor();

    RefPtr*      data;             // 0x00
    int32_t                size;             // 0x08
    int32_t                capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Releases every element, last first, then frees the storage.
void Array::hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor()
{
    RefPtr* elements = data;
    for (int32_t i = size - 1; i >= 0; --i)
    {
        elements[i].Release();
    }
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(RefPtr));
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor_CellHfCollision

// @f4 0x14005e350
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_dtor {
// hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::~hkArray
// src: PDB 1.10.155 0x14005e350

// A reference-counted object. Only the counts and the virtual slot that runs
// when the last reference goes are needed here.
class hkReferencedObject
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void DeleteThis();  // +0x18

    union RefCount
    {
        uint32_t m_value;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_derefCount;
        } m_parts;
    } m_count;  // +0x8
};

// One element of the array. The first pointer is its only non-trivial member.
struct hknpConstraintCinfo
{
    hkReferencedObject* m_constraint;  // +0x0
    uint32_t m_constraintType;         // +0x8
    uint32_t m_bodyA;                  // +0xc
    uint32_t m_bodyB;                  // +0x10
    uint32_t m_flags;                  // +0x14
};

// The allocator interface. Slot 4 (+0x20) frees a block.
class hkMemoryAllocator
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void m_unk18();
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

// The heap allocator singleton, which overrides the free slot.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray
{
    hknpConstraintCinfo* m_data;  // +0x0
    int m_size;                   // +0x8
    int m_capacityAndFlags;       // +0xc
};

void hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_dtor(hkArray* self)
{
    hknpConstraintCinfo* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
    {
        hknpConstraintCinfo* element = &data[i];
        hkReferencedObject* object = element->m_constraint;
        if (object != 0 && object->m_count.m_parts.m_derefCount != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = object->m_count.m_value;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            }
            while (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->m_count.m_value),
                                               static_cast<long>(newValue),
                                               static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                object->DeleteThis();
            }
        }
        element->m_constraint = 0;
    }

    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Deallocate(self->m_data,
                             (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hknpConstraintCinfo)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_dtor

// @f4 0x14005e420
namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Element
{
    ~Element() throw();
    char data[0x50];
};

void hkStringPtr_dtor(Element* self) throw();

Element::~Element() throw()
{
    hkStringPtr_dtor(this);
}

struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_hknpMaterial_hkContainerHeapAllocator_dtor();

    Element* m_data;      // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
};

void hkArray::hkArray_hknpMaterial_hkContainerHeapAllocator_dtor()
{
    Element* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Element();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_dtor

// @f4 0x14005e4b0
namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_dtor {
// Empties an hkArray of 64-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element64
{
    unsigned char unknown000[0x40];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_hknpMotionProperties_hkContainerHeapAllocator_dtor();

    Element64* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_hknpMotionProperties_hkContainerHeapAllocator_dtor()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element64));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_dtor

// @f4 0x14005e5a0
namespace ns_hkRefPtr_hkReferencedObject_dtor_CellHfCollision {
struct hkRefPtr_hkReferencedObject_dtor_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void hkRefPtr_hkReferencedObject_dtor(hkRefPtr_hkReferencedObject_dtor_Object** pointer)
{
    hkRefPtr_hkReferencedObject_dtor_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}
}   // namespace ns_hkRefPtr_hkReferencedObject_dtor_CellHfCollision

// @f4 0x14005e600
namespace ns_hkRefPtr_hkLocalFrame_dtor {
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
}   // namespace ns_hkRefPtr_hkLocalFrame_dtor

// @f4 0x14005e660
namespace ns_hkRefPtr_hkObjectResource_dtor {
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
}   // namespace ns_hkRefPtr_hkObjectResource_dtor

// @f4 0x14005e6c0
namespace ns_hkRefPtr_hknpShape_dtor_CellHfCollision {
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
}   // namespace ns_hkRefPtr_hknpShape_dtor_CellHfCollision

// @f4 0x14005e720
namespace ns_hkRefPtr_hkpConstraintData_dtor {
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
}   // namespace ns_hkRefPtr_hkpConstraintData_dtor

// @f4 0x14005e780
namespace ns_hknpSparseCompactMap_unsigned_short_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<class T> struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if (capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct IndexArrays {
    void hknpSparseCompactMap_unsigned_short_dtor();

    uint64_t unk00;
    hkArray<uint16_t> first;
    hkArray<uint16_t> second;
};

// Frees both index arrays.
void IndexArrays::hknpSparseCompactMap_unsigned_short_dtor() {
    second.clearAndDeallocate();
    first.clearAndDeallocate();
}
}   // namespace ns_hknpSparseCompactMap_unsigned_short_dtor

// @f4 0x14005e810
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_dtor {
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
void hknpMinMaxQuadTree_MinMaxLevel_dtor(ValueBuffer* buffer)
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
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_dtor

// @f4 0x14005e890
namespace ns_hknpBSHeightFieldShape_dtor {
struct Member30
{
	char data[0x80];
};

struct Memberb0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	Memberb0 kb0;
};
extern void* hknpBSHeightFieldShape_vftable[];
void hknpMinMaxQuadTree_dtor(void* apThis);
void hknpSparseCompactMap_unsigned_short_dtor(void* apThis);
void hknpShape_dtor(Object* apThis);

void hknpBSHeightFieldShape_dtor(Object* apThis)
{
	apThis->pVtable = hknpBSHeightFieldShape_vftable;
	hknpMinMaxQuadTree_dtor(&apThis->kb0);
	hknpSparseCompactMap_unsigned_short_dtor(&apThis->k30);
	hknpShape_dtor(apThis);
}
}   // namespace ns_hknpBSHeightFieldShape_dtor

// @f4 0x14005e8d0
namespace ns_hknpBodyCinfo_dtor {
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

struct HavokReferenceOwnerPart;
// destructor of the member at +0x20
void hkStringPtr_dtor(HavokReferenceOwnerPart* part);

// The member at +0x20.  src: reasoned
struct HavokReferenceOwnerPart {
    uint8_t data[0x38];
};

// An object with a member at +0x20 and an hkRefPtr<T> at +0x58.  src: reasoned
struct HavokReferenceOwner {
    void Release();

    uint8_t unk00[0x20];
    HavokReferenceOwnerPart part;
    hkReferencedObject* object;
};

// src: reasoned name (drops the held reference, then destroys the member at +0x20)
void HavokReferenceOwner::Release()
{
    if (object)
        object->removeReference();
    object = 0;
    hkStringPtr_dtor(&part);
}
}   // namespace ns_hknpBodyCinfo_dtor

// @f4 0x14005e930
namespace ns_hknpCompositeShape_dtor {
extern "C" {
    void hknpSparseCompactMap_unsigned_short_dtor(void* a);
    void* hknpShape_dtor(void* a);
}

void* hknpCompositeShape_dtor(char* self)
{
    hknpSparseCompactMap_unsigned_short_dtor(self + 0x30);
    return hknpShape_dtor(self);
}
}   // namespace ns_hknpCompositeShape_dtor

// @f4 0x14005e950
namespace ns_hknpConstraintCinfo_dtor {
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
}   // namespace ns_hknpConstraintCinfo_dtor

// @f4 0x14005e9b0
namespace ns_hknpHeightFieldShape_dtor {
extern "C" {
    void hknpMinMaxQuadTree_dtor(void* a);
    void hknpSparseCompactMap_unsigned_short_dtor(void* a);
    void* hknpShape_dtor(void* a);
}
void* hknpHeightFieldShape_dtor(char* self)
{
    hknpMinMaxQuadTree_dtor(self + 0xb0);
    hknpSparseCompactMap_unsigned_short_dtor(self + 0x30);
    return hknpShape_dtor(self);
}
}   // namespace ns_hknpHeightFieldShape_dtor

// @f4 0x14005e9e0
namespace ns_hknpMinMaxQuadTree_dtor {
// Allocator interface; only the release slot is used here.
struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Free(void* memory, uint32_t size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Free(memory, size);
}

// Growable array of 32-bit values; the capacity's top bit marks storage that must not be released.
struct ValueArray
{
    uint32_t* data;
    uint32_t size;
    int32_t capacity;
};

// An entry that owns a value array.
struct ArrayEntry
{
    ValueArray values;
    uint64_t reserved;
};

struct EntryArray
{
    ArrayEntry* data;
    uint32_t size;
    int32_t capacity;

    void hknpMinMaxQuadTree_dtor();
};

// Releases every entry's values, then the entry storage itself, leaving the array empty.
void EntryArray::hknpMinMaxQuadTree_dtor()
{
    ArrayEntry* entries = data;
    for (int64_t index = (int32_t)(size - 1); index >= 0; --index)
    {
        ValueArray& values = entries[index].values;
        int32_t valueCapacity = values.capacity;
        values.size = 0;
        if (valueCapacity >= 0)
        {
            ReleaseMemory(values.data, (valueCapacity & 0x3fffffff) * 4);
        }
        values.data = 0;
        values.capacity = (int32_t)0x80000000;
    }
    int32_t entryCapacity = capacity;
    size = 0;
    if (entryCapacity >= 0)
    {
        ReleaseMemory(data, (entryCapacity & 0x3fffffff) * 24);
    }
    data = 0;
    capacity = (int32_t)0x80000000;
}
}   // namespace ns_hknpMinMaxQuadTree_dtor

// @f4 0x14005eac0
namespace ns_hkRefCountedProperties_operator_new_u_int64 {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hkRefCountedProperties_operator_new_u_int64()
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, 0x10);
}
}   // namespace ns_hkRefCountedProperties_operator_new_u_int64

// @f4 0x14005eaf0
namespace ns_hknpCompressedHeightFieldShape_operator_new {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpCompressedHeightFieldShape_operator_new(uint64_t a)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, (uint32_t)a);
}
}   // namespace ns_hknpCompressedHeightFieldShape_operator_new

// @f4 0x14005eb20
namespace ns_hknpPhysicsSystemData_operator_new {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpPhysicsSystemData_operator_new(uint64_t a)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, uint32_t))vt[1])(obj, (uint32_t)a);
}
}   // namespace ns_hknpPhysicsSystemData_operator_new

// @f4 0x14005eb60
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void hknpMinMaxQuadTree_MinMaxLevel_operator_delete(void* object)
{
    if (object == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    unsigned int size = 0x18;
    void* target = object;
    threadData->unknown058->unknown010(target, size);
}
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_operator_delete

// @f4 0x14005eba0
namespace ns_hknpBodyCinfo_operator_delete {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpBodyCinfo_operator_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x60);
}
}   // namespace ns_hknpBodyCinfo_operator_delete

// @f4 0x14005ebe0
namespace ns_hknpConstraintCinfo_operator_delete {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpConstraintCinfo_operator_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x18);
}
}   // namespace ns_hknpConstraintCinfo_operator_delete

// @f4 0x14005ec20
namespace ns_hknpHeightFieldShape_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpHeightFieldShape_operator_delete(uint64_t a2);
};

void Cls::hknpHeightFieldShape_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hknpHeightFieldShape_operator_delete

// @f4 0x14005ec70
namespace ns_hknpMaterial_operator_delete {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpMaterial_operator_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*obj;
    ((void (*)(void*, void*, uint32_t))vt[2])(obj, p, 0x50);
}
}   // namespace ns_hknpMaterial_operator_delete

// @f4 0x14005ecb0
namespace ns_hknpPhysicsSystemData_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpPhysicsSystemData_operator_delete(uint64_t a2);
};

void Cls::hknpPhysicsSystemData_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hknpPhysicsSystemData_operator_delete

// @f4 0x14005ed00
namespace ns_NiPointer_NiCollisionObject_operator_assign {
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
RefCell42a* NiPointer_NiCollisionObject_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_NiCollisionObject_operator_assign

// @f4 0x14005ee40
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_bhkNPCollisionObject_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_bhkNPCollisionObject_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_bhkNPCollisionObject_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x14005eeb0
namespace ns_hkRefPtr_hkReferencedObject_scalar_deleting_dtor_CellHfCollision {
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
struct hkRefPtr_14005eeb0 {
    hkRefPtr_14005eeb0& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_14005eeb0& hkRefPtr_14005eeb0::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hkReferencedObject_scalar_deleting_dtor_CellHfCollision

// @f4 0x14005ef20
namespace ns_CellHfCollision_scalar_deleting_dtor {
extern "C" {
extern const uint8_t CellHfCollision_vftable;
extern const uint8_t NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void CellHfCollision_Kill(void* object);
void BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(void* member);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, uint32_t flags);
}

// src: CellHfCollision and NiRefObject vtables identify the deleting destructor.
void* DestroyCellHfCollision(void* object, uint32_t flags)
{
    *static_cast<const void**>(object) = &CellHfCollision_vftable;
    CellHfCollision_Kill(object);
    BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(static_cast<uint8_t*>(object) + 0x10);
    *static_cast<const void**>(object) = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CellHfCollision_scalar_deleting_dtor

// @f4 0x14005efa0
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

// src: PC_PDB_2019 0x14005efa0
hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * sizeof(uint32_t)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_scalar_deleting_dtor

// @f4 0x1429a2dd0
namespace ns_init_DEG_1_CellHfCollision {
extern float DEG_TO_RAD_CellHfCollision;
extern float DEG_1_CellHfCollision;

void init_DEG_1_CellHfCollision()
{
    DEG_1_CellHfCollision = DEG_TO_RAD_CellHfCollision;
}
}   // namespace ns_init_DEG_1_CellHfCollision

// @f4 0x1429a2df0
namespace ns_init_DEG_90_CellHfCollision {
extern float DEG_1_CellHfCollision;
extern float DEG_90_CellHfCollision;

// Derives one global setting from another at startup.
void init_DEG_90_CellHfCollision()
{
    DEG_90_CellHfCollision = DEG_1_CellHfCollision * 90.0f;
}
}   // namespace ns_init_DEG_90_CellHfCollision

// @f4 0x1429a2e10
namespace ns_init_bhkConvert_fBS2HkScaleSC_CellHfCollision {
extern float fHk2BSScaleSC_CellHfCollision;
extern float fBS2HkScaleSC_CellHfCollision;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CellHfCollision()
{
    fBS2HkScaleSC_CellHfCollision = 1.0f / fHk2BSScaleSC_CellHfCollision;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CellHfCollision

// @f4 0x1429a2e30
namespace ns_init_bhkConvert_vBS2HkScaleSC_CellHfCollision {
extern "C" float fBS2HkScaleSC_CellHfCollision;
extern "C" float vBS2HkScaleSC_CellHfCollision;
extern "C" float vBS2HkScaleSC_m128_f32_1_CellHfCollision;
extern "C" float vBS2HkScaleSC_m128_f32_2_CellHfCollision;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_CellHfCollision()
{
    float v = fBS2HkScaleSC_CellHfCollision;
    vBS2HkScaleSC_CellHfCollision = v;
    vBS2HkScaleSC_m128_f32_1_CellHfCollision = v;
    vBS2HkScaleSC_m128_f32_2_CellHfCollision = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CellHfCollision

// @f4 0x1429a2e60
namespace ns_init_bhkConvert_vHk2BSScaleSC_CellHfCollision {
extern "C" float fHk2BSScaleSC_CellHfCollision;
extern "C" float vHk2BSScaleSC_CellHfCollision;
extern "C" float vHk2BSScaleSC_m128_f32_1_CellHfCollision;
extern "C" float vHk2BSScaleSC_m128_f32_2_CellHfCollision;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_CellHfCollision()
{
    float v = fHk2BSScaleSC_CellHfCollision;
    vHk2BSScaleSC_CellHfCollision = v;
    vHk2BSScaleSC_m128_f32_1_CellHfCollision = v;
    vHk2BSScaleSC_m128_f32_2_CellHfCollision = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CellHfCollision
