// Functions of game/ai/animation/BSAlignBoneModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>

// @f4 0x140834280
namespace ns_HK2NINS_NiTransform_hkQsTransformf {
struct Quaternion
{
    float w, x, y, z;
};
struct PackedTransform
{
    __m128 translation;
    float x, y, z, w;
    __m128 scale;
};
struct AlignedTransform
{
    __m128 basis[3];
    __m128 translationAndScale;
};


extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;
void NiQuaternion_ToRotation(const Quaternion* rotation, AlignedTransform* output);

AlignedTransform* HK2NINS_NiTransform_hkQsTransformf(AlignedTransform* output, const PackedTransform* input)
{
    Quaternion rotation;
    rotation.x = input->x;
    rotation.w = input->w;
    rotation.y = input->y;
    rotation.z = input->z;
    float inverseLength = 1.0f / sqrtf(rotation.w * rotation.w + rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z);
    rotation.w *= inverseLength;
    rotation.x *= inverseLength;
    rotation.y *= inverseLength;
    rotation.z *= inverseLength;
    NiQuaternion_ToRotation(&rotation, output);
    __m128 scale = _mm_and_ps(_mm_shuffle_ps(input->scale, input->scale, 0), DirectX_g_XMMaskW);
    __m128 translation = _mm_and_ps(input->translation, DirectX_g_XMMask3);
    output->translationAndScale = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(translation)));
    return output;
}
}   // namespace ns_HK2NINS_NiTransform_hkQsTransformf
