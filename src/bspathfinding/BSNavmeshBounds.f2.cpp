// Functions of bspathfinding/BSNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <stddef.h>
#include <math.h>

// @f4 0x1425106e0
namespace ns_BSNavmeshBounds_IsPointInBounds {
extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3 &aTriVert1Loc, const NiPoint3 &aTriVert2Loc, const NiPoint3 &aTriVert3Loc,
                          const NiPoint3 &aLocation, float &afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);

// src: PC_PDB_2019 BSNavmeshBounds
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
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
      const NiPoint3 &v1 = pVertices[tri.indices[0]];
      const NiPoint3 &v2 = pVertices[tri.indices[1]];
      const NiPoint3 &v3 = pVertices[tri.indices[2]];
      bResult = BSNavmeshMath_IsPointInsideTriangle(v1, v2, v3, aPoint, zdiff, 180.0f, 64.0f);
    }
  }
  return bResult;
}
}   // namespace ns_BSNavmeshBounds_IsPointInBounds

// @f4 0x142510820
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
extern const NiPoint3 NiPoint3_INFINITY_POINT3, NiPoint3_ZERO_2;
extern bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, float &, float, float);
extern void BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_NiPoint3(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
struct Triangle {
  unsigned short index[3];
};
struct Bounds {
  NiPoint3 low, high;
  const Triangle *triangles;
  const NiPoint3 *vertices;
  unsigned short count;
  NiPoint3 BSNavmeshBounds_DistanceFromPointToBounds(const NiPoint3 &point) const;
};
NiPoint3 Bounds::BSNavmeshBounds_DistanceFromPointToBounds(const NiPoint3 &point) const {
  if (vertices) {
    NiPoint3 nearest;
    float distance = FLT_MAX;
    for (unsigned i = 0; i < count; ++i) {
      const Triangle &tri = triangles[i];
      NiPoint3 corners[3] = {vertices[tri.index[0]], vertices[tri.index[1]],
                             vertices[tri.index[2]]};
      float dz;
      float height = high.z - low.z;
      if (BSNavmeshMath_IsPointInsideTriangle(corners[0], corners[1], corners[2], point, dz, height,
                        height))
        return NiPoint3(0, 0, dz);
      for (int j = 0; j < 3; ++j) {
        NiPoint3 candidate = NiPoint3_INFINITY_POINT3;
        int next = j + 1;
        if (next == 3)
          next = 0;
        BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_NiPoint3(point, corners[j], corners[next], candidate);
        float d = (point - candidate).squared();
        if (d < distance) {
          nearest = candidate;
          distance = d;
        }
      }
    }
    return nearest - point;
  }
  if (point.x >= low.x && point.x <= high.x && point.y >= low.y &&
      point.y <= high.y && point.z >= low.z && point.z <= high.z)
    return NiPoint3_ZERO_2;
  NiPoint3 result;
  if (point.x > high.x)
    result.x = point.x - high.x;
  else if (point.x < low.x)
    result.x = point.x - low.x;
  else
    result.x = 0.f;
  if (point.y > high.y)
    result.y = point.y - high.y;
  else if (point.y < low.y)
    result.y = point.y - low.y;
  else
    result.y = 0.f;
  if (point.z > high.z)
    result.z = point.z - high.z;
  else if (point.z < low.z)
    result.z = point.z - low.z;
  else
    result.z = 0.f;
  return result;
}
}   // namespace ns_BSNavmeshBounds_DistanceFromPointToBounds

// @f4 0x142512dd0
namespace ns_EditorNavMeshBounds_CheckEdgeAgainstTriangle {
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
extern bool BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3(const Point3&, const Point3&, const Point3&, const Point3&, Point3&);

bool EditorNavMeshBounds_CheckEdgeAgainstTriangle(void*, const Point3& start, const Point3& end, const Point3* const* vertices) {
    Point3 from(start), to(end);
    Point3 offset = to - from;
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
    from.x += offset.x;
    from.y += offset.y;
    from.z += offset.z;
    to.x -= offset.x;
    to.y -= offset.y;
    to.z -= offset.z;
    Point3 normal;
    float area;
    BSNavmeshMath_ComputeTriangleNormalAndXYArea(*vertices[0], *vertices[1], *vertices[2], normal, area);
    bool clear = true;
    for (unsigned i = 0; i < 3 && clear; ++i) {
        Point3 first(*vertices[i]), second(*vertices[(i+1)%3]), hit;
        if (BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3(from, to, first, second, hit)) {
            float height = normal.dot(hit - *vertices[0]) / normal.dot(NiPoint3_UNIT_Z);
            clear = !(height < 180.0f && height > -64.0f);
        }
    }
    return clear;
}
}   // namespace ns_EditorNavMeshBounds_CheckEdgeAgainstTriangle
