// Functions of bsmain/BSOcclusionBox in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include <string.h>

// @f4 0x141cc91a0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSOcclusionBox_UpdateForViewPlanes {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

static inline __m128 DotVector(__m128 a, __m128 b) {
  __m128 m = _mm_mul_ps(a, b);
  __m128 yz = _mm_shuffle_ps(m, m, 0x99);
  __m128 zz = _mm_shuffle_ps(yz, yz, 0x55);
  m = _mm_add_ss(m, yz);
  m = _mm_add_ss(m, zz);
  return _mm_shuffle_ps(m, m, 0);
}

class NiPlane {
public:
  NiPoint3 m_kNormal;
  float m_fConstant;
  float Distance(const NiPoint3 &q) const {
    return m_kNormal.y * q.y + m_kNormal.x * q.x + m_kNormal.z * q.z -
           m_fConstant;
  }
};

class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
  bool IsPlaneActive(unsigned i) const {
    return (m_uiActivePlanes & (1u << i)) != 0;
  }
  void EnablePlane(unsigned i) { m_uiActivePlanes |= 1u << i; }
  void DisablePlane(unsigned i) { m_uiActivePlanes &= ~(1u << i); }
};

class BSMultiBoundShape;

class BSOcclusionShape {
public:
  unsigned char shapeData[0x60];
  static bool TestQuadVisible(const NiFrustumPlanes &aViewPlanes,
                              NiPoint3 *apQuadPoints, bool *apEdgeDisabled);
};

extern NiFrustumPlanes BSOcclusionShape_kAdjustedViewPlanes;
extern const unsigned BSOcclusionBox_kTriangles[6][6];

class BSOcclusionBox : public BSOcclusionShape {
public:
  NiPoint3A kHalfExtents;
  NiFrustumPlanes kCachedPlanes[2];
  __declspec(align(16)) NiPoint3A kCachedVertices[8];
  BSMultiBoundShape *pMBShape;
  bool bDisabledPlanes[12];
  int iSecondaryFacePlanes[6];
  unsigned uiHullIndex[8];
  unsigned uiHullLength;
  bool UpdateForViewPlanes(const NiPoint3 &aViewPos);
};

