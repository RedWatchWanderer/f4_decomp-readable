// BSPathing: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonExplicit.h"
#include "BSTSmartPointer.h"
#include "combat/FindTriangleForLocationFilterCheckDeltaZ.h"

struct AngleSinCosArc;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriLocation;
class BSNavmesh;
struct BSNavmeshEdgeLocation;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSPathingCell;
class BSPathingDoor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
class BSPathingLocation;
class BSPathingLockData;
class BSPathingRequest;
class BSPathingSolution;
struct BSScrapNavmeshInfoPath;
struct BSTObjectArenaScrapAlloc;
struct FindTriangleForLocationFilter;
struct IPathSmootherRayCast;
struct ITrianglePathSplitter;
class NiAVObject;
class NiPoint3;
class NiPoint3A;
struct Sphere;
template<class T0> class BSScrapArray;
template<class T0, class T1, unsigned int N> class BSTObjectArena;
template<class T0, class T1> class BSTScrapHashMap;

class BSPathing : public BSTSingletonExplicit<BSPathing>
{
public:
    enum DOOR_LOCK_DISPOSITION
    {
        DOOR_LOCK_DISPOSITION_NORMAL,
        DOOR_LOCK_DISPOSITION_IGNORELOCKS,
        DOOR_LOCK_DISPOSITION_LOCKS_ARE_MINIMAL_USE,
        DOOR_LOCK_DISPOSITION_RADIO,
    };

    enum FIND_CLOSEST_EDGES_RESULT
    {
        FIND_CLOSEST_EDGES_NONE,
        FIND_CLOSEST_EDGES_ONTRI,
        FIND_CLOSEST_EDGES_OK,
    };

    enum TELEPORT_DOOR_PATH_RESTRICTION
    {
        TELEPORT_DOOR_PATH_NONE,
        TELEPORT_DOOR_PATH_START_SPACE_ONLY,
        TELEPORT_DOOR_PATH_INTERIORS_ONLY,
        TELEPORT_DOOR_PATH_FIND_FIRST_WORLDSPACE,
    };

    enum UPDATE_DETAILED_PATH_RESULT
    {
        FAILED = -1,
        NO_CHANGE,
        CLEARED_DETAILED_PATH,
        CREATED_DETAILED_PATH,
        UPDATED_DETAILED_PATH,
    };

    struct CheckLineOfSightFilter;

    struct EdgeFoundVisitor;

    BSPathing();
    virtual ~BSPathing();
    virtual const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *GetPotentialNavMeshInfoForLocation(const BSPathingCell &) = 0;
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool GetAllLoadedNavmeshes(BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator> &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSScrapArray<BSNavmeshInfo const *> &) = 0;
    virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>> &) = 0;
    virtual unsigned int GetSelectedDebugRef() const = 0;
    UPDATE_DETAILED_PATH_RESULT UpdateSolution(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, unsigned int, const NiPoint3 &);
    UPDATE_DETAILED_PATH_RESULT UpdateSolutionMoveToLow(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    UPDATE_DETAILED_PATH_RESULT UpdateSolutionMoveToHigh(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, unsigned int);
    bool UpdateSolutionNewGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, unsigned int);
    bool Pathfind(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    bool FindClosestEdges(BSPathingLocation &, const unsigned char, unsigned int, const BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> &, float, BSScrapArray<BSNavmeshEdgeLocation> &);
    bool FindClosestEdges(BSPathingLocation &, const unsigned char, unsigned int, const BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>> &, float, BSScrapArray<BSNavmeshEdgeLocation> &);
    FIND_CLOSEST_EDGES_RESULT FindClosestEdges(BSPathingLocation &, const unsigned char, unsigned int, BSScrapArray<BSNavmeshEdgeLocation> &);
    bool FindClosestOpenEdge(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &, const NiPoint3 &, float, const unsigned char, BSNavmeshEdgeLocation &);
    bool FindClosestOpenEdge(BSPathingLocation &, float, const unsigned char, BSNavmeshEdgeLocation &);
    bool FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &, const NiPoint3 &, float, float, float, const unsigned char, BSScrapArray<BSFastNavmeshEdgeLocation> &);
    float ComputeApproxPathLengthFromInfoSearchResults(BSPathingLocation &, BSPathingLocation &, const BSScrapNavmeshInfoPath &);
    bool ComputeApproximatePathingDistance(BSPathingLocation &, BSPathingLocation &, BSPathingAvoidNodeArray *, float *, BSScrapArray<BSFastNavmeshTriLocation> *);
    bool CanCreatePath(BSPathingLocation &, BSPathingLocation &, BSPathingAvoidNodeArray *);
    bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &, BSNavmesh *, unsigned short, BSPathingLocation *, CheckLineOfSightFilter *);
    bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &, BSPathingLocation *, CheckLineOfSightFilter *);
    bool CheckLineOfSight(BSPathingLocation &, BSPathingLocation &, BSPathingLocation *, CheckLineOfSightFilter *);
    bool CheckLineOfSightRadius(BSPathingLocation &, BSPathingLocation &, float, CheckLineOfSightFilter *, CheckLineOfSightFilter *, bool);
    bool CheckLineOfSightRadius(BSPathingLocation &, BSPathingLocation &, float, BSPathingLocation &, CheckLineOfSightFilter *, CheckLineOfSightFilter *, bool);
    bool ComputeLineOfSightMap(BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> &, BSScrapArray<BSPathingLocation> &, BSScrapArray<float> *);
    bool ComputeLineOfSightMapForLocation(BSPathingLocation &, BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> &, bool, float, float);
    bool GetNavmeshNormalForLocation(BSPathingLocation &, NiPoint3 &);
    bool DoAABBsOverlap(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &) const;
    bool CheckCastSphere(BSPathingLocation &, float, const unsigned char, const NiPoint3 &);
    bool CheckArc(BSNavmesh *, unsigned short, int, Sphere &, const AngleSinCosArc &, BSFastNavmeshEdgeLocation *, BSFastNavmeshTriLocation *, CheckLineOfSightFilter *);
    bool CheckArc(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &, unsigned short, int, Sphere &, const AngleSinCosArc &, BSFastNavmeshEdgeLocation *, BSFastNavmeshTriLocation *, CheckLineOfSightFilter *);
    bool GetNavMeshZForLocation(BSPathingLocation &, float &);
    NiPoint3 ComputeInitialTangentForActor(float, const BSPathingLocation &, const BSPathingLocation &, float);
    NiPoint3 ComputeFinalTangentForActor(float, const BSPathingLocation &, float);
    FindTriangleForLocationFilter &QDefaultTriangleFilter();
    virtual bool GetPathingDoorFromCollision(NiAVObject *, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &, NiPoint3A &) = 0;
    bool CheckSphere(BSPathingLocation &, float, const unsigned char) const;
    bool CheckSphereNoWater(BSPathingLocation &, float, const unsigned char) const;
    bool MakeSimplePathFromPoints(const BSScrapArray<BSPathingLocation> &, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const;
    bool MakeSimpleRequestFromPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const;
    bool AdjustPathStartTangent(const BSPathingRequest &, BSPathingSolution &);
    bool AdjustPathEndTangent(const BSPathingRequest &, BSPathingSolution &);
    void ForEachOpenEdgeWithinRadius(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &, const NiPoint3 &, float, const unsigned char, EdgeFoundVisitor &) const;
    void ForEachOpenEdgeWithinRadius(BSPathingLocation &, float, const unsigned char, EdgeFoundVisitor &) const;
    bool ComputePathTangents(BSPathingSolution &, const bool, const bool) const;
    bool BuildStraightPath(BSPathingLocation &, BSPathingLocation &, const BSPathingRequest &, CheckLineOfSightFilter &, BSPathingSolution *) const;
    bool PiecewiseSmoothPath(BSPathingRequest &, BSPathingSolution &, IPathSmootherRayCast &, ITrianglePathSplitter &, const NiPoint3 &, const NiPoint3 &, BSScrapArray<BSFastNavmeshEdgeHandle> &, const BSScrapArray<BSFastNavmeshTriLocation> &, const BSScrapArray<BSFastNavmeshEdgeHandle> &) const;
    bool PiecewiseSmoothPath(BSPathingRequest &, BSPathingSolution &, IPathSmootherRayCast &, const NiPoint3 &, const NiPoint3 &, BSScrapArray<BSFastNavmeshEdgeHandle> &, const BSScrapArray<BSFastNavmeshTriLocation> &, const BSScrapArray<BSFastNavmeshEdgeHandle> &) const;
    bool PiecewiseSmoothPath(BSPathingRequest &, BSPathingSolution &, IPathSmootherRayCast &, const NiPoint3 &, const NiPoint3 &, const BSScrapArray<BSFastNavmeshTriLocation> &, const BSScrapArray<BSFastNavmeshEdgeHandle> &) const;
    bool PiecewiseSmoothPath(BSPathingRequest &, BSPathingSolution &, const NiPoint3 &, const NiPoint3 &, const BSScrapArray<BSFastNavmeshTriLocation> &, const BSScrapArray<BSFastNavmeshEdgeHandle> &) const;
    bool FindBestActorLocationFromTriangleEdge(const BSFastNavmeshEdgeHandle &, float, float, BSFastNavmeshTriLocation &);
    bool BuildNavmeshInfoPathUsingPrecomputedPaths(BSPathingLockData *, const NiPoint3 &, const BSNavmeshInfo *, const NiPoint3 &, const BSNavmeshInfo *, BSScrapNavmeshInfoPath &, DOOR_LOCK_DISPOSITION);
    bool TryLockExpiredNavMeshesForWrite();
    void UnlockExpiredNavMeshesForWrite();
    void LockExpiredNavMeshesForRead();
    void UnlockExpiredNavMeshesForRead();
    void AddExpiredNavmesh(BSNavmesh *);

    FindTriangleForLocationFilterCheckDeltaZ DefaultTriangleFilter;   // 0x8
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ExpiredNavmeshArray;   // 0x18
    BSReadWriteLock ExpiredNavmeshLock;   // 0x30
};   // 0x38
