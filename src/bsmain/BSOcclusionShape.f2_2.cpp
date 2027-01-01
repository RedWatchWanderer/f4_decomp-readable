// Functions of bsmain/BSOcclusionShape in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x141cbf290  bsmain/BSOcclusionShape.cpp:137
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSMultiBoundShape;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;

// src: PDB 1.10.155 (virtual slots 0 to 39, the reference count)
// src: PDB 1.10.155 (members, Distance)
class NiPlane
{
public:
    float Distance(const NiPoint3& point) const { return m_kNormal.Dot(point) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members, GetPlane)
class NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];

    const NiPlane& GetPlane(unsigned int uiPlane) const { return m_akCullingPlanes[uiPlane]; }
};

// src: PDB 1.10.155 (enumerators)
class BSMultiBoundShape
{
public:
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0,
        BS_CULL_VISIBLE = 1,
        BS_CULL_CULLED = 2,
        BS_CULL_OCCLUDED = 3
    };
};

// src: PDB 1.10.155 (base, members, slots 40 and 41)
class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane() = 0;  // slot 40
    virtual bool GetIsBox() = 0;  // slot 41

    static bool TestLineSegmentAllPlanes(NiPoint3& kStart, NiPoint3& kEnd, const NiPlane& kPlane, const NiFrustumPlanes& kPlanes);
    static bool TestQuadVisible(const NiFrustumPlanes& aViewPlanes, NiPoint3* apQuadPoints, bool* apEdgeDisabled);

private:
    NiPoint3A kCenter;
    NiMatrix3 kRotation;
    BSMultiBoundShape::BSMBCullResult kCullResult;
    bool bDirtyVertices;
};

// src: PC_PDB_2019 0x141cbf290
__forceinline bool Cond_1(unsigned int uiBit, const NiFrustumPlanes& aViewPlanes, unsigned int& uiCrossed)
{
    return (uiBit & aViewPlanes.m_uiActivePlanes) && (uiBit & uiCrossed);
}

bool BSOcclusionShape::TestQuadVisible(const NiFrustumPlanes& aViewPlanes, NiPoint3* apQuadPoints, bool* apEdgeDisabled)
{
    NiPoint3 kRayEnd;
    const int uipair[4][2] = { { 0, 1 }, { 3, 2 }, { 0, 3 }, { 2, 1 } };
    {
      unsigned int ivertNegativeFlag[4];
      ivertNegativeFlag[0] = ivertNegativeFlag[1] = ivertNegativeFlag[2] = ivertNegativeFlag[3] = 0;

      union { unsigned int uiPlaneBit; unsigned char pad_1[12]; }; uiPlaneBit = 1;
      for (int iPlane = 0; iPlane < 6; ++iPlane, uiPlaneBit <<= 1)
      {
          if (aViewPlanes.m_uiActivePlanes & uiPlaneBit)
          {
              const NiPlane& kPlane = aViewPlanes.m_akCullingPlanes[iPlane];
              bool ballneg = true;
              for (int iVertex = 0; iVertex < 4; ++iVertex)
              {
                  if (kPlane.Distance(apQuadPoints[iVertex]) >= 0.0f)
                      ballneg = false;
                  else
                      ivertNegativeFlag[iVertex] = ivertNegativeFlag[iVertex] | (1 << iPlane);
              }
              if (ballneg)
                  return false;
          }
      }

      for (int iEdge = 0; iEdge < 4; ++iEdge)
      {
          unsigned int uiStart = uipair[iEdge][0];
          unsigned int uiEnd = uipair[iEdge][1];
          unsigned int uiEndFlag = ivertNegativeFlag[uiEnd];
          unsigned int uiStartFlag = ivertNegativeFlag[uiStart];
          apEdgeDisabled[iEdge] = (uiEndFlag & uiStartFlag) != 0;
          if (apEdgeDisabled[iEdge])
              continue;


          bool bedgevis = true;
          unsigned int uitestplanes = uiStartFlag ^ uiEndFlag;
          if ((uitestplanes & uitestplanes))
          {
              const NiPoint3& kStart = apQuadPoints[uiStart];
              NiPoint3 klinev = apQuadPoints[uiEnd] - kStart;
              bedgevis = false;
              unsigned int ishift = 1;
              for (unsigned int uiplane = 0; uiplane < 6 && !bedgevis; ++uiplane, ishift <<= 1)
              {
                  if (Cond_1(ishift, aViewPlanes, uitestplanes))
                  {
                      const NiPlane& kPlane = aViewPlanes.m_akCullingPlanes[uiplane];
                      NiPoint3 kppoint = kPlane.m_kNormal * kPlane.m_fConstant;
                      float fDenominator = kPlane.m_kNormal.Dot(klinev);
                      if (fDenominator != 0.0f)
                      {
                          float fFraction = kPlane.m_kNormal.Dot(kppoint - kStart) / fDenominator;
                          if (fFraction >= 0.0f && fFraction <= 1.0f)
                          {
                              NiPoint3 kHit = klinev * fFraction + kStart;
                              unsigned int uitshift = 1;
                              bool ballpositive = true;
                              for (unsigned int uitplane = 0; uitplane < 6 && ballpositive; ++uitplane, uitshift <<= 1)
                              {
                                  if ((uitshift & aViewPlanes.m_uiActivePlanes) && uitplane != uiplane && aViewPlanes.m_akCullingPlanes[uitplane].Distance(kHit) < 0.0f)
                                      ballpositive = false;
                              }
                              bedgevis = ballpositive;
                          }
                      }
                  }
              }
          }
          apEdgeDisabled[iEdge] = !bedgevis;
      }
    }

    if (!apEdgeDisabled[0] || !apEdgeDisabled[1] || !apEdgeDisabled[2] || !apEdgeDisabled[3])
        return true;

    bool bvisible = false;
    const NiPlane& kNearPlane = aViewPlanes.m_akCullingPlanes[0];
    NiPoint3 kRayStart;

    NiPoint3 kRayDirection;
    kRayStart = kNearPlane.m_kNormal * kNearPlane.m_fConstant;
    kRayEnd = kRayStart + kNearPlane.m_kNormal;
    kRayDirection = kRayEnd - kRayStart;
    NiPoint3 kpnorm = (apQuadPoints[1] - apQuadPoints[0]).UnitCross(apQuadPoints[2] - apQuadPoints[1]);
    float fDenominator = kpnorm.Dot(kRayDirection);
    if (fDenominator != 0.0f)
    {
        float fFraction = kpnorm.Dot(apQuadPoints[0] - kRayStart) / fDenominator;
        if (fFraction > 0.0f)
        {
            NiPoint3 kHit = kRayDirection * fFraction + kRayStart;
            NiPoint3 kquadcenter = (apQuadPoints[0] + apQuadPoints[1] + apQuadPoints[2] + apQuadPoints[3]) * 0.25f;
            NiPoint3 kvect = kHit - kquadcenter;
            NiPoint3 kSecondSide = apQuadPoints[2] - apQuadPoints[1];
            float fSecondLength = kSecondSide.UnitizeGetLength();
            float fSecondDistance = fabsf(kSecondSide.Dot(kvect));
            NiPoint3 kFirstSide = apQuadPoints[1] - apQuadPoints[0];
            float fFirstLength = kFirstSide.UnitizeGetLength();
            float fFirstDistance = fabsf(kFirstSide.Dot(kvect));
            bvisible = fSecondDistance <= fSecondLength * 0.5f && fFirstDistance <= fFirstLength * 0.5f;
        }
    }

    if (!bvisible)
    for (int iPlane = 2; iPlane < 6 && !bvisible; ++iPlane)
    {
        if (TestLineSegmentAllPlanes(apQuadPoints[0], apQuadPoints[2], aViewPlanes.GetPlane(iPlane), aViewPlanes)
            || TestLineSegmentAllPlanes(*(1 + apQuadPoints), apQuadPoints[3], aViewPlanes.GetPlane(iPlane), aViewPlanes))
            bvisible = true;
    }
    return bvisible;
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
