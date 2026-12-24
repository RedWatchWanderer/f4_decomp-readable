// Functions of game/interface/MenuControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ace570
namespace ns_init_fFavoritesGamepadDelay {
// src: PC_PDB_2019 0x142ace570: fFavoritesGamepadDelay. One definition, two functions: its dynamic initializer 0x142ace570 and its atexit
// destructor 0x142bf5090.
SettingT<INISettingCollection> fFavoritesGamepadDelay("fFavoritesGamepadDelay:Controls", 0.3f);
}   // namespace ns_init_fFavoritesGamepadDelay

// @f4 0x142ace5e0
namespace ns_init_fKeyboardRepeatDelay_G {
// src: PC_PDB_2019 0x142ace5e0: fKeyboardRepeatDelay_G. One definition, two functions: its dynamic initializer 0x142ace5e0 and its atexit
// destructor 0x142bf50d0.
SettingT<INISettingCollection> fKeyboardRepeatDelay_G("fKeyboardRepeatDelay:Controls", 0.3f);
}   // namespace ns_init_fKeyboardRepeatDelay_G

// @f4 0x142ace650
namespace ns_init_fKeyboardRepeatRate_G {
// src: PC_PDB_2019 0x142ace650: fKeyboardRepeatRate_G. One definition, two functions: its dynamic initializer 0x142ace650 and its atexit
// destructor 0x142bf5110.
SettingT<INISettingCollection> fKeyboardRepeatRate_G("fKeyboardRepeatRate:Controls", 0.05f);
}   // namespace ns_init_fKeyboardRepeatRate_G

// @f4 0x142ace700
namespace ns_init_fPermitPipboyInvocationTimer {
// src: PC_PDB_2019 0x142ace700: fPermitPipboyInvocationTimer. One definition, two functions: its dynamic initializer 0x142ace700 and its atexit
// destructor 0x142bf5150.
SettingT<INISettingCollection> fPermitPipboyInvocationTimer("fPipboyZoomDelay:Controls", 0.18f);
}   // namespace ns_init_fPermitPipboyInvocationTimer

// @f4 0x142ace770
namespace ns_init_fPipboyLightDelay {
// src: PC_PDB_2019 0x142ace770: fPipboyLightDelay. One definition, two functions: its dynamic initializer 0x142ace770 and its atexit
// destructor 0x142bf5190.
SettingT<INISettingCollection> fPipboyLightDelay("fPipboyLightDelay:Controls", 0.3f);
}   // namespace ns_init_fPipboyLightDelay
