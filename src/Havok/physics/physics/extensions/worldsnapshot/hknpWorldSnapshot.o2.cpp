// Functions of Havok/physics/physics/extensions/worldsnapshot/hknpWorldSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dd9260
namespace ns_hkArray_clearAndDeallocate_hknpWorldSnapshot {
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
struct Item141dd9260 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item141dd9260* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hknpWorldSnapshot();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hknpWorldSnapshot()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141dd9260)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpWorldSnapshot

// @f4 0x141dd92e0
namespace ns_hkArray_pushBack_ObjectConverter_ReplacedGeometry {
extern "C" {
    extern void hkArrayUtil_reserveMore(void* allocator, void* array, unsigned int itemSize);
    extern unsigned char hkContainerHeapAllocator_s_alloc;
}

struct Entry {
    uint64_t first;
    uint64_t second;
};

// src: reasoned name — BSTArray-style append with the packed capacity mask.
class EntryArray {
public:
    void push_back(const Entry* entry);

private:
    Entry* entries;     // +0x00
    int size;           // +0x08
    uint32_t capacity;  // +0x0c
};

void EntryArray::push_back(const Entry* entry) {
    if (size == (capacity & 0x3fffffffu)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Entry));
    }
    Entry* dst = entries + size;
    dst->first = entry->first;
    dst->second = entry->second;
    ++size;
}
}   // namespace ns_hkArray_pushBack_ObjectConverter_ReplacedGeometry

// @f4 0x141dd9340
namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_pushBack {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hknpBody
{
    unsigned char data[0x90];
};

struct hkContainerHeapAllocator;

void hkArrayUtil_reserveMore(void*, void*, int);

template <class T, class Allocator>
class hkArray
{
public:
    void pushBack(const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dd9340
template <>
void hkArray<hknpBody, hkContainerHeapAllocator>::pushBack(const hknpBody& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBody));
    }
    hknpBody* dst = m_data + m_size;
    const unsigned char* src = (const unsigned char*)&e;
    unsigned char* out = (unsigned char*)dst;
    for (int i = 9; i > 0; --i)
    {
        __m128 value = _mm_load_ps((const float*)src);
        _mm_store_ps((float*)(out + (src - (const unsigned char*)&e)), value);
        src += 0x10;
    }
    ++m_size;
}
}   // namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_pushBack

// @f4 0x141dd9420
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_reserve

// @f4 0x141dd9480
namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_setSize {
struct IntegerArray
{
    int32_t* values;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_hknpMotionId_hkContainerHeapAllocator_setSize(int32_t newSize);
};

struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ReserveResult
{
    int32_t status;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, IntegerArray* array,
                   int32_t capacity, int32_t elementSize);

void IntegerArray::hkArray_hknpMotionId_hkContainerHeapAllocator_setSize(int32_t newSize)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        ReserveResult result;
        const int32_t doubled = capacity * 2;
        const int32_t newCapacity = newSize < doubled ? doubled : newSize;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(*values));
    }
    size = newSize;
}
}   // namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_setSize
