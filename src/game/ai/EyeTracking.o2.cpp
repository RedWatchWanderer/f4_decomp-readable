// Functions of game/ai/EyeTracking in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "Setting.h"

// @f4 0x1409be800
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CalculateTargetTexCoordOffsets {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern float fSinEyeLeftRightMaximumAngle, fSinEyeUpMaximumAngle, fSinEyeDownMaximumAngle;

extern SettingT<GameSettingCollection> fEyeProjectionMult;
namespace {
// src: PC_PDB_2019 0x1409be800
void CalculateTargetTexCoordOffsets(const NiPoint3 *apNormalizedRelativeToEye,
                                    const NiMatrix3 **apEyeParentWorldMatrices,
                                    unsigned uiNumToCompute,
                                    NiPoint2 *apTexCoords) {
  const unsigned count = uiNumToCompute;
  for (unsigned i = 0; i < count; ++i) {
    const NiMatrix3 &parent = *apEyeParentWorldMatrices[i];
    const NiPoint3 up = NiPoint3(parent.m_pEntry[2].v.x, parent.m_pEntry[2].v.y, parent.m_pEntry[2].v.z);
    const float upDot = (apNormalizedRelativeToEye[i] * up);
    const NiPoint3 upOffset = apNormalizedRelativeToEye[i] - upDot * up;
    float horizontal = -upOffset.z;
    const NiPoint3 right = NiPoint3(parent.m_pEntry[0].v.x, parent.m_pEntry[0].v.y, parent.m_pEntry[0].v.z);
    float vertical = (apNormalizedRelativeToEye[i] - right * (apNormalizedRelativeToEye[i] * right)).x;
    if (horizontal >= fSinEyeLeftRightMaximumAngle) horizontal = fSinEyeLeftRightMaximumAngle;
    const float horizontalScale = fEyeProjectionMult.Float();
    apTexCoords[i].x = (-fSinEyeLeftRightMaximumAngle > horizontal ? -fSinEyeLeftRightMaximumAngle : horizontal) * horizontalScale;
    if (vertical >= fSinEyeUpMaximumAngle) vertical = fSinEyeUpMaximumAngle;
    const float verticalScale = fEyeProjectionMult.Float();
    apTexCoords[i].y = (fSinEyeDownMaximumAngle > vertical ? fSinEyeDownMaximumAngle : vertical) * verticalScale;
  }
}
}
}   // namespace ns_CalculateTargetTexCoordOffsets
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
