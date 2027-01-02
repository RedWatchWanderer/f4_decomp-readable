// Functions of Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x142007930  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:55
namespace ns_HasHeadingLimits {
struct hkBool {
    bool m_bool;
};

struct BSDirectAtModifier {
    uint8_t unk00[0x64];
    float m_limitHeadingDegreesCCW;
    float m_limitHeadingDegreesCW;
};


hkBool* HasHeadingLimits(hkBool* result, BSDirectAtModifier* arMod)
{
    float limit = 180.0f;
    if (limit > arMod->m_limitHeadingDegreesCCW || limit > arMod->m_limitHeadingDegreesCW)
        result->m_bool = true;
    else
        result->m_bool = false;
    return result;
}
}   // namespace ns_HasHeadingLimits

// @f4 0x142007c40  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:115
namespace ns_GetSourceBoneTargetOffsets {
class hkbModifier
{
public:
    virtual ~hkbModifier();
    uint64_t m_unk08;   // meaning unknown
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t m_unk40;
    uint64_t m_nodeInfo;
    hkBool m_enable;    // 0x50
};

class BSDirectAtModifier : public hkbModifier
{
public:
    hkBool m_directAtOn;                  // 0x58
    int8_t m_target;                      // 0x59
    int8_t m_context;                     // 0x5A
    int16_t m_sourceBoneIndex;            // 0x5C
    hkBool m_offsetsCharacterRelative;    // 0x5E
    int16_t m_startBoneIndex;             // 0x60
    int16_t m_endBoneIndex;               // 0x62
    float m_limitHeadingDegreesCCW;   // 0x64
    float m_limitHeadingDegreesCW;    // 0x68
    float m_limitPitchDegreesUp;      // 0x6C
    float m_limitPitchDegreesDown;    // 0x70
};

namespace BSCustomUtils
{
    float ComputeYawOffsetBetweenVectors(const hkVector4f& arVector1, const hkVector4f& arVector2);
    float ComputePitchOffsetBetweenVectors(const hkVector4f& arVector1, const hkVector4f& arVector2);
}

// `anonymous namespace'::HasHeadingLimits
hkBool HasHeadingLimits(const BSDirectAtModifier& arMod);

namespace
{
    // src: PC_PDB_2019 0x142007c40
    void GetSourceBoneTargetOffsets(const BSDirectAtModifier& arMod, hkBool aDirectAt, const hkVector4f& arTargetLocation,
                                    const hkVector4f& arSourceLocation, const hkVector4f& arSourceDir, float& arYawOffset,
                                    float& arPitchOffset)
    {
        if (aDirectAt)
        {
            const float fDegToRad = 0.017453292f;
            hkVector4f vecSourceToTarget;
            vecSourceToTarget.setSub(arTargetLocation, arSourceLocation);
            vecSourceToTarget.normalize<3>();

            arYawOffset = -BSCustomUtils::ComputeYawOffsetBetweenVectors(arSourceDir, vecSourceToTarget);
            arPitchOffset = BSCustomUtils::ComputePitchOffsetBetweenVectors(arSourceDir, vecSourceToTarget);

            const float fPitchUp = arMod.m_limitPitchDegreesUp * fDegToRad;
            const float fPitchDown = arMod.m_limitPitchDegreesDown * fDegToRad;
            if (HasHeadingLimits(arMod))
            {
                arYawOffset = hkMath::clamp(arYawOffset, -(arMod.m_limitHeadingDegreesCW * fDegToRad),
                                            arMod.m_limitHeadingDegreesCCW * fDegToRad);
            }
            arPitchOffset = hkMath::clamp(arPitchOffset, -fPitchDown, fPitchUp);
        }
        else
        {
            arYawOffset = 0.0f;
            arPitchOffset = 0.0f;
        }
    }
}
}   // namespace ns_GetSourceBoneTargetOffsets

// @f4 0x142007f50  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:179
namespace ns_UnwrapForNoYawLimit {
class hkBool {
public:
    char m_bool;
};

class BSDirectAtModifier {
public:
    char pad00[0xc4];
    float m_headingOffset;
};

namespace BSCustomUtils {
    void Wrap(float& value, float minVal, float maxVal);
}

namespace {
// src: PC_PDB_2019 0x142007f50
void UnwrapForNoYawLimit(BSDirectAtModifier& arMod, hkBool aWasWrapped) {
    if (aWasWrapped.m_bool) {
        BSCustomUtils::Wrap(arMod.m_headingOffset, -3.1415927f, 3.1415927f);
    }
}
}
}   // namespace ns_UnwrapForNoYawLimit

