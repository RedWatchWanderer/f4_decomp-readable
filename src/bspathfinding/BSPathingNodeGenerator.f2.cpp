// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSPathSmootherPOV.h"
#include "types/Sphere.h"

// @f4 0x142557be0  bspathfinding/BSPathingNodeGenerator.cpp:544
struct GroundPathRayValidator;


// src: RTTI (slot 2 of GroundPathRayValidator's vtable); the function's name is not known. Accepts the step when the
// height of the end point (+0x20) differs from the start point's (+0xC) by less than the tolerance real_43340000.
bool GroundPathRayValidator_ValidateCastResult(GroundPathRayValidator* object, const BSPathSmootherPOV* arDestinationPOV, const BSFastNavmeshEdgeLocation* arCastEndLocation)
{
    return !(fabsf(arCastEndLocation->Location.z - arDestinationPOV->SphereData.Center.z) >= 180.0f);
}

// @f4 0x142557f50  bspathfinding/BSPathingNodeGenerator.cpp:333
namespace ns_PathSmootherAddNodeForWaterPath_operator_call {
struct NiPoint3 { float x, y, z; };

struct BSFastNavmeshEdgeLocation
{
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& o)
        : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle), iEdgeIndex(o.iEdgeIndex)
    {
        Location.x = o.Location.x;
        Location.y = o.Location.y;
        Location.z = o.Location.z;
    }

    void* pNavMesh;               // 0x00
    uint16_t usTriangle;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t iEdgeIndex;             // 0x10
    uint32_t pad14;
    NiPoint3 Location;     // 0x18
};

bool BSNavmeshMath_SnapPointToPlane(const NiPoint3* pos, void* a, void* b, float* out);
bool BSNavmesh_ComputeTriangleZForLocation(void* target, uint16_t id, const NiPoint3* pos, float* out);
void BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void* self, const BSFastNavmeshEdgeLocation* element);

class Owner
{
public:
    char pad[0x40];
    void* first;    // 0x40
    void* second;   // 0x48
    bool PathSmootherAddNodeForWaterPath_operator_call(const BSFastNavmeshEdgeLocation* arSource);
};

bool Owner::PathSmootherAddNodeForWaterPath_operator_call(const BSFastNavmeshEdgeLocation* arSource)
{
    BSFastNavmeshEdgeLocation intersectionLoc(*arSource);
    float fplaneZ = intersectionLoc.Location.z;
    float fnavmeshZ = intersectionLoc.Location.z;
    if (BSNavmeshMath_SnapPointToPlane(&intersectionLoc.Location, first, second, &fplaneZ)
        && BSNavmesh_ComputeTriangleZForLocation(arSource->pNavMesh, arSource->usTriangle, &arSource->Location, &fnavmeshZ)
        && fplaneZ < fnavmeshZ)
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(this, &intersectionLoc);
    return true;
}
}   // namespace ns_PathSmootherAddNodeForWaterPath_operator_call

// @f4 0x142559400  bspathfinding/BSNavmeshRaycast.h:78
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmeshRaycast_Cast_PathSmootherAddNodeForWaterPath {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    char ucTraversalFlags;
};

class BSNavmesh {
public:
    char pad0[0x10];
    NiPoint3* Vertices_pBuffer;
    char pad1[0x10];
    BSNavmeshTriangle* Triangles_pBuffer;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    __declspec(align(8)) int iEdgeIndex;
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& o) : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle), iEdgeIndex(o.iEdgeIndex) {}
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) { pNavMesh = o.pNavMesh; usTriangle = o.usTriangle; iEdgeIndex = o.iEdgeIndex; return *this; }
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& o) : BSFastNavmeshEdgeHandle(o), location(o.location) {}
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& o) { BSFastNavmeshEdgeHandle::operator=(o); location = o.location; return *this; }
};

struct BSNavmeshRaycast {
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;

    template <class FindMatchingEdgeFunctor, class TraverseFunctor>
    bool Cast(FindMatchingEdgeFunctor& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation);
};


class PathSmootherAddNodeForWaterPath {
public:
    char nodes[0x40];
    const NiPoint3* pointOnPlane;
    const NiPoint3* planeNormal;
};

extern int BSNavmesh_FindExitEdge(BSNavmesh *self, unsigned short aTriIndex, class NiPoint3 const & arRayStart, class NiPoint3 const & arRayEnd, class NiPoint3 & arOUTIntersectionPoint);
extern int BSNavmesh_GetEdgeType(struct BSFastNavmeshEdgeHandle const & arEdge);
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(struct BSFastNavmeshEdgeHandle const & arThisEdge, struct BSFastNavmeshEdgeHandle & arRetOtherEdge);
extern bool BSNavmeshMath_SnapPointToPlane(class NiPoint3 const & arPoint, class NiPoint3 const & arPointOnPlane, class NiPoint3 const & arPlaneNormal, float & arfOutPlaneZ);
extern bool BSNavmesh_ComputeTriangleZForLocation(BSNavmesh const *self, unsigned short ausTriangleIndex, class NiPoint3 const & arLocation, float & arfRetZCoord);
extern unsigned int BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void *self, struct BSFastNavmeshEdgeLocation const & aValue);
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *self, unsigned short ausTriIndex, int aiEdgeIndex, class NiPoint3 * apRetVert1, class NiPoint3 * apRetVert2);
extern bool BSNavmeshMath_LineSegmentToLine2DIntersection(class NiPoint3 const & arSegment1, class NiPoint3 const & arSegment2, class NiPoint3 const & arLine1, class NiPoint3 const & arLine2, float & arfReturnParameter);

