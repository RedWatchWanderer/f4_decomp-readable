// Functions of Havok/geometry/internal/algorithms/raycast/hkcdRayCastTriangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1a50
namespace ns_init_hkcdRayCastTriangle_g_defaultTolerance {
extern __m128 hkcdRayCastTriangle_g_defaultTolerance;

// Static initializer: all four lanes of the vector constant hold 0.0002f.
void init_hkcdRayCastTriangle_g_defaultTolerance()
{
    float value = 0.0002f;
    __m128 v = _mm_load_ss(&value);
    hkcdRayCastTriangle_g_defaultTolerance = _mm_shuffle_ps(v, v, 0);
}
}   // namespace ns_init_hkcdRayCastTriangle_g_defaultTolerance

// @f4 0x142ae1a70
namespace ns_init_hkcdRayCastTriangle_g_tolerance {
// src: Havok hkVector4 / hkIntVector
struct hkVector4_142ae1a70
{
    __m128 quad;
};

struct hkIntVector_142ae1a70
{
    __m128i quad;
};

extern const hkVector4_142ae1a70 hkcdRayCastTriangle_g_defaultTolerance;
extern hkIntVector_142ae1a70     hkcdRayCastTriangle_g_tolerance;

// Static initialiser: copies a constant vector into its integer twin.
void init_hkcdRayCastTriangle_g_tolerance()
{
    *reinterpret_cast<hkVector4_142ae1a70*>(&hkcdRayCastTriangle_g_tolerance) = hkcdRayCastTriangle_g_defaultTolerance;
}
}   // namespace ns_init_hkcdRayCastTriangle_g_tolerance
