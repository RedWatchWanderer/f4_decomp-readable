// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141e17080
namespace ns_bhkQuadOrientationController_AddSupportHeight {
extern const __m128 hkVector4fComparison_maskToComparison_16_bhkQuadOrientationController;
extern const float real_00800000;

struct hkVector4f
{
    __m128 m_quad;
};

class bhkQuadOrientationController
{
public:
    virtual void v0();
    char unk08[8];
    hkVector4f SupportQueryPosA_WS[4];
    hkVector4f SupportQueryPosA_BS[4];
    hkVector4f SupportHeight[4];
    unsigned int SupportHeightCount[4];
    void AddSupportHeight(unsigned int aiIndex, const hkVector4f& arvContactPoint);
};

void bhkQuadOrientationController::AddSupportHeight(unsigned int aiIndex, const hkVector4f& arvContactPoint)
{
    __m128 cur = SupportHeight[aiIndex].m_quad;
    __m128 a = _mm_and_ps(hkVector4fComparison_maskToComparison_16_bhkQuadOrientationController, cur);
    a = _mm_or_ps(a, _mm_shuffle_ps(a, a, 0x4e));
    a = _mm_or_ps(a, _mm_shuffle_ps(a, a, 0xb1));
    __m128 nv;
    if (_mm_cvtss_f32(a) != real_00800000)
        nv = _mm_add_ps(arvContactPoint.m_quad, cur);
    else
        nv = arvContactPoint.m_quad;
    SupportHeight[aiIndex].m_quad = nv;
    ++SupportHeightCount[aiIndex];
}
}   // namespace ns_bhkQuadOrientationController_AddSupportHeight
