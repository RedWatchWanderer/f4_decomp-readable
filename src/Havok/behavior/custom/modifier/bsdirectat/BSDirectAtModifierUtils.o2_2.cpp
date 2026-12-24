// Functions of Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14e80
namespace ns_init_CharacterFwd {
extern __m128 xmm_00000000000000003f80000000000000;
extern __m128 CharacterFwd;

// src: REASONED; Copies the static scalar value.
void init_CharacterFwd() {
    CharacterFwd = xmm_00000000000000003f80000000000000;
}
}   // namespace ns_init_CharacterFwd
