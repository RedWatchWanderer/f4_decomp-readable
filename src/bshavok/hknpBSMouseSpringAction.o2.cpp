// Functions of bshavok/hknpBSMouseSpringAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8bc0
namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpBSMouseSpringAction {
extern float fHk2BSScaleSC_hknpBSMouseSpringAction;
extern float fBS2HkScaleSC_hknpBSMouseSpringAction;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_hknpBSMouseSpringAction()
{
    fBS2HkScaleSC_hknpBSMouseSpringAction = 1.0f / fHk2BSScaleSC_hknpBSMouseSpringAction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpBSMouseSpringAction

// @f4 0x142af8be0
namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpBSMouseSpringAction {
extern float fBS2HkScaleSC_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_m128_f32_1_hknpBSMouseSpringAction;
extern float vBS2HkScaleSC_m128_f32_2_hknpBSMouseSpringAction;

void init_bhkConvert_vBS2HkScaleSC_hknpBSMouseSpringAction()
{
	vBS2HkScaleSC_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
	vBS2HkScaleSC_m128_f32_1_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
	vBS2HkScaleSC_m128_f32_2_hknpBSMouseSpringAction = fBS2HkScaleSC_hknpBSMouseSpringAction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpBSMouseSpringAction
