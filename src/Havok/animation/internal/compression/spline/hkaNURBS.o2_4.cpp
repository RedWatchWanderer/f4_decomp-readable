// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x141fc3090
namespace ns_hkaNURBS_BasisFuns {
struct KnotArray {
    const float* data;
};

// hkaNURBS::BasisFuns  // src: PC_PDB_2019 0x141fc3090
void hkaNURBS_BasisFuns(int span, float parameter, int degree,
                   const KnotArray& knots, float* basis)
{
    float right[4];
    float left[4];

    basis[0] = 1.0f;
    for (int order = 1; order <= degree; ++order) {
        left[order] = parameter - knots.data[span - order + 1];
        right[order] = knots.data[span + order] - parameter;
        float saved = 0.0f;
        for (int j = 0; j < order; ++j) {
            const float temp = basis[j] / (right[j + 1] + left[order - j]);
            basis[j] = saved + right[j + 1] * temp;
            saved = left[order - j] * temp;
        }
        basis[order] = saved;
    }
}
}   // namespace ns_hkaNURBS_BasisFuns

// @f4 0x141fc83a0
namespace ns_hkaMatrix_float_Width {
struct Object
{
    uint8_t unk00[0x14];
    uint32_t value; // 0x14
};

// Returns the 32-bit field at offset 0x14.
uint32_t hkaMatrix_float_Width(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkaMatrix_float_Width

// @f4 0x141fc83b0
namespace ns_hkArrayBase_hkaNURBS_Point_clearAndDeallocate {
struct BlockAllocator
{
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void Free(void* block, uint32_t bytes);
    virtual void* Resize(void* block, uint32_t oldBytes, uint32_t newBytes);
    virtual void FreeBuffer(void* block, uint32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    uint32_t length;
    int32_t capacityAndFlags;

    void hkArrayBase_hkaNURBS_Point_clearAndDeallocate(BlockAllocator* allocator);
};

void ArrayStorage::hkArrayBase_hkaNURBS_Point_clearAndDeallocate(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    length = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(entries, (static_cast<uint32_t>(capacity) & 0x3fffffffu) * 16);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArrayBase_hkaNURBS_Point_clearAndDeallocate

// @f4 0x141fc8410
namespace ns_hkArrayBase_hkaNURBS_Point_reserve {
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
}   // namespace ns_hkArrayBase_hkaNURBS_Point_reserve

// @f4 0x141fc8480
namespace ns_hkArrayBase_hkaNURBS_Point_setSize {
// src: Havok (hkArrayBase<T>::_setSize for a 16-byte element with a constructor): reserves max(n, twice the
// capacity) through hkArrayUtil::_reserve when needed, constructs the new elements (each set to (0, 0, 0, 0) by
// hkaNURBS_Point_ctor) and sets the size to n.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    Element() { hkaNURBS_Point_ctor(0.0f, 0.0f, 0.0f, 0.0f); }
    void hkaNURBS_Point_ctor(float x, float y, float z, float w) throw();

    float values[4];
};

// src: Havok (hkArrayUtil::construct)
template <class T>
inline void Construct(T* p, int n)
{
    for (int i = 0; i < n; ++i)
        ::new ((void*)(p + i)) T();
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141fc8480
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141fc8480<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size);
    m_size = n;
}

template class hkArrayBase141fc8480<Element>;
}   // namespace ns_hkArrayBase_hkaNURBS_Point_setSize

// @f4 0x141fc8540
namespace ns_hkArray_hkaNURBS_Point_hkContainerHeapAllocator_clearAndDeallocate {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141fc8540 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item141fc8540* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_hkaNURBS_Point_hkContainerHeapAllocator_clearAndDeallocate();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_hkaNURBS_Point_hkContainerHeapAllocator_clearAndDeallocate()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141fc8540)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_hkaNURBS_Point_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141fc86d0
namespace ns_hkArray_float_hkContainerHeapAllocator_swap {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_float_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_swap

// @f4 0x141fc8700
namespace ns_hkArray_hkaNURBS_Point_hkContainerHeapAllocator_swap {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_hkaNURBS_Point_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace ns_hkArray_hkaNURBS_Point_hkContainerHeapAllocator_swap
