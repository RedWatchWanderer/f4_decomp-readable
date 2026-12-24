// Functions of game/ai/camera/FreeCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142beebc0
namespace ns_atexit_fFreeCameraRotationSpeed_G {
// src: PC_PDB_2019 0x142ac3630: fFreeCameraRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3630 and its atexit
// destructor 0x142beebc0.
SettingT<INISettingCollection> fFreeCameraRotationSpeed_G("fFreeCameraRotationSpeed:Camera", 3.0f);
}   // namespace ns_atexit_fFreeCameraRotationSpeed_G

// @f4 0x142beec00
namespace ns_atexit_fFreeCameraRunSpeed_G {
// src: PC_PDB_2019 0x142ac36a0: fFreeCameraRunSpeed_G. One definition, two functions: its dynamic initializer 0x142ac36a0 and its atexit
// destructor 0x142beec00.
SettingT<INISettingCollection> fFreeCameraRunSpeed_G("fFreeCameraRunSpeed:Camera", 2.0f);
}   // namespace ns_atexit_fFreeCameraRunSpeed_G

// @f4 0x142beec40
namespace ns_atexit_fFreeCameraTranslationSpeed_G {
// src: PC_PDB_2019 0x142ac3710: fFreeCameraTranslationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3710 and its atexit
// destructor 0x142beec40.
SettingT<INISettingCollection> fFreeCameraTranslationSpeed_G("fFreeCameraTranslationSpeed:Camera", 20.0f);
}   // namespace ns_atexit_fFreeCameraTranslationSpeed_G

// @f4 0x142beec80
namespace ns_atexit_fFreeCameraTriggerDeadzone_G {
// src: PC_PDB_2019 0x142ac3780: fFreeCameraTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142ac3780 and its atexit
// destructor 0x142beec80.
SettingT<INISettingCollection> fFreeCameraTriggerDeadzone_G("fFreeCameraTriggerDeadzone:Camera", 0.1f);
}   // namespace ns_atexit_fFreeCameraTriggerDeadzone_G
