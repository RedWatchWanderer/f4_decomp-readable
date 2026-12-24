// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <vector>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "NiExtraData.h"
#include <stdexcept>

// @f4 0x140691190
namespace ns_AllocateSufficient_BGSHeadPart_BSScrapArrayAllocator {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BGSHeadPartPtrArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, sizeof(BGSHeadPart*));
    }
}
}   // namespace ns_AllocateSufficient_BGSHeadPart_BSScrapArrayAllocator

// @f4 0x140692f00
namespace ns_BSFaceGenUtils_CopyOutHeadParts_ctor {
// The scrap allocator the array uses; only the type name matters here.
class BSScrapArrayAllocator {
};

// A dynamic array with the scrap allocator: data at 0, capacity at 0x10 and
// the shared size bookkeeping at 0x18.
struct ScrapArray {
    void* data;         // 0x00
    uint64_t data08;    // 0x08
    uint32_t capacity;  // 0x10
    uint32_t data14;    // 0x14
    BSTArrayBase base;  // 0x18
};

// The holder whose first field remembers the array.
struct Holder {
    void* field00;  // 0x00
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t needed, uint32_t itemSize);

Holder* BSFaceGenUtils_CopyOutHeadParts_ctor(Holder* self, ScrapArray* array, uint32_t extra)
{
    self->field00 = array;

    uint32_t needed = array->base.size + extra;
    if (needed > array->capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)array);
        BSTArrayBase_SetAllocSize(&array->base, &functor, array->capacity, needed, 8);
    }
    return self;
}
}   // namespace ns_BSFaceGenUtils_CopyOutHeadParts_ctor

// @f4 0x140693640
namespace ns_BSFaceGenUtils_CopyOutHeadParts_operator_call {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A scrap array of pointers.
struct PointerScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t Push(void* a_item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
        if (index != 0xFFFFFFFF)
            new (&static_cast<void**>(data)[index]) void*(a_item);
        return index;
    }
};

// Something that collects pointers into a scrap array it does not own.
struct PointerCollector {
    PointerScrapArray* m_array;

    uint32_t BSFaceGenUtils_CopyOutHeadParts_operator_call(void* a_item);
};

// Appends a_item to the collector's array (nothing is stored when the array could not grow); always returns 1, so
// the caller goes on to the next item.
uint32_t PointerCollector::BSFaceGenUtils_CopyOutHeadParts_operator_call(void* a_item)
{
    m_array->Push(a_item);
    return 1;
}
}   // namespace ns_BSFaceGenUtils_CopyOutHeadParts_operator_call

// @f4 0x140694300
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSHeadPart_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSHeadPart_BSScrapArrayAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_SetAllocSize
