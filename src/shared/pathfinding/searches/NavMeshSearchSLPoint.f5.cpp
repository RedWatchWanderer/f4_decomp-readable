// Functions of shared/pathfinding/searches/NavMeshSearchSLPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <intrin.h>

// @f4 0x14078d480
namespace ns_NavMeshSearchSLPoint_FindStraightLinePath {
struct BSFastNavmeshEdgeHandle;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSTSmallArrayHeapAllocatorCore;
struct NiPoint3 {
    float x, y, z;
    void Copy(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
    NiPoint3 operator+(const NiPoint3 &p) const {
        NiPoint3 r = {x + p.x, y + p.y, z + p.z};
        return r;
    }
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &p) const {
        NiPoint3 r = {x - p.x, y - p.y, z - p.z};
        return r;
    }
    NiPoint3 operator*(float f) const {
        NiPoint3 r = {x * f, y * f, z * f};
        return r;
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class BSNavmesh {
  public:
    typedef NiPoint3 Vertex;
    struct Triangle {
        unsigned short vertices[3];
        char rest[18];
    };
    virtual ~BSNavmesh();
    virtual unsigned GetID() const;
    char pad08[8];
    const Vertex *pVertices;
    char pad18[16];
    const Triangle *pTriangles;
};
struct BSFastNavmeshTriHandle {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 position;
    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs) {
        mesh = rhs.mesh;
        triangle = rhs.triangle;
        position.Copy(rhs.position);
        return *this;
    }
    unsigned __int64 Key() const { return (mesh->GetID() << 16) | triangle; }
};
class BSScrapArrayAllocator;
class BSTSmallArrayHeapAllocatorCore;
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &arFunctor, unsigned auiReserveSize, unsigned auiElemSize);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void *self);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self);
extern void BSTArray_dtor_NavMeshSearchClosePoint_3(void *self);
extern float real_3f800000;
class BSScrapArrayAllocator {
  public:
    void *heap;
    void *data;
    unsigned capacity;
    void Deallocate() { BSScrapArrayAllocator_Deallocate(this); }
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray(unsigned reserve, unsigned elemSize) {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, elemSize);
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BSPathingLockData {
  public:
    virtual ~BSPathingLockData();
    long refCount;
};

class BSTSmallArrayHeapAllocatorCore {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *heap;
        char stack[64];
    };
    void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(this); }
};