extern float BSNavmeshRaycast_fEpsilonSC;

// src: PC_PDB_2019 0x142559400
template <class FindMatchingEdgeFunctor, class TraverseFunctor>
bool BSNavmeshRaycast::Cast(FindMatchingEdgeFunctor& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool bres = rStartLocation.pNavMesh != 0;
    if (bres) {
        NiPoint3 rayStart = rStartLocation.location;
        NiPoint3 rayEnd = rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = rStartLocation;
        BSFastNavmeshEdgeHandle hmatchingEdge;
        NiPoint3 edgeVert1;
        NiPoint3 edgeVert0;
        float fsegmentParameter;
        float ftriZ;
        unsigned int uisafetyCounter = 0;
        do {
            hcurrentEdge.iEdgeIndex = BSNavmesh_FindExitEdge(hcurrentEdge.pNavMesh, hcurrentEdge.usTriangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.iEdgeIndex == -1)
                break;
            bres = ++uisafetyCounter < 1000;
            if (!bres)
                break;
            int type = BSNavmesh_GetEdgeType(hcurrentEdge);
            if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hcurrentEdge, hmatchingEdge)) {
                bres = false;
                break;
            }
            BSFastNavmeshEdgeLocation loc = hcurrentEdge;
            float planeZ = hcurrentEdge.location.z;
            ftriZ = hcurrentEdge.location.z;
            if (BSNavmeshMath_SnapPointToPlane(loc.location, *arTraverseFunctor.pointOnPlane, *arTraverseFunctor.planeNormal, planeZ)
                && BSNavmesh_ComputeTriangleZForLocation(hcurrentEdge.pNavMesh, hcurrentEdge.usTriangle, hcurrentEdge.location, ftriZ)
                && planeZ < ftriZ)
                BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(&arTraverseFunctor, loc);
            bres = true;
            if (type != -1) {
                bres = BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.pNavMesh, hmatchingEdge.usTriangle, hmatchingEdge.iEdgeIndex, &edgeVert0, &edgeVert1);
                if (!bres)
                    break;
                fsegmentParameter = 0.5f;
                BSNavmeshMath_LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, fsegmentParameter);
                if (fsegmentParameter > 1.0f)
                    fsegmentParameter = 1.0f;
                else if (fsegmentParameter < 0.0f)
                    fsegmentParameter = 0.0f;
                NiPoint3 d = edgeVert1 - edgeVert0;
                rayStart = edgeVert0 + d * fsegmentParameter;
                const BSNavmeshTriangle& tri = hmatchingEdge.pNavMesh->Triangles_pBuffer[hmatchingEdge.usTriangle];
                const NiPoint3* verts = hmatchingEdge.pNavMesh->Vertices_pBuffer;
                NiPoint3 c = verts[tri.Vertices[0]]; c += verts[tri.Vertices[1]]; c += verts[tri.Vertices[2]]; c *= 0.333333f;
                rayStart = (c - rayStart) * BSNavmeshRaycast_fEpsilonSC + rayStart;
                NiPoint3 r = rayEnd - rayStart; float cross = r.y * d.x - r.x * d.y;
                if (!(cross > 0.0f))
                    rayEnd = rayStart;
            }
            hcurrentEdge.pNavMesh = hmatchingEdge.pNavMesh;
            hcurrentEdge.usTriangle = hmatchingEdge.usTriangle;
            hcurrentEdge.iEdgeIndex = hmatchingEdge.iEdgeIndex;
        } while (hcurrentEdge.iEdgeIndex != -1);
        arOutLocation = hcurrentEdge;

        if (bres) {
            arOutLocation.iEdgeIndex = -1;
            fsegmentParameter = rayEnd.z;
            BSNavmesh_ComputeTriangleZForLocation(arOutLocation.pNavMesh, arOutLocation.usTriangle, rayEnd, fsegmentParameter);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = fsegmentParameter;
        }
    }
    return bres;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, PathSmootherAddNodeForWaterPath>(FindMatchingEdgeFunctorUseHandles&, PathSmootherAddNodeForWaterPath&, BSFastNavmeshEdgeLocation&);
}   // namespace ns_BSNavmeshRaycast_Cast_PathSmootherAddNodeForWaterPath
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
