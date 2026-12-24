// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1410af320
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_GetProjectedPointForTarget_NiPoint3_NiPoint3_NiPoint3_float_float_bool {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
extern int iAimingNumIterations_uValue_str;
extern const float DEG_45_CombatUtilities;

// The five scalar arguments occupy the same slots as the static member.
// @f4-second-body 0x1410afa50
float CombatUtilities_FindAngleOfProjectile_float_float_float_float_bool(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot) {
  const float speedSquared = afSpeed * afSpeed;
  const float denominator = afGravity * afDeltaXY;
  const float discriminant =
      speedSquared * speedSquared -
      afGravity * (afGravity * afDeltaXY * afDeltaXY + 2.0f * afDeltaZ * speedSquared);
  if (discriminant > 0.0f) {
    const float root = sqrtf(discriminant);
    const float first = (speedSquared - root) / denominator;
    const float second = (speedSquared + root) / denominator;
    float selected;
    if (abLargeRoot)
      selected = first > second ? first : second;
    else
      selected = first < second ? first : second;
    return atanf(selected);
  }
  return DEG_45_CombatUtilities;
}

class CombatUtilities {
public:
  static NiPoint3 GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 aTargetLocation,
                                             NiPoint3 aTargetVelocity, float afProjectileSpeed,
                                             float afProjectileGravity, bool abHighArc);
};

// src: PC_PDB_2019 0x1410af320
NiPoint3 CombatUtilities::GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 aTargetLocation,
                                                     NiPoint3 aTargetVelocity, float afProjectileSpeed,
                                                     float afProjectileGravity, bool abHighArc) {
  int iNumIterations = iAimingNumIterations_uValue_str;
  if (aTargetVelocity.x == 0.0f && aTargetVelocity.y == 0.0f && aTargetVelocity.z == 0.0f)
    iNumIterations = 1;
  NiPoint3 kResult = aTargetLocation;
  if (afProjectileGravity == 0.0f) {
    for (int i = 0; i < iNumIterations; ++i) {
      float fDistance = (kResult - aStartLocation).Length();
      if (fDistance < 1.0f || fDistance > 8192.0f)
        break;
      float fTime = fDistance / afProjectileSpeed;
      kResult = aTargetLocation + aTargetVelocity * fTime;
    }
    return kResult;
  }
  float fAngle = 0.0f;
  for (int i = 0; i < iNumIterations; ++i) {
    NiPoint3 kDelta = kResult - aStartLocation;
    float fDeltaXY = kDelta.XYLength();
    float fDeltaZ = kDelta.z;
    if (fDeltaZ > 8192.0f || fDeltaXY < 1.0f || fDeltaXY > 8192.0f)
      break;
    fAngle = CombatUtilities_FindAngleOfProjectile_float_float_float_float_bool(fDeltaXY, fDeltaZ, afProjectileSpeed, afProjectileGravity, abHighArc);
    float fTime = fDeltaXY / (cosf(fAngle) * afProjectileSpeed);
    kResult = aTargetLocation + aTargetVelocity * fTime;
  }
  float fDeltaXY = (kResult - aStartLocation).XYLength();
  kResult.z = aStartLocation.z + fDeltaXY * tanf(fAngle);
  return kResult;
}
}   // namespace ns_CombatUtilities_GetProjectedPointForTarget_NiPoint3_NiPoint3_NiPoint3_float_float_bool
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
