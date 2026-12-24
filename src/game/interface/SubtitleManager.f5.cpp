// Functions of game/interface/SubtitleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acf180
namespace ns_init_fMaxSubtitleDistance_G {
// src: PC_PDB_2019 0x142acf180: fMaxSubtitleDistance_G. One definition, two functions: its dynamic initializer 0x142acf180 and its atexit
// destructor 0x142bf5660.
SettingT<INISettingCollection> fMaxSubtitleDistance_G("fMaxSubtitleDistance:Interface", 1500.0f);
}   // namespace ns_init_fMaxSubtitleDistance_G
