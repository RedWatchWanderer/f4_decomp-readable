// Functions of Havok/physics/physics/collide/query/collector/hknpAllHitsCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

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

struct CollisionList
{
    char pad[0x20];
    hknpCollisionResult* results;
    int32_t count;
};

void hknpAllHitsCollector_sortHits(CollisionList* list)
{
    hkAlgorithm::sort<hknpCollisionResult>(list->results, list->count);
}
}   // namespace ns_hknpAllHitsCollector_sortHits

// @f4 0x14151ed80
namespace ns_hknpAllHitsCollector_addHit {
class Object_141516280;

struct Object_14151ed80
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
    Object_14151ed80* data;
    int32_t size;
    uint32_t capacityBits;
};

struct Owner
{
    uint8_t unk00[0x20];
    EntryArray array;
};

extern Object_141516280 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hknpAllHitsCollector_addHit(Owner* owner, const Object_14151ed80* entry)
{
    EntryArray* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    Object_14151ed80* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hknpAllHitsCollector_addHit

// @f4 0x14151ee80
namespace ns_hkAlgorithm_quickSort_hknpCollisionResult_int_hkAlgorithm_less_hknpCollisionResult {
struct hknpCollisionResult;

namespace hkAlgorithm {

template <class T>
class less {
};

template <class T, class Compare>
void quickSortRecursive(T* elements, int first, int last, Compare compare);

}

void hkAlgorithm_quickSort_hknpCollisionResult_int_hkAlgorithm_less_hknpCollisionResult(hknpCollisionResult* elements, int count, hkAlgorithm::less<hknpCollisionResult> compare)
{
    if (count <= 1)
        return;

    hkAlgorithm::quickSortRecursive<hknpCollisionResult, hkAlgorithm::less<hknpCollisionResult> >(elements, 0, count - 1, compare);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpCollisionResult_int_hkAlgorithm_less_hknpCollisionResult
