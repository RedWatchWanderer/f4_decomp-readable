// Functions of game/interface/menus/DialogueMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac7f50
namespace ns_init_fDialogueMaxCursorLookSpeed {
// src: PC_PDB_2019 0x142ac7f50: fDialogueMaxCursorLookSpeed. One definition, two functions: its dynamic initializer 0x142ac7f50 and its atexit
// destructor 0x142bf1250.
SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed("fDialogueMaxCursorLookSpeed:Dialogue", 10.0f);
}   // namespace ns_init_fDialogueMaxCursorLookSpeed

// @f4 0x142ac8030
namespace ns_init_fDialogueScreenDivider {
// src: PC_PDB_2019 0x142ac8030: fDialogueScreenDivider. One definition, two functions: its dynamic initializer 0x142ac8030 and its atexit
// destructor 0x142bf12d0.
SettingT<INISettingCollection> fDialogueScreenDivider("fDialogueScreenDivider:Dialogue", 0.2f);
}   // namespace ns_init_fDialogueScreenDivider
