// Functions of shared/havok/HitCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d9630
namespace ns_init_fHitCasterSizeLarge {
// src: PC_PDB_2019 0x1429d9630: fHitCasterSizeLarge. One definition, two functions: its dynamic initializer 0x1429d9630 and its atexit
// destructor 0x142b70370.
SettingT<GameSettingCollection> fHitCasterSizeLarge("fHitCasterSizeLarge", 24.0f);
}   // namespace ns_init_fHitCasterSizeLarge

// @f4 0x1429d96a0
namespace ns_init_fHitCasterSizeSmall {
// src: PC_PDB_2019 0x1429d96a0: fHitCasterSizeSmall. One definition, two functions: its dynamic initializer 0x1429d96a0 and its atexit
// destructor 0x142b703b0.
SettingT<GameSettingCollection> fHitCasterSizeSmall("fHitCasterSizeSmall", 12.0f);
}   // namespace ns_init_fHitCasterSizeSmall

// @f4 0x142b70370
namespace ns_atexit_fHitCasterSizeLarge {
// src: PC_PDB_2019 0x1429d9630: fHitCasterSizeLarge. One definition, two functions: its dynamic initializer 0x1429d9630 and its atexit
// destructor 0x142b70370.
SettingT<GameSettingCollection> fHitCasterSizeLarge("fHitCasterSizeLarge", 24.0f);
}   // namespace ns_atexit_fHitCasterSizeLarge

// @f4 0x142b703b0
namespace ns_atexit_fHitCasterSizeSmall {
// src: PC_PDB_2019 0x1429d96a0: fHitCasterSizeSmall. One definition, two functions: its dynamic initializer 0x1429d96a0 and its atexit
// destructor 0x142b703b0.
SettingT<GameSettingCollection> fHitCasterSizeSmall("fHitCasterSizeSmall", 12.0f);
}   // namespace ns_atexit_fHitCasterSizeSmall
