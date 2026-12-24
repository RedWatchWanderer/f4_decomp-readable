// Functions of shared/tesforms/world/BGSLargeRefData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429cac10
namespace ns_init_fLargeRefMinSize {
// src: PC_PDB_2019 0x1429cac10: fLargeRefMinSize. One definition, two functions: its dynamic initializer 0x1429cac10 and its atexit
// destructor 0x142b68110.
SettingT<GameSettingCollection> fLargeRefMinSize("fLargeRefMinSize", 1024.0f);
}   // namespace ns_init_fLargeRefMinSize

// @f4 0x142b68110
namespace ns_atexit_fLargeRefMinSize {
// src: PC_PDB_2019 0x1429cac10: fLargeRefMinSize. One definition, two functions: its dynamic initializer 0x1429cac10 and its atexit
// destructor 0x142b68110.
SettingT<GameSettingCollection> fLargeRefMinSize("fLargeRefMinSize", 1024.0f);
}   // namespace ns_atexit_fLargeRefMinSize
