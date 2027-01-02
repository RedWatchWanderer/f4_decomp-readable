// Functions of Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <emmintrin.h>
#include "shared/HashSlot.h"
#include "shared/TwoPointers.h"
#include "shared/ValueBuffer.h"

// @f4 0x141e19e00  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:37
TwoPointers* hkaNpRagdollPenetrationDetector_Setup_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x141e19e20  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:44
// Initialises the record: the 32-bit header to 0x10000 and the two vectors at +0x10 and +0x20 to zero; returns it.
char* hkaNpRagdollPenetrationDetector_BonePenetration_ctor(char* record)
{
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<uint32_t*>(record) = 0x10000;
    *reinterpret_cast<__m128*>(record + 0x10) = zero;
    *reinterpret_cast<__m128*>(record + 0x20) = zero;
    return record;
}

// @f4 0x141e19e40  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:61
// Does nothing (an empty override or callback).
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor()
{
}

// @f4 0x141e1a200  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:50
struct hkaNpRagdollPenetrationDetector
{
    char unk00[0x28];
    int* m_boneStates_m_data;
    int m_boneStates_m_size;
    uint32_t m_boneStates_m_capacityAndFlags;
    uint8_t m_ragdollIsOut;
};

void hkaNpRagdollPenetrationDetector_resetBoneStates(hkaNpRagdollPenetrationDetector* owner)
{
    int index = 0;
    if (owner->m_boneStates_m_size > 0) {
        do {
            owner->m_boneStates_m_data[index] = 1;
            ++index;
        } while (index < owner->m_boneStates_m_size);
    }
    owner->m_ragdollIsOut = 0;
}

// @f4 0x141e1a240  Havok/common/base/container/array/hkArrayUtil.inl:33
struct Rotation {
    __m128 column0;
    __m128 column1;
    __m128 column2;
};

// Copies the rotation into `count` consecutive slots (placement copies; null slots are skipped).
void hkArrayUtil_constructWithCopy_BonePenetration(Rotation* slot, int count, const Rotation* tcopy)
{
    int64_t left = count;
    if (count > 0) {
        do {
            if (slot) {
                *slot = *tcopy;
            }
            ++slot;
        } while (--left);
    }
}

// @f4 0x141e1a270  Havok/common/base/container/array/hkArrayUtil.inl:33
// Copies one source value into a run of destination slots.  src: reasoned name
void hkArrayUtil_constructWithCopy_BonePenetrationStatus(uint32_t* puiDst, int32_t iCount, const uint32_t* tcopy)
{
    int64_t iLeft = iCount;
    if (iLeft > 0)
    {
        do
        {
            if (puiDst != NULL)
                *puiDst = *tcopy;
            ++puiDst;
        } while (--iLeft != 0);
    }
}

// @f4 0x141e1a290  Havok/common/base/container/array/hkArrayUtil.inl:66
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector()
{
}

// @f4 0x141e1a2a0  Havok/common/base/types/hkBaseTypes.h:57
void* hkAddByteOffsetConst_hkaNpRagdollPenetrationDetector_BonePenetration(void* base, long long offset)
{
    return (char*)base + offset;
}

// @f4 0x141e1a2b0  Havok/common/base/types/hkBaseTypes.h:57
void* hkAddByteOffsetConst_hkaNpRagdollPenetrationDetector_BonePenetrationStatus(void* base, long long offset)
{
    return (char*)base + offset;
}

