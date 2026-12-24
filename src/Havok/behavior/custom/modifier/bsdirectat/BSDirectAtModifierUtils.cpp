// Functions of Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142008080
namespace ns_UpdateGains {
struct hkBool
{
    char m_bool;
};

struct BSDirectAtModifier
{
    char pad00[0x58];
    char pad58[0x1c];
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    char pad84[0x38];
    float m_currentGain;
    char padC0[0x90];
    hkBool m_counteractSourceBoneWorldSpaceDelta;
};

extern "C" float BSCustomUtils_CalcTimeDeltaAdjustedGain(float gain, float timeStep);

namespace
{
// src: PC_PDB_2019 0x142008080
void UpdateGains(BSDirectAtModifier& arMod, hkBool aDirectAt, float aTimeStep)
{
    float gain = BSCustomUtils_CalcTimeDeltaAdjustedGain(aDirectAt.m_bool ? arMod.m_onGain : arMod.m_offGain, aTimeStep);
    float leadIn = BSCustomUtils_CalcTimeDeltaAdjustedGain(aDirectAt.m_bool ? arMod.m_onLeadIn : arMod.m_offLeadIn, aTimeStep);
    if (arMod.m_counteractSourceBoneWorldSpaceDelta.m_bool)
    {
        arMod.m_currentGain = 1.0f;
        arMod.m_counteractSourceBoneWorldSpaceDelta.m_bool = 0;
        return;
    }
    float currentGain = arMod.m_currentGain;
    arMod.m_currentGain = currentGain + (gain - currentGain) * leadIn;
}
}
}   // namespace ns_UpdateGains

// @f4 0x142008140
namespace ns_UpdateAngles {
void UpdateAngles(int64_t argument1,float argument2,float argument3)
{
  *(float *)(argument1 + 0xc4) =
       (argument2 - *(float *)(argument1 + 0xc4)) * *(float *)(argument1 + 0xbc) +
       *(float *)(argument1 + 0xc4);
  *(float *)(argument1 + 200) =
       (argument3 - *(float *)(argument1 + 200)) * *(float *)(argument1 + 0xbc) +
       *(float *)(argument1 + 200);
  return;
}
}   // namespace ns_UpdateAngles

// @f4 0x142008190
namespace ns_ApplyHeuristics {
extern unsigned char real_3c23d70a[];

int ApplyHeuristics(__int64 a0, unsigned char a1, float a2, float a3)
{
    float t1004;
    unsigned int t1006;
    float t1001;
    float v_lh1;
    __m128 t5001;
    __m128i t1002;
    __m128i t1003;
    __m128i t1005;
    __m128 t5002;
    float t5003;
    float t1007;
    __m128 t5004;
    __m128i t1008;
    __m128i t1009;
    __m128i t1010;
    __m128 t5005;
    float t5006;
    float t1011;
    __m128 t5007;
    __m128i t1012;
    __m128i t1013;
    __m128i t1014;
    __m128 t5008;
    float t5009;
    float t1015;
    __m128 t5010;
    __m128i t1016;
    __m128i t1017;
    __m128i t1018;
    __m128 t5011;
    float t5012;
    t1004 = (float)((float)(*(float*)real_3c23d70a));
    t1006 = (unsigned int)((unsigned int)0);
    if ((unsigned char)(a1) == (unsigned char)0) {
        t1001 = (float)(*(float*)((char*)((__int64)(a0)) + 196));
        v_lh1 = (float)(t1001);
        t5001 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1002 = _mm_castps_si128(t5001);
        t1003 = _mm_slli_epi32(t1002, (int)1);
        t1005 = _mm_srli_epi32(t1003, (int)1);
        t5002 = _mm_castsi128_ps(t1005);
        t5003 = _mm_cvtss_f32(t5002);
        if (!(t5003 >= t1004)) {
            *(int*)((char*)((__int64)(a0)) + 196) = (int)(t1006);
        }
        t1007 = (float)(*(float*)((char*)((__int64)(a0)) + 200));
        v_lh1 = (float)(t1007);
        t5004 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1008 = _mm_castps_si128(t5004);
        t1009 = _mm_slli_epi32(t1008, (int)1);
        t1010 = _mm_srli_epi32(t1009, (int)1);
        t5005 = _mm_castsi128_ps(t1010);
        t5006 = _mm_cvtss_f32(t5005);
        if (!(t5006 >= t1004)) {
            *(int*)((char*)((__int64)(a0)) + 200) = (int)(t1006);
        }
    }
    t1011 = (float)((float)(a2) - (float)*(float*)((char*)((__int64)(a0)) + 196));
    v_lh1 = (float)(t1011);
    t5007 = _mm_load_ss((float*)((__int64)&v_lh1));
    t1012 = _mm_castps_si128(t5007);
    t1013 = _mm_slli_epi32(t1012, (int)1);
    t1014 = _mm_srli_epi32(t1013, (int)1);
    t5008 = _mm_castsi128_ps(t1014);
    t5009 = _mm_cvtss_f32(t5008);
    if (!(t5009 >= t1004)) {
        t1015 = (float)((float)(a3) - (float)*(float*)((char*)((__int64)(a0)) + 200));
        v_lh1 = (float)(t1015);
        t5010 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1016 = _mm_castps_si128(t5010);
        t1017 = _mm_slli_epi32(t1016, (int)1);
        t1018 = _mm_srli_epi32(t1017, (int)1);
        t5011 = _mm_castsi128_ps(t1018);
        t5012 = _mm_cvtss_f32(t5011);
        if (!(t5012 >= t1004)) {
            *(int*)((char*)((__int64)(a0)) + 188) = (int)(t1006);
        }
    }
    return (int)((int)(t1006));
}
}   // namespace ns_ApplyHeuristics

