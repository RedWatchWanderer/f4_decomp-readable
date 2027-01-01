// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "BSTArray.h"
#include "NiPoint2.h"
#include "types/Sphere.h"
#include "types/Segment.h"
#include "types/BSNavmesh.h"
#include "types/BSPathSmootherPOV.h"
#include "enums/CREATE_ASTARNODE_RESULT.h"

// @f4 0x1424cf7a0  bspathfinding/BSPathSmootherPOV.cpp:1137
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathSmootherPOVSearch_CheckAndAddNodeConnection {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmesh;

extern bool BSNavmesh_ComputeTriangleZForLocation(const BSNavmesh *self, unsigned short ausTriangleIndex, const NiPoint3 &arLocation,
                          float &arfRetZCoord);

struct BSFastNavmeshTriHandle {
    BSNavmesh *pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &arOther) {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        iEdge = arOther.iEdge;
    }
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &arOther) {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        iEdge = arOther.iEdge;
        return *this;
    }
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation &arOther)
        : BSFastNavmeshEdgeHandle(arOther), Location(arOther.Location) {}
    BSFastNavmeshEdgeLocation &operator=(const BSFastNavmeshEdgeLocation &arOther) {
        BSFastNavmeshEdgeHandle::operator=(arOther);
        Location = arOther.Location;
        return *this;
    }
    void Set(const BSFastNavmeshTriLocation &arLocation) {
        iEdge = -1;
        pNavMesh = arLocation.pNavMesh;
        usTriangle = arLocation.usTriangle;
        const NiPoint3 &rLocation = arLocation.Location;
        Location = rLocation;
        BSNavmesh_ComputeTriangleZForLocation(pNavMesh, usTriangle, rLocation, Location.z);
    }
    NiPoint3 Location;
};

extern float TWOPI_BSPathSmootherPOV;

struct AngleSinCos {
    AngleSinCos() {}
    AngleSinCos(const AngleSinCos &arOther) : fCos(arOther.fCos), fSin(arOther.fSin) {}
    AngleSinCos &operator=(const AngleSinCos &arOther) {
        fCos = arOther.fCos;
        fSin = arOther.fSin;
        return *this;
    }
    AngleSinCos operator-(const AngleSinCos &arOther) const {
        AngleSinCos Result;
        Result.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        Result.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return Result;
    }
    float GetAngle() const { return atan2f(fSin, fCos); }
    float fCos;
    float fSin;
};

extern AngleSinCos AngleSinCos_AngleSinCos0;

struct AngleSinCosArc {
    AngleSinCosArc(const AngleSinCos &arStart, const AngleSinCos &arEnd, int aeDirection)
        : Start(arStart), End(arEnd), Dir(aeDirection) {}
    __forceinline float GetAngle() const {
        float fAngle = (End - Start).GetAngle();
        if (Dir == 0) {
            if (fAngle < 0.0f)
                fAngle += TWOPI_BSPathSmootherPOV;
        } else if (fAngle < 0.0f) {
            fAngle = -fAngle;
        } else {
            fAngle = TWOPI_BSPathSmootherPOV - fAngle;
        }
        return fAngle;
    }
    AngleSinCos Start;
    AngleSinCos End;
    int Dir;
};

struct Sphere {
    NiPoint3 Center;
    float fRadius;
};

struct BSPathSmootherPOV {
    int eType;
    Sphere SphereData;
    char traversalData[0x1c];
    float fCostFactor;
    BSPathSmootherPOV *pAvoidNode;
};

struct BSPathSmootherPOVTangent {
    AngleSinCos ExitAngle;
    AngleSinCos EntryAngle;
    int eSide;
};

struct BSPathSmootherPOVNode {
    BSPathSmootherPOVNode(const BSPathSmootherPOV *apPOV, int aeSide) : rPOV(apPOV), eDir(aeSide) {}
    unsigned __int64 GetKey() const { return reinterpret_cast<unsigned __int64>(rPOV) + eDir; }
    const BSPathSmootherPOV *rPOV;
    int eDir;
};

struct BSPathSmootherPOVLink {
    AngleSinCos ExitAngle;
    AngleSinCos EntryAngle;
    BSFastNavmeshEdgeLocation ExitLocation;
    BSFastNavmeshEdgeLocation EntryLocation;
};

template <class Node, class Link> class AStarNode {
public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
};

typedef AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> POVAStarNode;

template <class Node, class Link> struct CopyConstructNodeHelper {
    CopyConstructNodeHelper(void *apPool, const Node &arNode) : rHeap(apPool), rNodeData(&arNode) {}
    void *rHeap;
    const Node *rNodeData;
};

struct BSPathingLockData {
    virtual ~BSPathingLockData();
    volatile long uiRefCount;
};

struct BSPathSmootherRayCastParams {
    BSPathSmootherRayCastParams() : spActorLockData(0) {}
    BSPathSmootherRayCastParams(const BSPathSmootherRayCastParams &arOther)
        : fPreferredCostMultiplier(arOther.fPreferredCostMultiplier), spActorLockData(arOther.spActorLockData) {
        if (spActorLockData)
            _InterlockedIncrement(&spActorLockData->uiRefCount);
        ucTraversalFlags = arOther.ucTraversalFlags;
        IgnoreLocks = arOther.IgnoreLocks;
    }
    ~BSPathSmootherRayCastParams() {
        BSPathingLockData *pOld = spActorLockData;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    float fPreferredCostMultiplier;
    BSPathingLockData *spActorLockData;
    bool ucTraversalFlags;
    bool IgnoreLocks;
};

class IPathSmootherRayCast;

class PathSmootherActorWidthCast {
public:
    PathSmootherActorWidthCast(const BSPathSmootherRayCastParams &arParams, IPathSmootherRayCast &arRayCast,
                               float afRadius)
        : SmoothingParams(arParams), rCostComputingRaycast(arRayCast), fRadius(afRadius) {}
    BSPathSmootherRayCastParams SmoothingParams;
    IPathSmootherRayCast &rCostComputingRaycast;
    float fRadius;
};

class ISmoothingRayValidator {
public:
    virtual ~ISmoothingRayValidator();
    virtual bool ValidateZDelta(const BSPathSmootherPOV &arFrom, const BSPathSmootherPOV &arTo);
    virtual bool ValidateCastResult(const BSPathSmootherPOV &arPOV, const BSFastNavmeshEdgeLocation &arLocation);
};

class IPathSmootherTracker {
public:
    virtual ~IPathSmootherTracker();
    virtual void AddPOV();
    virtual void AddRayTest(const NiPoint3 &arStart, const NiPoint3 &arEnd, bool abValid);
    virtual void AddArcTest(const Sphere &arSphere, const AngleSinCosArc &arArc, bool abValid);
};

class BSPathingRequest {
public:
    bool IgnoreValidator() const { return QIgnoreValidatorA() || QIgnoreValidatorB(); }
    bool QIgnoreValidatorA() const { return (uiFlags & 4) != 0; }
    bool QIgnoreValidatorB() const { return (uiFlags & 8) != 0; }
    char requestData[0xc0];
    float fRadius;
    char castSettings[0x18];
    unsigned char uiFlags;
};

class BSPathSmootherPOVSearch;
class IPathingNodeGenerator;
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

extern void BSPathingRequest_GetSmoothingParameters(const BSPathingRequest *self, BSPathSmootherRayCastParams &arOutParams);
extern unsigned int FindValidTangents(const BSPathSmootherPOVNode &arParentPOVNode,
                                  const BSPathSmootherPOVLink &arParentPOVLink, const BSPathSmootherPOV &arThisPOV,
                                  BSPathSmootherPOVTangent *apOutTraversals);
extern bool PathSmootherActorWidthCast_CheckArcAgainstNavMesh(const PathSmootherActorWidthCast *self, const BSFastNavmeshEdgeLocation &arEntryLocation,
                          const Sphere &arSphere, const AngleSinCosArc &arArc,
                          BSFastNavmeshEdgeLocation &arReturnLocation);
extern bool BSPathingRequest_GetLargeCreature(const BSPathingRequest *self);
extern bool PathSmootherActorWidthCast_TripleCheckSegmentAgainstNavMesh(const PathSmootherActorWidthCast *self, const BSFastNavmeshEdgeLocation &arStartLocation,
                          const NiPoint3 &arEndLocation, BSFastNavmeshEdgeLocation &arReturnLocation,
                          bool abStartNode, bool abGoalNode, bool abIgnoreLeft, bool abIgnoreRight,
                          bool abAllowExtraRaycasts, float &arfRetCost);
extern bool PathSmootherActorWidthCast_DoubleCheckArcAgainstNavMesh(const PathSmootherActorWidthCast *self, const BSFastNavmeshEdgeLocation &arEntryLocation,
                          const Sphere &arSphere, const AngleSinCosArc &arArc);
extern bool BSPathSmootherPOVSearch_CheckSegmentAgainstAvoidNodes(BSPathSmootherPOVSearch *self, const BSPathSmootherPOV &arPrevPOV,
                          const BSPathSmootherPOV &arNextPOV, const NiPoint3 &arStart, const NiPoint3 &arGoal,
                          float &arfRetCost);
enum CREATE_ASTARNODE_RESULT { created, found, failed };
template <class Node, class Link, int Count> class AStarSearch {
protected:
    char searchState[16];
    char NodePool[0x58];
    char queueAndNodes[0x148];
};
extern CREATE_ASTARNODE_RESULT
AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> *self, unsigned __int64 aiKey,
              float afCost, const CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink> &arHelper,
              POVAStarNode *&arpRetNode);

class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void *pHeap;
        unsigned char Local[sizeof(void *)];
    } Buffer;
    void *GetBuffer() { return uiUsingInternalBuffer ? Buffer.Local : Buffer.pHeap; }
};

template <int N> class BSTSmallArrayHeapAllocator {
public:
    union {
        BSTSmallArrayHeapAllocatorCore Allocator;
        unsigned char Storage[N + sizeof(void *)];
    } ExtendedBuffer;
};

template <class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {
public:
    T *GetData() { return static_cast<T *>(this->ExtendedBuffer.Allocator.GetBuffer()); }
    __forceinline void Add(const T &arItem) {
        unsigned uiIndex;
        {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N * sizeof(T)>> functor(this);
            uiIndex = this->AddUninitialized(functor, this->ExtendedBuffer.Allocator.uiAllocSize, sizeof(T));
        }
        if (uiIndex != 0xffffffff)
            new (&GetData()[uiIndex]) T(arItem);
    }
};

class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
public:
    BSPathingRequest &rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    IPathSmootherRayCast &rPreferredRayCast;
    ISmoothingRayValidator &rRayValidator;
    IPathingNodeGenerator &rNodeGenerator;
    const BSScrapArray<BSFastNavmeshTriLocation> &rTriangles;
    const BSScrapArray<BSFastNavmeshEdgeHandle> &rEdges;
    BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
    BSScrapArray<BSPathSmootherPOV *> LeftPOVs;
    BSScrapArray<BSPathSmootherPOV *> RightPOVs;
    BSScrapArray<BSPathSmootherPOV *> AvoidNodePOVs;
    BSScrapArray<BSPathSmootherPOV *> StartEdgeHelperPOVs;
    BSScrapArray<BSPathSmootherPOV *> GoalEdgeHelperPOVs;
    BSScrapArray<BSPathSmootherPOV *> AvoidNodeHelpers;
    BSPathSmootherPOV *pStartPov;
    BSPathSmootherPOV *pGoalPov;
    IPathSmootherTracker *pTracker;

private:
    bool CheckAndAddNodeConnection(const POVAStarNode *apNode, const BSPathSmootherPOV &arPOV,
                                   BSTSmallArray<POVAStarNode *, 12> &arRetNodes);
};

// src: PC_PDB_2019 0x1424cf7a0
bool BSPathSmootherPOVSearch::CheckAndAddNodeConnection(const POVAStarNode *apNode, const BSPathSmootherPOV &arPOV,
                                                        BSTSmallArray<POVAStarNode *, 12> &arRetNodes) {
    const BSPathSmootherPOVNode &parent = apNode->NodeData;
    const BSPathSmootherPOVLink &parentLink = apNode->ParentLink;
    const BSPathSmootherPOV *pParentPOV = parent.rPOV;
    bool bparentNodeIsStart = pParentPOV->eType == ::BSPathSmootherPOV::POV_TYPE_START;
    bool bthisNodeIsGoal = arPOV.eType == ::BSPathSmootherPOV::POV_TYPE_GOAL;
    bool bIgnoreValidator = rRequest.IgnoreValidator();
    bool bres = true;
    if (&arPOV != pParentPOV && (bIgnoreValidator || rRayValidator.ValidateZDelta(*pParentPOV, arPOV))) {
        BSPathSmootherRayCastParams rayCastParams;
        BSPathingRequest_GetSmoothingParameters(&rRequest, rayCastParams);
        PathSmootherActorWidthCast actorCast(rayCastParams, rPreferredRayCast, rRequest.fRadius);
        BSPathSmootherPOVTangent nodeTraversals[2];
        unsigned uiCount = FindValidTangents(parent, parentLink, arPOV, nodeTraversals);
        bres = uiCount == 0;
        for (unsigned i = 0; i < uiCount; ++i) {
            const BSPathSmootherPOVTangent &tangent = nodeTraversals[i];
            AngleSinCosArc arcToTangent(bparentNodeIsStart ? AngleSinCos_AngleSinCos0 : parentLink.EntryAngle, tangent.ExitAngle,
                                        parent.eDir);
            // Q14: Copy the arc before taking the exit angle to preserve the order of the angle products.
            AngleSinCos exitAngle = AngleSinCosArc(arcToTangent).End;
            BSFastNavmeshEdgeLocation parentEntryLocation(parentLink.EntryLocation);
            bool bnodeIsValid = true;
            if (bparentNodeIsStart) {
                parentEntryLocation.Set(StartTriLocation);
            }
            BSFastNavmeshEdgeLocation exitLocation(parentEntryLocation);
            if (!bparentNodeIsStart) {
                bnodeIsValid =
                    PathSmootherActorWidthCast_CheckArcAgainstNavMesh(&actorCast, parentEntryLocation, pParentPOV->SphereData, arcToTangent, exitLocation);
                if (pTracker)
                    pTracker->AddArcTest(pParentPOV->SphereData, arcToTangent, bnodeIsValid);
                bnodeIsValid = bnodeIsValid && rRayValidator.ValidateCastResult(*pParentPOV, exitLocation);
            }
            BSFastNavmeshEdgeLocation entryLocation;
            float fsegmentCost = 0.0f;
            float favoidNodeCost = 0.0f;
            if (bnodeIsValid) {
                const NiPoint3 &center = arPOV.SphereData.Center;
                NiPoint3 entryLoc(center);
                AngleSinCos entryAngle(tangent.EntryAngle);
                entryLoc +=
                    NiPoint3(arPOV.SphereData.fRadius * entryAngle.fCos, arPOV.SphereData.fRadius * entryAngle.fSin, 0.0f);
                bool bHelper =
                    (pParentPOV->eType == ::BSPathSmootherPOV::POV_TYPE_START && arPOV.eType == ::BSPathSmootherPOV::POV_TYPE_NAVMESH_START_EDGE_HELPER) || (pParentPOV->eType == ::BSPathSmootherPOV::POV_TYPE_NAVMESH_GOAL_EDGE_HELPER && arPOV.eType == ::BSPathSmootherPOV::POV_TYPE_GOAL);
                bool bIgnoreLeft = bHelper && tangent.eSide == 0;
                bool bIgnoreRight = bHelper && tangent.eSide == 1;
                bnodeIsValid = PathSmootherActorWidthCast_TripleCheckSegmentAgainstNavMesh(&actorCast, exitLocation, entryLoc, entryLocation, bparentNodeIsStart, bthisNodeIsGoal,
                                       bIgnoreLeft, bIgnoreRight, BSPathingRequest_GetLargeCreature(&rRequest), fsegmentCost);
                if (pTracker)
                    pTracker->AddRayTest(exitLocation.Location, entryLoc, bnodeIsValid);
                if (bnodeIsValid && rRayValidator.ValidateCastResult(arPOV, entryLocation)) {
                    bnodeIsValid = bparentNodeIsStart ||
                             PathSmootherActorWidthCast_DoubleCheckArcAgainstNavMesh(&actorCast, parentEntryLocation, pParentPOV->SphereData, arcToTangent);
                    if (pTracker)
                        pTracker->AddArcTest(pParentPOV->SphereData, arcToTangent, bnodeIsValid);
                    if (bnodeIsValid && BSPathSmootherPOVSearch_CheckSegmentAgainstAvoidNodes(this, *apNode->NodeData.rPOV, arPOV, exitLocation.Location,
                                                entryLocation.Location, favoidNodeCost)) {
                        float fCost = apNode->fCost +
                                      arcToTangent.GetAngle() * pParentPOV->SphereData.fRadius * pParentPOV->fCostFactor +
                                      (fsegmentCost + favoidNodeCost) * arPOV.fCostFactor;
                        POVAStarNode *pnode = 0;
                        BSPathSmootherPOVNode newNode(&arPOV, tangent.eSide);
                        switch (AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(this, newNode.GetKey(), fCost,
                                              CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>(
                                                  NodePool, newNode),
                                              pnode)) {
                            case created: {
                                const NiPoint3 goal = pGoalPov->SphereData.Center;
                                pnode->fHeuristic = (arPOV.SphereData.Center - goal).Length() * 0.1f;
                            }
                            // Fall through to update the link for either result.
                            case ASTAR_MUST_SET_LINKDATA:
                                pnode->ParentLink.ExitLocation = exitLocation;
                                pnode->ParentLink.EntryLocation = entryLocation;
                                pnode->ParentLink.ExitAngle = exitAngle;
                                pnode->ParentLink.EntryAngle = entryAngle;
                                arRetNodes.Add(pnode);
                                break;
                        }
                        bres = true;
                    }
                }
            }
        }
    }
    return bres;
}
}   // namespace ns_BSPathSmootherPOVSearch_CheckAndAddNodeConnection
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424d0b20  bspathfinding/BSPathSmootherPOV.cpp:591
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_FindBestExitAngle {
// src: PC_PDB_2019 0x1424d0b20 (function name, parameters, locals, layouts of Sphere and AngleSinCos)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts of the navmesh types)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

struct AngleSinCos
{
    AngleSinCos() {}
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos(float afCos, float afSin) : fCos(afCos), fSin(afSin) {}
    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    int QQuadrant() const
    {
        int iQuadrant = 0;
        if (fSin < 0.0f)
            iQuadrant = 3;
        if (fCos < 0.0f)
            iQuadrant ^= 1;
        return iQuadrant;
    }

    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        float fOtherSin = arOther.fSin;
        float fThisSin = fSin;
        float fThisCos = fCos;
        float fOtherCos = arOther.fCos;
        return AngleSinCos(fOtherCos * fThisCos + fThisSin * fOtherSin, fOtherCos * fThisSin - fOtherSin * fThisCos);
    }

    bool operator<(const AngleSinCos& arOther) const
    {
        int iQuadrant = QQuadrant();
        int iOtherQuadrant = arOther.QQuadrant();
        if (iQuadrant < iOtherQuadrant)
            return true;
        if (iQuadrant == iOtherQuadrant)
        {
            if ((iQuadrant == 0 || iQuadrant == 3) && fSin < arOther.fSin)
                return true;
            if ((iQuadrant == 1 || iQuadrant == 2) && fSin > arOther.fSin)
                return true;
        }
        return false;
    }

    bool operator>(const AngleSinCos& arOther) const
    {
        int iQuadrant = QQuadrant();
        int iOtherQuadrant = arOther.QQuadrant();
        if (iQuadrant > iOtherQuadrant)
            return true;
        if (iQuadrant == iOtherQuadrant)
        {
            if ((iQuadrant == 0 || iQuadrant == 3) && fSin > arOther.fSin)
                return true;
            if ((iQuadrant == 1 || iQuadrant == 2) && fSin < arOther.fSin)
                return true;
        }
        return false;
    }

    float fCos;
    float fSin;
};

struct AngleSinCosArc
{
    AngleSinCosArc(const AngleSinCosArc& arRange) : Start(arRange.Start), End(arRange.End), Dir(arRange.Dir) {}
    AngleSinCosArc(AngleSinCos arStart, AngleSinCos arEnd, ANGLE_DIRECTION aeDir) : Start(arStart), End(arEnd), Dir(aeDir) {}

    bool WithinRange(const AngleSinCos& arAngle) const
    {
        const AngleSinCos& rFrom = Dir ? End : Start;
        const AngleSinCos& rTo = Dir ? Start : End;
        AngleSinCos angleDelta = arAngle - rFrom;
        AngleSinCos rangeDelta = rTo - rFrom;
        return !(rangeDelta < angleDelta);
    }

    void GetMidAngle(AngleSinCos& arOutMidAngle) const;

    AngleSinCos GetCWDelta() const
    {
        float fStartCos = Start.fCos;
        float fStartSin = Start.fSin;
        float fEndSin = End.fSin;
        float fEndCos = End.fCos;
        AngleSinCos kDelta;
        kDelta.fCos = fEndCos * fStartCos;
        kDelta.fSin = fEndCos * fStartSin;
        kDelta.fCos += fEndSin * fStartSin;
        kDelta.fSin -= fEndSin * fStartCos;
        return kDelta;
    }

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};




struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& rhs_) { BSFastNavmeshEdgeHandle::operator=(rhs_); Location = rhs_.Location; return *this; }
};

class BSNavmeshMath
{
public:
    struct CSIResults
    {
        int eType;
        float fParam1;
        NiPoint3 Point1;
        float fParam2;
        NiPoint3 Point2;
    };

    static bool CircleSegmentIntersection(const Sphere& arSphere, const Segment& arSegment, CSIResults& arResults);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        BSTArrayBase::InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    unsigned int QSize() const { return this->size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { const T* pData = static_cast<const T*>(this->data); return pData[auiIndex]; }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    template <class T1, class T2, class T3>
    unsigned int Add(T1 a1, T2 a2, T3 a3)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(a1, a2, a3);
        return uiIndex;
    }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiMoveCount = (this->size - auiIndex - auiCount) < auiCount ? (this->size - auiIndex - auiCount) : auiCount;
        BSTArrayBase::MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }
};

inline void Unitize(NiPoint2& arPoint)
{
    float fSqrLength = arPoint.x * arPoint.x;
    fSqrLength += arPoint.y * arPoint.y;
    float fLength = sqrtf(fSqrLength);
    if (fLength > 1e-06f)
    {
        float fRecip = 1.0f / fLength;
        arPoint.x *= fRecip;
        arPoint.y *= fRecip;
    }
    else
    {
        arPoint.x = 0.0f;
        arPoint.y = 0.0f;
    }
}

template <class T, class Compare, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, Compare& arCompare, unsigned int auiFirst, unsigned int auiLast);
template <class T, class Compare, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, Compare& arCompare, unsigned int auiFirst, unsigned int auiLast);

template <class T, class Compare, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, Compare& arCompare, unsigned int auiFirst, unsigned int auiLast)
{
    if (auiFirst < auiLast)
    {
        unsigned int uiPivot = ArrayPartitionRecursive(arArray, arCompare, auiFirst, auiLast);
        if (uiPivot > auiFirst)
            ArrayQuickSortRecursive(arArray, arCompare, auiFirst, uiPivot - 1);
        if (uiPivot < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, arCompare, uiPivot + 1, auiLast);
    }
}

extern const float AngleSinCos_AngleSinCos0;
extern const float AngleSinCos_AngleSinCos0_fSin;
int AngleArcStartSort(const AngleSinCosArc& arFirst, const AngleSinCosArc& arSecond);

namespace
{

// src: PC_PDB_2019 0x1424d0b20
bool FindBestExitAngle(const BSScrapArray<BSFastNavmeshEdgeLocation>& arClosestEdges, const Sphere& arActorSphere, AngleSinCos& arOutBestExitAngle)
{
    BSScrapArray<AngleSinCosArc> invalidArcsA(arClosestEdges.QSize());

    Segment edgeSegment;
    BSNavmeshMath::CSIResults results;
    for (unsigned int i = 0; i < arClosestEdges.QSize(); ++i)
    {
        if (!arClosestEdges[i].pNavMesh->GetEdgeVertices(arClosestEdges[i].usTriangle, arClosestEdges[i].iEdgeIndex, &edgeSegment.Start, &edgeSegment.End))
            continue;
        NiPoint2 edgeDir;
        edgeDir.x = edgeSegment.End.x - edgeSegment.Start.x;
        edgeDir.y = edgeSegment.End.y - edgeSegment.Start.y;
        NiPoint2 toEnd;
        toEnd.x = edgeSegment.End.x - arActorSphere.Center.x;
        toEnd.y = edgeSegment.End.y - arActorSphere.Center.y;
        if (toEnd.x * edgeDir.y - toEnd.y * edgeDir.x <= 0.0f)
            continue;

        BSNavmeshMath::CircleSegmentIntersection(arActorSphere, edgeSegment, results);
        switch (results.eType)
        {
        case 1:
            {
                NiPoint2 startDir;
                startDir.x = edgeSegment.Start.x - arActorSphere.Center.x;
                startDir.y = edgeSegment.Start.y - arActorSphere.Center.y;
                Unitize(startDir);
                invalidArcsA.Add(AngleSinCos(results.Point1.x, results.Point1.y), AngleSinCos(startDir.x, startDir.y), AD_CW);
            }
            break;
        case 2:
            {
                NiPoint2 endDir;
                endDir.x = edgeSegment.End.x - arActorSphere.Center.x;
                endDir.y = edgeSegment.End.y - arActorSphere.Center.y;
                Unitize(endDir);
                invalidArcsA.Add(AngleSinCos(endDir.x, endDir.y), AngleSinCos(results.Point1.x, results.Point1.y), AD_CW);
            }
            break;
        case 4:
            invalidArcsA.Add(AngleSinCos(results.Point2.x, results.Point2.y), AngleSinCos(results.Point1.x, results.Point1.y), AD_CW);
            break;
        case 5:
            {
                NiPoint2 startDir;
                NiPoint2 endDir;
                startDir.x = edgeSegment.Start.x - arActorSphere.Center.x;
                startDir.y = edgeSegment.Start.y - arActorSphere.Center.y;
                Unitize(startDir);

                endDir.x = edgeSegment.End.x - arActorSphere.Center.x;
                endDir.y = edgeSegment.End.y - arActorSphere.Center.y;
                Unitize(endDir);
                invalidArcsA.Add(AngleSinCos(endDir.x, endDir.y), AngleSinCos(startDir.x, startDir.y), AD_CW);
            }
            break;
        default:
            break;
        }
    }

    bool bValid = invalidArcsA.QSize() != 0;
    unsigned int uiArcCount = invalidArcsA.QSize();
    if (bValid)
    {
        bool bChanged;
        do
        {
            bChanged = false;
            for (unsigned int j = 0; j < uiArcCount && bValid; ++j)
            {
                for (unsigned int i = j + 1; i < uiArcCount && bValid; ++i)
                {
                    AngleSinCosArc& rArcI = invalidArcsA[i];
                    AngleSinCosArc& rArcJ = invalidArcsA[j];
                    bool bStartWithin = rArcJ.WithinRange(rArcI.Start);
                    bool bEndWithin = rArcJ.WithinRange(rArcI.End);
                    if (bStartWithin && !bEndWithin)
                    {
                        invalidArcsA[j].End = rArcI.End;
                    }
                    else if (bStartWithin && bEndWithin)
                    {
                        const AngleSinCos& rJStart = rArcJ.Start;
                        AngleSinCos startDelta = rArcI.Start - rJStart;
                        AngleSinCos endDelta = rArcI.End - rJStart;
                        if (startDelta < endDelta)
                        {
                            bValid = false;
                            continue;
                        }
                    }
                    else if (bEndWithin)
                    {
                        rArcJ.Start = rArcI.Start;
                    }
                    else
                    {
                        continue;
                    }
                    invalidArcsA.RemoveFast(i, 1);
                    uiArcCount = invalidArcsA.QSize();
                    --i;
                    bChanged = true;
                }
            }
        } while (bChanged && bValid);

        if (bValid)
        {
            if (uiArcCount > 1)
                ArrayQuickSort(invalidArcsA, AngleArcStartSort, 0, uiArcCount - 1);

            BSScrapArray<AngleSinCosArc> validArcs(invalidArcsA.QSize());
            {
                unsigned int i = 0;
                for (; i < invalidArcsA.QSize() - 1; ++i)
                    validArcs.Add(AngleSinCosArc(invalidArcsA[i].End, invalidArcsA[i + 1].Start, AD_CW));
                validArcs.Add(AngleSinCosArc(invalidArcsA[i].End, invalidArcsA[0].Start, AD_CW));
            }

            AngleSinCos largestArcDelta(AngleSinCos_AngleSinCos0, AngleSinCos_AngleSinCos0_fSin);
            unsigned int uiBestIndex = 0xFFFFFFFF;
            for (unsigned int k = 0; k < validArcs.QSize(); ++k)
            {
                AngleSinCos delta = validArcs[k].GetCWDelta();
                if (delta > largestArcDelta)
                {
                    largestArcDelta = delta;
                    uiBestIndex = k;
                }
            }
            bValid = uiBestIndex != 0xFFFFFFFF;
            if (bValid)
                validArcs[uiBestIndex].GetMidAngle(arOutBestExitAngle);
        }
    }
    return bValid;
}

}
}   // namespace ns_FindBestExitAngle
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
