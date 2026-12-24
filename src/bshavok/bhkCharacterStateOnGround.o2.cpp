// Functions of bshavok/bhkCharacterStateOnGround in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14800
namespace ns_init_bUseUnsupportedCastS {
extern __declspec(thread) uint32_t etMemContextS_2;

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* SettingT_INISettingCollection_pCollection;
extern char bUseUnsupportedCastS[];
void SettingT_INISettingCollection_InitCollection();
void atexit_bUseUnsupportedCastS();
int atexit_atonexit(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
void RegisterStaticEntry()
{
    uint32_t savedContext = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(bUseUnsupportedCastS);
    etMemContextS_2 = savedContext;
    atexit_atonexit(atexit_bUseUnsupportedCastS);
}
}   // namespace ns_init_bUseUnsupportedCastS

// @f4 0x142b14860
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateOnGround {
extern float fHk2BSScaleSC_bhkCharacterStateOnGround;
extern float fBS2HkScaleSC_bhkCharacterStateOnGround;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateOnGround()
{
    fBS2HkScaleSC_bhkCharacterStateOnGround = 1.0f / fHk2BSScaleSC_bhkCharacterStateOnGround;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateOnGround

// @f4 0x142b14960
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateOnGround {
extern float fBS2HkScaleSC_bhkCharacterStateOnGround;
extern float vBS2HkScaleSC_bhkCharacterStateOnGround; // three consecutive floats (a vector)
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterStateOnGround;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterStateOnGround;

// Start-up initialiser: fills a three-component vector with one value.
void init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateOnGround()
{
    float value = fBS2HkScaleSC_bhkCharacterStateOnGround;
    vBS2HkScaleSC_bhkCharacterStateOnGround = value;
    vBS2HkScaleSC_m128_f32_1_bhkCharacterStateOnGround = value;
    vBS2HkScaleSC_m128_f32_2_bhkCharacterStateOnGround = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateOnGround
