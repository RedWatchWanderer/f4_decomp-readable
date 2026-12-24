// Functions of game/interface/menus/ContainerMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a82da0
namespace ns_init_fContainer3DItemScreenPosX {
// src: PC_PDB_2019 0x142a82da0: fContainer3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a82da0 and its atexit
// destructor 0x142bcbb90.
SettingT<INISettingCollection> fContainer3DItemScreenPosX("fContainer3DItemScreenPosX:Interface", 0.5f);
}   // namespace ns_init_fContainer3DItemScreenPosX

// @f4 0x142a82e10
namespace ns_init_fContainer3DItemScreenPosY {
// src: PC_PDB_2019 0x142a82e10: fContainer3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a82e10 and its atexit
// destructor 0x142bcbbd0.
SettingT<INISettingCollection> fContainer3DItemScreenPosY("fContainer3DItemScreenPosY:Interface", 0.35f);
}   // namespace ns_init_fContainer3DItemScreenPosY

// @f4 0x142a82e80
namespace ns_init_fContainerMenu_MaxZoomDistance {
// src: PC_PDB_2019 0x142a82e80: fContainerMenu_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a82e80 and its atexit
// destructor 0x142bcbc10.
SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance("fContainerMenu_MaxZoomDistance:Interface", 40.0f);
}   // namespace ns_init_fContainerMenu_MaxZoomDistance

// @f4 0x142a82ef0
namespace ns_init_fContainerMenu_MinZoomDistance {
// src: PC_PDB_2019 0x142a82ef0: fContainerMenu_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142a82ef0 and its atexit
// destructor 0x142bcbc50.
SettingT<INISettingCollection> fContainerMenu_MinZoomDistance("fContainerMenu_MinZoomDistance:Interface", -40.0f);
}   // namespace ns_init_fContainerMenu_MinZoomDistance

// @f4 0x142a82f60
namespace ns_init_fContainerMenu_ThumbstickAxisMin {
// src: PC_PDB_2019 0x142a82f60: fContainerMenu_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a82f60 and its atexit
// destructor 0x142bcbc90.
SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin("fContainerMenu_ThumbstickMin:Interface", 0.35f);
}   // namespace ns_init_fContainerMenu_ThumbstickAxisMin

// @f4 0x142a82fd0
namespace ns_init_fContainerMenu_ThumbstickToZoomSpeed {
// src: PC_PDB_2019 0x142a82fd0: fContainerMenu_ThumbstickToZoomSpeed. One definition, two functions: its dynamic initializer 0x142a82fd0 and its atexit
// destructor 0x142bcbcd0.
SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed("fContainerMenu_ThumbstickToZoomSpeed:Interface", 35.0f);
}   // namespace ns_init_fContainerMenu_ThumbstickToZoomSpeed

// @f4 0x142a830c0
namespace ns_init_fUIHUDGlass_TranslateX {
// src: PC_PDB_2019 0x142a830c0: fUIHUDGlass_TranslateX. One definition, two functions: its dynamic initializer 0x142a830c0 and its atexit
// destructor 0x142bcbd10.
SettingT<INISettingCollection> fUIHUDGlass_TranslateX("fUIHUDGlass_TranslateX:Interface", 0.0f);
}   // namespace ns_init_fUIHUDGlass_TranslateX

// @f4 0x142a831a0
namespace ns_init_fUIHUDGlass_TranslateZ {
// src: PC_PDB_2019 0x142a831a0: fUIHUDGlass_TranslateZ. One definition, two functions: its dynamic initializer 0x142a831a0 and its atexit
// destructor 0x142bcbd90.
SettingT<INISettingCollection> fUIHUDGlass_TranslateZ("fUIHUDGlass_TranslateZ:Interface", 0.0f);
}   // namespace ns_init_fUIHUDGlass_TranslateZ
