// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b149e0
namespace ns_init_StabilityBackC {
class BSFixedString;

extern BSFixedString StabilityBackC_bhkQuadOrientationController;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StabilityBackC();
extern int atexit_atonexit(void (*cleanup)());

void init_StabilityBackC()
{
    BSFixedString_ctor_char(&StabilityBackC_bhkQuadOrientationController, "P-CCStabilityBack");
    atexit_atonexit(atexit_StabilityBackC);
}
}   // namespace ns_init_StabilityBackC

// @f4 0x142b14a10
namespace ns_init_StabilityFrontC {
class BSFixedString;

extern BSFixedString StabilityFrontC_bhkQuadOrientationController;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StabilityFrontC();
extern int atexit_atonexit(void (*cleanup)());

void init_StabilityFrontC()
{
    BSFixedString_ctor_char(&StabilityFrontC_bhkQuadOrientationController, "P-CCStabilityFront");
    atexit_atonexit(atexit_StabilityFrontC);
}
}   // namespace ns_init_StabilityFrontC

// @f4 0x142b14a40
namespace ns_init_StabilityLeftC {
class BSFixedString;

extern BSFixedString StabilityLeftC_bhkQuadOrientationController;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StabilityLeftC();
extern int atexit_atonexit(void (*cleanup)());

void init_StabilityLeftC()
{
    BSFixedString_ctor_char(&StabilityLeftC_bhkQuadOrientationController, "P-CCStabilityLeft");
    atexit_atonexit(atexit_StabilityLeftC);
}
}   // namespace ns_init_StabilityLeftC

// @f4 0x142b14a70
namespace ns_init_StabilityRightC {
class BSFixedString;

extern BSFixedString StabilityRightC_bhkQuadOrientationController;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StabilityRightC();
extern int atexit_atonexit(void (*cleanup)());

void init_StabilityRightC()
{
    BSFixedString_ctor_char(&StabilityRightC_bhkQuadOrientationController, "P-CCStabilityRight");
    atexit_atonexit(atexit_StabilityRightC);
}
}   // namespace ns_init_StabilityRightC

// @f4 0x142b14aa0
namespace ns_init_bUseCastFromOffset {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseCastFromOffset_2;   // INISetting "bUseCastFromOffset:Havok"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseCastFromOffset();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCastFromOffset:Havok": registers it with the INISettingCollection.
// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at bUseCastFromOffset_2)
void InitINISetting_bUseCastFromOffset_Havok()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseCastFromOffset_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bUseCastFromOffset);
}
}   // namespace ns_init_bUseCastFromOffset

// @f4 0x142b14b00
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkQuadOrientationController {
extern float fHk2BSScaleSC_bhkQuadOrientationController;
extern float fBS2HkScaleSC_bhkQuadOrientationController;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkQuadOrientationController()
{
    fBS2HkScaleSC_bhkQuadOrientationController = 1.0f / fHk2BSScaleSC_bhkQuadOrientationController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkQuadOrientationController

// @f4 0x142b14b20
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkQuadOrientationController {
extern float fBS2HkScaleSC_bhkQuadOrientationController;
extern float vBS2HkScaleSC_bhkQuadOrientationController;
extern float vBS2HkScaleSC_m128_f32_1_bhkQuadOrientationController;
extern float vBS2HkScaleSC_m128_f32_2_bhkQuadOrientationController;

void init_bhkConvert_vBS2HkScaleSC_bhkQuadOrientationController()
{
	vBS2HkScaleSC_bhkQuadOrientationController = fBS2HkScaleSC_bhkQuadOrientationController;
	vBS2HkScaleSC_m128_f32_1_bhkQuadOrientationController = fBS2HkScaleSC_bhkQuadOrientationController;
	vBS2HkScaleSC_m128_f32_2_bhkQuadOrientationController = fBS2HkScaleSC_bhkQuadOrientationController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkQuadOrientationController
