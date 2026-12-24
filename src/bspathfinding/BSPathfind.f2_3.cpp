// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424969c0
namespace ns_BSPathing_CheckTangents_FindMatchingEdgeFunctorKeepSmartPointers {
struct BSNavmesh;
struct __declspec(align(16)) Direction { float x, y, z, w; };
struct TriangleHandle { BSNavmesh* mesh; unsigned short triangle; };
struct PathPoint { TriangleHandle face; NiPoint3 position; };
struct TriangleEdge {
    TriangleHandle face;
    int edgeIndex;
};
struct NavLocation : TriangleEdge {
    NiPoint3 position;
    NavLocation() {}
    NavLocation(const PathPoint& src) {
        face.mesh = src.face.mesh;
        face.triangle = src.face.triangle;
        edgeIndex = -1;
        position.x = src.position.x;
        position.y = src.position.y;
        position.z = src.position.z;
    }
};
struct NavSegment { const NavLocation& start; const NiPoint3& end; };
struct TraversalContext;
typedef bool (*TraversalFilter)(const NavLocation&, const NavLocation&, int);
extern bool TangentScalerEdgeTraversalFunctor(const NavLocation&, const NavLocation&, int);
extern bool BSNavmeshRaycast_Cast_bool(const NavSegment&, TraversalContext&, TraversalFilter, NavLocation&);

void BSPathing_CheckTangents_FindMatchingEdgeFunctorKeepSmartPointers(void*, float scale, TraversalContext& context, const PathPoint& first,
                   const Direction& firstDir, float firstScale, const PathPoint& second,
                   const Direction& secondDir, float secondScale, float& firstLength, float& secondLength) {
    NavLocation start(first), end(second);
    NavLocation front(first), back(second), intersection;
    NavSegment crossing = {front, back.position};
    firstLength = scale * firstScale;
    secondLength = scale * secondScale;
    for (unsigned attempt = 0; attempt < 3; ++attempt) {
        if (firstScale != 0.0f) {
            NiPoint3 goal = {firstDir.x, firstDir.y, firstDir.z};
            float span = firstLength * 0.3333f;
            goal.x *= span;
            goal.y *= span;
            goal.z *= span;
            goal.x += start.position.x;
            goal.y += start.position.y;
            goal.z += start.position.z;
            NavSegment ray = {start, goal};
            if (!BSNavmeshRaycast_Cast_bool(ray, context, TangentScalerEdgeTraversalFunctor, front)) {
                float dx = front.position.x - first.position.x;
                float dy = front.position.y - first.position.y;
                float limit = sqrtf(dx * dx + dy * dy) * 3.0f;
                firstLength = firstLength < limit ? firstLength : limit;
            }
        }
        if (secondScale != 0.0f) {
            NiPoint3 goal = {secondDir.x, secondDir.y, secondDir.z};
            float span = secondLength * 0.3333f;
            goal.x *= span;
            goal.y *= span;
            goal.z *= span;
            goal.x += end.position.x;
            goal.y += end.position.y;
            goal.z += end.position.z;
            NavSegment ray = {end, goal};
            if (!BSNavmeshRaycast_Cast_bool(ray, context, TangentScalerEdgeTraversalFunctor, back)) {
                float dx = back.position.x - second.position.x;
                float dy = back.position.y - second.position.y;
                float limit = sqrtf(dx * dx + dy * dy) * 3.0f;
                secondLength = secondLength < limit ? secondLength : limit;
            }
        }
        if (BSNavmeshRaycast_Cast_bool(crossing, context, TangentScalerEdgeTraversalFunctor, intersection)) return;
        firstLength *= 0.5f;
        secondLength *= 0.5f;
    }
    firstLength = 0.0f;
    secondLength = 0.0f;
}
}   // namespace ns_BSPathing_CheckTangents_FindMatchingEdgeFunctorKeepSmartPointers
