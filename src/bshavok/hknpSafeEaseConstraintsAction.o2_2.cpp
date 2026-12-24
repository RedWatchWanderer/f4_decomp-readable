// Functions of bshavok/hknpSafeEaseConstraintsAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8f20
namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpSafeEaseConstraintsAction {
extern float fHk2BSScaleSC_hknpSafeEaseConstraintsAction;
extern float fBS2HkScaleSC_hknpSafeEaseConstraintsAction;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_hknpSafeEaseConstraintsAction()
{
    fBS2HkScaleSC_hknpSafeEaseConstraintsAction = 1.0f / fHk2BSScaleSC_hknpSafeEaseConstraintsAction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpSafeEaseConstraintsAction

// @f4 0x142af8f40
namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpSafeEaseConstraintsAction {
extern float fBS2HkScaleSC_hknpSafeEaseConstraintsAction;
extern float vBS2HkScaleSC_hknpSafeEaseConstraintsAction;
extern float vBS2HkScaleSC_m128_f32_1_hknpSafeEaseConstraintsAction;
extern float vBS2HkScaleSC_m128_f32_2_hknpSafeEaseConstraintsAction;

void init_bhkConvert_vBS2HkScaleSC_hknpSafeEaseConstraintsAction()
{
	vBS2HkScaleSC_hknpSafeEaseConstraintsAction = fBS2HkScaleSC_hknpSafeEaseConstraintsAction;
	vBS2HkScaleSC_m128_f32_1_hknpSafeEaseConstraintsAction = fBS2HkScaleSC_hknpSafeEaseConstraintsAction;
	vBS2HkScaleSC_m128_f32_2_hknpSafeEaseConstraintsAction = fBS2HkScaleSC_hknpSafeEaseConstraintsAction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpSafeEaseConstraintsAction
