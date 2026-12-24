// Functions of Havok/physics/physics/dynamics/solver/hknpSolverInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1417647c0
namespace ns_hknpSolverInfo_ctor {
struct Object {
    uint8_t unk00[0xb0];
    float unkB0;
    uint8_t unkB4[0x18];
    uint32_t unkCC;
};

extern "C" float real_3f666666;
extern "C" float real_3f000000;
extern "C" __m128 xmm_0000000000000000c11cf5c300000000;
extern "C" float real_3c83126f;
extern "C" float real_3dcccccd;
extern "C" float real_42c80000;

void hknpSolverInfo_setTauAndDamping(Object* object, float weight, float minimum);
void hknpSolverInfo_setStepInfo(Object* object, const void* config, float scale, float delta, int count, int flags);
void hknpSolverInfo_setMaxTimDistance(Object* object, float threshold);

Object* hknpSolverInfo_ctor(Object* __restrict object)
{
    hknpSolverInfo_setTauAndDamping(object, real_3f000000, real_3f666666);

    __m128 config = xmm_0000000000000000c11cf5c300000000;
    hknpSolverInfo_setStepInfo(object, &config, real_3dcccccd, real_3c83126f, 4, 1);

    object->unkB0 = 0.1f;
    hknpSolverInfo_setMaxTimDistance(object, real_42c80000);
    object->unkCC = 0;

    return object;
}
}   // namespace ns_hknpSolverInfo_ctor

// @f4 0x141764b90
namespace ns_hknpSolverInfo_setMaxTimDistance {
extern float real_46fffe00;
extern __m128 hkMath_hkSse_floatTwo;

struct SolverInfo
{
    char pad[0x60];
    float invValue[4];
    float refinedValue[4];
};

struct SimdFloat4
{
    __m128 value;
    SimdFloat4() {}
    SimdFloat4(float scalar) { value = _mm_shuffle_ps(_mm_load_ss(&scalar), _mm_load_ss(&scalar), 0); }
    operator __m128() const { return value; }
};

void hknpSolverInfo_setMaxTimDistance(SolverInfo* self, float x)
{
    float inv = real_46fffe00 / x;
    SimdFloat4 v(inv);
    __m128 r = _mm_rcp_ps(v);
    _mm_store_ps(self->invValue, v);
    __m128 product = _mm_mul_ps(v, r);
    __m128 refined = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    __m128 result = _mm_mul_ps(refined, r);
    _mm_store_ps(self->refinedValue, result);
}
}   // namespace ns_hknpSolverInfo_setMaxTimDistance
