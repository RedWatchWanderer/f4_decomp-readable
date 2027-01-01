// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a14c0  Havok/common/internal/convexhull/hkGeometryUtility.cpp:1196
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS
extern const hkSimdFloat32 epsilon_hkGeometryUtility;
extern const hkSimdFloat32 g_vectorfConstants_18_m128_f32_0, g_vectorfConstants_2_m128_f32_0;
namespace {
class MinBoundingSphereFinder {
public:
  class SimplexBoundingSphere {
  public:
    hkVector4f posAndRadSq, descriptor;
    hkSimdFloat32 radPlusEpsSq;
    hkInplaceArray<hkVector4f, 4> simplex;
    hkArray<hkVector4f> pending;

    void Expand(const hkVector4f &newVert);
  };
};
}
extern const hkSimdFloat32 g_vectorfConstants_33_m128_f32_0;

// The sphere arrives in the first argument register before the two references.
// @f4-second-body 0x1416a1b50
int MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert(MinBoundingSphereFinder::SimplexBoundingSphere* self,
                  const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) {
  int first = -1;
  hkSimdFloat32 best = g_vectorfConstants_33_m128_f32_0;
  for (int i = 0; i < verts.getSize(); ++i) {
    hkVector4f offset;
    offset.setSub(verts[i], self->posAndRadSq);
    if (offset.lengthSquared<3>().isGreaterEqual(self->radPlusEpsSq)) {
      const hkSimdFloat32 distance = verts[i].dot<3>(orientation);
      if (distance.isLess(best)) {
        best = distance;
        first = i;
      }
    }
  }
  return first;
}

// src: PC_PDB_2019 0x1416a14c0
void MinBoundingSphereFinder::SimplexBoundingSphere::Expand(const hkVector4f &newVert) {
  simplex.pushBack(newVert);
  int size = simplex.getSize();
  switch (size) {
  case 1:
    posAndRadSq = newVert;
    posAndRadSq.setW(g_vectorfConstants_2_m128_f32_0);
    break;
  case 2: {
    posAndRadSq.add(newVert);
    posAndRadSq.mul(g_vectorfConstants_18_m128_f32_0);
    hkVector4f offset;
    offset.setSub(newVert, posAndRadSq);
    hkVector4f squared;
    squared.setMul(offset, offset);
    const hkSimdFloat32 radiusSq = squared.horizontalAdd<3>();
    posAndRadSq.setW(radiusSq);
    descriptor = offset;
    break;
  }
  case 3:
  case 4: {
    hkVector4f altitude, oblique;
    hkVector4f &projected = size == 3 ? oblique : altitude;
    hkVector4f &remainder = size == 3 ? altitude : oblique;
    hkVector4f delta;
    delta.setSub(newVert, posAndRadSq);
    const hkSimdFloat32& dot = delta.dot<3>(descriptor);
    const hkSimdFloat32 ratio = descriptor.lengthSquared<3>().reciprocal() * dot;
    projected.setMul(descriptor, ratio);
    remainder = delta;
    remainder.sub(projected);
    hkSimdFloat32 obliqueSq = oblique.lengthSquared<3>();
    hkSimdFloat32 altitudeSq = altitude.lengthSquared<3>();
    hkSimdFloat32 radiusSq = posAndRadSq.getComponent<3>();
    if (obliqueSq.isGreater(radiusSq)) {
      hkInplaceArray<hkVector4f, 4> oldSimplex(simplex);
      simplex.clear();
      Expand(newVert);
      int a = MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert(this, oldSimplex, oblique);
      if (a >= 0)
        Expand(oldSimplex[a]);
      int b = MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert(this, oldSimplex, oblique);
      if (b >= 0) {
        if (oldSimplex.getSize() < 4)
        {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "SphereFinder::SimplexBoundingSphere::Expand has found a non-minimal simplex without any internal points.";
          if (hkError::messageError(0x4c74ccb1, assertBuf, "ConvexHull\\hkGeometryUtility.cpp", 1279))
            __debugbreak();
        }
        Expand(oldSimplex[b]);
        const ptrdiff_t last = 3 - ptrdiff_t(a) - ptrdiff_t(b);
        hkVector4f offset;
        const hkVector4f& remaining = oldSimplex.begin()[last];
        offset.setSub(remaining, posAndRadSq);
        if (offset.lengthSquared<3>().isGreaterEqual(radPlusEpsSq))
        {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "SphereFinder::SimplexBoundingSphere::Expand has found a non-minimal simplex without any internal points.";
          if (hkError::messageError(0x4c74ccb1, assertBuf, "ConvexHull\\hkGeometryUtility.cpp", 1287))
            __debugbreak();
        }
      }
      for (int i = 0; i < oldSimplex.getSize() - 1; ++i)
        if (i != a && i != b)
          pending.pushBack(oldSimplex[i]);
    } else {
      hkSimdFloat32 factor = ((altitudeSq + obliqueSq - radiusSq) * g_vectorfConstants_18_m128_f32_0) * altitudeSq.reciprocal();
      altitude.mul(factor);
      posAndRadSq.add(altitude);
      hkVector4f offset;
      offset.setSub(newVert, posAndRadSq);
      posAndRadSq.setW(offset.lengthSquared<3>());
      if (size == 3) {
        hkVector4f first, second;
        const hkVector4f& a = simplex[0];
        const hkVector4f& b = simplex[1];
        const hkVector4f& c = simplex[2];
        first.setSub(a, b);
        second.setSub(b, c);
        descriptor.setCross(first, second);
      }
    }
    break;
  }
  }
  const hkSimdFloat32 square = posAndRadSq.getComponent<3>();
  const hkVector4fComparison& nonpositive = square.lessEqualZero();
  radPlusEpsSq = square.sqrt<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
  radPlusEpsSq.zeroIfTrue(nonpositive);
  radPlusEpsSq.add(epsilon_hkGeometryUtility);
  const hkSimdFloat32 tolerance = radPlusEpsSq;
  radPlusEpsSq.mul(tolerance);
  for (int i = 0; i < pending.getSize(); ++i) {
    hkVector4f offset;
    offset.setSub(pending[i], posAndRadSq);
    if (offset.lengthSquared<3>().isGreaterEqual(radPlusEpsSq)) {
      hkVector4f temp = pending[i];
      pending.removeAt(i);
      Expand(temp);
    }
  }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
