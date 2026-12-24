// Functions of shared/havok/LoadedAreaBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "hknpCollisionTypes.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140639d60
namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_ctor {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_ctor
