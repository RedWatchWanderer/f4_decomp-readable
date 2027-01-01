// Functions of shared/pathfinding/searches/NavMeshSearchSLPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/DispatchObject.h"
#include "shared/BSPathingRequest.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x14078d3c0  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:36
namespace ns_NavMeshSearchSLPoint_ctor {
struct PathingRequestSafeStraightLine
{
    char pad0[0x8C];
    float Goal_fGoalRadius; // +0x8C
    char pad90[0xE8];
    float fMinDistance; // +0x178
    float fMaxDistance; // +0x17C
};

struct NavMeshSearchSLPoint
{
    char pad0[0x1E0];
    uint64_t rCurrentRequest; // +0x1E0
    uint64_t rBadNodes; // +0x1E8
    uint64_t rHighLevelSolution; // +0x1F0
    float fMinValidRadius; // +0x1F8
    float fMaxValidRadius; // +0x1FC
};

uint64_t BSNavmeshSearch_ctor();

extern unsigned char NavMeshSearchSLPoint_vftable[];

uint64_t NavMeshSearchSLPoint_ctor(uint64_t self, uint64_t arRequest, uint64_t arHighLevelSolution, uint64_t arBadNodeArray)
{
    NavMeshSearchSLPoint* pThis = reinterpret_cast<NavMeshSearchSLPoint*>(self);
    PathingRequestSafeStraightLine* pPathingRequestSafeStraightLine = reinterpret_cast<PathingRequestSafeStraightLine*>(arRequest);
    BSNavmeshSearch_ctor();
    pThis->rCurrentRequest = arRequest;
    pThis->rBadNodes = arBadNodeArray;
    pThis->rHighLevelSolution = arHighLevelSolution;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NavMeshSearchSLPoint_vftable);
    const float value6 = pPathingRequestSafeStraightLine->fMinDistance;
    const float value7 = pPathingRequestSafeStraightLine->Goal_fGoalRadius;
    pThis->fMinValidRadius = (value6 + value7);
    const float value9 = pPathingRequestSafeStraightLine->fMaxDistance;
    const float value10 = pPathingRequestSafeStraightLine->Goal_fGoalRadius;
    pThis->fMaxValidRadius = (value9 + value10);
    return self;
}
}   // namespace ns_NavMeshSearchSLPoint_ctor

// @f4 0x14078d460  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:42
extern const char NavMeshSearchSLPoint_vftable[];
void BSNavmeshSearch_dtor(DispatchObject* self);

void NavMeshSearchSLPoint_dtor(DispatchObject* self)
{
    self->dispatch = NavMeshSearchSLPoint_vftable;
    BSNavmeshSearch_dtor(self);
}

// @f4 0x14078d860  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:100
namespace ns_NavMeshSearchSLPoint_BuildPathToSafeStraightLine {
// External routines used by this search.
void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void* p);                       // avoid-node array DecRefCount
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);                       // small-array allocator Deallocate
void BSTArrayBase_dtor(void* p);                       // BSTArrayBase destructor
void BSTArray_dtor_BSNavmesh_256(void* p);                       // navmesh smart-pointer array destructor
void BSNavmeshSearchFilters_ctor(void* filters, const void* request, const void* highLevel, const void* badNodes);
bool BSNavmeshSearch_BuildNodePath(void* self, const void* start, const void* goal, void* nodes, void* links, void* filters, const void* navmesh);
void INavmeshSearchFilterSet_dtor(void* p);                       // filter-set base destructor


template <class T> class BSScrapArray { public: char opaque[32]; };

// A released-by-reference-count array of avoid nodes held by the filter set.
struct BSTArrayRefCountedBSPathingAvoidNode { char pBuffer[8]; };

// An intrusive-reference-counted target released with an argument of one.
struct BSPathingLockData {
    void* vftable;
    volatile long uiRefCount;
};

// The allocator and array bookkeeping of the small avoid-node array.
struct NavmeshSearchTriangleFlagFilter {
    uint32_t flags;
    uint32_t reserved0;
    void* data;
    char inlineStorage[0x38];
    uint32_t FlagFilters_FlagCostsA_iSize;
    char tail[8];
};

// Layout of the filter set built by the constructor.
struct BSNavmeshSearchFilters {
    char base[0x10];
    char navmeshes[0x128];
    BSPathingLockData* DoorFilter_spActorLockData;      // +0x138
    char gap[0x18];
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;                // +0x158
    BSTArrayRefCountedBSPathingAvoidNode* AvoidNodeFilter; // +0x1b0
    char tail[8];
};

class NavMeshSearchSLPoint {
    char base[0x1e0];
    const BSPathingRequest* rCurrentRequest;                         // +0x1e0
    const BSScrapArray<const BSNavmeshInfo*>* rBadNodes;             // +0x1e8
    const BSScrapArray<BSFastNavmeshEdgeHandle>* rHighLevelSolution; // +0x1f0
public:
    // src: PC_PDB_2019 0x14078d860
    bool BuildPathToSafeStraightLine(BSFastNavmeshTriLocation& arStartNode, BSFastNavmeshTriLocation& arGoalNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle>& arLinksA);
};

bool NavMeshSearchSLPoint::BuildPathToSafeStraightLine(BSFastNavmeshTriLocation& arStartNode, BSFastNavmeshTriLocation& arGoalNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle>& arLinksA)
{
    BSNavmeshSearchFilters filters;
    BSNavmeshSearchFilters_ctor(&filters, rCurrentRequest, rHighLevelSolution, rBadNodes);
    const bool result = BSNavmeshSearch_BuildNodePath(this, &arStartNode, &arGoalNode, &arNodesA, &arLinksA, &filters, 0);

    if (filters.AvoidNodeFilter)
        BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(filters.AvoidNodeFilter);
    if ((filters.TriangleFlagsFilter.flags & 0x80000000u) || filters.TriangleFlagsFilter.data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&filters.TriangleFlagsFilter);
        filters.TriangleFlagsFilter.FlagFilters_FlagCostsA_iSize = 0;
    }
    BSTArrayBase_dtor(&filters.TriangleFlagsFilter.FlagFilters_FlagCostsA_iSize);
    BSPathingLockData* ref = filters.DoorFilter_spActorLockData;
    if (ref) {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0) {
            typedef void (__fastcall* ReleaseFn)(BSPathingLockData*, int);
            reinterpret_cast<ReleaseFn*>(ref->vftable)[0](ref, 1);
        }
    }
    BSTArray_dtor_BSNavmesh_256(filters.navmeshes);
    INavmeshSearchFilterSet_dtor(&filters);
    return result;
}
}   // namespace ns_NavMeshSearchSLPoint_BuildPathToSafeStraightLine

// @f4 0x14078e500
namespace ns_NavMeshSearchSLPoint_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSNavmeshSearch_dtor(void* object);

// src: RTTI (NavMeshSearchSLPoint, vtable slot 0 is its scalar deleting destructor)
class NavMeshSearchSLPoint
{
public:
	virtual ~NavMeshSearchSLPoint() { BSNavmeshSearch_dtor(this); }

	void* NavMeshSearchSLPoint_scalar_deleting_dtor(unsigned int flags);
};

void* NavMeshSearchSLPoint::NavMeshSearchSLPoint_scalar_deleting_dtor(unsigned int flags)
{
	this->NavMeshSearchSLPoint::~NavMeshSearchSLPoint();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NavMeshSearchSLPoint_scalar_deleting_dtor
