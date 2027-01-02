// BSNavmesh: class, a navigation mesh: vertices, triangles and what links them
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// The four hash tables stay bytes: BSTHashMap.h and BSTSet.h clash with tables of their own in ten of the files that use this header.
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "enums/EDGE_EXTRA_INFO_TYPE.h"
#include "enums/ANGLE_DIRECTION.h"
#include "BSTArray_inst.h"
#include "types/BSNavmeshGrid.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"

template <class T> class NiPointer;
template<class K, class V> struct BSTDefaultScatterTable;
template<class K, class V, template<class, class> class ScatterTable> class BSTHashMap;
template<class K> struct BSTScatterTableDefaultHashPolicy;
template<class K, template<class> class HashPolicy> class BSTSet;
template<class T0> class BSScrapArray;
struct AngleSinCos;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle;
struct BSNavmeshClosedDoorInfo;
class BSNavmeshCoverEdge;
struct BSNavmeshEdge;
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshEdgeHandle;
struct BSNavmeshEdgeVertices;
class BSNavmeshInfo;
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
struct BSNavmeshTriHandle;
struct BSNavmeshTriangle;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshVertex;
struct BSNavmeshWaypoint;
class BSPathingCell;
class BSPathingDoor;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct FindTriangleForLocationFilter;
class NiPoint2;
class NiPoint3;
class NiPoint3A;
struct Sphere;
namespace BSNavMeshInternal { struct FIEResult; struct FSIEResult; }

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;
    struct DisabledLink
    {
    public:
        unsigned short TriIndex;   // 0x0
        unsigned short AdjTriIndex;   // 0x2
        int EdgeIndex;   // 0x4
        int AdjEdgeIndex;   // 0x8
    };   // 0xc
    // virtual functions of this class in vftable order
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
    BSNavmesh();
    const BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> &QParentCell() const;
    BSNavmeshInfo *QNavmeshInfo() const;
    void ClearNavmeshInfo();
    void DoClearNavMesh();
    unsigned int GetVertexCount() const;
    unsigned int GetTriangleCount() const;
    unsigned int GetExtraEdgeInfoCount() const;
    unsigned int GetDoorPortalCount() const;
    const BSNavmeshVertex *GetVertex(unsigned short) const;
    BSNavmeshVertex *GetVertex(unsigned short);
    static BSNavmeshTriangle *GetTriangle(const BSNavmeshTriHandle &);
    static const BSNavmeshTriangle *GetTriangle(const BSFastNavmeshTriHandle &);
    static BSNavmeshTriangle *GetTriangle(BSFastNavmeshTriHandle &);
    const BSNavmeshTriangle *GetTriangle(unsigned short) const;
    BSNavmeshTriangle *GetTriangle(unsigned short);
    const BSNavmeshTriangle *GetTriangle_Safe(unsigned short) const;
    BSNavmeshTriangle *GetTriangle_Safe(unsigned short);
    const BSNavmeshEdgeExtraInfo *GetExtraEdgeInfo(unsigned short) const;
    BSNavmeshEdgeExtraInfo *GetExtraEdgeInfo(unsigned short);
    const BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(unsigned short, int) const;
    BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(unsigned short, int);
    NiPoint3 GetCenter(const BSNavmeshTriangle &) const;
    NiPoint3 GetCenter(unsigned short) const;
    static NiPoint3 GetCenter(const BSFastNavmeshTriHandle &);
    static unsigned int GetKey(const BSFastNavmeshTriHandle &);
    static float CalcEdgeLengthCostMult(const BSFastNavmeshEdgeHandle &);
    void DeleteVertex(unsigned short);
    void DeleteExtraEdgeInfo(unsigned short);
    void CreatePortal(const unsigned short, const unsigned int, BSNavmesh *, const unsigned short, const unsigned int);
    unsigned short AddVertex(const BSNavmeshVertex &);
    unsigned short AddTriangle(const BSNavmeshTriangle &);
    unsigned short AddExtraEdgeInfo(const BSNavmeshEdgeExtraInfo &);
    unsigned int AddDoorPortal(const BSNavmeshTriangleDoorPortal &);
    unsigned short GetOrCreateVertexAt(const NiPoint3 &, const float);
    int BreakTriangleOnEdge(const unsigned short, const int, const unsigned short);
    void CollapseTriangle(const unsigned short);
    void ClearDisabledTriangleLinks();
    void LinkAdjacentTriangleEdges();
    unsigned short AddCoverEdge(const BSNavmeshCoverEdge &);
    void AddCoverToEdge(unsigned short, int, unsigned short);
    void RemoveCoverFromEdge(unsigned short, int);
    void RemoveCoverFromTriangle(unsigned short);
    unsigned short GetCoverIndexForEdge(unsigned short, int) const;
    unsigned short GetCoverIndexForVertex(unsigned short) const;
    bool GetEdgeForCoverEdge(unsigned short, unsigned short &, int &) const;
    unsigned short QCoverEdgeCount() const;
    const BSNavmeshCoverEdge &QCoverEdge(unsigned short) const;
    bool IsCoverEdgeDynamic(unsigned short) const;
    static unsigned short GetEdgeKey(unsigned short, int);
    static void GetEdgeKeyData(unsigned short, unsigned short &, int &);
    bool GetEdgeVertices(unsigned short, int, NiPoint3 *, NiPoint3 *);
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short, int);
    bool GetEdgeVertices(unsigned short, int, unsigned short &, unsigned short &) const;
    BSNavmeshEdge GetEdge(unsigned short, int);
    void GetTriangleVertices(unsigned short, BSNavmeshVertex *&, BSNavmeshVertex *&, BSNavmeshVertex *&);
    void GetTriangleVertices(unsigned short, const BSNavmeshVertex *&, const BSNavmeshVertex *&, const BSNavmeshVertex *&) const;
    static bool GetMatchingTri(const BSFastNavmeshEdgeHandle &, BSFastNavmeshTriHandle &);
    bool GetMatchingTri(const BSNavmeshEdgeHandle &, BSNavmeshTriHandle &);
    bool GetMatchingTri(unsigned short, int, BSNavmeshInfo *&, unsigned short &);
    bool GetMatchingTri(unsigned short, int, BSNavmesh *&, unsigned short &);
    bool GetMatchingTri(unsigned short, int, BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> &, unsigned short &);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle &, BSFastNavmeshEdgeHandle &);
    static bool GetMatchingEdge(const BSNavmeshEdgeHandle &, BSNavmeshEdgeHandle &);
    bool GetMatchingEdge(unsigned short, int, BSNavmesh *&, unsigned short &, int &);
    bool GetMatchingEdge(unsigned short, int, BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> &, unsigned short &, int &);
    static bool GetConnectingEdge(const BSFastNavmeshTriHandle &, const BSFastNavmeshTriHandle &, int &);
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle &);
    const BSNavmeshTriangleDoorPortal *GetDoorPortalForTriangle(unsigned short) const;
    BSNavmeshTriangleDoorPortal *GetDoorPortalForTriangle(unsigned short);
    const BSNavmeshTriangleDoorPortal *GetDoorPortalFromArray(unsigned short) const;
    BSNavmeshTriangleDoorPortal *GetDoorPortalFromArray(unsigned short);
    int GetDoorPortalArrayIndex(unsigned short) const;
    void Write(BSPathingStreamWrite &);
    void Read(BSPathingStreamRead &);
    void FixupNumericIDs(BSPathingNumericIDVisitor &);
    bool FindPortalTriangles(const BSNavmeshInfo *, BSScrapArray<int> &);
    bool HasPortalTriangles(const BSNavmeshInfo &);
    void GetVerticesForTriangles(const BSScrapArray<unsigned short> &, BSScrapArray<unsigned short> &);
    void GetExtraEdgeInfoForTriangles(const BSScrapArray<unsigned short> &, BSScrapArray<unsigned short> &);
    void GetExtraTriangleInfoForTriangles(const BSTArray<unsigned short,BSTArrayHeapAllocator> *, BSTArray<unsigned short,BSTArrayHeapAllocator> *);
    void FlipTriangle(unsigned short);
    void CloneTriangleSettings(const unsigned short, const unsigned short);
    bool ComputeLogicalBounds(NiPoint3 &, NiPoint3 &);
    bool ComputeGeometricBounds(NiPoint3 &, NiPoint3 &);
    void CreateGrid();
    bool AddTriangleToGrid(unsigned short);
    bool AddTrianglesToGrid(unsigned short, unsigned short);
    bool RemoveTriangleFromGrid(unsigned short);
    bool RemoveTrianglesFromGrid(unsigned short, unsigned short);
    bool GetBounds(NiPoint3 &, NiPoint3 &) const;
    NiPoint3 GetNormal(unsigned short) const;
    char GetNeighborCount(unsigned short) const;
    NiPoint3 GetCircumCenter(unsigned short) const;
    void GetCircumCenter2D(unsigned short, NiPoint3 &) const;
    NiPoint3 GetClosestVertex(unsigned short, unsigned short) const;
    unsigned short FindTriangleForLocation(const NiPoint3 &, FindTriangleForLocationFilter &, float &) const;
    unsigned short FindTriangleForLocation(const NiPoint3 &, FindTriangleForLocationFilter &) const;
    unsigned short FindTriangleForLocation(const NiPoint3 &) const;
    void GetTrianglesForAABB(const NiPoint3 &, const NiPoint3 &, BSScrapArray<unsigned short> &) const;
    void GetTrianglesForAABB(const NiPoint3 &, const NiPoint3 &, BSTArray<unsigned short,BSTArrayHeapAllocator> &) const;
    void GetTrianglesForAABB(const NiPoint3 &, const NiPoint3 &, BSTArray<unsigned short,BSTArrayHeapAllocator> *) const;
    bool FindClosestTriangleForLocation(const NiPoint3 &, FindTriangleForLocationFilter &, unsigned short &, bool &, float *) const;
    bool FindClosestTriangleForLocation(const NiPoint3 &, unsigned short &, bool &, float *) const;
    bool FindClosestOpenEdgeForLocation(const NiPoint3 &, float, unsigned short *, int *, bool);
    unsigned short FindPointForLocation(NiPoint3);
    bool IsSegmentInsideNavMesh(const NiPoint3 &, const NiPoint3 &);
    bool IsPointInsideNavmesh(const NiPoint3 &, FindTriangleForLocationFilter &);
    bool IsPointInsideNavmesh(const NiPoint3 &);
    bool IsPointInsideTriangle(unsigned short, const NiPoint3 &, FindTriangleForLocationFilter &, float &) const;
    bool IsPointInsideTriangle(unsigned short, const NiPoint3 &, float &) const;
    bool ComputeTriangleZForLocation(unsigned short, const NiPoint3 &, float &) const;
    bool ComputeNavMeshZForLocation(const NiPoint3 &, FindTriangleForLocationFilter &, float &) const;
    bool ComputeNavMeshZForLocation(const NiPoint3 &, float, float, float &) const;
    bool FindRandomPointAroundRadius(const NiPoint3 &, float, NiPoint3 *);
    bool FindRandomPointWithinRadius(const NiPoint3 &, float, NiPoint3 *);
    NiPoint3 MoveAwayFromEdge(const NiPoint3 &, float);
    void BuildEdgeList(BSTArray<BSNavmeshEdge,BSTArrayHeapAllocator> *);
    BSNavmeshEdgeExtraInfo *SetEmptyEdgeExtraInfo(unsigned short, int);
    void ClearPortal(unsigned short, int);
    bool CheckOpenEdgeFromTriToLocation(unsigned short, const NiPoint3 &, const NiPoint3 &);
    int FindInterectingEdge(unsigned short, int, const NiPoint2 &, const NiPoint2 &, NiPoint2 *);
    int FindExitEdge(const unsigned short, const NiPoint3 &, const NiPoint3 &, NiPoint3 &);
    void FindInterectingEdge2(BSNavMeshInternal::FIEResult &, unsigned short, int, const NiPoint3 &, NiPoint3 &);
    int FindIntersectingEdgeFast(unsigned short, int, const NiPoint3 &, const NiPoint3 &);
    void FindNextSphereIntersectingEdge(BSNavMeshInternal::FSIEResult &, unsigned short, int, const AngleSinCos &, ANGLE_DIRECTION, Sphere &);
    void FindSphereIntersectingEdge(BSNavMeshInternal::FSIEResult &, unsigned short, const AngleSinCos &, ANGLE_DIRECTION, Sphere &);
    bool DoesSegmentCrossEdge(unsigned short, int, const NiPoint2 &, const NiPoint2 &);
    bool AddObstacle(const NiPointer<BSNavmeshObstacleData> &);
    bool RemoveObstacle(unsigned int, const bool);
    bool RemoveObstacle(const NiPointer<BSNavmeshObstacleData> &, const bool);
    void ClearAllObstacles(const bool);
    void ClearAllClosedDoors();
    bool IsTriangleOverlapped(const unsigned short, const NiPointer<BSNavmeshObstacleData> &, const NiPoint3 &);
    void GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData> &, const NiPoint3 &, BSTArray<unsigned short,BSTArrayHeapAllocator> &);
    void GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData> &, const NiPoint3 &, BSScrapArray<unsigned short> &);
    unsigned int AddObstacleUndoData(BSNavmeshObstacleUndoData *);
    void RemoveObstacleUndoData(unsigned int);
    unsigned int GetUndoDataCount() const;
    NiPointer<BSNavmeshObstacleUndoData> &GetUndoDataByIndex(unsigned int);
    unsigned int GetUndoDataIndexForObstacle(const NiPointer<BSNavmeshObstacleData> &);
    unsigned int GetUndoDataForObstacle(const NiPointer<BSNavmeshObstacleData> &, BSNavmeshObstacleUndoData *&);
    unsigned int GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData *);
    bool GetObstacleForTriangle(unsigned short, NiPointer<BSNavmeshObstacleData> &) const;
    bool AddClosedDoor(const BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> &, const NiPointer<BSNavmeshObstacleData> &);
    bool RemoveClosedDoor(unsigned int);
    bool GetClosedDoorInfoForTriangle(unsigned short, BSScrapArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > &);
    bool GetClosedDoorClosestToPoint(const NiPoint3A &, const float, BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> &, NiPoint3 &);
    unsigned int GetGridCellCount() const;
    const BSTArray<unsigned short,BSTArrayHeapAllocator> *GetTrianglesForGridCell(unsigned int, unsigned int) const;
    const BSTArray<unsigned short,BSTArrayHeapAllocator> *GetTrianglesForGridCell(unsigned int) const;
    unsigned int GetGridIndex(const NiPoint3 &) const;
    unsigned int GetGridIndicesForTriangle(unsigned short, BSScrapArray<unsigned int> &) const;
    const BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> &GetVertexArray() const;
    const BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> &GetTriangleArray() const;
    const BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator> &GetEdgeExtraInfoArray() const;
    void SetEdgeExtraInfoArray(BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator> &);
    const BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> &GetDoorPortalArray() const;
    void DeleteOrphanVertices();
    void EnumerateWaypoints();
    void RemoveWaypointsFromChokepoints();
    void CoaleseWaypoints();
    void RemoveDisabledWaypoints();
    void ClipByPlane(const NiPoint3 &, const float, const float);
    BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator> &QWaypoints();
    const BSTHashMap<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTDefaultScatterTable> &QPrecuts() const;
    void AddPrecut(const unsigned int, const unsigned short);
    void RemovePrecutsForTriangle(const unsigned short);
    void RemovePrecutsForID(const unsigned int);
    void RemovePrecutsForTriangleRange(const unsigned short, const unsigned short);
    void ClearPrecuts();
    void ClearActivePrecuts();
    void UpdatePrecutState(const unsigned int, const bool);
    bool HasPrecutFor(const unsigned int) const;
    bool IsPrecutActive(const unsigned int) const;
    void GetPrecutIDsForTriangle(const unsigned short, BSScrapArray<unsigned int> &) const;
    void ApplyActivePrecuts(const BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy> &);
    void ResolvePortal(const unsigned short, const int, unsigned short &, int &) const;
    void SetPortalSwap(const unsigned short, const int, const unsigned short, const int);
    void ClearPortalSwap(const unsigned short, const int);
    void DisablePortal(const unsigned short, const int);
    void ReenablePortal(const unsigned short, const int);
    void ClearPortalSwapsForTriangleRange(const unsigned short, const unsigned short);
    bool IsWaterTriangle(unsigned short) const;
    bool Validate();
