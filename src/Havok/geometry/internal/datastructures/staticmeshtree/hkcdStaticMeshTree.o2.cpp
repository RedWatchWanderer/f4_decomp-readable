// Functions of Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1f30
namespace ns_init_hkcdStaticMeshTreeBase_s_zeroDistance {
extern __m128 hkcdStaticMeshTreeBase_s_zeroDistance;

// Static initializer: all four lanes of the vector constant hold 0.0001f.
void init_hkcdStaticMeshTreeBase_s_zeroDistance()
{
    float value = 0.0001f;
    __m128 v = _mm_load_ss(&value);
    hkcdStaticMeshTreeBase_s_zeroDistance = _mm_shuffle_ps(v, v, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBase_s_zeroDistance
