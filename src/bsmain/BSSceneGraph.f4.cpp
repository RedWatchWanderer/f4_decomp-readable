// Functions of bsmain/BSSceneGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142af5280
namespace ns_init_bAutoViewDistance {
// src: PC_PDB_2019 0x142af5280: bAutoViewDistance. One definition, two functions: its dynamic initializer 0x142af5280 and its atexit
// destructor 0x142bfe9a0.
SettingT<INISettingCollection> bAutoViewDistance("bAutoViewDistance:Display", false);
}   // namespace ns_init_bAutoViewDistance

// @f4 0x142af52e0
namespace ns_init_iAutoViewHiFrameRate {
// src: PC_PDB_2019 0x142af52e0: iAutoViewHiFrameRate. One definition, two functions: its dynamic initializer 0x142af52e0 and its atexit
// destructor 0x142bfe9e0.
SettingT<INISettingCollection> iAutoViewHiFrameRate("iAutoViewHiFrameRate:Display", 40);
}   // namespace ns_init_iAutoViewHiFrameRate

// @f4 0x142af5340
namespace ns_init_iAutoViewLowFrameRate {
// src: PC_PDB_2019 0x142af5340: iAutoViewLowFrameRate. One definition, two functions: its dynamic initializer 0x142af5340 and its atexit
// destructor 0x142bfea20.
SettingT<INISettingCollection> iAutoViewLowFrameRate("iAutoViewLowFrameRate:Display", 20);
}   // namespace ns_init_iAutoViewLowFrameRate

// @f4 0x142af53a0
namespace ns_init_iAutoViewMinDistance {
// src: PC_PDB_2019 0x142af53a0: iAutoViewMinDistance. One definition, two functions: its dynamic initializer 0x142af53a0 and its atexit
// destructor 0x142bfea60.
SettingT<INISettingCollection> iAutoViewMinDistance("iAutoViewMinDistance:Display", 2000);
}   // namespace ns_init_iAutoViewMinDistance

// @f4 0x142bfe9a0
namespace ns_atexit_bAutoViewDistance {
// src: PC_PDB_2019 0x142af5280: bAutoViewDistance. One definition, two functions: its dynamic initializer 0x142af5280 and its atexit
// destructor 0x142bfe9a0.
SettingT<INISettingCollection> bAutoViewDistance("bAutoViewDistance:Display", false);
}   // namespace ns_atexit_bAutoViewDistance

// @f4 0x142bfe9e0
namespace ns_atexit_iAutoViewHiFrameRate {
// src: PC_PDB_2019 0x142af52e0: iAutoViewHiFrameRate. One definition, two functions: its dynamic initializer 0x142af52e0 and its atexit
// destructor 0x142bfe9e0.
SettingT<INISettingCollection> iAutoViewHiFrameRate("iAutoViewHiFrameRate:Display", 40);
}   // namespace ns_atexit_iAutoViewHiFrameRate

// @f4 0x142bfea20
namespace ns_atexit_iAutoViewLowFrameRate {
// src: PC_PDB_2019 0x142af5340: iAutoViewLowFrameRate. One definition, two functions: its dynamic initializer 0x142af5340 and its atexit
// destructor 0x142bfea20.
SettingT<INISettingCollection> iAutoViewLowFrameRate("iAutoViewLowFrameRate:Display", 20);
}   // namespace ns_atexit_iAutoViewLowFrameRate

// @f4 0x142bfea60
namespace ns_atexit_iAutoViewMinDistance {
// src: PC_PDB_2019 0x142af53a0: iAutoViewMinDistance. One definition, two functions: its dynamic initializer 0x142af53a0 and its atexit
// destructor 0x142bfea60.
SettingT<INISettingCollection> iAutoViewMinDistance("iAutoViewMinDistance:Display", 2000);
}   // namespace ns_atexit_iAutoViewMinDistance
