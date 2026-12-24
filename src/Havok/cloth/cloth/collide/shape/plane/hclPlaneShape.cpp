// Functions of Havok/cloth/cloth/collide/shape/plane/hclPlaneShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f898b0
namespace ns_hclPlaneShape_ctor_hkVector4f {
extern unsigned char hclPlaneShape_vftable[];

uint64_t hclPlaneShape_ctor_hkVector4f(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff0001u;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 1;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hclPlaneShape_vftable);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    _mm_storeu_ps(reinterpret_cast<float*>(arg1 + 0x20), value4);
    return arg1;
}
}   // namespace ns_hclPlaneShape_ctor_hkVector4f
