// Functions of bsshader/shaders/BSLightingShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4b900
namespace ns_init_fDefaultLandscape_WetnessControl_EnvMapScale {
// src: PC_PDB_2019 0x142b4b900: fDefaultLandscape_WetnessControl_EnvMapScale. One definition, two functions: its dynamic initializer 0x142b4b900 and its atexit
// destructor 0x142c09210.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_EnvMapScale("fDefaultLandscape_WetnessControl_EnvMapScale", 1.5f);
}   // namespace ns_init_fDefaultLandscape_WetnessControl_EnvMapScale

// @f4 0x142b4b970
namespace ns_init_fDefaultLandscape_WetnessControl_FresnelPower {
// src: PC_PDB_2019 0x142b4b970: fDefaultLandscape_WetnessControl_FresnelPower. One definition, two functions: its dynamic initializer 0x142b4b970 and its atexit
// destructor 0x142c09250.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_FresnelPower("fDefaultLandscape_WetnessControl_FresnelPower", 0.65f);
}   // namespace ns_init_fDefaultLandscape_WetnessControl_FresnelPower

// @f4 0x142b4b9e0
namespace ns_init_fDefaultLandscape_WetnessControl_Metalness {
// src: PC_PDB_2019 0x142b4b9e0: fDefaultLandscape_WetnessControl_Metalness. One definition, two functions: its dynamic initializer 0x142b4b9e0 and its atexit
// destructor 0x142c09290.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_Metalness("fDefaultLandscape_WetnessControl_Metalness", 0.35f);
}   // namespace ns_init_fDefaultLandscape_WetnessControl_Metalness

// @f4 0x142b4ba50
namespace ns_init_fDefaultLandscape_WetnessControl_SpecMin {
// src: PC_PDB_2019 0x142b4ba50: fDefaultLandscape_WetnessControl_SpecMin. One definition, two functions: its dynamic initializer 0x142b4ba50 and its atexit
// destructor 0x142c092d0.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecMin("fDefaultLandscape_WetnessControl_SpecMin", 0.3f);
}   // namespace ns_init_fDefaultLandscape_WetnessControl_SpecMin

// @f4 0x142b4bac0
namespace ns_init_fDefaultLandscape_WetnessControl_SpecPowerScale {
// src: PC_PDB_2019 0x142b4bac0: fDefaultLandscape_WetnessControl_SpecPowerScale. One definition, two functions: its dynamic initializer 0x142b4bac0 and its atexit
// destructor 0x142c09310.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecPowerScale("fDefaultLandscape_WetnessControl_SpecPowerScale", 2.75f);
}   // namespace ns_init_fDefaultLandscape_WetnessControl_SpecPowerScale

// @f4 0x142b4bb30
namespace ns_init_fDefaultLandscape_WetnessControl_SpecScale {
// src: PC_PDB_2019 0x142b4bb30: fDefaultLandscape_WetnessControl_SpecScale. One definition, two functions: its dynamic initializer 0x142b4bb30 and its atexit
// destructor 0x142c09350.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecScale("fDefaultLandscape_WetnessControl_SpecScale", 0.5f);
}   // namespace ns_init_fDefaultLandscape_WetnessControl_SpecScale
