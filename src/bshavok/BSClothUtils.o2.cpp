// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "types/ScrapHeap.h"
#include "BSTArray.inl"

// @f4 0x141db2c60  bscore/BSTArray.inl:602
class BSDynamicTriShape;
template unsigned int BSTArray<BSDynamicTriShape*, BSScrapArrayAllocator>::Add(BSDynamicTriShape*&&);

// @f4 0x141db2cc0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSClothUtils {
namespace BSClothUtils
{
class BSTransformSet
{
public:
    struct DeformationBone
    {
        hkQsTransformf PreviousStepTransform;
        unsigned int uiBoneIndex;
        DeformationBone(DeformationBone&& other) : PreviousStepTransform(other.PreviousStepTransform), uiBoneIndex(other.uiBoneIndex) {}
    };
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amValue);
};
// src: PC_PDB_2019 0x141db2cc0
template<>
unsigned int BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::Add(BSClothUtils::BSTransformSet::DeformationBone&& amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, capacity, sizeof(BSClothUtils::BSTransformSet::DeformationBone));
    new (static_cast<BSClothUtils::BSTransformSet::DeformationBone*>(data) + index)
        BSClothUtils::BSTransformSet::DeformationBone(static_cast<BSClothUtils::BSTransformSet::DeformationBone&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_BSClothUtils

// @f4 0x141db2d30  bscore/BSTArray.inl:731
class BSDynamicTriShape;
template unsigned int BSTArray<BSDynamicTriShape*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x141db2d70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSClothUtils {
struct DeformationBone {
    uint64_t f[8];   // size 0x40
};
}   // namespace ns_BSTArray_AddUninitialized_BSClothUtils
template unsigned int BSTArray<ns_BSTArray_AddUninitialized_BSClothUtils::DeformationBone, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x141db2db0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_AddUninitialized {
struct NiPoint3A {
    uint64_t f[2];   // size 0x10
};
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_AddUninitialized
template unsigned int BSTArray<ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_AddUninitialized::NiPoint3A, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x141db2ee0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSClothUtils {
struct DeformationBone {
    uint64_t f[8];   // size 0x40
};
}   // namespace ns_BSTArray_InitialReserve_BSClothUtils
template bool BSTArray<ns_BSTArray_InitialReserve_BSClothUtils::DeformationBone, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