// @f4 0x142007f80  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:196
namespace ns_ApplySourceWSCounterAct {

float BSCustomUtils_ComputeYawOffsetBetweenVectors(void* self, void* arg);
float BSCustomUtils_ComputePitchOffsetBetweenVectors(void* self, void* arg);
float GetClampedSourceWSCounterActAngle(float a, float b);

struct BSDirectAtModifier {
    uint8_t unk00[0x9c];
    bool m_counteractSourceBoneWorldSpaceDelta;
    uint8_t unk9d[0x23];
    bool m_firstModify;
    float m_headingOffset;
    float m_pitchOffset;
    uint8_t unkCC[0x74];
    uint8_t data140[0x10];
};

void ApplySourceWSCounterAct(BSDirectAtModifier* arMod, bool aDirectAt, void* arSourceDirWS, float aYawTargetOffset, float aPitchTargetOffset)
{
    if (!aDirectAt)
        return;
    if (!arMod->m_counteractSourceBoneWorldSpaceDelta)
        return;
    if (arMod->m_firstModify)
        return;

    float a = BSCustomUtils_ComputeYawOffsetBetweenVectors(arMod->data140, arSourceDirWS);
    float negA = a;
    negA = -negA;
    float b = BSCustomUtils_ComputePitchOffsetBetweenVectors(arMod->data140, arSourceDirWS);

    float valueC42 = arMod->m_headingOffset;
    float r1 = GetClampedSourceWSCounterActAngle(negA, valueC42 - aYawTargetOffset);
    arMod->m_headingOffset = valueC42 - r1;

    float valueC82 = arMod->m_pitchOffset;
    float r2 = GetClampedSourceWSCounterActAngle(b, valueC82 - aPitchTargetOffset);
    arMod->m_pitchOffset = valueC82 - r2;
}
}   // namespace ns_ApplySourceWSCounterAct

// @f4 0x142008080  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:220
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

// @f4 0x142008140  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:242
struct BSDirectAtModifier
{
    char pad0[0xB0];
    uint8_t m_drawDebugInfo; // +0xB0
    char padB1[0xB];
    float m_currentGain; // +0xBC
    char padC0[0x4];
    float m_headingOffset; // +0xC4
    float m_pitchOffset; // +0xC8
};

void UpdateAngles(int64_t arMod,float aYawTargetOffset,float aPitchTargetOffset)
{
  BSDirectAtModifier* pBSDirectAtModifier = reinterpret_cast<BSDirectAtModifier*>(arMod);
  pBSDirectAtModifier->m_headingOffset =
       (aYawTargetOffset - pBSDirectAtModifier->m_headingOffset) * pBSDirectAtModifier->m_currentGain +
       pBSDirectAtModifier->m_headingOffset;
  pBSDirectAtModifier->m_pitchOffset =
       (aPitchTargetOffset - pBSDirectAtModifier->m_pitchOffset) * pBSDirectAtModifier->m_currentGain +
       pBSDirectAtModifier->m_pitchOffset;
}

// @f4 0x142008190  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:255
extern unsigned char real_3c23d70a[];

