// Functions of shared/havok/HitCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1429d95e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitCaster {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_HitCaster;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_HitCaster(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_HitCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitCaster

// @f4 0x1429d95f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitCaster_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_HitCaster_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_HitCaster_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_HitCaster_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HitCaster_2

// @f4 0x1429d9600
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HitCaster {
extern unsigned char EmptyIdentifierSC_HitCaster[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HitCaster()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_HitCaster, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HitCaster

// @f4 0x1429d9610
namespace ns_init_bhkConvert_fBS2HkScaleSC_HitCaster {
extern float fHk2BSScaleSC_HitCaster;
extern float fBS2HkScaleSC_HitCaster;

float init_bhkConvert_fBS2HkScaleSC_HitCaster()
{
    fBS2HkScaleSC_HitCaster = 1.0f / fHk2BSScaleSC_HitCaster;
    return 1.0f / fHk2BSScaleSC_HitCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HitCaster

// @f4 0x1429d9710
namespace ns_init_bhkConvert_vBS2HkScaleSC_HitCaster {
extern float fBS2HkScaleSC_HitCaster;
extern float vBS2HkScaleSC_HitCaster;
extern float vBS2HkScaleSC_m128_f32_1_HitCaster;
extern float vBS2HkScaleSC_m128_f32_2_HitCaster;

void init_bhkConvert_vBS2HkScaleSC_HitCaster()
{
	vBS2HkScaleSC_HitCaster = fBS2HkScaleSC_HitCaster;
	vBS2HkScaleSC_m128_f32_1_HitCaster = fBS2HkScaleSC_HitCaster;
	vBS2HkScaleSC_m128_f32_2_HitCaster = fBS2HkScaleSC_HitCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HitCaster

// @f4 0x1429d9740
namespace ns_init_bhkConvert_vHk2BSScaleSC_HitCaster {
extern float fHk2BSScaleSC_HitCaster;
extern float vHk2BSScaleSC_HitCaster;
extern float vHk2BSScaleSC_m128_f32_1_HitCaster;
extern float vHk2BSScaleSC_m128_f32_2_HitCaster;

void init_bhkConvert_vHk2BSScaleSC_HitCaster()
{
	vHk2BSScaleSC_HitCaster = fHk2BSScaleSC_HitCaster;
	vHk2BSScaleSC_m128_f32_1_HitCaster = fHk2BSScaleSC_HitCaster;
	vHk2BSScaleSC_m128_f32_2_HitCaster = fHk2BSScaleSC_HitCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HitCaster
