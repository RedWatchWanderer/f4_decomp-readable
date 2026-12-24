// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141915fe0
namespace ns_hkMath_prefetch128_hknpHybridAabbTree {
void hkMath_prefetch128_hknpHybridAabbTree(const void* p)
{
    _mm_prefetch((const char*)p, _MM_HINT_NTA);
}
}   // namespace ns_hkMath_prefetch128_hknpHybridAabbTree

// @f4 0x141915ff0
namespace ns_hkMath_max2_unsigned_short_unsigned_int {
int hkMath_max2_unsigned_short_unsigned_int(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_unsigned_short_unsigned_int
