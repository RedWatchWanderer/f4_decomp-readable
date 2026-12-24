// Functions of bshavok/bhkWorldM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af83d0
namespace ns_init_bhkWorldM_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkWorldM_ms_RTTI;
extern TypeInfo bhkWorld_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorldM type by name.  src: STRING "bhkWorldM"
void init_bhkWorldM_ms_RTTI()
{
    NiRTTI_ctor(&bhkWorldM_ms_RTTI, "bhkWorldM", &bhkWorld_ms_RTTI);
}
}   // namespace ns_init_bhkWorldM_ms_RTTI

// @f4 0x142af83f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkWorldM {
extern float fHk2BSScaleSC_bhkWorldM;
extern float fBS2HkScaleSC_bhkWorldM;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkWorldM()
{
    fBS2HkScaleSC_bhkWorldM = 1.0f / fHk2BSScaleSC_bhkWorldM;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkWorldM

// @f4 0x142af8410
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkWorldM {
extern float fBS2HkScaleSC_bhkWorldM;
extern float vBS2HkScaleSC_bhkWorldM;
extern float vBS2HkScaleSC_m128_f32_1_bhkWorldM;
extern float vBS2HkScaleSC_m128_f32_2_bhkWorldM;

void init_bhkConvert_vBS2HkScaleSC_bhkWorldM()
{
    const float component = fBS2HkScaleSC_bhkWorldM;
    vBS2HkScaleSC_bhkWorldM = component;
    vBS2HkScaleSC_m128_f32_1_bhkWorldM = component;
    vBS2HkScaleSC_m128_f32_2_bhkWorldM = component;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkWorldM
