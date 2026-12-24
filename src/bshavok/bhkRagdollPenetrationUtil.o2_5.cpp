// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8590
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkRagdollPenetrationUtil {
extern float fHk2BSScaleSC_bhkRagdollPenetrationUtil;
extern float fBS2HkScaleSC_bhkRagdollPenetrationUtil;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkRagdollPenetrationUtil()
{
    fBS2HkScaleSC_bhkRagdollPenetrationUtil = 1.0f / fHk2BSScaleSC_bhkRagdollPenetrationUtil;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkRagdollPenetrationUtil

// @f4 0x142af85b0
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkRagdollPenetrationUtil {
extern float fBS2HkScaleSC_bhkRagdollPenetrationUtil;
extern float vBS2HkScaleSC_bhkRagdollPenetrationUtil;
extern float vBS2HkScaleSC_m128_f32_1_bhkRagdollPenetrationUtil;
extern float vBS2HkScaleSC_m128_f32_2_bhkRagdollPenetrationUtil;

void init_bhkConvert_vBS2HkScaleSC_bhkRagdollPenetrationUtil()
{
	vBS2HkScaleSC_bhkRagdollPenetrationUtil = fBS2HkScaleSC_bhkRagdollPenetrationUtil;
	vBS2HkScaleSC_m128_f32_1_bhkRagdollPenetrationUtil = fBS2HkScaleSC_bhkRagdollPenetrationUtil;
	vBS2HkScaleSC_m128_f32_2_bhkRagdollPenetrationUtil = fBS2HkScaleSC_bhkRagdollPenetrationUtil;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkRagdollPenetrationUtil
