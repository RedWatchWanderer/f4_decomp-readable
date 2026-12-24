// Functions of bsshader/BSShaderResourceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1428fbbc0
namespace ns_MaxFloatRef {
// Returns the one of the two with the larger value (the first on a tie).
const float* MaxFloatRef(const float* a, const float* b)
{
    return *a >= *b ? a : b;
}
}   // namespace ns_MaxFloatRef

// @f4 0x1428fbbd0
namespace ns_MinIntRefQuad {
// Returns the one of the two with the smaller value (the first on a tie).
const int32_t* MinIntRefQuad(const int32_t* a, const int32_t* b)
{
    return *a <= *b ? a : b;
}
}   // namespace ns_MinIntRefQuad

// @f4 0x1428fbbe0
namespace ns_MinFloatRef {
// Returns the one of the two with the smaller value (the first on a tie).
const float* MinFloatRef(const float* a, const float* b)
{
    return *b >= *a ? a : b;
}
}   // namespace ns_MinFloatRef

// @f4 0x1428fc7f0
namespace ns_FindSmallestGrid {
struct Pair
{
    uint32_t first;
    uint32_t second;
};

Pair* FindSmallestGrid(Pair* result, int value)
{
    result->first = 1;
    result->second = 1;
    Pair* current = result;
    int square = value * value;
    for (int outer = 1; outer <= 4; ++outer)
    {
        int inner = 2;
        int other = outer - 2;
        int candidate = other * outer - value;
        for (; inner >= 0; --inner)
        {
            if (candidate >= 0 && candidate < square)
            {
                Pair values;
                values.first = outer;
                values.second = other;
                *current = values;
                square = candidate;
                if (candidate == 0)
                    return current;
            }
            ++other;
            candidate += outer;
        }
    }
    return current;
}
}   // namespace ns_FindSmallestGrid

// @f4 0x142b50300
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderResourceManager

// @f4 0x142b50310
namespace ns_init_gShaderResourceManagerInstance {
void atexit_atonexit(void (*)());
void atexit_gShaderResourceManagerInstance();

void init_gShaderResourceManagerInstance()
{
    atexit_atonexit(atexit_gShaderResourceManagerInstance);
}
}   // namespace ns_init_gShaderResourceManagerInstance

// @f4 0x142b50320
namespace ns_init_Umbra_g_intScale {
extern __m128 xmm_37800080378000803780008037800080;
extern __m128 Umbra_g_intScale;

// src: REASONED; Copies the static scalar value.
void init_Umbra_g_intScale() {
    Umbra_g_intScale = xmm_37800080378000803780008037800080;
}
}   // namespace ns_init_Umbra_g_intScale

// @f4 0x142b50330
namespace ns_init_Umbra_generatePortals_mask {
extern const __m128i xmm_0000ffff0000ffff0000ffff0000ffff;
extern __m128i Umbra_RuntimeTomeGenerator_generatePortals_data;

// Copies the 16-byte constant at 0x1430a0b80 into 0x146733720.
void init_Umbra_generatePortals_mask()
{
    Umbra_RuntimeTomeGenerator_generatePortals_data = xmm_0000ffff0000ffff0000ffff0000ffff;
}
}   // namespace ns_init_Umbra_generatePortals_mask

// @f4 0x142b50350
namespace ns_init_Umbra_copyLeafPortals_scale {
extern __m128 xmm_37800080378000803780008037800080;
extern __m128 Umbra_RuntimeTomeGenerator_copyLeafPortals_data;

// src: REASONED; Copies the static scalar value.
void init_Umbra_copyLeafPortals_scale() {
    Umbra_RuntimeTomeGenerator_copyLeafPortals_data = xmm_37800080378000803780008037800080;
}
}   // namespace ns_init_Umbra_copyLeafPortals_scale

// @f4 0x142b50360
namespace ns_init_Umbra_shrinkBoxMask_z {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_z: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data;

void init_Umbra_shrinkBoxMask_z()
{
    Umbra_Transformer_frustumShrinkBox_data = _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, 0));
}
}   // namespace ns_init_Umbra_shrinkBoxMask_z

// @f4 0x142b50370
namespace ns_init_Umbra_shrinkBoxMask_y {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_y: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data_4;

void init_Umbra_shrinkBoxMask_y()
{
    Umbra_Transformer_frustumShrinkBox_data_4 = _mm_castsi128_ps(_mm_set_epi32(0, 0, -1, 0));
}
}   // namespace ns_init_Umbra_shrinkBoxMask_y

// @f4 0x142b50380
namespace ns_init_Umbra_shrinkBoxMask_yz {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_yz: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data_3;

void init_Umbra_shrinkBoxMask_yz()
{
    Umbra_Transformer_frustumShrinkBox_data_3 = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, 0));
}
}   // namespace ns_init_Umbra_shrinkBoxMask_yz

// @f4 0x142b50390
namespace ns_init_Umbra_shrinkBoxMask_x {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_x: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data_2;

void init_Umbra_shrinkBoxMask_x()
{
    Umbra_Transformer_frustumShrinkBox_data_2 = _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, -1));
}
}   // namespace ns_init_Umbra_shrinkBoxMask_x

// @f4 0x142b503a0
namespace ns_init_Umbra_shrinkBoxMask_xz {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// init_Umbra_shrinkBoxMask_xz: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 Umbra_Transformer_frustumShrinkBox_data_6;

void init_Umbra_shrinkBoxMask_xz()
{
    Umbra_Transformer_frustumShrinkBox_data_6 = _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, -1));
}
}   // namespace ns_init_Umbra_shrinkBoxMask_xz
