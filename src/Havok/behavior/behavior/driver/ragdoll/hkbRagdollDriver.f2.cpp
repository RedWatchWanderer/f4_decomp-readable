// Functions of Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1416ff770
namespace ns_hkbRagdollDriver_setPhysicsToAnimationScale {
extern float real_3f800000;
extern float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
extern float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;

void hkbRagdollDriver_setPhysicsToAnimationScale(float arg1)
{
    if (!(arg1 == _mm_cvtss_f32(_mm_setzero_ps()))) {
        const float value81 = real_3f800000;
        hkbRagdollDriver_m_fPhysicsToAnimationScaleS = arg1;
        hkbRagdollDriver_m_fAnimationToPhysicsScaleS = (value81 / arg1);
    }
}
}   // namespace ns_hkbRagdollDriver_setPhysicsToAnimationScale
