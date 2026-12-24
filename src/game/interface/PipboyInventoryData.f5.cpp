// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8f7b0
namespace ns_init_fItemCompare_Better1Ratio {
// src: PC_PDB_2019 0x142a8f7b0: fItemCompare_Better1Ratio. One definition, two functions: its dynamic initializer 0x142a8f7b0 and its atexit
// destructor 0x142bd2930.
SettingT<GameSettingCollection> fItemCompare_Better1Ratio("fItemCompare_Better1Ratio", 1.0f);
}   // namespace ns_init_fItemCompare_Better1Ratio

// @f4 0x142a8f820
namespace ns_init_fItemCompare_Better2Ratio {
// src: PC_PDB_2019 0x142a8f820: fItemCompare_Better2Ratio. One definition, two functions: its dynamic initializer 0x142a8f820 and its atexit
// destructor 0x142bd2970.
SettingT<GameSettingCollection> fItemCompare_Better2Ratio("fItemCompare_Better2Ratio", 1.2f);
}   // namespace ns_init_fItemCompare_Better2Ratio

// @f4 0x142a8f890
namespace ns_init_fItemCompare_Better3Ratio {
// src: PC_PDB_2019 0x142a8f890: fItemCompare_Better3Ratio. One definition, two functions: its dynamic initializer 0x142a8f890 and its atexit
// destructor 0x142bd29b0.
SettingT<GameSettingCollection> fItemCompare_Better3Ratio("fItemCompare_Better3Ratio", 1.4f);
}   // namespace ns_init_fItemCompare_Better3Ratio

// @f4 0x142a8f900
namespace ns_init_fItemCompare_Worse1Ratio {
// src: PC_PDB_2019 0x142a8f900: fItemCompare_Worse1Ratio. One definition, two functions: its dynamic initializer 0x142a8f900 and its atexit
// destructor 0x142bd29f0.
SettingT<GameSettingCollection> fItemCompare_Worse1Ratio("fItemCompare_Worse1Ratio", 1.0f);
}   // namespace ns_init_fItemCompare_Worse1Ratio

// @f4 0x142a8f970
namespace ns_init_fItemCompare_Worse2Ratio {
// src: PC_PDB_2019 0x142a8f970: fItemCompare_Worse2Ratio. One definition, two functions: its dynamic initializer 0x142a8f970 and its atexit
// destructor 0x142bd2a30.
SettingT<GameSettingCollection> fItemCompare_Worse2Ratio("fItemCompare_Worse2Ratio", 0.8f);
}   // namespace ns_init_fItemCompare_Worse2Ratio

// @f4 0x142a8f9e0
namespace ns_init_fItemCompare_Worse3Ratio {
// src: PC_PDB_2019 0x142a8f9e0: fItemCompare_Worse3Ratio. One definition, two functions: its dynamic initializer 0x142a8f9e0 and its atexit
// destructor 0x142bd2a70.
SettingT<GameSettingCollection> fItemCompare_Worse3Ratio("fItemCompare_Worse3Ratio", 0.6f);
}   // namespace ns_init_fItemCompare_Worse3Ratio
