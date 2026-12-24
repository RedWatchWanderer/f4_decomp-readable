// Functions of game/ai/camera/FurnitureCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac39e0
namespace ns_init_fFurnitureCameraAngle_G {
// src: PC_PDB_2019 0x142ac39e0: fFurnitureCameraAngle_G. One definition, two functions: its dynamic initializer 0x142ac39e0 and its atexit
// destructor 0x142beedb0.
SettingT<INISettingCollection> fFurnitureCameraAngle_G("fFurnitureCameraAngle:Camera", 0.3926991f);
}   // namespace ns_init_fFurnitureCameraAngle_G

// @f4 0x142ac3a50
namespace ns_init_fFurnitureCameraZoom_G {
// src: PC_PDB_2019 0x142ac3a50: fFurnitureCameraZoom_G. One definition, two functions: its dynamic initializer 0x142ac3a50 and its atexit
// destructor 0x142beedf0.
SettingT<INISettingCollection> fFurnitureCameraZoom_G("fFurnitureCameraZoom:Camera", 250.0f);
}   // namespace ns_init_fFurnitureCameraZoom_G

// @f4 0x142ac3b20
namespace ns_init_fWorkbenchCameraPitch_G {
// src: PC_PDB_2019 0x142ac3b20: fWorkbenchCameraPitch_G. One definition, two functions: its dynamic initializer 0x142ac3b20 and its atexit
// destructor 0x142beee30.
SettingT<INISettingCollection> fWorkbenchCameraPitch_G("fWorkbenchCameraPitch:Camera", 0.5f);
}   // namespace ns_init_fWorkbenchCameraPitch_G

// @f4 0x142ac3b90
namespace ns_init_fWorkbenchCameraTranslateX_G {
// src: PC_PDB_2019 0x142ac3b90: fWorkbenchCameraTranslateX_G. One definition, two functions: its dynamic initializer 0x142ac3b90 and its atexit
// destructor 0x142beee70.
SettingT<INISettingCollection> fWorkbenchCameraTranslateX_G("fWorkbenchCameraTranslateX:Camera", 0.0f);
}   // namespace ns_init_fWorkbenchCameraTranslateX_G

// @f4 0x142ac3c00
namespace ns_init_fWorkbenchCameraTranslateY_G {
// src: PC_PDB_2019 0x142ac3c00: fWorkbenchCameraTranslateY_G. One definition, two functions: its dynamic initializer 0x142ac3c00 and its atexit
// destructor 0x142beeeb0.
SettingT<INISettingCollection> fWorkbenchCameraTranslateY_G("fWorkbenchCameraTranslateY:Camera", 50.0f);
}   // namespace ns_init_fWorkbenchCameraTranslateY_G

// @f4 0x142ac3c70
namespace ns_init_fWorkbenchCameraTranslateZ_G {
// src: PC_PDB_2019 0x142ac3c70: fWorkbenchCameraTranslateZ_G. One definition, two functions: its dynamic initializer 0x142ac3c70 and its atexit
// destructor 0x142beeef0.
SettingT<INISettingCollection> fWorkbenchCameraTranslateZ_G("fWorkbenchCameraTranslateZ:Camera", -50.0f);
}   // namespace ns_init_fWorkbenchCameraTranslateZ_G

// @f4 0x142ac3ce0
namespace ns_init_fWorkbenchCameraYaw_G {
// src: PC_PDB_2019 0x142ac3ce0: fWorkbenchCameraYaw_G. One definition, two functions: its dynamic initializer 0x142ac3ce0 and its atexit
// destructor 0x142beef30.
SettingT<INISettingCollection> fWorkbenchCameraYaw_G("fWorkbenchCameraYaw:Camera", -1.0f);
}   // namespace ns_init_fWorkbenchCameraYaw_G

// @f4 0x142ac3d50
namespace ns_init_fWorkbenchCameraZoom_G {
// src: PC_PDB_2019 0x142ac3d50: fWorkbenchCameraZoom_G. One definition, two functions: its dynamic initializer 0x142ac3d50 and its atexit
// destructor 0x142beef70.
SettingT<INISettingCollection> fWorkbenchCameraZoom_G("fWorkbenchCameraZoom:Camera", 100.0f);
}   // namespace ns_init_fWorkbenchCameraZoom_G
