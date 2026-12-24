// Functions of Havok/animation/animation/mapper/hkaSkeletonMapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141878000
namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_copyFromArray {
typedef int16_t hkInt16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

protected:
    // Assigns a's elements (plain-data version): reallocates exactly when the capacity is too small, then copies.
    // src: PC_PDB_2019 0x141878000
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
    {
        if (getCapacity() < a.getSize())
        {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
                alloc.bufFree(m_data, getCapacity() * int(sizeof(T)));
            int n = a.getSize();
            m_data = alloc._bufAlloc<T>(n);
            m_capacityAndFlags = n;
        }
        m_size = a.getSize();
        copy(m_data, a.m_data, m_size);
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template hkArrayBase<hkaSkeletonMapperData::ChainMapping>& hkArrayBase<hkaSkeletonMapperData::ChainMapping>::copyFromArray(
    hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperData::ChainMapping>& a, hkTrait::TraitBool<true>);
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_copyFromArray

// @f4 0x141878130
namespace ns_hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_copyFromArray {
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copyFromArray
// src: PDB 1.10.155

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* memory, int numBytes) = 0;
    virtual void* blockRealloc(void* memory, int numBytes) = 0;
    virtual void* bufAlloc(int& numBytes) = 0;
    virtual void bufFree(void* memory, int numBytes) = 0;
};

struct hkaSkeletonMapperData
{
    struct PartitionMappingRange
    {
        int partitionIndex;
        int rangeIndex;
    };
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        ELEMENT_SIZE = sizeof(T)
    };

    hkArrayBase& copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < array.m_size)
    {
        if (m_capacityAndFlags >= 0)
        {
            allocator->bufFree(m_data, capacity * ELEMENT_SIZE);
        }

        int numBytes = array.m_size * ELEMENT_SIZE;
        m_data = static_cast<T*>(allocator->bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / ELEMENT_SIZE;
    }

    int count = array.m_size;
    m_size = count;
    T* dst = m_data;
    const T* src = array.m_data;
    for (int i = 0; i < count; ++i)
    {
        dst[i] = src[i];
    }
    return *this;
}

template class hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>;
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_copyFromArray

// @f4 0x1418781f0
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_copyFromArray {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;
    __forceinline hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class __declspec(align(16)) hkQsTransformf {
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
    __forceinline hkQsTransformf& operator=(const hkQsTransformf& o) {
        m_translation = o.m_translation;
        m_rotation = o.m_rotation;
        m_scale = o.m_scale;
        return *this;
    }
};

struct hkaSkeletonMapperData {
    struct __declspec(align(16)) SimpleMapping {
        int16_t m_boneA;
        int16_t m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
        m_data = static_cast<hkaSkeletonMapperData::SimpleMapping*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
    }
    int n = a.m_size;
    m_size = n;
    hkaSkeletonMapperData::SimpleMapping* dst = m_data;
    const hkaSkeletonMapperData::SimpleMapping* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_copyFromArray

// @f4 0x141878330
namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_pushBack {
struct Object
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor_hkStringPtr(void*,void*);

void hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_pushBack(EntryArray* array, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    Object* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor_hkStringPtr((void*)slot, (void*)entry);
        slot->unk08 = entry->unk08;
        slot->unk0a = entry->unk0a;
    }

    ++array->size;
}
}   // namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_pushBack

// @f4 0x1418783b0
namespace ns_hkArray_short_hkContainerHeapAllocator_setSize_int_short {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418783b0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<short, hkContainerHeapAllocator>::setSize(int n, short const& fill);
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_setSize_int_short
