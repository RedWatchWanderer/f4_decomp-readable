// Functions of bshavok/bhkCharacterStateJumping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b147b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateJumping {
extern float fHk2BSScaleSC_bhkCharacterStateJumping;
extern float fBS2HkScaleSC_bhkCharacterStateJumping;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateJumping()
{
    fBS2HkScaleSC_bhkCharacterStateJumping = 1.0f / fHk2BSScaleSC_bhkCharacterStateJumping;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateJumping

// @f4 0x142b147d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateJumping {
extern float fBS2HkScaleSC_bhkCharacterStateJumping;
extern float vBS2HkScaleSC_bhkCharacterStateJumping;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterStateJumping;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterStateJumping;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateJumping()
{
	vBS2HkScaleSC_bhkCharacterStateJumping = fBS2HkScaleSC_bhkCharacterStateJumping;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterStateJumping = fBS2HkScaleSC_bhkCharacterStateJumping;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterStateJumping = fBS2HkScaleSC_bhkCharacterStateJumping;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateJumping
