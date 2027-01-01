// Functions of Havok/physics/physics/collide/query/collector/hknpAllHitsCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "hkAabb16.h"

// @f4 0x14151ed50  Havok/physics/physics/collide/query/collector/hknpAllHitsCollector.cpp:23
struct hknpCollisionResult;

namespace hkAlgorithm
{
    template <class T>
    class less { };

    template <class T, class Compare>
    extern void quickSortRecursive(T* data, int first, int last, Compare compare);

    template <class T>
    inline void sort(T* data, int count, less<T> cmp = less<T>())
    {
        if (count > 1)
            quickSortRecursive<T, less<T> >(data, 0, count - 1, cmp);
    }
}

struct hknpAllHitsCollector
{
    char pad[0x20];
    hknpCollisionResult* m_hits_m_data;
    int32_t m_hits_m_size;
    void sortHits();
};

void hknpAllHitsCollector::sortHits()
{
    hkAlgorithm::sort<hknpCollisionResult>(m_hits_m_data, m_hits_m_size);
}

// @f4 0x14151ed80  Havok/physics/physics/collide/query/collector/hknpAllHitsCollector.cpp:17
namespace ns_hknpAllHitsCollector_addHit {
class Object;

struct hknpCollisionResult
{
    __m128 m_position;
    __m128 m_normal;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct hkInplaceArray_hknpCollisionResult_10
{
    hknpCollisionResult* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

struct hknpAllHitsCollector
{
    uint8_t unk00[0x20];
    hkInplaceArray_hknpCollisionResult_10 m_hits;
};

extern Object hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hknpAllHitsCollector_addHit(hknpAllHitsCollector* owner, const hknpCollisionResult& hit)
{
    hkInplaceArray_hknpCollisionResult_10* array = &owner->m_hits;

    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpCollisionResult* slot = array->m_data + array->m_size;
    if (slot != 0)
        *slot = hit;

    array->m_size++;
}
}   // namespace ns_hknpAllHitsCollector_addHit

// @f4 0x14151ee80  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hknpCollisionResult {
struct hknpCollisionResult;

namespace hkAlgorithm {

template <class T>
class less {
};

template <class T, class Compare>
void quickSortRecursive(T* elements, int first, int last, Compare compare);

}

void hkAlgorithm_quickSort_hknpCollisionResult(hknpCollisionResult* pArr, int iSize, hkAlgorithm::less<hknpCollisionResult> cmpLess)
{
    if (iSize <= 1)
        return;

    hkAlgorithm::quickSortRecursive<hknpCollisionResult, hkAlgorithm::less<hknpCollisionResult> >(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpCollisionResult

// @f4 0x14151f1c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpCollisionResult_pushBack {
struct hknpCollisionResult
{
    __m128 m_position;
    __m128 m_normal;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct hkArrayBase_hknpCollisionResult
{
    hknpCollisionResult* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hknpCollisionResult_pushBack(hkArrayBase_hknpCollisionResult* array, void* alloc, const hknpCollisionResult* t)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x60);

    hknpCollisionResult* slot = array->m_data + array->m_size;
    if (slot != 0)
        *slot = *t;

    array->m_size++;
}
}   // namespace ns_hkArrayBase_hknpCollisionResult_pushBack

// @f4 0x14151f250  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_pushBack {
class Object;

struct hknpCollisionResult
{
    __m128 m_position;
    __m128 m_normal;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct hkArray_hknpCollisionResult
{
    hknpCollisionResult* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern Object hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_hknpCollisionResult_hkContainerHeapAllocator_pushBack(hkArray_hknpCollisionResult* array, const hknpCollisionResult* e)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpCollisionResult* slot = array->m_data + array->m_size;
    if (slot != 0)
        *slot = *e;

    array->m_size++;
}
}   // namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_pushBack
