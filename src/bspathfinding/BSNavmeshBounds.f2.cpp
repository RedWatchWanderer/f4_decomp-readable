// Functions of bspathfinding/BSNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <stddef.h>
#include <math.h>

// @f4 0x1425106e0  bspathfinding/BSNavmeshBounds.cpp:96
extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3 &aTriVert1Loc, const NiPoint3 &aTriVert2Loc, const NiPoint3 &aTriVert3Loc,
                          const NiPoint3 &aLocation, float &afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);

// src: PC_PDB_2019 BSNavmeshBounds
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short Vertices[3];
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  bool IsPointInBounds(const NiPoint3 &aPoint) const;
};

// src: PC_PDB_2019 0x1425106e0
bool BSNavmeshBounds::IsPointInBounds(const NiPoint3 &aPoint) const {
  bool bResult = true;
  if (aPoint.x < BoundingBoxMin.x || aPoint.x > BoundingBoxMax.x || aPoint.y < BoundingBoxMin.y ||
      aPoint.y > BoundingBoxMax.y || aPoint.z < BoundingBoxMin.z - 64.0f ||
      aPoint.z > BoundingBoxMax.z + 180.0f) {
    bResult = false;
  } else if (pVertices) {
    float zdiff;
    bResult = false;
    for (unsigned int i = 0; i < uiNumTriangles && !bResult; ++i) {
      const NavMeshBoundsTriangle &tri = pTriangles[i];
      const NiPoint3 &rTriVert1 = pVertices[tri.Vertices[0]];
      const NiPoint3 &rTriVert2 = pVertices[tri.Vertices[1]];
      const NiPoint3 &rTriVert3 = pVertices[tri.Vertices[2]];
      bResult = BSNavmeshMath_IsPointInsideTriangle(rTriVert1, rTriVert2, rTriVert3, aPoint, zdiff, 180.0f, 64.0f);
    }
  }
  return bResult;
}

// @f4 0x142510820  bspathfinding/BSNavmeshBounds.cpp:127
namespace ns_BSNavmeshBounds_DistanceFromPointToBounds {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float squared() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3, NiPoint3_ZERO;
extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, float &, float, float);
extern void BSNavmeshMath_ProjectPointOntoSegment(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
struct NavMeshBoundsTriangle {
  unsigned short Vertices[3];
};
struct BSNavmeshBounds {
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  const NavMeshBoundsTriangle *pTriangles;
  const NiPoint3 *pVertices;
  unsigned short uiNumTriangles;
  NiPoint3 BSNavmeshBounds_DistanceFromPointToBounds(const NiPoint3 &point) const;
};
NiPoint3 BSNavmeshBounds::BSNavmeshBounds_DistanceFromPointToBounds(const NiPoint3 &aPoint) const {
  if (pVertices) {
    NiPoint3 bestPoint;
    float fbestDistanceSqr = FLT_MAX;
    for (unsigned i = 0; i < uiNumTriangles; ++i) {
      const NavMeshBoundsTriangle &tri = pTriangles[i];
      NiPoint3 TriVerts[3] = {pVertices[tri.Vertices[0]], pVertices[tri.Vertices[1]],
                             pVertices[tri.Vertices[2]]};
      float zdiff;
      float maxzdelta = BoundingBoxMax.z - BoundingBoxMin.z;
      if (BSNavmeshMath_IsPointInsideTriangle(TriVerts[0], TriVerts[1], TriVerts[2], aPoint, zdiff, maxzdelta,
                        maxzdelta))
        return NiPoint3(0, 0, zdiff);
      for (int j = 0; j < 3; ++j) {
        NiPoint3 pointOnEdge = NiPoint3_INFINITY_POINT3;
        int f = j + 1;
        if (f == 3)
          f = 0;
        BSNavmeshMath_ProjectPointOntoSegment(aPoint, TriVerts[j], TriVerts[f], pointOnEdge);
        float fdistSqr = (aPoint - pointOnEdge).squared();
        if (fdistSqr < fbestDistanceSqr) {
          bestPoint = pointOnEdge;
          fbestDistanceSqr = fdistSqr;
        }
      }
    }
    return bestPoint - aPoint;
  }
  if (aPoint.x >= BoundingBoxMin.x && aPoint.x <= BoundingBoxMax.x && aPoint.y >= BoundingBoxMin.y &&
      aPoint.y <= BoundingBoxMax.y && aPoint.z >= BoundingBoxMin.z && aPoint.z <= BoundingBoxMax.z)
    return NiPoint3_ZERO;
  NiPoint3 retVal;
  if (aPoint.x > BoundingBoxMax.x)
    retVal.x = aPoint.x - BoundingBoxMax.x;
  else if (aPoint.x < BoundingBoxMin.x)
    retVal.x = aPoint.x - BoundingBoxMin.x;
  else
    retVal.x = 0.f;
  if (aPoint.y > BoundingBoxMax.y)
    retVal.y = aPoint.y - BoundingBoxMax.y;
  else if (aPoint.y < BoundingBoxMin.y)
    retVal.y = aPoint.y - BoundingBoxMin.y;
  else
    retVal.y = 0.f;
  if (aPoint.z > BoundingBoxMax.z)
    retVal.z = aPoint.z - BoundingBoxMax.z;
  else if (aPoint.z < BoundingBoxMin.z)
    retVal.z = aPoint.z - BoundingBoxMin.z;
  else
    retVal.z = 0.f;
  return retVal;
}
}   // namespace ns_BSNavmeshBounds_DistanceFromPointToBounds

// @f4 0x142512dd0  bspathfinding/BSNavmeshBounds.cpp:963
struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float x, float y, float z) : x(x), y(y), z(z) {}
    Point3(const Point3& p) : x(p.x), y(p.y), z(p.z) {}

    Point3 operator-(const Point3& p) const { return Point3(x - p.x, y - p.y, z - p.z); }
    float dot(const Point3& p) const { return x*p.x + y*p.y + z*p.z; }
};

extern Point3 NiPoint3_UNIT_Z;
extern void BSNavmeshMath_ComputeTriangleNormalAndXYArea(const Point3&, const Point3&, const Point3&, Point3&, float&);
extern bool BSNavmeshMath_Find2DIntersection_NiPoint3(const Point3&, const Point3&, const Point3&, const Point3&, Point3&);

bool EditorNavMeshBounds_CheckEdgeAgainstTriangle(void*, const Point3& apEdgeVert1, const Point3& apEdgeVert3, const Point3* const* apTriangle) {
    Point3 vert1Loc(apEdgeVert1), vert3Loc(apEdgeVert3);
    Point3 offset = vert3Loc - vert1Loc;
    float squared = offset.dot(offset);
    if (squared > 1.0f) {
        float length = sqrtf(squared);
        if (length > 0.000001f) {
            float inv = 1.0f / length;
            offset.x *= inv;
            offset.y *= inv;
            offset.z *= inv;
        } else {
            offset = Point3(0, 0, 0);
        }
    }
    offset.x *= 0.1f;
    offset.y *= 0.1f;
    offset.z *= 0.1f;
    vert1Loc.x += offset.x;
    vert1Loc.y += offset.y;
    vert1Loc.z += offset.z;
    vert3Loc.x -= offset.x;
    vert3Loc.y -= offset.y;
    vert3Loc.z -= offset.z;
    Point3 normal;
    float dummy;
    BSNavmeshMath_ComputeTriangleNormalAndXYArea(*apTriangle[0], *apTriangle[1], *apTriangle[2], normal, dummy);
    bool clear = true;
    for (unsigned v = 0; v < 3 && clear; ++v) {
        Point3 triVert1(*apTriangle[v]), triVert2(*apTriangle[(v+1)%3]), intersection;
        if (BSNavmeshMath_Find2DIntersection_NiPoint3(vert1Loc, vert3Loc, triVert1, triVert2, intersection)) {
            float height = normal.dot(intersection - *apTriangle[0]) / normal.dot(NiPoint3_UNIT_Z);
            clear = !(height < 180.0f && height > -64.0f);
        }
    }
    return clear;
}
