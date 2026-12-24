// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac8fa0
namespace ns_init_fPAEmergencyLightBlinkPercent {
// src: PC_PDB_2019 0x142ac8fa0: fPAEmergencyLightBlinkPercent. One definition, two functions: its dynamic initializer 0x142ac8fa0 and its atexit
// destructor 0x142bf1f90.
SettingT<INISettingCollection> fPAEmergencyLightBlinkPercent("fPAEmergencyLightBlinkPercent:Interface", 0.15f);
}   // namespace ns_init_fPAEmergencyLightBlinkPercent

// @f4 0x142ac9010
namespace ns_init_fPowerArmorCriticalDamagePercent {
// src: PC_PDB_2019 0x142ac9010: fPowerArmorCriticalDamagePercent. One definition, two functions: its dynamic initializer 0x142ac9010 and its atexit
// destructor 0x142bf1fd0.
SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent("fPowerArmorCriticalDamagePercent:Interface", 25.0f);
}   // namespace ns_init_fPowerArmorCriticalDamagePercent

// @f4 0x142ac9080
namespace ns_init_fShadedBackgroundDimFactor {
// src: PC_PDB_2019 0x142ac9080: fShadedBackgroundDimFactor. One definition, two functions: its dynamic initializer 0x142ac9080 and its atexit
// destructor 0x142bf2010.
SettingT<INISettingCollection> fShadedBackgroundDimFactor("fShadedBackgroundDimFactor:Interface", 4.5f);
}   // namespace ns_init_fShadedBackgroundDimFactor

// @f4 0x142ac9130
namespace ns_init_fUIPowerArmorGeometry_TranslateX16x10 {
// src: PC_PDB_2019 0x142ac9130: fUIPowerArmorGeometry_TranslateX16x10. One definition, two functions: its dynamic initializer 0x142ac9130 and its atexit
// destructor 0x142bf2050.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX16x10("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
}   // namespace ns_init_fUIPowerArmorGeometry_TranslateX16x10

// @f4 0x142ac91a0
namespace ns_init_fUIPowerArmorGeometry_TranslateX {
// src: PC_PDB_2019 0x142ac91a0: fUIPowerArmorGeometry_TranslateX. One definition, two functions: its dynamic initializer 0x142ac91a0 and its atexit
// destructor 0x142bf2090.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
}   // namespace ns_init_fUIPowerArmorGeometry_TranslateX

// @f4 0x142ac9210
namespace ns_init_fUIPowerArmorGeometry_TranslateY16x10 {
// src: PC_PDB_2019 0x142ac9210: fUIPowerArmorGeometry_TranslateY16x10. One definition, two functions: its dynamic initializer 0x142ac9210 and its atexit
// destructor 0x142bf20d0.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY16x10("fUIPowerArmorGeometry_TranslateY:Interface", 385.0f);
}   // namespace ns_init_fUIPowerArmorGeometry_TranslateY16x10

// @f4 0x142ac92f0
namespace ns_init_fUIPowerArmorGeometry_TranslateZ16x10 {
// src: PC_PDB_2019 0x142ac92f0: fUIPowerArmorGeometry_TranslateZ16x10. One definition, two functions: its dynamic initializer 0x142ac92f0 and its atexit
// destructor 0x142bf2150.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ16x10("fUIPowerArmorGeometry_TranslateZ:Interface", -6.5f);
}   // namespace ns_init_fUIPowerArmorGeometry_TranslateZ16x10

// @f4 0x142ac9360
namespace ns_init_fUIPowerArmorGeometry_TranslateZ {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fUIPowerArmorGeometry_TranslateZ();
extern "C" uint8_t fUIPowerArmorGeometry_TranslateZ_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fUIPowerArmorGeometry_TranslateZ_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fUIPowerArmorGeometry_TranslateZ);
}
}   // namespace ns_init_fUIPowerArmorGeometry_TranslateZ
