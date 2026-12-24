// Functions of bspathfinding/BSPathSmootherRayCast in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14252b0d0
namespace ns_BSNavmeshRaycast_Cast_BSPathSmootherRayCast {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    float height;
    uint32_t edgeFlags;
    uint8_t unknownFlag : 1;
    uint8_t preferred : 1;
    uint8_t otherFlags : 6;
    uint8_t extraFlags;
    uint16_t coverFlags;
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
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshTriangle* GetTriangle(uint16_t index) { return &static_cast<BSNavmeshTriangle*>(triangles.data)[index]; }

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

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// Decides edge by edge whether a path may cross.  src: modding community (Buffout 4 PDB)
struct EdgeFilterFunctor {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return EdgeFilterFunctor_operator_call(from, to, edgeType);
    }

    // EdgeFilterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    bool EdgeFilterFunctor_operator_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

namespace {
// A triangle is preferred when its preferred flag is set.  src: modding community (Buffout 4 PDB)
struct FlaggedPreferredTrianglesArePreferredFunctor {
    bool operator()(BSNavmeshTriangle& triangle) { return triangle.preferred; }
};

// Passes each edge to an edge filter and, along the way, sums the length walked, with the stretches through preferred
// triangles weighted.  src: modding community (Buffout 4 PDB)
template <class IsPreferredFunctor, class EdgeFilter>
struct PathSmootherCountPreferredPercentFunctor {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        bool canCross = edgeFilter(from, to, edgeType);
        BSNavmeshTriangle* triangle = to.navmesh->GetTriangle(to.triangle);
        if (canCross && triangle) {
            bool preferred = isPreferred(*triangle);
            if (preferred != lastPreferred) {
                NiPoint3 offset = from.location - lastLocation;
                float distance = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
                lastLocation = from.location;
                float weight = lastPreferred ? preferredWeight : 1.0f;
                lastPreferred = preferred;
                weightedLength += weight * distance;
            }
        }
        return canCross;
    }

    EdgeFilter& edgeFilter;
    IsPreferredFunctor& isPreferred;
    NiPoint3 lastLocation;
    float weightedLength;
    float preferredWeight;
    bool lastPreferred;
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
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
            current.navmesh->ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, PathSmootherCountPreferredPercentFunctor<FlaggedPreferredTrianglesArePreferredFunctor, EdgeFilterFunctor>>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, PathSmootherCountPreferredPercentFunctor<FlaggedPreferredTrianglesArePreferredFunctor, EdgeFilterFunctor>& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_BSPathSmootherRayCast

// @f4 0x14252d4e0
namespace ns_PathSmootherCountPreferredPercentFunctor_operator_call_BSPathSmootherRayCast {
// One navmesh triangle (24 bytes); only what this function needs.
struct BSNavmeshTriangle {
    unsigned short ausVertices[3];        // 0x00
    unsigned short ausEdges[3];           // 0x06
    float fCoverValue;                    // 0x0c
    unsigned int uiCoverFlags;            // 0x10
    unsigned char ucFlags;                // 0x14 (bit 1: preferred, reasoned)
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                    // 0x18
};

enum EDGE_EXTRA_INFO_TYPE { EDGE_EXTRA_INFO_NONE = -1 };

// src: PC_PDB_2019 (class key)
struct EdgeFilterFunctor {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);   // 0x14252d6b0
};

namespace {

// Whether a triangle is flagged preferred.  src: PC_PDB_2019 (name)
struct FlaggedPreferredTrianglesArePreferredFunctor {
    bool operator()(const BSNavmeshTriangle& arTriangle) const { return (arTriangle.ucFlags >> 1) & 1; }
};

// Counts how much of a smoothed path runs over preferred triangles.  src: PC_PDB_2019 (name); field names reasoned
template <class PREFERRED, class FILTER>
class PathSmootherCountPreferredPercentFunctor {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    FILTER* pFilter;                      // 0x00
    void* pUnknown08;                     // 0x08
    NiPoint3 kLastLocation;               // 0x10
    float fPreferredLength;               // 0x1c
    float fPreferredWeight;               // 0x20
    bool bLastPreferred;                  // 0x24
};

// src: PC_PDB_2019 0x14252d4e0
template <>
bool PathSmootherCountPreferredPercentFunctor<FlaggedPreferredTrianglesArePreferredFunctor, EdgeFilterFunctor>::operator()(
    const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    bool bResult = (*pFilter)(arSource, arDest, aEdgeType);
    const BSNavmeshTriangle* pTriangle = &arDest.pNavmesh->pTriangles[arDest.usTriangle];
    if (bResult && pTriangle) {
        bool bPreferred = FlaggedPreferredTrianglesArePreferredFunctor()(*pTriangle);
        if (bPreferred != bLastPreferred) {
            float fDX = arSource.Location.x - kLastLocation.x;
            float fDY = arSource.Location.y - kLastLocation.y;
            float fDZ = arSource.Location.z - kLastLocation.z;
            float fDistance = sqrtf(fDX * fDX + fDY * fDY + fDZ * fDZ);
            NiPoint3& rLast = kLastLocation;   // Q14: written through a reference, as the game's reload of bLastPreferred shows
            rLast.x = arSource.Location.x;
            rLast.y = arSource.Location.y;
            rLast.z = arSource.Location.z;
            fPreferredLength += (bLastPreferred ? fPreferredWeight : 1.0f) * fDistance;
            bLastPreferred = bPreferred;
        }
    }
    return bResult;
}

} // namespace
}   // namespace ns_PathSmootherCountPreferredPercentFunctor_operator_call_BSPathSmootherRayCast

// @f4 0x14252d5c0
namespace ns_PathSmootherCountPreferredPercentFunctor_operator_call_BSPathSmootherRayCast_2 {
// One navmesh triangle (24 bytes); only what this function needs.
struct BSNavmeshTriangle {
    unsigned short ausVertices[3];        // 0x00
    unsigned short ausEdges[3];           // 0x06
    float fCoverValue;                    // 0x0c
    unsigned int uiCoverFlags;            // 0x10
    unsigned char ucFlags;                // 0x14 (bit 1: preferred, reasoned)
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                    // 0x18
};

enum EDGE_EXTRA_INFO_TYPE { EDGE_EXTRA_INFO_NONE = -1 };

// src: PC_PDB_2019 (class key)
struct EdgeFilterFunctor {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);   // 0x14252d6b0
};

namespace {

// Whether a triangle lies on the given path.  src: PC_PDB_2019 (name)
class PathTriangleArePreferredFunctor {
public:
    bool IsPreferred(const BSFastNavmeshTriHandle& arHandle, const BSNavmeshTriangle& arTriangle);
};

// Counts how much of a smoothed path runs over preferred triangles.  src: PC_PDB_2019 (name); field names reasoned
template <class PREFERRED, class FILTER>
class PathSmootherCountPreferredPercentFunctor {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    FILTER* pFilter;                      // 0x00
    PREFERRED* pPreferred;                // 0x08
    NiPoint3 kLastLocation;               // 0x10
    float fPreferredLength;               // 0x1c
    float fPreferredWeight;               // 0x20
    bool bLastPreferred;                  // 0x24
};

// src: PC_PDB_2019 0x14252d5c0
template <>
bool PathSmootherCountPreferredPercentFunctor<PathTriangleArePreferredFunctor, EdgeFilterFunctor>::operator()(
    const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    bool bResult = (*pFilter)(arSource, arDest, aEdgeType);
    const BSNavmeshTriangle* pTriangle = &arDest.pNavmesh->pTriangles[arDest.usTriangle];
    if (bResult && pTriangle) {
        bool bPreferred = pPreferred->IsPreferred(arDest, *pTriangle);
        if (bPreferred != bLastPreferred) {
            float fDX = arSource.Location.x - kLastLocation.x;
            float fDY = arSource.Location.y - kLastLocation.y;
            float fDZ = arSource.Location.z - kLastLocation.z;
            float fDistance = sqrtf(fDX * fDX + fDY * fDY + fDZ * fDZ);
            NiPoint3& rLast = kLastLocation;   // Q14: written through a reference, as the game's reload of bLastPreferred shows
            rLast.x = arSource.Location.x;
            rLast.y = arSource.Location.y;
            rLast.z = arSource.Location.z;
            fPreferredLength += (bLastPreferred ? fPreferredWeight : 1.0f) * fDistance;
            bLastPreferred = bPreferred;
        }
    }
    return bResult;
}

} // namespace
}   // namespace ns_PathSmootherCountPreferredPercentFunctor_operator_call_BSPathSmootherRayCast_2
