// Functions of shared/camera/CameraCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc2c60
namespace ns_atexit_fActorFadeOutBoundMax {
// src: PC_PDB_2019 0x142a6ccc0: fActorFadeOutBoundMax. One definition, two functions: its dynamic initializer 0x142a6ccc0 and its atexit
// destructor 0x142bc2c60.
SettingT<INISettingCollection> fActorFadeOutBoundMax("fActorFadeOutBoundMax:Camera", 100.0f);
}   // namespace ns_atexit_fActorFadeOutBoundMax

// @f4 0x142bc2ca0
namespace ns_atexit_fActorFadeOutLimit_G {
// src: PC_PDB_2019 0x142a6cd30: fActorFadeOutLimit_G. One definition, two functions: its dynamic initializer 0x142a6cd30 and its atexit
// destructor 0x142bc2ca0.
SettingT<INISettingCollection> fActorFadeOutLimit_G("fActorFadeOutLimit:Camera", 30.0f);
}   // namespace ns_atexit_fActorFadeOutLimit_G

// @f4 0x142bc2ce0
namespace ns_atexit_fCameraCasterFadeSittingRadius {
// src: PC_PDB_2019 0x142a6cdc0: fCameraCasterFadeSittingRadius. One definition, two functions: its dynamic initializer 0x142a6cdc0 and its atexit
// destructor 0x142bc2ce0.
SettingT<INISettingCollection> fCameraCasterFadeSittingRadius("fCameraCasterFadeSittingRadius:HAVOK", 45.0f);
}   // namespace ns_atexit_fCameraCasterFadeSittingRadius

// @f4 0x142bc2d20
namespace ns_atexit_fCameraCollisionRigCastLength {
// src: PC_PDB_2019 0x142a6ce30: fCameraCollisionRigCastLength. One definition, two functions: its dynamic initializer 0x142a6ce30 and its atexit
// destructor 0x142bc2d20.
SettingT<INISettingCollection> fCameraCollisionRigCastLength("fCameraCollisionRigCastLength:Camera", 150.0f);
}   // namespace ns_atexit_fCameraCollisionRigCastLength

// @f4 0x142bc2d60
namespace ns_atexit_fCameraCollisionRigSphereRadius {
// src: PC_PDB_2019 0x142a6cea0: fCameraCollisionRigSphereRadius. One definition, two functions: its dynamic initializer 0x142a6cea0 and its atexit
// destructor 0x142bc2d60.
SettingT<INISettingCollection> fCameraCollisionRigSphereRadius("fCameraCollisionRigSphereRadius:Camera", 12.0f);
}   // namespace ns_atexit_fCameraCollisionRigSphereRadius

// @f4 0x142bc2da0
namespace ns_atexit_fCameraCollisionRigSpring {
// src: PC_PDB_2019 0x142a6cf10: fCameraCollisionRigSpring. One definition, two functions: its dynamic initializer 0x142a6cf10 and its atexit
// destructor 0x142bc2da0.
SettingT<INISettingCollection> fCameraCollisionRigSpring("fCameraCollisionRigSpring:Camera", 30.0f);
}   // namespace ns_atexit_fCameraCollisionRigSpring
