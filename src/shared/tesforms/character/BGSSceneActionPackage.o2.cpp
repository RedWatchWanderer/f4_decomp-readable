// Functions of shared/tesforms/character/BGSSceneActionPackage in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSTArray.inl"

// @f4 0x14059c950  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_TESPackage_BSTArrayHeapAllocator {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_TESPackage_BSTArrayHeapAllocator(PointerArray* arArray, uint32_t auiNumToAdd)
{
    uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(arArray);
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, sizeof(void*));
    }
}
}   // namespace ns_AllocateSufficient_TESPackage_BSTArrayHeapAllocator

// @f4 0x14059caa0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
class TESPackage;
template unsigned int BSTArray<TESPackage*, BSTArrayHeapAllocator>::Add(TESPackage* const&);

// @f4 0x14059cb50  bscore/BSTArray.inl:451
class TESPackage;
template bool BSTArray<TESPackage*, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