// @f4 0x1420089a0
namespace ns_SetOutputVariables {

float BSCustomUtils_ComputeYawOffsetBetweenVectors(void* a, void* b);
float BSCustomUtils_ComputePitchOffsetBetweenVectors(void* a, void* b);

struct State
{
    uint8_t unk00[0x5e];
    uint8_t flag;
    uint8_t unk5f[0xb4 - 0x5f];
    float x;
    float y;
    uint8_t unkbc[0xc4 - 0xbc];
    float srcX;
    float srcY;
};

void SetOutputVariables(void* a, void* b, State* state)
{
    state->x = state->srcX;
    state->y = state->srcY;

    if (state->flag)
    {
        float dx = BSCustomUtils_ComputeYawOffsetBetweenVectors(b, a);
        dx = -dx;
        float dy = BSCustomUtils_ComputePitchOffsetBetweenVectors(b, a);
        state->x = state->x - dx;
        state->y = state->y - dy;
    }
}
}   // namespace ns_SetOutputVariables

// @f4 0x142008a50
namespace ns_DrawDebugVisuals {
extern float real_41700000;

void BSCustomUtils_DrawDebugTripod(void* arg, float value);

void DrawDebugVisuals(uint8_t* object, void* arg)
{
    if (object[0xb0] != 0)
        BSCustomUtils_DrawDebugTripod(arg, real_41700000);
}
}   // namespace ns_DrawDebugVisuals

// @f4 0x142008a80
namespace ns_PostModify {
class hkBool
{
public:
    hkBool() : m_bool(false) {}
    hkBool(bool b) : m_bool(b) {}
    hkBool& operator=(bool b)
    {
        m_bool = b;
        return *this;
    }

private:
    bool m_bool;
};

class BSDirectAtModifier
{
public:
    uint8_t m_unk000[0xC0];     // 0x000
    hkBool  m_firstModify;      // 0x0C0
    uint8_t m_unk0C1[0x7F];     // 0x0C1
    __m128  m_sourceBoneDirWS;  // 0x140
};

void PostModify(BSDirectAtModifier& arMod, const __m128& aSourceDirWS)
{
    arMod.m_sourceBoneDirWS = aSourceDirWS;
    arMod.m_firstModify = false;
}
}   // namespace ns_PostModify