void ApplyHeuristics(__int64 arMod, unsigned char aDirectAt, float aYawTargetOffset, float aPitchTargetOffset)
{
    BSDirectAtModifier* pBSDirectAtModifier = reinterpret_cast<BSDirectAtModifier*>(arMod);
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
    __m128 t5007;
    __m128i t1012;
    __m128i t1013;
    __m128i t1014;
    __m128 t5008;
    float t1015;
    __m128 t5010;
    __m128i t1016;
    __m128i t1017;
    __m128i t1018;
    __m128 t5011;
    float t5012;
    float t1004 = *(float*)real_3c23d70a;
    unsigned int t1006 = (unsigned int)0;
    if (aDirectAt == (unsigned char)0) {
        t1001 = pBSDirectAtModifier->m_headingOffset;
        v_lh1 = t1001;
        t5001 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1002 = _mm_castps_si128(t5001);
        t1003 = _mm_slli_epi32(t1002, 1);
        t1005 = _mm_srli_epi32(t1003, 1);
        t5002 = _mm_castsi128_ps(t1005);
        t5003 = _mm_cvtss_f32(t5002);
        if (!(t5003 >= t1004)) {
            reinterpret_cast<int&>(pBSDirectAtModifier->m_headingOffset) = (int)(t1006);
        }
        t1007 = pBSDirectAtModifier->m_pitchOffset;
        v_lh1 = t1007;
        t5004 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1008 = _mm_castps_si128(t5004);
        t1009 = _mm_slli_epi32(t1008, 1);
        t1010 = _mm_srli_epi32(t1009, 1);
        t5005 = _mm_castsi128_ps(t1010);
        t5006 = _mm_cvtss_f32(t5005);
        if (!(t5006 >= t1004)) {
            reinterpret_cast<int&>(pBSDirectAtModifier->m_pitchOffset) = (int)(t1006);
        }
    }
    float t1011 = aYawTargetOffset - pBSDirectAtModifier->m_headingOffset;
    v_lh1 = t1011;
    t5007 = _mm_load_ss((float*)((__int64)&v_lh1));
    t1012 = _mm_castps_si128(t5007);
    t1013 = _mm_slli_epi32(t1012, 1);
    t1014 = _mm_srli_epi32(t1013, 1);
    t5008 = _mm_castsi128_ps(t1014);
    float t5009 = _mm_cvtss_f32(t5008);
    if (!(t5009 >= t1004)) {
        t1015 = aPitchTargetOffset - pBSDirectAtModifier->m_pitchOffset;
        v_lh1 = t1015;
        t5010 = _mm_load_ss((float*)((__int64)&v_lh1));
        t1016 = _mm_castps_si128(t5010);
        t1017 = _mm_slli_epi32(t1016, 1);
        t1018 = _mm_srli_epi32(t1017, 1);
        t5011 = _mm_castsi128_ps(t1018);
        t5012 = _mm_cvtss_f32(t5011);
        if (!(t5012 >= t1004)) {
            reinterpret_cast<int&>(pBSDirectAtModifier->m_currentGain) = (int)(t1006);
        }
    }
}

// @f4 0x1420089a0  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:367
namespace ns_SetOutputVariables {
float BSCustomUtils_ComputeYawOffsetBetweenVectors(void* a, void* b);
float BSCustomUtils_ComputePitchOffsetBetweenVectors(void* a, void* b);

struct BSDirectAtModifier
{
    uint8_t unk00[0x5e];
    uint8_t m_offsetsCharacterRelative;
    uint8_t unk5f[0xb4 - 0x5f];
    float m_currentHeadingOffset;
    float m_currentPitchOffset;
    uint8_t unkbc[0xc4 - 0xbc];
    float m_headingOffset;
    float m_pitchOffset;
};

void SetOutputVariables(void* arCharacterDir, void* arSourceDir, BSDirectAtModifier* arMod)
{
    arMod->m_currentHeadingOffset = arMod->m_headingOffset;
    arMod->m_currentPitchOffset = arMod->m_pitchOffset;

    if (arMod->m_offsetsCharacterRelative)
    {
        float dx = BSCustomUtils_ComputeYawOffsetBetweenVectors(arSourceDir, arCharacterDir);
        dx = -dx;
        float dy = BSCustomUtils_ComputePitchOffsetBetweenVectors(arSourceDir, arCharacterDir);
        arMod->m_currentHeadingOffset -= dx;
        arMod->m_currentPitchOffset -= dy;
    }
}
}   // namespace ns_SetOutputVariables

// @f4 0x142008a50  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:391

void BSCustomUtils_DrawDebugTripod(void* arg, float value);

void DrawDebugVisuals(uint8_t* arMod, void* arSourceBonePose)
{
    if (reinterpret_cast<BSDirectAtModifier*>(arMod)->m_drawDebugInfo != 0)
        BSCustomUtils_DrawDebugTripod(arSourceBonePose, 15.0f);
}

// @f4 0x142008a80  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:405
namespace ns_PostModify {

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

// @f4 0x142b14e80  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:26
extern __m128 xmm_00000000000000003f80000000000000;
extern __m128 CharacterFwd;

// src: REASONED; Copies the static scalar value.
void init_CharacterFwd() {
    CharacterFwd = xmm_00000000000000003f80000000000000;
}