// src: PC_PDB_2019 0x141cc91a0
bool BSOcclusionBox::UpdateForViewPlanes(const NiPoint3 &aViewPos) {
  __declspec(align(16)) NiPoint3A viewPos(aViewPos);
  __declspec(align(16)) NiPoint3A kadjBoxVertices[8];
  for (unsigned i = 0; i < 8; i++)
    _mm_store_ps(&kadjBoxVertices[i].x,
                 _mm_sub_ps(_mm_load_ps(&kCachedVertices[i].x),
                            _mm_load_ps(&viewPos.x)));

  // Each bit marks a view plane that excludes the hull vertex.
  int ivertNegativeFlag[12];
  memset(static_cast<void *>(ivertNegativeFlag), 0, sizeof(ivertNegativeFlag));
  unsigned planeBit;
  bool culled = false;
  for (unsigned i = 0; i < 6; i++) {
    if (BSOcclusionShape_kAdjustedViewPlanes.IsPlaneActive(i)) {
      bool allOutside = true;
      for (unsigned j = 0; j < uiHullLength; j++) {
        const NiPlane &plane = BSOcclusionShape_kAdjustedViewPlanes.m_akCullingPlanes[i];
        int &negative = ivertNegativeFlag[j];
        if (plane.Distance(kadjBoxVertices[uiHullIndex[j]]) >= 0.0f)
          allOutside = false;
        else {
          planeBit = 1u << i;
          negative |= planeBit;
        }
      }
      if (allOutside) {
        culled = true;
        break;
      }
    }
  }

  if (!culled) {
    for (unsigned i = 0; i < uiHullLength; i++) {
      int iflag = ivertNegativeFlag[i];
      unsigned uiPlane = i % 6;
      unsigned uiSet = i / 6;
      unsigned inext = (i + 1) % uiHullLength;
      int inextFlag = ivertNegativeFlag[inext];
      if (iflag & inextFlag) {
        kCachedPlanes[uiSet].DisablePlane(uiPlane);
        continue;
      }
      int idiff = iflag ^ inextFlag;
      // Only planes that separate the endpoints can cut this edge.
      if (idiff) {
        const NiPoint3A &kstart = kadjBoxVertices[uiHullIndex[i]];
        NiPoint3A kdir = kadjBoxVertices[uiHullIndex[inext]] - kstart;
        bool intersectionVisible = false;
        unsigned edgePlaneBit = 1;
        for (unsigned p = 0; p < 6 && !intersectionVisible;
             p++, edgePlaneBit <<= 1) {
          if ((edgePlaneBit & BSOcclusionShape_kAdjustedViewPlanes.m_uiActivePlanes) &&
              (idiff & edgePlaneBit)) {
            const NiPlane &kplane = BSOcclusionShape_kAdjustedViewPlanes.m_akCullingPlanes[p];
            __declspec(align(16)) NiPoint3A kpnorm(kplane.m_kNormal);
            __declspec(align(16)) NiPoint3A kpoint;
            _mm_store_ps(&kpoint.x,
                         _mm_mul_ps(_mm_load_ps1(&kplane.m_fConstant),
                                    _mm_load_ps(&kpnorm.x)));

            float fdenom =
                _mm_cvtss_f32(DotVector(kdir, _mm_load_ps(&kpnorm.x)));
            if (fdenom != 0.0f) {
              float ft = _mm_cvtss_f32(DotVector(_mm_sub_ps(kpoint, kstart),
                                                 _mm_load_ps(&kpnorm.x))) /
                         fdenom;
              if (ft < 0.0f || ft > 1.0f) {
                intersectionVisible = false;
              } else {
                __declspec(align(16)) NiPoint3A kinters;
                _mm_store_ps(
                    &kinters.x,
                    _mm_add_ps(_mm_mul_ps(_mm_load_ps1(&ft), kdir), kstart));
                planeBit = 1;
                intersectionVisible = true;
                for (unsigned q = 0; q < 6 && intersectionVisible;
                     q++, planeBit <<= 1) {
                  if ((planeBit & BSOcclusionShape_kAdjustedViewPlanes.m_uiActivePlanes) && q != p) {
                    if (BSOcclusionShape_kAdjustedViewPlanes.m_akCullingPlanes[q].Distance(kinters) <
                        0.0f)
                      intersectionVisible = false;
                  }
                }
              }
            }
          }
        }
        if (!intersectionVisible) {
          kCachedPlanes[uiSet].DisablePlane(uiPlane);
          continue;
        }
      }
      kCachedPlanes[uiSet].EnablePlane(uiPlane);
    }
  }

  bool anyVisible = false;
  for (unsigned i = 0; i < 6; i++) {
    int iplane = iSecondaryFacePlanes[i];
    if (iplane != -1) {
      NiPoint3 kcorners[4];
      bool bedges[4];
      kcorners[0] = kadjBoxVertices[BSOcclusionBox_kTriangles[i][0]];
      kcorners[1] = kadjBoxVertices[BSOcclusionBox_kTriangles[i][1]];
      kcorners[2] = kadjBoxVertices[BSOcclusionBox_kTriangles[i][2]];
      kcorners[3] = kadjBoxVertices[BSOcclusionBox_kTriangles[i][5]];
      if (TestQuadVisible(BSOcclusionShape_kAdjustedViewPlanes, kcorners, bedges)) {
        kCachedPlanes[static_cast<unsigned>(iplane >> 8)]
            .EnablePlane(iplane & 0xff);
        anyVisible = true;
      }
    }
  }
  return anyVisible;
}
}   // namespace ns_BSOcclusionBox_UpdateForViewPlanes
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
