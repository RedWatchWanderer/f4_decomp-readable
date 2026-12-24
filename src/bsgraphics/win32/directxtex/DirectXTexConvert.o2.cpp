// Functions of bsgraphics/win32/directxtex/DirectXTexConvert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>

// @f4 0x141d44d50
namespace ns_DirectX_TableDecodeGamma22 {
// Scale applied to the squared component before the table lookup.
extern float real_437e0000;
// Lookup table of 256 values, linearly interpolated.
extern float g_fDecodeGamma22[];

// Maps each of the four components through the lookup table, indexed by the scaled square of
// the component and linearly interpolated between neighbouring entries.
__m128 DirectX_TableDecodeGamma22(const float* color)
{
    float result[4];
    _mm_storeu_ps(result, _mm_loadu_ps(color));
    for (int i = 0; i < 4; ++i) {
        float x = result[i] * result[i] * real_437e0000;
        uint32_t index = static_cast<uint32_t>(x);
        index = std::min(index, 254u);
        float frac = x - static_cast<float>(index);
        result[i] = (g_fDecodeGamma22[index + 1] - g_fDecodeGamma22[index]) * frac + g_fDecodeGamma22[index];
    }
    return _mm_loadu_ps(result);
}
}   // namespace ns_DirectX_TableDecodeGamma22
