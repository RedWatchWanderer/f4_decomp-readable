// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424969c0  bspathfinding/BSPathfind.cpp:2543
struct BSNavmesh;
struct __declspec(align(16)) Direction { float x, y, z, w; };
struct TriangleHandle { BSNavmesh* mesh; unsigned short triangle; };
struct PathPoint { TriangleHandle face; NiPoint3 Location; };
struct TriangleEdge {
    TriangleHandle face;
    int edgeIndex;
};
struct NavLocation : TriangleEdge {
    NiPoint3 Location;
    NavLocation() {}
    NavLocation(const PathPoint& src) {
        face.mesh = src.face.mesh;
        face.triangle = src.face.triangle;
        edgeIndex = -1;
        Location.x = src.Location.x;
        Location.y = src.Location.y;
        Location.z = src.Location.z;
    }
};
struct NavSegment { const NavLocation& rStartLocation; const NiPoint3& rGoalLocation; };
struct FindMatchingEdgeFunctorKeepSmartPointers;
typedef bool (*TraversalFilter)(const NavLocation&, const NavLocation&, int);
extern bool TangentScalerEdgeTraversalFunctor(const NavLocation&, const NavLocation&, int);
extern bool BSNavmeshRaycast_Cast_bool(const NavSegment&, FindMatchingEdgeFunctorKeepSmartPointers&, TraversalFilter, NavLocation&);

void BSPathing_CheckTangents_FindMatchingEdgeFunctorKeepSmartPointers(void*, float afMaxScale, FindMatchingEdgeFunctorKeepSmartPointers& arMatchingEdgeFunctor, const PathPoint& arFirstLocation,
                   const Direction& arFirstUnitTangent, float afFirstMagnitude, const PathPoint& arSecondLocation,
                   const Direction& arSecondUnitTangent, float afSecondMagnitude, float& arfOutFirstMagnitude, float& arfOutSecondMagnitude) {
    NavLocation startEdgeLoc(arFirstLocation), endEdgeLoc(arSecondLocation);
    NavLocation startEdgeEndLocation(arFirstLocation), endEdgeEndLocation(arSecondLocation), ignore;
    NavSegment middleCast = {startEdgeEndLocation, endEdgeEndLocation.Location};
    arfOutFirstMagnitude = afMaxScale * afFirstMagnitude;
    arfOutSecondMagnitude = afMaxScale * afSecondMagnitude;
    for (unsigned uiretryCount = 0; uiretryCount < 3; ++uiretryCount) {
        if (afFirstMagnitude != 0.0f) {
            NiPoint3 goal = {arFirstUnitTangent.x, arFirstUnitTangent.y, arFirstUnitTangent.z};
            float span = arfOutFirstMagnitude * 0.3333f;
            goal.x *= span;
            goal.y *= span;
            goal.z *= span;
            goal.x += startEdgeLoc.Location.x;
            goal.y += startEdgeLoc.Location.y;
            goal.z += startEdgeLoc.Location.z;
            NavSegment ray = {startEdgeLoc, goal};
            if (!BSNavmeshRaycast_Cast_bool(ray, arMatchingEdgeFunctor, TangentScalerEdgeTraversalFunctor, startEdgeEndLocation)) {
                float dx = startEdgeEndLocation.Location.x - arFirstLocation.Location.x;
                float dy = startEdgeEndLocation.Location.y - arFirstLocation.Location.y;
                float limit = sqrtf(dx * dx + dy * dy) * 3.0f;
                arfOutFirstMagnitude = arfOutFirstMagnitude < limit ? arfOutFirstMagnitude : limit;
            }
        }
        if (afSecondMagnitude != 0.0f) {
            NiPoint3 goal = {arSecondUnitTangent.x, arSecondUnitTangent.y, arSecondUnitTangent.z};
            float span = arfOutSecondMagnitude * 0.3333f;
            goal.x *= span;
            goal.y *= span;
            goal.z *= span;
            goal.x += endEdgeLoc.Location.x;
            goal.y += endEdgeLoc.Location.y;
            goal.z += endEdgeLoc.Location.z;
            NavSegment ray = {endEdgeLoc, goal};
            if (!BSNavmeshRaycast_Cast_bool(ray, arMatchingEdgeFunctor, TangentScalerEdgeTraversalFunctor, endEdgeEndLocation)) {
                float dx = endEdgeEndLocation.Location.x - arSecondLocation.Location.x;
                float dy = endEdgeEndLocation.Location.y - arSecondLocation.Location.y;
                float limit = sqrtf(dx * dx + dy * dy) * 3.0f;
                arfOutSecondMagnitude = arfOutSecondMagnitude < limit ? arfOutSecondMagnitude : limit;
            }
        }
        if (BSNavmeshRaycast_Cast_bool(middleCast, arMatchingEdgeFunctor, TangentScalerEdgeTraversalFunctor, ignore)) return;
        arfOutFirstMagnitude *= 0.5f;
        arfOutSecondMagnitude *= 0.5f;
    }
    arfOutFirstMagnitude = 0.0f;
    arfOutSecondMagnitude = 0.0f;
}
