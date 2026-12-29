// Functions of game/interface/menus/LooksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a84d80
// src: PC_PDB_2019 0x142a84d80: fGamepadCursorSpeedLooksMenu_G. One definition, two functions: its dynamic initializer 0x142a84d80 and its atexit
// destructor 0x142bccb30.
SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G("fGamepadCursorSpeedLooksMenu_G:Interface", 650.0f);

// @f4 0x142a84e60
// src: PC_PDB_2019 0x142a84e60: fLooksMenuBoneTintColorB. One definition, two functions: its dynamic initializer 0x142a84e60 and its atexit
// destructor 0x142bccbb0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorB("fLooksMenuBoneTintColorB:Interface", 0.0f);

// @f4 0x142a84ed0
// src: PC_PDB_2019 0x142a84ed0: fLooksMenuBoneTintColorG. One definition, two functions: its dynamic initializer 0x142a84ed0 and its atexit
// destructor 0x142bccbf0.
SettingT<INISettingCollection> fLooksMenuBoneTintColorG("fLooksMenuBoneTintColorG:Interface", 1.0f);

// @f4 0x142a84f40
// src: PC_PDB_2019 0x142a84f40: fLooksMenuBoneTintColorR. One definition, two functions: its dynamic initializer 0x142a84f40 and its atexit
// destructor 0x142bccc30.
SettingT<INISettingCollection> fLooksMenuBoneTintColorR("fLooksMenuBoneTintColorR:Interface", 0.0f);

// @f4 0x142a84fb0
// src: PC_PDB_2019 0x142a84fb0: fLooksMenuBoneTintPulseRate. One definition, two functions: its dynamic initializer 0x142a84fb0 and its atexit
// destructor 0x142bccc70.
SettingT<INISettingCollection> fLooksMenuBoneTintPulseRate("fLooksMenuBoneTintPulseRate:Interface", 0.005f);

// @f4 0x142a85020
// src: PC_PDB_2019 0x142a85020: fLooksMenuDirectionRepeatRateLong. One definition, two functions: its dynamic initializer 0x142a85020 and its atexit
// destructor 0x142bcccb0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateLong("fLooksMenuDirectionRepeatRateLong:Interface", 0.2f);

// @f4 0x142a85090
// src: PC_PDB_2019 0x142a85090: fLooksMenuDirectionRepeatRateShort. One definition, two functions: its dynamic initializer 0x142a85090 and its atexit
// destructor 0x142bcccf0.
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateShort("fLooksMenuDirectionRepeatRateShort:Interface", 0.05f);

// @f4 0x142a85100
// src: PC_PDB_2019 0x142a85100: fLooksMenuHeadMousePitchScale. One definition, two functions: its dynamic initializer 0x142a85100 and its atexit
// destructor 0x142bccd30.
SettingT<INISettingCollection> fLooksMenuHeadMousePitchScale("fLooksMenuHeadMousePitchScale:Interface", 0.11f);

// @f4 0x142a85170
// src: PC_PDB_2019 0x142a85170: fLooksMenuHeadMouseSculptScale. One definition, two functions: its dynamic initializer 0x142a85170 and its atexit
// destructor 0x142bccd70.
SettingT<INISettingCollection> fLooksMenuHeadMouseSculptScale("fLooksMenuHeadMouseSculptScale:Interface", 0.1f);

// @f4 0x142a851e0
// src: PC_PDB_2019 0x142a851e0: fLooksMenuHeadMouseYawScale. One definition, two functions: its dynamic initializer 0x142a851e0 and its atexit
// destructor 0x142bccdb0.
SettingT<INISettingCollection> fLooksMenuHeadMouseYawScale("fLooksMenuHeadMouseYawScale:Interface", 0.11f);

// @f4 0x142a85250
// src: PC_PDB_2019 0x142a85250: fLooksMenuHeadTrackPitchMax. One definition, two functions: its dynamic initializer 0x142a85250 and its atexit
// destructor 0x142bccdf0.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMax("fLooksMenuHeadTrackPitchMax:Interface", 30.0f);

// @f4 0x142a852c0
// src: PC_PDB_2019 0x142a852c0: fLooksMenuHeadTrackPitchMin. One definition, two functions: its dynamic initializer 0x142a852c0 and its atexit
// destructor 0x142bcce30.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMin("fLooksMenuHeadTrackPitchMin:Interface", -30.0f);

// @f4 0x142a85330
// src: PC_PDB_2019 0x142a85330: fLooksMenuHeadTrackPitchScale. One definition, two functions: its dynamic initializer 0x142a85330 and its atexit
// destructor 0x142bcce70.
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale("fLooksMenuHeadTrackPitchScale:Interface", 70.0f);

// @f4 0x142a854f0
// src: PC_PDB_2019 0x142a854f0: fLooksMenuLookAtHeadOnGain. One definition, two functions: its dynamic initializer 0x142a854f0 and its atexit
// destructor 0x142bccf70.
SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain("fLooksMenuLookAtHeadOnGain:Interface", 0.1f);
