// Functions of Havok/geometry/internal/algorithms/intersect/hkcdIntersectAabbTriangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1420107e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdIntersectAabbTriangle {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

// src: PC_PDB_2019 0x1420107e0
unsigned hkcdIntersectAabbTriangle(const hkAabb &aabb, const hkVector4f &triA,
                                   const hkVector4f &triB,
                                   const hkVector4f &triC) {
  hkAabb triangleBounds;
  triangleBounds.m_max = triA;
  triangleBounds.m_min = triA;
  triangleBounds.includePoint(triB);
  triangleBounds.includePoint(triC);
  if (!aabb.overlaps(triangleBounds))
    return 0;
  hkVector4f center, half;
  aabb.getCenter(center);
  aabb.getHalfExtents(half);
  hkVector4f a, b, c, ab, bc, ca;
  a.setSub(triA, center);
  b.setSub(triB, center);
  c.setSub(triC, center);
  ab.setSub(triB, triA);
  bc.setSub(triC, triB);
  ca.setSub(triA, triC);
  for (int axis = 0; axis < 3; ++axis) {
    const hkVector4f &basis =
        hkVector4f::getConstant(hkVectorConstant(HK_QUADREAL_1000 + axis));
    hkVector4f u, v, w;
    u.setCross(basis, ab);
    v.setCross(basis, bc);
    w.setCross(basis, ca);
    hkVector4f pa, pb, pc;
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(a, u, v, w, pa);
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(b, u, v, w, pb);
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(c, u, v, w, pc);
    hkVector4f lo, hi;
    lo.setMin(pa, pb);
    lo.setMin(lo, pc);
    hi.setMax(pa, pb);
    hi.setMax(hi, pc);
    hi.setNeg<4>(hi);
    hi.setMax(hi, lo);
    u.setAbs(u);
    v.setAbs(v);
    w.setAbs(w);
    hkVector4f radii;
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(half, u, v, w, radii);
    if (radii.less(hi).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
      return 0;
  }
  hkVector4f plane;
  plane.setCross(ab, bc);
  plane.normalize<3>();
  plane.setW(-plane.dot<3>(a));
  plane.setAbs(plane);
  return plane.getComponent<3>() <= plane.dot<3>(half);
}
}   // namespace ns_hkcdIntersectAabbTriangle
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