struct NavmeshSearchHighLevelSolutionFilter {
    const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
    struct NavmeshArray {
        char storage[272];
        ~NavmeshArray() { BSTArray_dtor_NavMeshSearchClosePoint_3(this); }
    } LockMeshes;
};
struct NavmeshSearchLedgeFilter {
    char pad;
};
struct NavmeshSearchDistFromCenterFilter {
    const NiPoint3 *rCenter;
    float fSqrRadius;
};
struct NavmeshSearchDoorFilter {
    BSPathingLockData *spActorLockData;
    bool bCanOpenDoors;
    bool IgnoreLocks;
    ~NavmeshSearchDoorFilter() {
        BSPathingLockData *p = spActorLockData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};
struct NavmeshSearchBadNodeFilter {
    const BSScrapArray<BSFastNavmeshEdgeHandle> *rBadNodes;
    float fBadNodeCostMultiplier;
};
struct NavmeshSearchTriangleFlagFilter {
    BSTSmallArrayHeapAllocatorCore allocator;
    BSTArrayBase base;
    unsigned uiMustHaveFlags;
    unsigned uiCantHaveFlags;
    ~NavmeshSearchTriangleFlagFilter() {
        if (allocator.local || allocator.heap) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct NavmeshSearchAvoidNodeFilter {
    BSPathingAvoidNodeArray *spAvoidNodes;
    ~NavmeshSearchAvoidNodeFilter() {
        if (spAvoidNodes)
            BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(spAvoidNodes);
    }
};
struct NavmeshSearchEdgeLengthFilter {
    float fMaxEdgeLength;
};


class BSPathingRequest {
  public:
    char pad000[0x178];
};
class PathingRequestSafeStraightLine : public BSPathingRequest {
  public:
    float fMinDistance;
    float fMaxDistance;
};
class INavmeshSearchFilterSet {
  public:
    virtual ~INavmeshSearchFilterSet();
};
class BSNavmeshSearchFilters : public INavmeshSearchFilterSet {
  public:
    BSNavmeshSearchFilters(const BSPathingRequest &arRequest, const BSScrapArray<const BSNavmeshInfo *> &arHighLevelSolution,
                           const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes);
    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;
    NavmeshSearchLedgeFilter LedgeFilter;
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;
    NavmeshSearchDoorFilter DoorFilter;
    NavmeshSearchBadNodeFilter BadNodeFilter;
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;
};

class BSNavmeshSearch {
  public:
    char pad000[0x168];
    BSFastNavmeshTriLocation StartNode;
    BSFastNavmeshTriLocation GoalNode;
    char pad1a0[0x1b8 - 0x188 - sizeof(BSFastNavmeshTriLocation)];
};

extern bool BSNavmeshSearch_BuildNodePath(BSNavmeshSearch *self, const BSFastNavmeshTriLocation &arStartNode,
                          const BSFastNavmeshTriLocation &arGoalNode, BSScrapArray<BSFastNavmeshTriLocation> &arReturnNodeArray,
                          BSScrapArray<BSFastNavmeshEdgeHandle> &arReturnLinkArray, INavmeshSearchFilterSet &arFilters,
                          const BSScrapArray<BSFastNavmeshTriLocation> *apOptionalStartsArray);

class NavMeshSearchSLPoint : public BSNavmeshSearch {
  public:
    NiPoint3 GoalLocation;
    NiPoint3 RightUnitVector;
    NiPoint3 TestStartPoint;
    const PathingRequestSafeStraightLine &rCurrentRequest;
    const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
    const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
    float fMinValidRadius;
    float fMaxValidRadius;

    bool FindStraightLinePath(BSFastNavmeshTriLocation &arStartNode, BSFastNavmeshTriLocation &arGoalNode);
};

// src: PC_PDB_2019 0x14078d480
bool NavMeshSearchSLPoint::FindStraightLinePath(BSFastNavmeshTriLocation &arStartNode, BSFastNavmeshTriLocation &arGoalNode) {
    NiPoint3 diff = arGoalNode.position - arStartNode.position;
    float distSq = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
    float maxDist = rCurrentRequest.fMaxDistance;
    float minDist = rCurrentRequest.fMinDistance;
    if (distSq > maxDist * maxDist) {
        if (arStartNode.mesh == arGoalNode.mesh && arStartNode.triangle == arGoalNode.triangle) {
            float inv = real_3f800000 / sqrtf(distSq);
            StartNode = arStartNode;
            GoalNode = arGoalNode;
            diff.x *= inv; diff.y *= inv; diff.z *= inv;
            diff.x *= maxDist; diff.y *= maxDist; diff.z *= maxDist;
            GoalLocation = GoalNode.position - diff;
            return true;
        }
    } else if (distSq > minDist * minDist) {
        StartNode = arStartNode;
        GoalNode = arGoalNode;
        GoalLocation.Copy(arStartNode.position);
        return true;
    }
    BSScrapArray<BSFastNavmeshTriLocation> nodes(0x20, 0x20);
    BSScrapArray<BSFastNavmeshEdgeHandle> links(0x20, 0x18);
    BSNavmeshSearchFilters filters(rCurrentRequest, rHighLevelSolution, rBadNodes);
    return BSNavmeshSearch_BuildNodePath(this, arStartNode, arGoalNode, nodes, links, filters, 0);
}
}   // namespace ns_NavMeshSearchSLPoint_FindStraightLinePath
