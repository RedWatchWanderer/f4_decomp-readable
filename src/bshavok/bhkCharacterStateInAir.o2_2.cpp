// Functions of bshavok/bhkCharacterStateInAir in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b146f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateInAir {
extern float fHk2BSScaleSC_bhkCharacterStateInAir;
extern float fBS2HkScaleSC_bhkCharacterStateInAir;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateInAir()
{
    fBS2HkScaleSC_bhkCharacterStateInAir = 1.0f / fHk2BSScaleSC_bhkCharacterStateInAir;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateInAir

// @f4 0x142b14780
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateInAir {
extern float fBS2HkScaleSC_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterStateInAir;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateInAir()
{
	vBS2HkScaleSC_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateInAir
