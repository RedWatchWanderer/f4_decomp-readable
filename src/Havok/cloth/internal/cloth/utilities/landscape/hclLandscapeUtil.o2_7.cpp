// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14e70
namespace ns_init_maxLength {
extern __m128 xmm_49742400497424004974240049742400;
extern __m128 maxLength_hclLandscapeUtil;

// src: REASONED; Copies the static scalar value.
void init_maxLength() {
    maxLength_hclLandscapeUtil = xmm_49742400497424004974240049742400;
}
}   // namespace ns_init_maxLength
