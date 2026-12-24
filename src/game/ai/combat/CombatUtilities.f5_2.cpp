// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142abb5e0
namespace ns_init_fDebugCombatTextSize {
// src: PC_PDB_2019 0x142abb5e0: fDebugCombatTextSize. One definition, two functions: its dynamic initializer 0x142abb5e0 and its atexit
// destructor 0x142beb1f0.
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);
}   // namespace ns_init_fDebugCombatTextSize

// @f4 0x142abb650
namespace ns_init_fLowPerfCombatantVoiceDistance {
// src: PC_PDB_2019 0x142abb650: fLowPerfCombatantVoiceDistance. One definition, two functions: its dynamic initializer 0x142abb650 and its atexit
// destructor 0x142beb230.
SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);
}   // namespace ns_init_fLowPerfCombatantVoiceDistance
