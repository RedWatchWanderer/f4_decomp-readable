// Functions of shared/pathfinding/searches/NavMeshSearchClosePoint in the original source (src: PDB 1.10.155).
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
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "enums/CREATE_ASTARNODE_RESULT.h"
#include "AStarSearch.inl"

// @f4 0x1407829c0  bspathfinding/astarsearch.h:404
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::Search<BSScrapArrayAllocator>(BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>&, BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, bool);

// @f4 0x140782b40  bspathfinding/astarqueue.h:77
template AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::AStarQueue();

// @f4 0x140783e20  bspathfinding/astarqueue.h:101
template void AStarQueue<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::AddNode(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*);

// @f4 0x140783ea0  bspathfinding/astarsearch.h:338
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::AddNode(unsigned __int64, const BSFastNavmeshTriLocation&, float, float);

// @f4 0x140784060  bspathfinding/astarsearch.h:312
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::AddStartNode(unsigned __int64, const BSFastNavmeshTriLocation&, float);

// @f4 0x140784090  bspathfinding/astarsearch.h:323
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::AddStartNode(unsigned __int64, const BSFastNavmeshTriLocation&, float, float);

// @f4 0x140784280  bspathfinding/astarnodeheap.h:110
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* AStarNodeHeap<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 512>::AllocateNode(const BSFastNavmeshTriLocation&);

// @f4 0x1407842f0  bspathfinding/astarnodeheap.h:93
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* AStarNodeHeap<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 512>::AllocateNode();

// @f4 0x140784330  bspathfinding/astarsearch.h:489
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::BuildNodePath();

// @f4 0x140784390  bspathfinding/astarsearch.h:502
template void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::BuildPathStart();

// @f4 0x140784850  bspathfinding/astarsearch.h:237
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::CheckSearchTimer() const;

// @f4 0x140784ee0  bspathfinding/astarsearch.h:719
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetOrCreateAStarNode(unsigned __int64, float, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*&);

// @f4 0x140784f10  bspathfinding/astarsearch.h:733
template CREATE_ASTARNODE_RESULT AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetOrCreateAStarNode(unsigned __int64, float, const BSFastNavmeshTriLocation&, AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>*&);
