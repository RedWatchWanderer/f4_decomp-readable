// Functions of shared/pathfinding/searches/NavMeshSearchClosePoint in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/AStarNode.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray_inst.h"
#include "BSTArray.inl"
#include "BSTArrayAllocatorFunctor.inl"

// @f4 0x140782c50  bscore/BSTArray.inl:43
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;
template BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*, BSTSmallArrayHeapAllocator<24>>::BSTArray();

// @f4 0x140783b10  bscore/BSTArray.inl:584
template unsigned int BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*, BSTSmallArrayHeapAllocator<24>>::Add(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* const&);

// @f4 0x1407840d0  bscore/BSTArray.inl:731
template unsigned int BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();

// @f4 0x140784220  bscore/BSTArray.h:838
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::Allocate(unsigned int, unsigned int) const;

// @f4 0x140784890  bscore/BSTArray.inl:1188
template void BSTArray<AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*, BSTSmallArrayHeapAllocator<24>>::Clear(bool);

// @f4 0x140784c40  bscore/BSTArray.h:847
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::Deallocate() const;

// @f4 0x140784c50  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<256>::Deallocate();

// @f4 0x140784c60  bscore/BSTSmallArray.inl:59
template void BSTSmallArrayHeapAllocator<64>::Deallocate();
