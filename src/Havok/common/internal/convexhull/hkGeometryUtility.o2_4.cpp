// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0980
namespace ns_init_epsilon {
extern __m128 epsilon_hkGeometryUtility;

// Static initializer: all four lanes of the vector constant hold 1e-05f.
void init_epsilon()
{
    float value = 1e-05f;
    __m128 v = _mm_load_ss(&value);
    epsilon_hkGeometryUtility = _mm_shuffle_ps(v, v, 0);
}
}   // namespace ns_init_epsilon
