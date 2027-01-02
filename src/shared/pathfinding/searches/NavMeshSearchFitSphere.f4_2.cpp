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
#include "combat/CombatNavmeshSearchNode.h"
#include "AStarSearch.inl"

// @f4 0x140787d50  bspathfinding/astarsearch.h:338
template AStarNode<BSFastNavmeshTriLocation, void*>* AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AddNode(unsigned __int64, const BSFastNavmeshTriLocation&, float, float);

// @f4 0x140787f40  bspathfinding/astarsearch.h:323
template AStarNode<BSFastNavmeshTriLocation, void*>* AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AddStartNode(unsigned __int64, const BSFastNavmeshTriLocation&, float, float);
