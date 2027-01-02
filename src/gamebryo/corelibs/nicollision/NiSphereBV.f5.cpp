// Functions of gamebryo/corelibs/nicollision/NiSphereBV in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3CROSS_BY_MEMBER
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiSphere.h"

// @f4 0x141bf1540  gamebryo/corelibs/nicollision/NiSphereBV.cpp:265
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiSphereBV : public NiBoundingVolume {
public:
  NiSphere m_kSphere;
  static bool SphereTriFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0,
                                     const NiPoint3 &kVert0, const NiPoint3 &kVert1, const NiPoint3 &kVert2,
                                     const NiPoint3 &kV1, float &fIntrTime, NiPoint3 &kIntrPt,
                                     bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1);
};

class NiTrigon {
public:
  NiPoint3 m_kOrigin;
  NiPoint3 m_kEdge0;
  NiPoint3 m_kEdge1;
  NiPoint3 GetPoint(float fTriParm0, float fTriParm1) const {
    return m_kOrigin + m_kEdge0 * fTriParm0 + m_kEdge1 * fTriParm1;
  }
  NiPoint3 GetNormal() const;
};

class NiIntersector {
public:
  virtual ~NiIntersector();
  float m_fMaxTime, m_fDerivativeTimeStep, m_fInvDerivativeTimeStep;
  float m_fPseudodistanceThreshold;
  int m_iMaxIterations, m_eIntersectionType;
  float m_fContactTime;
  NiPoint3 m_kContactPoint, m_kContactNormal;
  virtual void Test(const NiPoint3 &, const NiPoint3 &);
  virtual void Find(const NiPoint3 &, const NiPoint3 &);
  float GetContactTime() const;
  enum IntersectionType { IT_CONTACT = 2, IT_OVERLAP = 3 };
  IntersectionType GetIntersectionType() const;
  const NiPoint3 &GetContactPoint() const;
  const NiPoint3 &GetContactNormal() const;
};

class NiSphereTriIntersector : public NiIntersector {
  const NiSphereBV &m_kSphere;
  NiTrigon m_kTri;
  float m_fInvRadiusSqr, m_fParameter0, m_fParameter1;

public:
  NiSphereTriIntersector(const NiSphereBV &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float,
                         float, float, int);
};
class NiSqrDistance {
public:
  static float Compute(const NiPoint3 &kPnt, const NiTrigon &kTri, float &fTriParm0, float &fTriParm1);
};

struct IntersectionData {
  NiPoint3 m_kCenter;
  NiPoint3 m_kVelocity;
  NiTrigon m_kTri;
  float m_fRSqr, m_fT0, m_fT1;
};

// src: PC_PDB_2019 0x141bf1540
bool NiSphereBV::SphereTriFindIntersect(float fTime, const NiBoundingVolume &kABV0, const NiPoint3 &kV0,
                                        const NiPoint3 &kVert0, const NiPoint3 &kVert1,
                                        const NiPoint3 &kVert2, const NiPoint3 &kV1, float &fIntrTime,
                                        NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0,
                                        NiPoint3 &kNormal1) {
  const NiSphereBV &kSphereABV = static_cast<const NiSphereBV &>(kABV0);
  IntersectionData kData;
  kData.m_kCenter = kSphereABV.m_kSphere.m_kCenter;
  kData.m_fRSqr = kSphereABV.m_kSphere.m_fRadius * kSphereABV.m_kSphere.m_fRadius;
  kData.m_kTri.m_kOrigin = kVert0;
  kData.m_kTri.m_kEdge0 = kVert1 - kVert0;
  kData.m_kTri.m_kEdge1 = kVert2 - kVert0;

  float fSqrDist = NiSqrDistance::Compute(kData.m_kCenter, kData.m_kTri, kData.m_fT0, kData.m_fT1);
  if (fSqrDist - kData.m_fRSqr <= 0.0f) {
    // The sphere already touches the triangle.
    fIntrTime = 0.0f;
    kIntrPt = kData.m_kTri.GetPoint(kData.m_fT0, kData.m_fT1);
    if (bCalcNormals) {
      kNormal1 = kData.m_kTri.GetNormal();
      kNormal0 = -kNormal1;
    }
    return true;
  }

  kData.m_kVelocity = kV0 - kV1;
  if (!(kData.m_kVelocity.Dot(kData.m_kVelocity) * fTime > 1e-5f))
    return false;

  NiPoint3 kTriNormal = -kData.m_kTri.m_kEdge0.Cross(kData.m_kTri.m_kEdge1);
  const NiPoint3 &kCenter = kData.m_kCenter;
  float fNdotC = kTriNormal.Dot(kCenter);
  float fNormRadiusSqr = kTriNormal.Dot(kTriNormal) * kData.m_fRSqr;
  float fNdotT = kTriNormal.Dot(kVert0);
  float fDistSphereTri = fNdotC - fNdotT;
  if (fDistSphereTri * fDistSphereTri > fNormRadiusSqr) {
    kTriNormal.Unitize();
    NiPoint3 kSurfacePt;
    if (fNdotC > fNdotT) {
      if (kData.m_kVelocity.Dot(kTriNormal) >= 0.0f)
        return false;
      kSurfacePt = kCenter - kSphereABV.m_kSphere.m_fRadius * kTriNormal;
    } else {
      if (kData.m_kVelocity.Dot(kTriNormal) <= 0.0f)
        return false;
      kSurfacePt = kCenter + kSphereABV.m_kSphere.m_fRadius * kTriNormal;
    }
    float fPlaneEnd = kVert0.Dot(kTriNormal) + 0.001f;
    if (kSurfacePt.Dot(kTriNormal) > fPlaneEnd) {
      float fEnd = (kSurfacePt + kData.m_kVelocity * fTime).Dot(kTriNormal);
      if (fEnd > fPlaneEnd)
        return false;
    }
  }

  NiSphereTriIntersector kIntersector(kSphereABV, kVert0, kVert1, kVert2, fTime, 0.001f, 0.0001f, 0x20);
  kIntersector.Find(kV0, kV1);
  fIntrTime = kIntersector.GetContactTime();
  bool bResult;
  if (kIntersector.GetIntersectionType() == NiIntersector::IT_OVERLAP ||
      kIntersector.GetIntersectionType() == NiIntersector::IT_CONTACT) {
    kIntrPt = kIntersector.GetContactPoint();
    if (bCalcNormals) {
      kNormal0 = kIntersector.GetContactNormal();
      kNormal1 = -kNormal0;
    }
    bResult = true;
  } else {
    bResult = false;
  }
  return bResult;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
