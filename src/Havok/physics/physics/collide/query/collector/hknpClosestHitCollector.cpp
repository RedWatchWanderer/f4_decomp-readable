// Functions of Havok/physics/physics/collide/query/collector/hknpClosestHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x1414ae7e0
namespace ns_hknpClosestHitCollector_addHit {
union ExtentValue
{
    float value;
    uint32_t bits;
};

struct BlockPair
{
    __m128 first;
    __m128 second;
};

struct Source
{
    BlockPair blocks;
    ExtentValue extent;
    uint32_t unk24;
    uint32_t unk28;
    uint16_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint16_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint64_t unk50;
    uint32_t unk58;
    uint32_t unk5C;
};

struct Dest
{
    uint64_t unk00;
    uint64_t unk08;
    __m128 broadcast;
    BlockPair blocks;
    ExtentValue extent;
    uint32_t unk44;
    uint32_t unk48;
    uint16_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint64_t unk58;
    uint32_t unk60;
    uint16_t unk64;
    uint32_t unk68;
    uint32_t unk6C;
    uint64_t unk70;
    uint32_t unk78;
    uint32_t unk7C;
    uint8_t flag;
};

void hknpClosestHitCollector_addHit(Dest* dest, const Source* source)
{
    if (dest->extent.value > source->extent.value)
    {
        dest->blocks = source->blocks;
        dest->extent.bits = source->extent.bits;
        dest->unk48 = source->unk28;
        dest->unk4C = source->unk2C;
        dest->unk50 = source->unk30;
        dest->unk54 = source->unk34;
        dest->unk58 = source->unk38;
        dest->unk60 = source->unk40;
        dest->unk64 = source->unk44;
        dest->unk68 = source->unk48;
        dest->unk6C = source->unk4C;
        dest->unk70 = source->unk50;
        dest->unk78 = source->unk58;
        dest->unk7C = source->unk5C;
        (&dest->flag)[0] = 1;
        dest->broadcast = _mm_set1_ps(source->extent.value);
    }
}
}   // namespace ns_hknpClosestHitCollector_addHit

// @f4 0x1414ae870
namespace ns_hkSimdFloat32_load_1 {
void hkSimdFloat32_load_1(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace ns_hkSimdFloat32_load_1

// @f4 0x1414ae880
namespace ns_hkSimdReal_AdvancedInterface_unrollf_load_1_apply {
// src: Havok hkVector4
struct hkVector4_1414ae880
{
    void hkSimdReal_AdvancedInterface_unrollf_load_1_apply(const float& value); // setAll
    __m128 quad;
};

void hkVector4_1414ae880::hkSimdReal_AdvancedInterface_unrollf_load_1_apply(const float& value)
{
    quad = _mm_set1_ps(value);
}
}   // namespace ns_hkSimdReal_AdvancedInterface_unrollf_load_1_apply

// @f4 0x1414ae890
namespace ns_hkSimdReal_AdvancedInterface_unrollf_load_2_apply {
void hkSimdReal_AdvancedInterface_unrollf_load_2_apply(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace ns_hkSimdReal_AdvancedInterface_unrollf_load_2_apply

// @f4 0x1414ae8a0
namespace ns_hkSimdReal_AdvancedInterface_unrollf_load_0_apply {
void hkSimdReal_AdvancedInterface_unrollf_load_0_apply(float* destination, float* source)
{
    __m128 value = _mm_load_ss(source);
    value = _mm_shuffle_ps(value, value, 0);
    _mm_store_ps(destination, value);
}
}   // namespace ns_hkSimdReal_AdvancedInterface_unrollf_load_0_apply

// @f4 0x1414ae8b0
namespace ns_hkPadSpu_float_ref {
void* hkPadSpu_float_ref(void* value)
{
    return value;
}
}   // namespace ns_hkPadSpu_float_ref
