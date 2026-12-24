// Functions of bshavok/bhkCharacterStateSwimming in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14990
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateSwimming {
extern float fHk2BSScaleSC_bhkCharacterStateSwimming;
extern float fBS2HkScaleSC_bhkCharacterStateSwimming;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateSwimming()
{
    fBS2HkScaleSC_bhkCharacterStateSwimming = 1.0f / fHk2BSScaleSC_bhkCharacterStateSwimming;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateSwimming

// @f4 0x142b149b0
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateSwimming {
extern float fBS2HkScaleSC_bhkCharacterStateSwimming;
extern float vBS2HkScaleSC_bhkCharacterStateSwimming;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterStateSwimming;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterStateSwimming;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateSwimming()
{
	vBS2HkScaleSC_bhkCharacterStateSwimming = fBS2HkScaleSC_bhkCharacterStateSwimming;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterStateSwimming = fBS2HkScaleSC_bhkCharacterStateSwimming;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterStateSwimming = fBS2HkScaleSC_bhkCharacterStateSwimming;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateSwimming
