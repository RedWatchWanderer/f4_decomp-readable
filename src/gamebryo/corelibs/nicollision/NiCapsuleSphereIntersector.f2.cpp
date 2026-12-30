// Functions of gamebryo/corelibs/nicollision/NiCapsuleSphereIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/Segment.h"

// @f4 0x141bfea80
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
  NiPoint3 center, axis;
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
  float maxTime, timeStep, inverseTimeStep, tolerance;
  unsigned maxIterations, type;
  float time;
  NiPoint3 point, normal;
  NiCapsuleBV *first;
  NiSphereBV *second;
  float distanceSquared, firstParameter;
  void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);
};
extern void NiSegment_GetPoint(const Segment &, NiPoint3 &, float);
extern float NiPoint3_Unitize(NiPoint3 &);
extern const NiPoint3 NiPoint3_UNIT_Z;

// src: RTTI class and corresponding box-sphere contact method
void NiCapsuleSphereIntersector::ComputeContactInformation(
    const NiPoint3 &velocity0, const NiPoint3 &velocity1) {
  NiPoint3 first;
  NiSegment_GetPoint(this->first->segment, first, firstParameter);
  NiPoint3 second = this->second->m_kSphere;
  if (type == 2) {
    first += velocity0 * time;
    second += velocity1 * time;
    const NiPoint3 contactCenter = first;
    normal = second;
    normal -= first;
    NiPoint3_Unitize(normal);
    point = normal;
    point *= this->first->m_kCapsule_m_fRadius;
    point += contactCenter;
  } else {
    point = first;
    point += second;
    point *= 0.5f;
    if (first == second)
      normal = NiPoint3_UNIT_Z;
    else {
      normal = second;
      normal -= first;
      NiPoint3_Unitize(normal);
    }
  }
}
}   // namespace ns_NiCapsuleSphereIntersector_ComputeContactInformation
