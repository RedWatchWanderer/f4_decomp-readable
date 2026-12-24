// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14200b910
namespace ns_GetBoneLimitsFwd {
class hkaPose;
extern const hkQsTransformf &hkaPose_calculateBoneModelSpace(const hkaPose *, int);
class hkaPose {
  char skeletonAndLocalPose[24];
  hkQsTransformf *modelPose;
  int modelSize, modelCapacity;
  unsigned *boneFlags;

public:
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    if (!(boneFlags[bone] & 2))
      return modelPose[bone];
    return hkaPose_calculateBoneModelSpace(this, bone);
  }
};
struct BSLookAtModifierBoneData {
  short boneIndex;
  char axes[54];
  float limitUp, limitDown;
  char trackingData[448];
  float angleOffset;
};
class BSLookAtModifier {
public:
  char modifierState[89];
  bool adjustLimits;
};
extern void BSLookAtModifierBoneData_GetUpAxisMS(const BSLookAtModifierBoneData *,
                          const hkQsTransformf &, hkVector4f &);
extern const BSLookAtModifierBoneData &
GetBoneParent_BSLookAtModifier_BSLookAtModifierBoneData(const BSLookAtModifier &, const BSLookAtModifierBoneData &);
extern void BSLookAtModifierUtils_GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData &,
                          const hkQsTransformf &,
                          const BSLookAtModifierBoneData &,
                          const hkQsTransformf &, float &);

void GetBoneLimitsFwd_BSLookAtModifierUtils(const BSLookAtModifier &modifier, const hkaPose &pose,
                   int boneCount, const BSLookAtModifierBoneData &bone,
                   float &upper, float &lower) {
  hkVector4f up;
  BSLookAtModifierBoneData_GetUpAxisMS(&bone, pose.getBoneModelSpace(bone.boneIndex), up);
  float upAngle = bone.limitUp * 0.01745329252f;
  float downAngle = bone.limitDown * 0.01745329252f;
  bool inverted = up(2) < 0;
  upper = inverted ? downAngle : upAngle;
  lower = inverted ? upAngle : downAngle;
  if (modifier.adjustLimits) {
    if (bone.angleOffset > 0)
      upper = hkMath::max2(upper - hkMath::fabs(bone.angleOffset), 0.0f);
    else if (bone.angleOffset < 0)
      lower = hkMath::max2(lower - hkMath::fabs(bone.angleOffset), 0.0f);
    float offset = 0;
    const BSLookAtModifierBoneData &parent = GetBoneParent_BSLookAtModifier_BSLookAtModifierBoneData(modifier, bone);
    if (parent.boneIndex >= 0 && parent.boneIndex < boneCount) {
      BSLookAtModifierUtils_GetBoneAngleOffsetFwd(bone, pose.getBoneModelSpace(bone.boneIndex), parent,
                    pose.getBoneModelSpace(parent.boneIndex), offset);
      if (offset > 0)
        upper = hkMath::max2(upper - hkMath::fabs(offset), 0.0f);
      else if (offset < 0)
        lower = hkMath::max2(lower - hkMath::fabs(offset), 0.0f);
    }
  }
}
}   // namespace ns_GetBoneLimitsFwd

// @f4 0x14200bb90
namespace ns_GetBoneLimitsVert {
class hkaPose {
public:
  char localPose[0x18];
  hkQsTransformf *modelPose;
  char count[8];
  unsigned *flags;
  const hkQsTransformf &getBoneModelSpace(int index) const;
};
struct BSLookAtModifierBoneData {
  short boneIndex;
  char axisData[0x3e];
  float limitUp, limitDown;
  char boneData[0x200 - 0x48];
  float angleHorz, angleVert;
};
class BSLookAtModifier {
public:
  char modifierData[0x59];
  bool useBoneGains;
};
extern class hkQsTransformf const &hkaPose_calculateBoneModelSpace(hkaPose const *self,
                                                 int theBoneIdx);
extern void BSLookAtModifierBoneData_GetUpAxisMS(BSLookAtModifierBoneData const *self,
                          class hkQsTransformf const &arBoneMS,
                          class hkVector4f &arOut);
extern struct BSLookAtModifierBoneData const &
GetBoneParent_BSLookAtModifier_BSLookAtModifierBoneData(class BSLookAtModifier const &arModifierC,
              struct BSLookAtModifierBoneData const &arBoneC);
extern void BSLookAtModifierUtils_GetBoneAngleOffsetVert(struct BSLookAtModifierBoneData const &arBoneC,
                          class hkQsTransformf const &arBoneMSC,
                          struct BSLookAtModifierBoneData const &arParentBoneC,
                          class hkQsTransformf const &arParentBoneMSC,
                          float &arAngleOffsetVert);

inline const hkQsTransformf &hkaPose::getBoneModelSpace(int i) const {
  if (!(flags[i] & 2))
    return modelPose[i];
  return hkaPose_calculateBoneModelSpace(this, i);
}
inline float reduceAngle(float limit, float offset) {
  __m128i bits = _mm_castps_si128(_mm_load_ss(&offset));
  __m128 magnitude =
      _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
  float zero = 0;
  float difference = limit - _mm_cvtss_f32(magnitude);
  return _mm_cvtss_f32(
      _mm_max_ss(_mm_load_ss(&difference), _mm_load_ss(&zero)));
}
// src: PC_PDB_2019 0x14200bb90
void GetBoneLimitsVert(const BSLookAtModifier &arModifierC,
                       const hkaPose &arPoseC, int aiBoneCountC,
                       const BSLookAtModifierBoneData &arBoneC,
                       float &aVertPlaneLimitPos, float &aVertPlaneLimitNeg) {
  hkVector4f up;
  BSLookAtModifierBoneData_GetUpAxisMS(&arBoneC, arPoseC.getBoneModelSpace(arBoneC.boneIndex), up);
  float hi = arBoneC.limitUp * 0.017453292f,
        lo = arBoneC.limitDown * 0.017453292f;
  bool inverted = up.m_quad.m128_f32[2] < 0;
  aVertPlaneLimitPos = inverted ? lo : hi;
  aVertPlaneLimitNeg = inverted ? hi : lo;
  if (arModifierC.useBoneGains) {
    if (arBoneC.angleVert > 0)
      aVertPlaneLimitPos = reduceAngle(aVertPlaneLimitPos, arBoneC.angleVert);
    else if (arBoneC.angleHorz < 0)
      aVertPlaneLimitNeg = reduceAngle(aVertPlaneLimitNeg, arBoneC.angleVert);
    float offset = 0;
    const BSLookAtModifierBoneData &parent =
        GetBoneParent_BSLookAtModifier_BSLookAtModifierBoneData(arModifierC, arBoneC);
    if (parent.boneIndex >= 0 && parent.boneIndex < aiBoneCountC) {
      BSLookAtModifierUtils_GetBoneAngleOffsetVert(arBoneC, arPoseC.getBoneModelSpace(arBoneC.boneIndex),
                    parent, arPoseC.getBoneModelSpace(parent.boneIndex),
                    offset);
      if (offset > 0)
        aVertPlaneLimitPos = reduceAngle(aVertPlaneLimitPos, offset);
      else if (offset < 0)
        aVertPlaneLimitNeg = reduceAngle(aVertPlaneLimitNeg, offset);
    }
  }
}
}   // namespace ns_GetBoneLimitsVert
