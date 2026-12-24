// Functions of Havok/physics/constraintsolver/constraint/bilateral/hkp1dBilateralConstraintBuildJacobian in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1419e7d70
namespace ns_hkMath_quadReciprocal_hkp1dBilateralConstraintBuildJacobian {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkp1dBilateralConstraintBuildJacobian(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hkp1dBilateralConstraintBuildJacobian
