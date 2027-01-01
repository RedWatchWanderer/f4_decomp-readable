// Functions of gamebryo/corelibs/nicollision/NiCapsuleCapsuleIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/Segment.h"

// @f4 0x141bfe640  gamebryo/corelibs/nicollision/NiCapsuleCapsuleIntersector.cpp:53
namespace ns_NiCapsuleCapsuleIntersector_ComputeContactInformation {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) { *this = p; }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }

  NiPoint3 &operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    return *this;
  }

  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }

  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};

struct NiCapsuleBV {
  virtual ~NiCapsuleBV();
  NiPoint3 m_kCenter, m_kAxis;
  float m_fExtent;
  Segment segment;
  float m_kCapsule_m_fRadius;
};
struct NiCapsuleCapsuleIntersector {
  virtual ~NiCapsuleCapsuleIntersector();
  float m_fMaxTime, m_fDerivativeTimeStep, m_fInvDerivativeTimeStep, m_fPseudodistanceThreshold;
  unsigned m_iMaxIterations, m_eIntersectionType;
  float m_fContactTime;
  NiPoint3 m_kContactPoint, m_kContactNormal;
  NiCapsuleBV *m_kCapsule0, *m_kCapsule1;
  float m_fInvRadiusSumSqr, m_fParameter0, m_fParameter1;
  void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);
};
extern void NiSegment_GetPoint(const Segment &, NiPoint3 &, float);
extern float NiPoint3_Unitize(NiPoint3 &);
extern const NiPoint3 NiPoint3_UNIT_Z;

// src: RTTI class and corresponding box-sphere contact method
void NiCapsuleCapsuleIntersector::ComputeContactInformation(
    const NiPoint3 &kV0, const NiPoint3 &kV1) {
  NiPoint3 kSeg0, kSeg1;
  NiSegment_GetPoint(this->m_kCapsule0->segment, kSeg0, m_fParameter0);
  NiSegment_GetPoint(this->m_kCapsule1->segment, kSeg1, m_fParameter1);
  if (m_eIntersectionType == 2) {
    kSeg0 += kV0 * m_fContactTime;
    kSeg1 += kV1 * m_fContactTime;
    const NiPoint3 contactCenter = kSeg0;
    m_kContactNormal = kSeg1;
    m_kContactNormal -= kSeg0;
    NiPoint3_Unitize(m_kContactNormal);
    m_kContactPoint = m_kContactNormal;
    m_kContactPoint *= this->m_kCapsule0->m_kCapsule_m_fRadius;
    m_kContactPoint += contactCenter;
  } else {
    m_kContactPoint = kSeg1;
    m_kContactPoint += kSeg0;
    m_kContactPoint *= 0.5f;
    if (kSeg1 == kSeg0)
      m_kContactNormal = NiPoint3_UNIT_Z;
    else {
      m_kContactNormal = kSeg1;
      m_kContactNormal -= kSeg0;
      NiPoint3_Unitize(m_kContactNormal);
    }
  }
}
}   // namespace ns_NiCapsuleCapsuleIntersector_ComputeContactInformation
