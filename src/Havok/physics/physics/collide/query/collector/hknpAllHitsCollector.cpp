// Functions of Havok/physics/physics/collide/query/collector/hknpAllHitsCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "hkAabb16.h"

// @f4 0x14151ed50
namespace ns_hknpAllHitsCollector_sortHits {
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
};

void hknpAllHitsCollector_sortHits(hknpAllHitsCollector* list)
{
    hkAlgorithm::sort<hknpCollisionResult>(list->m_hits_m_data, list->m_hits_m_size);
}
}   // namespace ns_hknpAllHitsCollector_sortHits

// @f4 0x14151ed80
namespace ns_hknpAllHitsCollector_addHit {
class Object;

struct hknpCollisionResult
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct EntryArray
{
    hknpCollisionResult* data;
    int32_t size;
    uint32_t capacityBits;
};

struct hknpAllHitsCollector
{
    uint8_t unk00[0x20];
    EntryArray m_hits;
};

extern Object hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hknpAllHitsCollector_addHit(hknpAllHitsCollector* owner, const hknpCollisionResult* entry)
{
    EntryArray* array = &owner->m_hits;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpCollisionResult* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hknpAllHitsCollector_addHit

// @f4 0x14151ee80
namespace ns_hkAlgorithm_quickSort_hknpCollisionResult {
struct hknpCollisionResult;

namespace hkAlgorithm {

template <class T>
class less {
};

template <class T, class Compare>
void quickSortRecursive(T* elements, int first, int last, Compare compare);

}

void hkAlgorithm_quickSort_hknpCollisionResult(hknpCollisionResult* elements, int count, hkAlgorithm::less<hknpCollisionResult> compare)
{
    if (count <= 1)
        return;

    hkAlgorithm::quickSortRecursive<hknpCollisionResult, hkAlgorithm::less<hknpCollisionResult> >(elements, 0, count - 1, compare);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpCollisionResult

// @f4 0x14151f1c0
namespace ns_hkArrayBase_hknpCollisionResult_pushBack {
struct hknpCollisionResult
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct EntryArray
{
    hknpCollisionResult* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hknpCollisionResult_pushBack(EntryArray* array, void* lock, const hknpCollisionResult* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x60);

    hknpCollisionResult* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArrayBase_hknpCollisionResult_pushBack

// @f4 0x14151f250
namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_pushBack {
class Object;

struct hknpCollisionResult
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct EntryArray
{
    hknpCollisionResult* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_hknpCollisionResult_hkContainerHeapAllocator_pushBack(EntryArray* array, const hknpCollisionResult* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpCollisionResult* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_pushBack
