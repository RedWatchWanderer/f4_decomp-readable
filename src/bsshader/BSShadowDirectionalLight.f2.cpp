// Functions of bsshader/BSShadowDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <immintrin.h>
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x1428ccda0  bsshader/BSShadowDirectionalLight.cpp:892
struct __declspec(align(16)) ClipVector {
  float x, y, z, w;
  ClipVector(__m128 value) { _mm_store_ps(&x, value); }

  operator __m128() const { return _mm_load_ps(&x); }
  ClipVector operator+(const ClipVector &rhs) const {
    return _mm_add_ps(*this, rhs);
  }
  ClipVector operator-(const ClipVector &rhs) const {
    return _mm_sub_ps(*this, rhs);
  }
  ClipVector operator-() const { return _mm_sub_ps(_mm_setzero_ps(), *this); }
};
extern const __m128 DirectX_g_XMInfinity;
struct ClipPlane {
  float x, y, z, m_fConstant;
  ClipPlane &operator=(const ClipPlane &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    m_fConstant = other.m_fConstant;
    return *this;
  }
};
struct NiFrustumPlanes {
  ClipPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes;
};
extern ClipPlane *NiPlane_ctor_NiPoint3_2(ClipPlane *, const ClipVector &,
                                const ClipVector &, const ClipVector &);
extern ClipPlane *NiPlane_ctor_NiPoint3(ClipPlane *, const ClipVector &,
                                const ClipVector &);

static inline float edgeLength(__m128 difference) {
  __m128 square = _mm_mul_ps(difference, difference);
  __m128 zy = _mm_shuffle_ps(square, square, 0x66);
  __m128 sum = _mm_add_ss(square, zy);
  sum = _mm_add_ss(sum, _mm_shuffle_ps(zy, zy, 0x55));
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmp_ps(DirectX_g_XMInfinity, length, _CMP_NEQ_UQ), length));
}

void BSShadowDirectionalLight_ComputeCullingPlanesFromHull(void *, NiFrustumPlanes &aPlanes, const ClipVector *apFrustumCorners,
                   const unsigned *pHullSegmentIndices, unsigned auiHullIndexCount,
                   const ClipVector &arProjectionDir, const ClipVector &arCameraPosition,
                   unsigned auiMaxDepthIndex) {
  aPlanes.m_uiActivePlanes = NVAPI_INACTIVE;
  float fpsegmentlength[5];
  unsigned uishortestsegment = 0;
  ClipPlane plane;
  unsigned i = 0;
  for (; i < auiHullIndexCount; ++i) {

    unsigned uiplane = i;
    float length =
        edgeLength(apFrustumCorners[pHullSegmentIndices[i]] - apFrustumCorners[pHullSegmentIndices[(i + 1) % auiHullIndexCount]]);
    if (i > 4 && length > fpsegmentlength[uishortestsegment]) {
      fpsegmentlength[uishortestsegment] = length;
      uiplane = uishortestsegment;
      uishortestsegment = 0;
      for (unsigned uishortiter = 1; uishortiter < i; ++uishortiter) {
        if (uishortiter >= 5)
          break;
        if (fpsegmentlength[uishortiter] < fpsegmentlength[uishortestsegment])
          uishortestsegment = uishortiter;
      }
    }
    if (uiplane < 5) {
      fpsegmentlength[uiplane] = length;
      if (length < fpsegmentlength[uishortestsegment])
        uishortestsegment = uiplane;

      aPlanes.m_akCullingPlanes[uiplane] =
          *NiPlane_ctor_NiPoint3_2(&plane, apFrustumCorners[pHullSegmentIndices[i]] + arCameraPosition,
                         apFrustumCorners[pHullSegmentIndices[(i + 1) % auiHullIndexCount]] + arCameraPosition,
                         apFrustumCorners[pHullSegmentIndices[i]] + arCameraPosition - arProjectionDir);
      aPlanes.m_uiActivePlanes |= 1u << uiplane;
    }
  }
  unsigned cap = i < 5 ? i : 5;
  aPlanes.m_akCullingPlanes[cap] =
      *NiPlane_ctor_NiPoint3(&plane, -arProjectionDir, apFrustumCorners[auiMaxDepthIndex] + arCameraPosition);
  aPlanes.m_uiActivePlanes |= 1u << cap;
}
