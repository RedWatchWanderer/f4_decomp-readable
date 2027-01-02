// Functions of shared/pathfinding/searches/NavMeshSearchFitSphere in the original source (src: PDB 1.10.155).
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NISQRT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "enums/CREATE_ASTARNODE_RESULT.h"
#include "AStarSearch.inl"

// @f4 0x140787050  bspathfinding/astarsearch.h:404
template bool AStarSearch<BSFastNavmeshTriLocation, void*, 3>::Search<BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>&, BSTArray<void*, BSTArrayHeapAllocator>&, bool);

// @f4 0x1407871d0  bspathfinding/astarqueue.h:77
template AStarQueue<BSFastNavmeshTriLocation, void*>::AStarQueue();

// @f4 0x140787cd0  bspathfinding/astarqueue.h:101
template void AStarQueue<BSFastNavmeshTriLocation, void*>::AddNode(AStarNode<BSFastNavmeshTriLocation, void*>*);

// @f4 0x140787f10  bspathfinding/astarsearch.h:312
template AStarNode<BSFastNavmeshTriLocation, void*>* AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AddStartNode(unsigned __int64, const BSFastNavmeshTriLocation&, float);

// @f4 0x1407880d0  bspathfinding/astarnodeheap.h:110
template AStarNode<BSFastNavmeshTriLocation, void*>* AStarNodeHeap<BSFastNavmeshTriLocation, void*, 512>::AllocateNode(const BSFastNavmeshTriLocation&);

// @f4 0x140788140  bspathfinding/astarnodeheap.h:93
template AStarNode<BSFastNavmeshTriLocation, void*>* AStarNodeHeap<BSFastNavmeshTriLocation, void*, 512>::AllocateNode();

// @f4 0x140788180  bspathfinding/astarsearch.h:489
template AStarNode<BSFastNavmeshTriLocation, void*>* AStarSearch<BSFastNavmeshTriLocation, void*, 3>::BuildNodePath();

// @f4 0x1407881e0  bspathfinding/astarsearch.h:502
template void AStarSearch<BSFastNavmeshTriLocation, void*, 3>::BuildPathStart();

// @f4 0x140788420  bspathfinding/astarsearch.h:237
template bool AStarSearch<BSFastNavmeshTriLocation, void*, 3>::CheckSearchTimer() const;

// @f4 0x1407889e0  bspathfinding/astarsearch.h:719
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, void*, 3>::GetOrCreateAStarNode(unsigned __int64, float, AStarNode<BSFastNavmeshTriLocation, void*>*&);

// @f4 0x140788a10  bspathfinding/astarsearch.h:733
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, void*, 3>::GetOrCreateAStarNode(unsigned __int64, float, const BSFastNavmeshTriLocation&, AStarNode<BSFastNavmeshTriLocation, void*>*&);