// @f4 0x141e1a2c0  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_ctor_hkaNpRagdollPenetrationDetector {
struct hkArray_hkaNpRagdollPenetrationDetector_BonePenetrationStatus
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern "C" hkArray_hkaNpRagdollPenetrationDetector_BonePenetrationStatus* hkArray_ctor_hkaNpRagdollPenetrationDetector(hkArray_hkaNpRagdollPenetrationDetector_BonePenetrationStatus* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->m_size = 0;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArray_ctor_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a2e0  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor {
struct hkArrayBase
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern "C" hkArrayBase* hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor(hkArrayBase* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->m_size = 0;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor

// @f4 0x141e1a300  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_BonePenetrationStatus {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hkaNpRagdollPenetrationDetector(ValueBuffer* buffer)
{
    int32_t count = buffer->m_capacityAndFlags;
    buffer->m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_data, bytes);
    }
    buffer->m_data = 0;
    buffer->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_BonePenetrationStatus

// @f4 0x141e1a370
namespace ns_hkaNpRagdollPenetrationDetector_dtor {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkaNpRagdollPenetrationDetector {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_setup_m_ragdollSkeleton;
    uint64_t m_setup_m_raycastInterface;
    uint64_t unk20;
    void* m_boneStates_m_data;
    uint32_t m_boneStates_m_size;
    int32_t m_boneStates_m_capacityAndFlags;
};

void hkaNpRagdollPenetrationDetector_dtor(hkaNpRagdollPenetrationDetector* object)
{
    int32_t count = object->m_boneStates_m_capacityAndFlags;
    object->m_boneStates_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(object->m_boneStates_m_data, bytes);
    }
    object->vtable = hkBaseObject_vftable;
    object->m_boneStates_m_data = 0;
    object->m_boneStates_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_dtor

// @f4 0x141e1a3d0  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.h:40
namespace ns_hkaNpRagdollPenetrationDetector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaNpRagdollPenetrationDetector_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_operator_delete

// @f4 0x141e1a430
namespace ns_hkaNpRagdollPenetrationDetector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot


class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class LocalHkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};




class __declspec(novtable) hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    virtual ~hkaNpRagdollPenetrationDetector() throw() {}
    void* hkaNpRagdollPenetrationDetector_scalar_deleting_dtor(uint32_t flags);

    char m_setup[0x10];             // 0x10
    int m_numBones;                 // 0x20
    hkArray<int> m_boneStates;      // 0x28
    bool m_ragdollIsOut;            // 0x38
};

// src: PC_PDB_2019 0x141e1a430
void* hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector_scalar_deleting_dtor(uint32_t flags)
{
    this->hkaNpRagdollPenetrationDetector::~hkaNpRagdollPenetrationDetector();
    if (flags & 1)
        operator delete(this, sizeof(hkaNpRagdollPenetrationDetector));
    return this;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_scalar_deleting_dtor

// @f4 0x141e1a4d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_BonePenetrationStatus {
struct BonePenetrationStatus {
    uint32_t f;
};
}   // namespace ns_hkArrayBase_clearAndDeallocate_BonePenetrationStatus
template void hkArrayBase<ns_hkArrayBase_clearAndDeallocate_BonePenetrationStatus::BonePenetrationStatus>::_clearAndDeallocate(hkMemoryAllocator&);

// @f4 0x141e1a530  Havok/common/base/container/array/hkarray.inl:274
struct Object
{
    __m128 unk00;
    __m128 m_penetrationPoint;
    __m128 m_penetrationNormal;
};

struct EntryArray
{
    Object* data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_pushBack(EntryArray* array, void* alloc, const Object* entry)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x30);

    Object* slot = array->data + array->m_size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->m_penetrationPoint = entry->m_penetrationPoint;
        slot->m_penetrationNormal = entry->m_penetrationNormal;
    }

    array->m_size++;
}

// @f4 0x141e1a5a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkaNpRagdollPenetrationDetector {
struct hkArrayBase
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, hkArrayBase* table, int capacity, int mode);

HashSlot* hkArrayBase_reserve_hkaNpRagdollPenetrationDetector(hkArrayBase* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a5f0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_setSize_hkaNpRagdollPenetrationDetector {
class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        HK_NOP = 0
    };
};
}   // namespace ns_hkArrayBase_setSize_hkaNpRagdollPenetrationDetector
template void hkArrayBase<ns_hkArrayBase_setSize_hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_setSize(hkMemoryAllocator&, int, const ns_hkArrayBase_setSize_hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector::BonePenetrationStatus&);

// @f4 0x141e1a690  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BonePenetrationStatus {
// src: PC_PDB_2019 0x140060630 (twin 0x141e1a690)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_BonePenetrationStatus

// @f4 0x141e1a710  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkaNpRagdollPenetrationDetector {
class hkVector4f {
public:
    __m128 m_quad;
};
class hkaNpRagdollPenetrationDetector {
public:
    struct BonePenetration {
        int16_t m_boneBeginIndex;
        int16_t m_boneEndIndex;
        hkVector4f m_penetrationPoint;    // 10
        hkVector4f m_penetrationNormal;   // 20
    };
};
typedef hkaNpRagdollPenetrationDetector::BonePenetration BonePenetration;
}   // namespace ns_hkArray_pushBack_hkaNpRagdollPenetrationDetector
template void hkArray<ns_hkArray_pushBack_hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::pushBack(const ns_hkArray_pushBack_hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector::BonePenetration&);

// @f4 0x141e1a780  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_hkaNpRagdollPenetrationDetector {
class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        HK_NOP
    };
};
}   // namespace ns_hkArray_setSize_hkaNpRagdollPenetrationDetector
template void hkArray<ns_hkArray_setSize_hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::setSize(int, const ns_hkArray_setSize_hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector::BonePenetrationStatus&);
