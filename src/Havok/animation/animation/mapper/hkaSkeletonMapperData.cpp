// Functions of Havok/animation/animation/mapper/hkaSkeletonMapperData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include "shared/ValueBuffer.h"
#include "havok_base.h"

// @f4 0x141988850  Havok/animation/animation/mapper/hkaSkeletonMapperData.cpp:14
namespace ns_hkaSkeletonMapperData_ctor {
// src: PC_PDB_2019 0x141988850
extern const __m128 g_vectorfConstants_32_m128_f32_0, g_vectorfConstants_3_m128_f32_0;
template<class T> struct hkRefPtr { T* ptr; hkRefPtr() : ptr(0) {} };
template<class T> struct hkArray { T* data; int size,capacity; hkArray() : data(0),size(0),capacity(0x80000000) {} };
class hkaSkeleton;
class hkaSkeletonMapperData {
public:
    struct PartitionMappingRange;
    struct SimpleMapping;
    struct ChainMapping;
    hkRefPtr<const hkaSkeleton> m_skeletonA,m_skeletonB;
    hkArray<short> m_partitionMap;
    hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges,m_chainMappingPartitionRanges;
    hkArray<SimpleMapping> m_simpleMappings;
    hkArray<ChainMapping> m_chainMappings;
    hkArray<short> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    bool m_keepUnmappedLocal;
    int m_mappingType;
    hkaSkeletonMapperData();
};
hkaSkeletonMapperData::hkaSkeletonMapperData() : m_keepUnmappedLocal(true) {
    m_extractedMotionMapping.setIdentity();
}
}   // namespace ns_hkaSkeletonMapperData_ctor

// @f4 0x1419888f0  Havok/animation/animation/mapper/hkaSkeletonMapperData.cpp:28
// src: PC_PDB_2019 0x1419888f0  hkaSkeletonMapperData::hkaSkeletonMapperData(hkFinishLoadedObjectFlag f)
struct hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag
{
    hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag();
};

hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag::hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141988c50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaSkeletonMapperData_ChainMapping_hkContainerHeapAllocator_dtor {
// addr: 0x1400603a0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray_hkaSkeletonMapperData_ChainMapping {
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};


void hkArray_hkaSkeletonMapperData_ChainMapping_hkContainerHeapAllocator_dtor(hkArray_hkaSkeletonMapperData_ChainMapping* buffer)
{
    int32_t count = buffer->m_capacityAndFlags;
    buffer->m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_data, bytes);
    }
    buffer->m_data = 0;
    buffer->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkaSkeletonMapperData_ChainMapping_hkContainerHeapAllocator_dtor

// @f4 0x141988cb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_PartitionMappingRange {
// src: PC_PDB_2019 0x140060630 (twin 0x141988cb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_PartitionMappingRange

// @f4 0x141988d10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_SimpleMapping {
// src: PC_PDB_2019 0x140060630 (twin 0x141988d10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_SimpleMapping

// @f4 0x141988da0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_clearAndDeallocate {
class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        void* unk48;
        void* unk50;
        void* unk58;
        void* unk60;
        void* unk68;
    };
};
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_clearAndDeallocate
template void hkArrayBase<ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_clearAndDeallocate::hkaSkeletonMapperData::ChainMapping>::_clearAndDeallocate(hkMemoryAllocator&);

// @f4 0x141988e00  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkaSkeletonMapperData {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void bufFree(void* block, uint32_t bytes);
};

void hkArrayBase_clearAndDeallocate_hkaSkeletonMapperData(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkaSkeletonMapperData

// @f4 0x141988e60  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_clearAndDeallocate {
struct SimpleMapping {
    uint64_t f[8];
};
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_clearAndDeallocate
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141988e60)
template void hkArrayBase<ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_clearAndDeallocate::SimpleMapping>::_clearAndDeallocate(hkMemoryAllocator&);

// @f4 0x141988ef0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ChainMapping {
// addr: 0x1400603a0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray_hkaSkeletonMapperData_ChainMapping {
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};


void hkArray_clearAndDeallocate_hkaSkeletonMapperData(hkArray_hkaSkeletonMapperData_ChainMapping* buffer)
{
    int32_t count = buffer->m_capacityAndFlags;
    buffer->m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_data, bytes);
    }
    buffer->m_data = 0;
    buffer->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_ChainMapping

// @f4 0x141988f50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_PartitionMappingRange {
struct PartitionMappingRange {
    uint64_t f;
};
}   // namespace ns_hkArray_clearAndDeallocate_PartitionMappingRange
// src: PC_PDB_2019 0x140060630 (twin 0x141988f50)
template void hkArray<ns_hkArray_clearAndDeallocate_PartitionMappingRange::PartitionMappingRange, hkContainerHeapAllocator>::clearAndDeallocate();

// @f4 0x141988fb0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_SimpleMapping {
struct SimpleMapping {
    uint64_t f[8];
};
}   // namespace ns_hkArray_clearAndDeallocate_SimpleMapping
// src: PC_PDB_2019 0x140060630 (twin 0x141988fb0)
template void hkArray<ns_hkArray_clearAndDeallocate_SimpleMapping::SimpleMapping, hkContainerHeapAllocator>::clearAndDeallocate();
