// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "shared/bscoremath.h"

// @f4 0x140f014f0  game/ai/PlayerCharacter_Combat.cpp:1695
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A& p) const {
        return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x));
    }
    float dot(const NiPoint3& p) const { return x*p.x + y*p.y + z*p.z; }
};
struct NiMatrix3 {
    NiPoint3A m_pEntry[3];
    NiPoint3 rotate(const NiPoint3& v) const {
        NiPoint3 r = {
            v.x*m_pEntry[0].x + v.y*m_pEntry[1].x + v.z*m_pEntry[2].x,
            v.x*m_pEntry[0].y + v.y*m_pEntry[1].y + v.z*m_pEntry[2].y,
            v.x*m_pEntry[0].z + v.y*m_pEntry[1].z + v.z*m_pEntry[2].z
        };
        return r;
    }
};
struct Actor { char referenceData[0xd0]; NiPoint3A data_Location; };
struct ActorTargetFinder {
    char state[0x10];
    NiPoint3 origin;
    NiPoint3 previous;
    NiPoint3 direction;
    char directionState[0x14];
    bool bIsValid;
};
extern float fMagnetismFalloffBorderMinRange_uValue_str, fMagnetismFalloffBorderMaxRange_uValue_str, fMagnetismMinActorWidth_uValue_str, fMagnetismFalloffBorderMaxMult_uValue_str, fMagnetismFalloffBorderMinMult_uValue_str;
extern float Actor_GetWidth(Actor*);
extern void NiMatrix3_FromEulerAnglesZXY(NiMatrix3*, float, float, float);

static float clamp(float const& value, float const& low, float const& high) {
    if (value > high) return high;
    if (value < low) return low;
    return value;
}

void PlayerMagnetismUtil_ActorTargetFinder_CalculateMagnetism(const ActorTargetFinder& test, float& arfFalloffMult, const NiPoint3& arRotationDelta, Actor* apActor, float afMagnetismFalloffBorder) {
    arfFalloffMult = 1.0f;
    if (apActor && test.bIsValid) {
        NiPoint3A delta = apActor->data_Location - NiPoint3A(test.origin);
        float distance = sqrtf(delta.dot(delta));
        if (distance > fMagnetismFalloffBorderMaxRange_uValue_str) distance = fMagnetismFalloffBorderMaxRange_uValue_str;
        else if (distance < fMagnetismFalloffBorderMinRange_uValue_str) distance = fMagnetismFalloffBorderMinRange_uValue_str;
        float fraction = (distance - fMagnetismFalloffBorderMinRange_uValue_str) / (fMagnetismFalloffBorderMaxRange_uValue_str - fMagnetismFalloffBorderMinRange_uValue_str);
        float scale = fraction * (fMagnetismFalloffBorderMaxMult_uValue_str - fMagnetismFalloffBorderMinMult_uValue_str) + fMagnetismFalloffBorderMinMult_uValue_str;
        float minimumRadius = fMagnetismMinActorWidth_uValue_str;
        float radius = Actor_GetWidth(apActor);
        float ffalloffRange = ((BSMAX(minimumRadius, radius)) * 0.5f + afMagnetismFalloffBorder) * scale;
        if (ffalloffRange > 0.0f) {
            NiMatrix3 deltaRot;
            NiMatrix3_FromEulerAnglesZXY(&deltaRot, arRotationDelta.z, arRotationDelta.x, 0.0f);
            float targetAimDotPerp = delta.dot(deltaRot.rotate(test.direction));
            targetAimDotPerp = clamp(targetAimDotPerp, -ffalloffRange, ffalloffRange);
            arfFalloffMult = 1.0f - powf(fabsf(targetAimDotPerp) / ffalloffRange, 0.7f);
        }
    }
}
