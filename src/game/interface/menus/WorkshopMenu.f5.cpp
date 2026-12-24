// Functions of game/interface/menus/WorkshopMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8ddb0
namespace ns_init_fWorkshopAnimTime {
// src: PC_PDB_2019 0x142a8ddb0: fWorkshopAnimTime. One definition, two functions: its dynamic initializer 0x142a8ddb0 and its atexit
// destructor 0x142bd1eb0.
SettingT<INISettingCollection> fWorkshopAnimTime("fWorkshopAnimTime:Interface", 500.0f);
}   // namespace ns_init_fWorkshopAnimTime

// @f4 0x142a8de20
namespace ns_init_fWorkshopDirectionalLIghtDimmer {
// src: PC_PDB_2019 0x142a8de20: fWorkshopDirectionalLIghtDimmer. One definition, two functions: its dynamic initializer 0x142a8de20 and its atexit
// destructor 0x142bd1ef0.
SettingT<INISettingCollection> fWorkshopDirectionalLIghtDimmer("fWorkshopDirectionalLIghtDimmer:Interface", 3.0f);
}   // namespace ns_init_fWorkshopDirectionalLIghtDimmer

// @f4 0x142a8de90
namespace ns_init_fWorkshopDirectionalLightColorB {
// src: PC_PDB_2019 0x142a8de90: fWorkshopDirectionalLightColorB. One definition, two functions: its dynamic initializer 0x142a8de90 and its atexit
// destructor 0x142bd1f30.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorB("fWorkshopDirectionalLightColorB:Interface", 0.65f);
}   // namespace ns_init_fWorkshopDirectionalLightColorB

// @f4 0x142a8df00
namespace ns_init_fWorkshopDirectionalLightColorG {
// src: PC_PDB_2019 0x142a8df00: fWorkshopDirectionalLightColorG. One definition, two functions: its dynamic initializer 0x142a8df00 and its atexit
// destructor 0x142bd1f70.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorG("fWorkshopDirectionalLightColorG:Interface", 0.7f);
}   // namespace ns_init_fWorkshopDirectionalLightColorG

// @f4 0x142a8df70
namespace ns_init_fWorkshopDirectionalLightColorR {
// src: PC_PDB_2019 0x142a8df70: fWorkshopDirectionalLightColorR. One definition, two functions: its dynamic initializer 0x142a8df70 and its atexit
// destructor 0x142bd1fb0.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorR("fWorkshopDirectionalLightColorR:Interface", 0.7f);
}   // namespace ns_init_fWorkshopDirectionalLightColorR

// @f4 0x142a8dfe0
namespace ns_init_fWorkshopDirectionalLightXYAngle {
// src: PC_PDB_2019 0x142a8dfe0: fWorkshopDirectionalLightXYAngle. One definition, two functions: its dynamic initializer 0x142a8dfe0 and its atexit
// destructor 0x142bd1ff0.
SettingT<INISettingCollection> fWorkshopDirectionalLightXYAngle("fWorkshopDirectionalLightXYAngle:Interface", -80.0f);
}   // namespace ns_init_fWorkshopDirectionalLightXYAngle

// @f4 0x142a8e050
namespace ns_init_fWorkshopDirectionalLightZAngle {
// src: PC_PDB_2019 0x142a8e050: fWorkshopDirectionalLightZAngle. One definition, two functions: its dynamic initializer 0x142a8e050 and its atexit
// destructor 0x142bd2030.
SettingT<INISettingCollection> fWorkshopDirectionalLightZAngle("fWorkshopDirectionalLightZAngle:Interface", -20.0f);
}   // namespace ns_init_fWorkshopDirectionalLightZAngle

// @f4 0x142a8e0c0
namespace ns_init_fWorkshopFadeOut3DAlpha {
// src: PC_PDB_2019 0x142a8e0c0: fWorkshopFadeOut3DAlpha. One definition, two functions: its dynamic initializer 0x142a8e0c0 and its atexit
// destructor 0x142bd2070.
SettingT<INISettingCollection> fWorkshopFadeOut3DAlpha("fWorkshopFadeOut3DAlpha:Interface", 0.75f);
}   // namespace ns_init_fWorkshopFadeOut3DAlpha

// @f4 0x142a8e130
namespace ns_init_fWorkshopMenuItem3DCameraFOV {
// src: PC_PDB_2019 0x142a8e130: fWorkshopMenuItem3DCameraFOV. One definition, two functions: its dynamic initializer 0x142a8e130 and its atexit
// destructor 0x142bd20b0.
SettingT<INISettingCollection> fWorkshopMenuItem3DCameraFOV("fWorkshopMenuItem3DCameraFOR:Interface", 53.0f);
}   // namespace ns_init_fWorkshopMenuItem3DCameraFOV

// @f4 0x142a8e1a0
namespace ns_init_fWorkshopMenuItem3DScale {
// src: PC_PDB_2019 0x142a8e1a0: fWorkshopMenuItem3DScale. One definition, two functions: its dynamic initializer 0x142a8e1a0 and its atexit
// destructor 0x142bd20f0.
SettingT<INISettingCollection> fWorkshopMenuItem3DScale("fWorkshopMenuItem3DScale:Interface", 6.0f);
}   // namespace ns_init_fWorkshopMenuItem3DScale

// @f4 0x142a8e210
namespace ns_init_fWorkshopMenuItemGlassPosition {
// src: PC_PDB_2019 0x142a8e210: fWorkshopMenuItemGlassPosition. One definition, two functions: its dynamic initializer 0x142a8e210 and its atexit
// destructor 0x142bd2130.
SettingT<INISettingCollection> fWorkshopMenuItemGlassPosition("fWorkshopMenuItemGlassPosition:Interface", 570.0f);
}   // namespace ns_init_fWorkshopMenuItemGlassPosition

// @f4 0x142a8e280
namespace ns_init_fWorkshopReenterTime {
// src: PC_PDB_2019 0x142a8e280: fWorkshopReenterTime. One definition, two functions: its dynamic initializer 0x142a8e280 and its atexit
// destructor 0x142bd2170.
SettingT<INISettingCollection> fWorkshopReenterTime("fWorkshopReenterTime:Interface", 45.0f);
}   // namespace ns_init_fWorkshopReenterTime

// @f4 0x142a8e2f0
namespace ns_init_fWorkshopRepeatTime {
// src: PC_PDB_2019 0x142a8e2f0: fWorkshopRepeatTime. One definition, two functions: its dynamic initializer 0x142a8e2f0 and its atexit
// destructor 0x142bd21b0.
SettingT<INISettingCollection> fWorkshopRepeatTime("fWorkshopRepeatTime:Interface", 0.25f);
}   // namespace ns_init_fWorkshopRepeatTime

// @f4 0x142a8e360
namespace ns_init_fWorkshopRotateSpeed {
// src: PC_PDB_2019 0x142a8e360: fWorkshopRotateSpeed. One definition, two functions: its dynamic initializer 0x142a8e360 and its atexit
// destructor 0x142bd21f0.
SettingT<INISettingCollection> fWorkshopRotateSpeed("fWorkshopRotateSpeed:Interface", 1.0f);
}   // namespace ns_init_fWorkshopRotateSpeed
