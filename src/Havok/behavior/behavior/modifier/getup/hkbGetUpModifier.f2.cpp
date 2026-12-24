// Functions of Havok/behavior/behavior/modifier/getup/hkbGetUpModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ede320
namespace ns_hkbGetUpModifier_isValid {
extern "C" {
const void* hkbVariableBindingSet_findBindingByMemberPath(const void*, const char*);
void* hkStringPtr_operator_assign_char(void*, const char*);
extern __m128 g_vectorfConstants_2_m128_f32_0;
}

struct GetUpMod {
    uint8_t pad0[0x10];
    const void* bindingSet;
    uint8_t pad18[0x48];
    __m128 groundNormal;
    uint32_t pad70;
    float alignWithGroundDuration;
    int16_t rootBoneIndex;
    int16_t otherBoneIndex;
    int16_t anotherBoneIndex;
};

extern "C" bool hkbGetUpModifier_isValid(const GetUpMod* self, const void* character, void* errorOut) {
    const void* bs = self->bindingSet;
    bool hasRoot = (self->rootBoneIndex >= 0) || (bs && hkbVariableBindingSet_findBindingByMemberPath(bs, "rootBoneIndex") != 0);
    bool hasOther = (self->otherBoneIndex >= 0) || (bs && hkbVariableBindingSet_findBindingByMemberPath(bs, "otherBoneIndex") != 0);
    bool hasAnother = (self->anotherBoneIndex >= 0) || (bs && hkbVariableBindingSet_findBindingByMemberPath(bs, "anotherBoneIndex") != 0);

    if ((int)hasAnother + (int)hasOther + (int)hasRoot < 3) {
        hkStringPtr_operator_assign_char(errorOut, "You must specify all three bone indices.");
        return false;
    }

    if (self->rootBoneIndex >= 0 && self->otherBoneIndex >= 0 && self->anotherBoneIndex >= 0) {
        if (self->rootBoneIndex == self->otherBoneIndex ||
            self->rootBoneIndex == self->anotherBoneIndex ||
            self->otherBoneIndex == self->anotherBoneIndex) {
            hkStringPtr_operator_assign_char(errorOut, "You must specify unique bone indices for the pose matching bones.");
            return false;
        }
    }

    bool hasDur = (self->alignWithGroundDuration > 0.0f) || (bs && hkbVariableBindingSet_findBindingByMemberPath(bs, "alignWithGroundDuration") != 0);

    __m128 diff = _mm_sub_ps(self->groundNormal, g_vectorfConstants_2_m128_f32_0);
    __m128 absDiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    bool isZero = (_mm_movemask_ps(_mm_cmple_ps(absDiff, _mm_set1_ps(0.001f))) == 0xf);
    bool hasNormal = !isZero || (bs && hkbVariableBindingSet_findBindingByMemberPath(bs, "groundNormal") != 0);

    if (hasDur && !hasNormal) {
        hkStringPtr_operator_assign_char(errorOut, "If m_alignWithGroundDuration is non-zero you should set m_groundNormal.");
        return false;
    }
    return true;
}
}   // namespace ns_hkbGetUpModifier_isValid
