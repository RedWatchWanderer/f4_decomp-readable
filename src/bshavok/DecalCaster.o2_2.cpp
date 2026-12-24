// Functions of bshavok/DecalCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7e80
namespace ns_init_bhkConvert_fBS2HkScaleSC_DecalCaster {
extern float fHk2BSScaleSC_DecalCaster;
extern float fBS2HkScaleSC_DecalCaster;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_DecalCaster()
{
    fBS2HkScaleSC_DecalCaster = 1.0f / fHk2BSScaleSC_DecalCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DecalCaster

// @f4 0x142af7ea0
namespace ns_init_bhkConvert_vBS2HkScaleSC_DecalCaster {
extern float fBS2HkScaleSC_DecalCaster;
extern float vBS2HkScaleSC_DecalCaster;
extern float vBS2HkScaleSC_m128_f32_1_DecalCaster;
extern float vBS2HkScaleSC_m128_f32_2_DecalCaster;

void init_bhkConvert_vBS2HkScaleSC_DecalCaster()
{
	vBS2HkScaleSC_DecalCaster = fBS2HkScaleSC_DecalCaster;
	vBS2HkScaleSC_m128_f32_1_DecalCaster = fBS2HkScaleSC_DecalCaster;
	vBS2HkScaleSC_m128_f32_2_DecalCaster = fBS2HkScaleSC_DecalCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DecalCaster
