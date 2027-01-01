// Functions of gamebryo/corelibs/nicollision/NiCapsuleSphereIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/Segment.h"

// @f4 0x141bfea80  gamebryo/corelibs/nicollision/NiCapsuleSphereIntersector.cpp:55
namespace ns_NiCapsuleSphereIntersector_ComputeContactInformation {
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
struct NiSphereBV {
  virtual ~NiSphereBV();
  NiPoint3 m_kSphere;
  float m_kSphere_m_fRadius;
};
struct NiCapsuleSphereIntersector {
  virtual ~NiCapsuleSphereIntersector();
  float m_fMaxTime, m_fDerivativeTimeStep, m_fInvDerivativeTimeStep, m_fPseudodistanceThreshold;
  unsigned m_iMaxIterations, m_eIntersectionType;
  float m_fContactTime;
  NiPoint3 m_kContactPoint, m_kContactNormal;
  NiCapsuleBV *m_kCapsule;
  NiSphereBV *m_kSphere;
  float m_fInvRadiusSumSqr, m_fParameter;
  void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);
};
extern void NiSegment_GetPoint(const Segment &, NiPoint3 &, float);
extern float NiPoint3_Unitize(NiPoint3 &);
extern const NiPoint3 NiPoint3_UNIT_Z;

// src: RTTI class and corresponding box-sphere contact method
void NiCapsuleSphereIntersector::ComputeContactInformation(
    const NiPoint3 &kV0, const NiPoint3 &kV1) {
  NiPoint3 kSeg;
  NiSegment_GetPoint(this->m_kCapsule->segment, kSeg, m_fParameter);
  NiPoint3 kCen = this->m_kSphere->m_kSphere;
  if (m_eIntersectionType == 2) {
    kSeg += kV0 * m_fContactTime;
    kCen += kV1 * m_fContactTime;
    const NiPoint3 contactCenter = kSeg;
    m_kContactNormal = kCen;
    m_kContactNormal -= kSeg;
    NiPoint3_Unitize(m_kContactNormal);
    m_kContactPoint = m_kContactNormal;
    m_kContactPoint *= this->m_kCapsule->m_kCapsule_m_fRadius;
    m_kContactPoint += contactCenter;
  } else {
    m_kContactPoint = kSeg;
    m_kContactPoint += kCen;
    m_kContactPoint *= 0.5f;
    if (kSeg == kCen)
      m_kContactNormal = NiPoint3_UNIT_Z;
    else {
      m_kContactNormal = kCen;
      m_kContactNormal -= kSeg;
      NiPoint3_Unitize(m_kContactNormal);
    }
  }
}
}   // namespace ns_NiCapsuleSphereIntersector_ComputeContactInformation
