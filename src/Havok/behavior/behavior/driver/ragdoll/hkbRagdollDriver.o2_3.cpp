// Functions of Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1010
namespace ns_init_hkbRagdollDriver_m_fAnimationToPhysicsScaleS {
extern float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
extern float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;

// Derives one global setting from another at startup.
void init_hkbRagdollDriver_m_fAnimationToPhysicsScaleS()
{
    hkbRagdollDriver_m_fAnimationToPhysicsScaleS = 1.0f / hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
}
}   // namespace ns_init_hkbRagdollDriver_m_fAnimationToPhysicsScaleS