protected:
    bool TryGetDisabledLinkForEdge(const unsigned short, const int, unsigned short &, int &) const;
public:
    BSTArray<BSNavmeshVertex,BSTArrayHeapAllocator> Vertices;   // 0x10
    BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> Triangles;   // 0x28
    BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator> ExtraEdgeInfo;   // 0x40
    BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> DoorPortals;   // 0x58
    BSTArray<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator> ClosedDoors;   // 0x70
    BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator> CoverArray;   // 0x88
    __declspec(align(8)) uint8_t CoverMap[0x30];   // BSTHashMap<unsigned short,unsigned short,BSTDefaultScatterTable>, 0xa0
    BSNavmeshGrid MeshGrid;   // 0xd0
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator> Obstacles;   // 0x100
    BSTHashMap<unsigned short,NiPointer<BSNavmeshObstacleData>,BSTDefaultScatterTable> *pTriangleToObstacleMap;   // 0x118
    BSTArray<unsigned short,BSTArrayHeapAllocator> ObstaclePOVs;   // 0x120
    __declspec(align(8)) uint8_t Precuts[0x30];   // BSTHashMap<unsigned int,BSTArray<unsigned short,BSTArrayHeapAllocator> *,BSTDefaultScatterTable>, 0x138
    __declspec(align(8)) uint8_t ActivePrecutsA[0x30];   // BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy>, 0x168
    __declspec(align(8)) uint8_t PortalSwapsA[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x198
    BSTArray<BSNavmesh::DisabledLink,BSTArrayHeapAllocator> DisabledLinksA;   // 0x1c8
    BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spParentCell;   // 0x1e0
    BSNavmeshInfo *pNavmeshInfo;   // 0x1e8
    BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator> WaypointsA;   // 0x1f0
};   // 0x208
