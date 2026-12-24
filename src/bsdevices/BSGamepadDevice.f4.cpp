// Functions of bsdevices/BSGamepadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aed7d0
namespace ns_init_fLThumbDeadzoneMax_G {
// src: PC_PDB_2019 0x142aed7d0: fLThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed7d0 and its atexit
// destructor 0x142bfda50.
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
}   // namespace ns_init_fLThumbDeadzoneMax_G

// @f4 0x142aed840
namespace ns_init_fLThumbDeadzone_G {
// src: PC_PDB_2019 0x142aed840: fLThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed840 and its atexit
// destructor 0x142bfda90.
SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
}   // namespace ns_init_fLThumbDeadzone_G

// @f4 0x142aed8b0
namespace ns_init_fRThumbDeadzoneMax_G {
// src: PC_PDB_2019 0x142aed8b0: fRThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed8b0 and its atexit
// destructor 0x142bfdad0.
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
}   // namespace ns_init_fRThumbDeadzoneMax_G

// @f4 0x142aedae0
namespace ns_init_uRepeatsUntilShort {
// src: PC_PDB_2019 0x142aedae0: uRepeatsUntilShort. One definition, two functions: its dynamic initializer 0x142aedae0 and its atexit
// destructor 0x142bfdc10.
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
}   // namespace ns_init_uRepeatsUntilShort

// @f4 0x142bfda10
namespace ns_atexit_fDirectionalDeadzone {
// src: PC_PDB_2019 0x142aed760: fDirectionalDeadzone. One definition, two functions: its dynamic initializer 0x142aed760 and its atexit
// destructor 0x142bfda10.
SettingT<INISettingCollection> fDirectionalDeadzone("fDirectionalDeadzone:Controls", 0.5f);
}   // namespace ns_atexit_fDirectionalDeadzone

// @f4 0x142bfda50
namespace ns_atexit_fLThumbDeadzoneMax_G {
// src: PC_PDB_2019 0x142aed7d0: fLThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed7d0 and its atexit
// destructor 0x142bfda50.
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
}   // namespace ns_atexit_fLThumbDeadzoneMax_G

// @f4 0x142bfda90
namespace ns_atexit_fLThumbDeadzone_G {
// src: PC_PDB_2019 0x142aed840: fLThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed840 and its atexit
// destructor 0x142bfda90.
SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
}   // namespace ns_atexit_fLThumbDeadzone_G

// @f4 0x142bfdad0
namespace ns_atexit_fRThumbDeadzoneMax_G {
// src: PC_PDB_2019 0x142aed8b0: fRThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed8b0 and its atexit
// destructor 0x142bfdad0.
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
}   // namespace ns_atexit_fRThumbDeadzoneMax_G

// @f4 0x142bfdb10
namespace ns_atexit_fRThumbDeadzone_G {
// src: PC_PDB_2019 0x142aed920: fRThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed920 and its atexit
// destructor 0x142bfdb10.
SettingT<INISettingCollection> fRThumbDeadzone_G("fRThumbDeadzone:Controls", 0.25f);
}   // namespace ns_atexit_fRThumbDeadzone_G

// @f4 0x142bfdb50
namespace ns_atexit_fThumbstickRepeatLong {
// src: PC_PDB_2019 0x142aed990: fThumbstickRepeatLong. One definition, two functions: its dynamic initializer 0x142aed990 and its atexit
// destructor 0x142bfdb50.
SettingT<INISettingCollection> fThumbstickRepeatLong("fThumbstickRepeatLong:Controls", 0.5f);
}   // namespace ns_atexit_fThumbstickRepeatLong

// @f4 0x142bfdb90
namespace ns_atexit_fThumbstickRepeatShort {
// src: PC_PDB_2019 0x142aeda00: fThumbstickRepeatShort. One definition, two functions: its dynamic initializer 0x142aeda00 and its atexit
// destructor 0x142bfdb90.
SettingT<INISettingCollection> fThumbstickRepeatShort("fThumbstickRepeatShort:Controls", 0.1f);
}   // namespace ns_atexit_fThumbstickRepeatShort

// @f4 0x142bfdbd0
namespace ns_atexit_fTriggerDeadzone_G {
// src: PC_PDB_2019 0x142aeda70: fTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142aeda70 and its atexit
// destructor 0x142bfdbd0.
SettingT<INISettingCollection> fTriggerDeadzone_G("fTriggerDeadzone:Controls", 0.05f);
}   // namespace ns_atexit_fTriggerDeadzone_G

// @f4 0x142bfdc10
namespace ns_atexit_uRepeatsUntilShort {
// src: PC_PDB_2019 0x142aedae0: uRepeatsUntilShort. One definition, two functions: its dynamic initializer 0x142aedae0 and its atexit
// destructor 0x142bfdc10.
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
}   // namespace ns_atexit_uRepeatsUntilShort
