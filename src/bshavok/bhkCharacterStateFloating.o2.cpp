// Functions of bshavok/bhkCharacterStateFloating in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b146d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateFloating {
extern float fHk2BSScaleSC_bhkCharacterStateFloating;
extern float fBS2HkScaleSC_bhkCharacterStateFloating;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateFloating()
{
    fBS2HkScaleSC_bhkCharacterStateFloating = 1.0f / fHk2BSScaleSC_bhkCharacterStateFloating;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateFloating
