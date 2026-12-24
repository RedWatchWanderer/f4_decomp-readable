// Functions of game/ai/camera/WorldCameraMode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6fd00
namespace ns_init_fOverlayNormalSnowStrength {
// src: PC_PDB_2019 0x142a6fd00: fOverlayNormalSnowStrength. One definition, two functions: its dynamic initializer 0x142a6fd00 and its atexit
// destructor 0x142bc43b0.
SettingT<INISettingCollection> fOverlayNormalSnowStrength("fOverlayNormalSnowStrength:Camera", 0.4f);
}   // namespace ns_init_fOverlayNormalSnowStrength

// @f4 0x142a6fd70
namespace ns_init_fOverlayNormalStrength {
// src: PC_PDB_2019 0x142a6fd70: fOverlayNormalStrength. One definition, two functions: its dynamic initializer 0x142a6fd70 and its atexit
// destructor 0x142bc43f0.
SettingT<INISettingCollection> fOverlayNormalStrength("fOverlayNormalStrength:Camera", 1.1f);
}   // namespace ns_init_fOverlayNormalStrength

// @f4 0x142a6fde0
namespace ns_init_fOverlayScale {
// src: PC_PDB_2019 0x142a6fde0: fOverlayScale. One definition, two functions: its dynamic initializer 0x142a6fde0 and its atexit
// destructor 0x142bc4430.
SettingT<INISettingCollection> fOverlayScale("fOverlayScale:Camera", 3.5e-05f);
}   // namespace ns_init_fOverlayScale

// @f4 0x142a6fe50
namespace ns_init_fOverlaySnowScale {
// src: PC_PDB_2019 0x142a6fe50: fOverlaySnowScale. One definition, two functions: its dynamic initializer 0x142a6fe50 and its atexit
// destructor 0x142bc4470.
SettingT<INISettingCollection> fOverlaySnowScale("fOverlaySnowScale:Camera", 4.5e-05f);
}   // namespace ns_init_fOverlaySnowScale

// @f4 0x142a6ff00
namespace ns_init_fWorldCameraDepthBlurScale {
// src: PC_PDB_2019 0x142a6ff00: fWorldCameraDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a6ff00 and its atexit
// destructor 0x142bc44b0.
SettingT<INISettingCollection> fWorldCameraDepthBlurScale("fWorldCameraDepthBlurScale:Camera", 0.3f);
}   // namespace ns_init_fWorldCameraDepthBlurScale

// @f4 0x142a6ff70
namespace ns_init_fWorldCameraFocalDepth {
// src: PC_PDB_2019 0x142a6ff70: fWorldCameraFocalDepth. One definition, two functions: its dynamic initializer 0x142a6ff70 and its atexit
// destructor 0x142bc44f0.
SettingT<INISettingCollection> fWorldCameraFocalDepth("fWorldCameraFocalDepth:Camera", 45000.0f);
}   // namespace ns_init_fWorldCameraFocalDepth

// @f4 0x142a6ffe0
namespace ns_init_fWorldCameraMaximumDepthBlur {
// src: PC_PDB_2019 0x142a6ffe0: fWorldCameraMaximumDepthBlur. One definition, two functions: its dynamic initializer 0x142a6ffe0 and its atexit
// destructor 0x142bc4530.
SettingT<INISettingCollection> fWorldCameraMaximumDepthBlur("fWorldCameraMaximumDepthBlur:Camera", 0.45f);
}   // namespace ns_init_fWorldCameraMaximumDepthBlur

// @f4 0x142a70050
namespace ns_init_fWorldCameraNearDepthBlurScale {
// src: PC_PDB_2019 0x142a70050: fWorldCameraNearDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a70050 and its atexit
// destructor 0x142bc4570.
SettingT<INISettingCollection> fWorldCameraNearDepthBlurScale("fWorldCameraNearDepthBlurScale:Camera", 4.0f);
}   // namespace ns_init_fWorldCameraNearDepthBlurScale

// @f4 0x142a700c0
namespace ns_init_fWorldTransitionHeight {
// src: PC_PDB_2019 0x142a700c0: fWorldTransitionHeight. One definition, two functions: its dynamic initializer 0x142a700c0 and its atexit
// destructor 0x142bc45b0.
SettingT<INISettingCollection> fWorldTransitionHeight("fWorldTransitionHeight:Camera", 10000.0f);
}   // namespace ns_init_fWorldTransitionHeight
