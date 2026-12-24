// Functions of bshavok/hknpUniqueBodyIdHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8380
namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpUniqueBodyIdHitCollector {
extern float fHk2BSScaleSC_hknpUniqueBodyIdHitCollector;
extern float fBS2HkScaleSC_hknpUniqueBodyIdHitCollector;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_hknpUniqueBodyIdHitCollector()
{
    fBS2HkScaleSC_hknpUniqueBodyIdHitCollector = 1.0f / fHk2BSScaleSC_hknpUniqueBodyIdHitCollector;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_hknpUniqueBodyIdHitCollector

// @f4 0x142af83a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpUniqueBodyIdHitCollector {
extern float fBS2HkScaleSC_hknpUniqueBodyIdHitCollector;
extern float vBS2HkScaleSC_hknpUniqueBodyIdHitCollector;
extern float vBS2HkScaleSC_m128_f32_1_hknpUniqueBodyIdHitCollector;
extern float vBS2HkScaleSC_m128_f32_2_hknpUniqueBodyIdHitCollector;

void init_bhkConvert_vBS2HkScaleSC_hknpUniqueBodyIdHitCollector()
{
	vBS2HkScaleSC_hknpUniqueBodyIdHitCollector = fBS2HkScaleSC_hknpUniqueBodyIdHitCollector;
	vBS2HkScaleSC_m128_f32_1_hknpUniqueBodyIdHitCollector = fBS2HkScaleSC_hknpUniqueBodyIdHitCollector;
	vBS2HkScaleSC_m128_f32_2_hknpUniqueBodyIdHitCollector = fBS2HkScaleSC_hknpUniqueBodyIdHitCollector;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_hknpUniqueBodyIdHitCollector
