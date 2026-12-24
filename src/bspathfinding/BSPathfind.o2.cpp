// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x142495f60
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshRaycast_Cast_BSPathfind_2 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, const NiPoint3& location, float& z) const;
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle_BSFastNavmeshEdgeHandle(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle, keeping smart pointers to the navmeshes.
// src: modding community (Buffout 4 PDB)
template<class T> class BSScrapArray;
template<class T, template<class> class RefCount> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;

struct FindMatchingEdgeFunctorKeepSmartPointers {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return FindMatchingEdgeFunctorKeepSmartPointers_operator_call(edge, matchingEdge);
    }

    BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >& rKeepMeshes;
    // FindMatchingEdgeFunctorKeepSmartPointers::operator()  // src: modding community (Buffout 4 PDB)
    bool FindMatchingEdgeFunctorKeepSmartPointers_operator_call(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class CheckLineOfSightFilter {
public:
    virtual ~CheckLineOfSightFilter();
    virtual bool CanCross(BSFastNavmeshEdgeLocation& arFrom, BSFastNavmeshEdgeHandle& arTo) = 0;
};

namespace {
class CheckLineOfSightFilterAdapter {
public:
    bool operator()(BSFastNavmeshEdgeLocation& arFrom, BSFastNavmeshEdgeHandle& arTo, EDGE_EXTRA_INFO_TYPE aeType)
    {
        bool bResult = !pFilter || pFilter->CanCross(arFrom, arTo);
        if (bResult) {
            bResult = aeType != 1;
        }
        return bResult;
    }
    CheckLineOfSightFilter* pFilter;
};
}

class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
// src: PC_PDB_2019 0x142495f60
template<class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = rStartLocation.navmesh != NULL;
    if (success) {
        NiPoint3 position = rStartLocation.location;
        NiPoint3 target = rGoalLocation;
        BSFastNavmeshEdgeLocation current = rStartLocation;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            result.navmesh->ComputeTriangleZForLocation(result.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorKeepSmartPointers, CheckLineOfSightFilterAdapter>(FindMatchingEdgeFunctorKeepSmartPointers&, CheckLineOfSightFilterAdapter&, BSFastNavmeshEdgeLocation&);


}   // namespace ns_BSNavmeshRaycast_Cast_BSPathfind_2
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142496400
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshRaycast_Cast_BSPathfind_3 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Fraction by which a crossing point is pulled towards the next triangle's centre.
static const float fEdgeNudge = 0.01f;

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_NONE = -1,
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE = 1
};

struct BSNavmeshTriangle
{
    unsigned short usVertices[3];
    unsigned short usTriangles[3];
    unsigned char pad0C[8];
    unsigned char ucFlags;
    unsigned char pad15[3];
};

class BSNavmesh;

struct BSFastNavmeshTriangleHandle
{
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriangleHandle() {}
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& arOther) : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle) {}
    BSFastNavmeshTriangleHandle& operator=(const BSFastNavmeshTriangleHandle& arOther)
    {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriangleHandle
{
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
};

class BSNavmesh
{
public:
    int FindExitEdge(unsigned short ausTriangle, const NiPoint3& arStart, const NiPoint3& arEnd, NiPoint3& arOut);
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatch);
    bool GetEdgeVertices(unsigned short ausTriangle, int aiEdge, NiPoint3* apVert0, NiPoint3* apVert1);
    bool ComputeTriangleZForLocation(unsigned short ausTriangle, const NiPoint3& arLocation, float& arZ) const;

    unsigned char pad00[0x10];
    NiPoint3* pVertices;
    unsigned char pad18[0x10];
    BSNavmeshTriangle* pTriangles;
};

class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arA, const NiPoint3& arB, const NiPoint3& arC, const NiPoint3& arD, float& arT);
};

class PathSmootherAddNodeForLargeZDeltaFunctor
{
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType);
};

struct EdgeFilterFunctor_NoLedgesNoWater
{
    unsigned char ucFlags;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType)
    {
        const BSNavmeshTriangle* pFrom = arEdge.pNavmesh ? &arEdge.pNavmesh->pTriangles[arEdge.usTriangle] : 0;
        const BSNavmeshTriangle* pTo = arMatch.pNavmesh ? &arMatch.pNavmesh->pTriangles[arMatch.usTriangle] : 0;
        if (!pFrom || !pTo)
            return false;

        bool bFromBlocked = ((pFrom->ucFlags >> 2) & 1) != 0;
        bool bToBit0 = (pTo->ucFlags & 1) != 0;
        bool bToBlocked = ((pTo->ucFlags >> 2) & 1) != 0;
        bool bToBit4 = ((pTo->ucFlags >> 4) & 1) != 0;
        bool bAllowBit0 = ((ucFlags >> 4) & 1) == 0;
        bool bAllowBit4 = ((ucFlags >> 3) & 1) != 0;

        if (aeType != EDGE_EXTRA_INFO_NONE && aeType != EDGE_EXTRA_INFO_PORTAL)
            return false;
        if (bFromBlocked || bToBlocked)
            return false;
        if (!bAllowBit0 && bToBit0)
            return false;
        if (!bAllowBit4 && bToBit4)
            return false;
        return true;
    }
};

class NavmeshEdgeValidator
{
public:
    virtual void Unk00();
    virtual bool Validate(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch);
};

struct CheckLineOfSightFilterAdapter
{
    NavmeshEdgeValidator* pValidator;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch)
    {
        return !pValidator || pValidator->Validate(arEdge, arMatch);
    }
};

template <class Filter, class AddNode, class LineOfSight>
struct EdgeTraversal3FunctorWrapper
{
    Filter* pFilter;
    AddNode* pAddNode;
    LineOfSight* pLineOfSight;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType)
    {
        bool bResult = (*pFilter)(arEdge, arMatch, aeType) && (*pAddNode)(arEdge, arMatch, aeType) && (*pLineOfSight)(arEdge, arMatch);
        if (bResult)
            bResult = aeType != EDGE_EXTRA_INFO_LEDGE;
        return bResult;
    }
};

struct FindMatchingEdgeFunctorUseHandles
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatch)
    {
        return BSNavmesh::GetMatchingEdge(arEdge, arMatch);
    }
};

class BSNavmeshRaycast
{
public:
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;

};

typedef EdgeTraversal3FunctorWrapper<EdgeFilterFunctor_NoLedgesNoWater, PathSmootherAddNodeForLargeZDeltaFunctor, CheckLineOfSightFilterAdapter> TraverseFunctor;

// src: PC_PDB_2019 0x142496400
bool BSNavmeshRaycast_Cast_BSPathfind_3(BSNavmeshRaycast& arRay, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool bSuccess = arRay.rStartLocation.pNavmesh != 0;
    if (bSuccess)
    {
        NiPoint3 rayStart = arRay.rStartLocation.Location;
        NiPoint3 rayEnd = arRay.rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = arRay.rStartLocation;
        unsigned int uiCount = 0;

        do
        {
            hcurrentEdge.iEdge = hcurrentEdge.pNavmesh->FindExitEdge(hcurrentEdge.usTriangle, rayStart, rayEnd, hcurrentEdge.Location);
            if (hcurrentEdge.iEdge == -1)
                break;
            bSuccess = ++uiCount < 1000;
            if (!bSuccess)
                break;

            EDGE_EXTRA_INFO_TYPE eType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            bSuccess = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, eType);
            if (!bSuccess)
                break;

            if (eType != EDGE_EXTRA_INFO_NONE)
            {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                bSuccess = hmatchingEdge.pNavmesh->GetEdgeVertices(hmatchingEdge.usTriangle, hmatchingEdge.iEdge, &edgeVert0, &edgeVert1);
                if (!bSuccess)
                    break;

                float fsegmentParameter = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, fsegmentParameter);
                if (fsegmentParameter > 1.0f)
                    fsegmentParameter = 1.0f;
                else if (!(fsegmentParameter >= 0.0f))
                    fsegmentParameter = 0.0f;

                NiPoint3 edgeDir = edgeVert1 - edgeVert0;
                rayStart = edgeDir * fsegmentParameter + edgeVert0;

                BSNavmesh* pNavmesh = hmatchingEdge.pNavmesh;
                const BSNavmeshTriangle& rTri = pNavmesh->pTriangles[hmatchingEdge.usTriangle];
                NiPoint3 center = pNavmesh->pVertices[rTri.usVertices[0]];
                center += pNavmesh->pVertices[rTri.usVertices[1]];
                center += pNavmesh->pVertices[rTri.usVertices[2]];
                center *= 0.333333f;
                center -= rayStart;
                center *= fEdgeNudge;
                rayStart += center;

                NiPoint3 toEnd = rayEnd - rayStart;
                if (!(toEnd.y * edgeDir.x - toEnd.x * edgeDir.y > 0.0f))
                    rayEnd = rayStart;
            }

            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.iEdge != -1);

        arOutLocation = hcurrentEdge;
        if (bSuccess)
        {
            arOutLocation.iEdge = -1;
            float ftriZ = rayEnd.z;
            hcurrentEdge.pNavmesh->ComputeTriangleZForLocation(hcurrentEdge.usTriangle, rayEnd, ftriZ);
            arOutLocation.Location = NiPoint3(rayEnd.x, rayEnd.y, ftriZ);
        }
    }
    return bSuccess;
}
}   // namespace ns_BSNavmeshRaycast_Cast_BSPathfind_3
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
