// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141db5330
namespace ns_hkMath_quadReciprocal_bhkRagdollPenetrationUtil {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_bhkRagdollPenetrationUtil(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_bhkRagdollPenetrationUtil

// @f4 0x141db5350
namespace ns_hkMath_quadReciprocalSquareRoot_bhkRagdollPenetrationUtil {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_bhkRagdollPenetrationUtil(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_bhkRagdollPenetrationUtil

// @f4 0x141db5f70
namespace ns_bhkRagdollPenetrationUtil_ResetSystems {
extern const float real_447a0000;
extern float BSPrecisionTimer_fFrequencyMS;
extern float bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec_uValue_str;

// src: PDB 1.10.155
struct RagdollDetector;

// src: PDB 1.10.155
struct RagdollConstrainedSystem {
    void* pRoot3d;
    void* spRagdollSystem;
    RagdollDetector* pDetectionUtil;
    char PenetratedBones[0x10];
    bool bPenetrating;
};

// Layout of the ActiveSystems member: src: PDB 1.10.155
struct ActiveSystemArray : BSTArrayHeapAllocator, BSTArrayBase {
};

extern void hkaNpRagdollPenetrationDetector_resetBoneStates(RagdollDetector* detector);
extern int64_t BSPrecisionTimer_GetTimer();

// src: PDB 1.10.155
struct RagdollPenetrationUtil {
    char BaseSubobjects[0x10];
    ActiveSystemArray ActiveSystems;
    const void* pWorld;
    int64_t iStartTime;
    int64_t iTargetTime;

    // bhkRagdollPenetrationUtil::ResetSystems  // src: PDB 1.10.155
    void bhkRagdollPenetrationUtil_ResetSystems();
};

void RagdollPenetrationUtil::bhkRagdollPenetrationUtil_ResetSystems()
{
    for (uint32_t i = 0; i < ActiveSystems.size; ++i) {
        ((RagdollConstrainedSystem**)ActiveSystems.data)[i]->bPenetrating = true;
        hkaNpRagdollPenetrationDetector_resetBoneStates(((RagdollConstrainedSystem**)ActiveSystems.data)[i]->pDetectionUtil);
    }

    float scaledUpdateTime = real_447a0000 * bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec_uValue_str;
    iStartTime = BSPrecisionTimer_GetTimer();
    iTargetTime = (int64_t)(BSPrecisionTimer_fFrequencyMS * scaledUpdateTime);
}
}   // namespace ns_bhkRagdollPenetrationUtil_ResetSystems
