// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7b20
namespace ns_init_bhkCharacterController_DownVecSC {
extern __m128 xmm_00000000bf8000000000000000000000;
extern __m128 bhkCharacterController_DownVecSC;

// src: REASONED; Copies the static scalar value.
void init_bhkCharacterController_DownVecSC() {
    bhkCharacterController_DownVecSC = xmm_00000000bf8000000000000000000000;
}
}   // namespace ns_init_bhkCharacterController_DownVecSC

// @f4 0x142af7b30
namespace ns_init_bhkCharacterController_UpVecSC {
extern __m128 xmm_000000003f8000000000000000000000;
extern __m128 bhkCharacterController_UpVecSC;

// src: REASONED; Copies the static scalar value.
void init_bhkCharacterController_UpVecSC() {
    bhkCharacterController_UpVecSC = xmm_000000003f8000000000000000000000;
}
}   // namespace ns_init_bhkCharacterController_UpVecSC

// @f4 0x142af7b40
namespace ns_init_bhkCharacterController_bUseCharacterRBS {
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
extern Setting bhkCharacterController_bUseCharacterRBS;   // INISetting "bUseCharacterRB:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bhkCharacterController_bUseCharacterRBS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCharacterRB:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at bhkCharacterController_bUseCharacterRBS)
void InitINISetting_bUseCharacterRB_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bhkCharacterController_bUseCharacterRBS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bhkCharacterController_bUseCharacterRBS);
}
}   // namespace ns_init_bhkCharacterController_bUseCharacterRBS

// @f4 0x142af7c10
namespace ns_init_bhkCharacterControllerCinfo_spDefaultConvexShape {
void atexit_bhkCharacterControllerCinfo_spDefaultConvexShape();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_bhkCharacterControllerCinfo_spDefaultConvexShape()
{
    atexit_atonexit(atexit_bhkCharacterControllerCinfo_spDefaultConvexShape);
}
}   // namespace ns_init_bhkCharacterControllerCinfo_spDefaultConvexShape

// @f4 0x142af7c20
namespace ns_init_CharNonVertSC {
extern __m128 xmm_00000000000000003f8000003f800000;
extern __m128 CharNonVertSC;

// src: REASONED; Copies the static scalar value.
void init_CharNonVertSC() {
    CharNonVertSC = xmm_00000000000000003f8000003f800000;
}
}   // namespace ns_init_CharNonVertSC

// @f4 0x142af7c30
namespace ns_init_bAllowCharacterBumper {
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
extern Setting bAllowCharacterBumper_2;   // INISetting "bAllowCharacterBumper:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAllowCharacterBumper();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowCharacterBumper:HAVOK": registers it with the INISettingCollection.
// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at bAllowCharacterBumper_2)
void InitINISetting_bAllowCharacterBumper_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAllowCharacterBumper_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bAllowCharacterBumper);
}
}   // namespace ns_init_bAllowCharacterBumper

// @f4 0x142af7c90
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterController {
extern float fHk2BSScaleSC_bhkCharacterController;
extern float fBS2HkScaleSC_bhkCharacterController;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterController()
{
    fBS2HkScaleSC_bhkCharacterController = 1.0f / fHk2BSScaleSC_bhkCharacterController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterController

// @f4 0x142af7cb0
namespace ns_init_fCheckDistanceSC {
extern float fBS2HkScaleSC_bhkCharacterController;
extern float fCheckDistanceSC;

// Derives one global setting from another at startup.
void init_fCheckDistanceSC()
{
    fCheckDistanceSC = fBS2HkScaleSC_bhkCharacterController * 32.0f;
}
}   // namespace ns_init_fCheckDistanceSC

// @f4 0x142af7e20
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterController {
extern float fBS2HkScaleSC_bhkCharacterController;
extern float vBS2HkScaleSC_bhkCharacterController;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterController;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterController;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterController()
{
	vBS2HkScaleSC_bhkCharacterController = fBS2HkScaleSC_bhkCharacterController;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterController = fBS2HkScaleSC_bhkCharacterController;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterController = fBS2HkScaleSC_bhkCharacterController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterController

// @f4 0x142af7e50
namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkCharacterController {
extern float fHk2BSScaleSC_bhkCharacterController;
extern float vHk2BSScaleSC_bhkCharacterController;
extern float vHk2BSScaleSC_m128_f32_1_bhkCharacterController;
extern float vHk2BSScaleSC_m128_f32_2_bhkCharacterController;

void init_bhkConvert_vHk2BSScaleSC_bhkCharacterController()
{
	vHk2BSScaleSC_bhkCharacterController = fHk2BSScaleSC_bhkCharacterController;
	vHk2BSScaleSC_m128_f32_1_bhkCharacterController = fHk2BSScaleSC_bhkCharacterController;
	vHk2BSScaleSC_m128_f32_2_bhkCharacterController = fHk2BSScaleSC_bhkCharacterController;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkCharacterController
