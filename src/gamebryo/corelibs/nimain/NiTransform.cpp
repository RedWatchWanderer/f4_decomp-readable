// Functions of gamebryo/corelibs/nimain/NiTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee8f0
namespace ns_init_NiTransform_IDENTITY {
extern __m128 xmm_00000000000000003f80000000000000;
extern __m128 xmm_000000003f8000000000000000000000;
extern __m128 xmm_0000000000000000000000003f800000;
extern __m128 xmm_3f800000000000000000000000000000;
extern __m128 NiTransform_IDENTITY;
extern __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x;
extern __m128 NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x;
extern __m128 NiTransform_IDENTITY_m_Translate_x;

__m128 init_NiTransform_IDENTITY()
{
    NiTransform_IDENTITY = xmm_0000000000000000000000003f800000;
    NiTransform_IDENTITY_m_Translate_x = xmm_3f800000000000000000000000000000;
    NiTransform_IDENTITY_m_Rotate_m_pEntry_1_v_x = xmm_00000000000000003f80000000000000;
    NiTransform_IDENTITY_m_Rotate_m_pEntry_2_v_x = xmm_000000003f8000000000000000000000;
    return xmm_3f800000000000000000000000000000;
}
}   // namespace ns_init_NiTransform_IDENTITY

// @f4 0x142aee930
namespace ns_init_NiTransform_PlayerAdjust {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float NiTransform_PlayerAdjust;
extern float NiTransform_PlayerAdjust_y;
extern float NiTransform_PlayerAdjust_z;

void init_NiTransform_PlayerAdjust()
{
    NiTransform_PlayerAdjust = NiPoint3_ZERO_2;
    NiTransform_PlayerAdjust_y = NiPoint3_ZERO_y;
    NiTransform_PlayerAdjust_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_NiTransform_PlayerAdjust

// @f4 0x142aee970
namespace ns_init_NiTransform_ZERO {
extern __declspec(align(16)) unsigned char NiTransform_ZERO[];
extern __declspec(align(16)) unsigned char NiTransform_ZERO_m_Rotate_m_pEntry_1_v_x[];
extern __declspec(align(16)) unsigned char NiTransform_ZERO_m_Rotate_m_pEntry_2_v_x[];
extern __declspec(align(16)) unsigned char NiTransform_ZERO_m_Translate_x[];

// Zeroes four aligned 16-byte globals and returns 0.0f.
// Q14: each zero is spelled differently so cl keeps three separate xorps registers (as in the original).
float init_NiTransform_ZERO(void)
{
    __m128 zA = _mm_setzero_ps();
    __m128 zB = _mm_set1_ps(0.0f);
    __m128 zC = _mm_set_ps(0.0f, 0.0f, 0.0f, 0.0f);
    *(__m128*)NiTransform_ZERO = zA;
    *(__m128*)NiTransform_ZERO_m_Rotate_m_pEntry_1_v_x = zB;
    *(__m128*)NiTransform_ZERO_m_Rotate_m_pEntry_2_v_x = zC;
    *(__m128*)NiTransform_ZERO_m_Translate_x = zA;
    return _mm_cvtss_f32(zA);
}
}   // namespace ns_init_NiTransform_ZERO
