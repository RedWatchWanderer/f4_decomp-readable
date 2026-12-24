// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab6980
namespace ns_init_fVATSAttackTimeSecMin {
// src: PC_PDB_2019 0x142ab6980: fVATSAttackTimeSecMin. One definition, two functions: its dynamic initializer 0x142ab6980 and its atexit
// destructor 0x142be9580.
SettingT<INISettingCollection> fVATSAttackTimeSecMin("fVATSAttackTimeSecMin:VATS", 0.3f);
}   // namespace ns_init_fVATSAttackTimeSecMin

// @f4 0x142ab6bb0
namespace ns_init_fVATSLightElevation {
// src: PC_PDB_2019 0x142ab6bb0: fVATSLightElevation. One definition, two functions: its dynamic initializer 0x142ab6bb0 and its atexit
// destructor 0x142be96c0.
SettingT<INISettingCollection> fVATSLightElevation("fVATSLightElevation:VATS", 100.0f);
}   // namespace ns_init_fVATSLightElevation

// @f4 0x142ab6c20
namespace ns_init_fVATSLightLevelMax {
// src: PC_PDB_2019 0x142ab6c20: fVATSLightLevelMax. One definition, two functions: its dynamic initializer 0x142ab6c20 and its atexit
// destructor 0x142be9700.
SettingT<INISettingCollection> fVATSLightLevelMax("fVATSLightLevelMax:VATS", 400.0f);
}   // namespace ns_init_fVATSLightLevelMax

// @f4 0x142ab6d00
namespace ns_init_fVATSPathGenTimeMax {
// src: PC_PDB_2019 0x142ab6d00: fVATSPathGenTimeMax. One definition, two functions: its dynamic initializer 0x142ab6d00 and its atexit
// destructor 0x142be9780.
SettingT<INISettingCollection> fVATSPathGenTimeMax("fVATSPathGenTimeMax:VATS", 1.0f);
}   // namespace ns_init_fVATSPathGenTimeMax

// @f4 0x142ab6d70
namespace ns_init_fVATSProjectileHide3DAngleDeg {
// src: PC_PDB_2019 0x142ab6d70: fVATSProjectileHide3DAngleDeg. One definition, two functions: its dynamic initializer 0x142ab6d70 and its atexit
// destructor 0x142be97c0.
SettingT<INISettingCollection> fVATSProjectileHide3DAngleDeg("fVATSProjectileHide3DAngleDeg:VATS", 20.0f);
}   // namespace ns_init_fVATSProjectileHide3DAngleDeg

// @f4 0x142ab6de0
namespace ns_init_fVATSProjectileMissLimitDeg {
// src: PC_PDB_2019 0x142ab6de0: fVATSProjectileMissLimitDeg. One definition, two functions: its dynamic initializer 0x142ab6de0 and its atexit
// destructor 0x142be9800.
SettingT<INISettingCollection> fVATSProjectileMissLimitDeg("fVATSProjectileMissLimitDeg:VATS", 5.0f);
}   // namespace ns_init_fVATSProjectileMissLimitDeg

// @f4 0x142ab6e50
namespace ns_init_fVATSRangedLongDistance {
// src: PC_PDB_2019 0x142ab6e50: fVATSRangedLongDistance. One definition, two functions: its dynamic initializer 0x142ab6e50 and its atexit
// destructor 0x142be9840.
SettingT<INISettingCollection> fVATSRangedLongDistance("fVATSRangedLongDistance:VATS", 2500.0f);
}   // namespace ns_init_fVATSRangedLongDistance

// @f4 0x142ab6ec0
namespace ns_init_fVATSRangedLowHealthPercent {
// src: PC_PDB_2019 0x142ab6ec0: fVATSRangedLowHealthPercent. One definition, two functions: its dynamic initializer 0x142ab6ec0 and its atexit
// destructor 0x142be9880.
SettingT<INISettingCollection> fVATSRangedLowHealthPercent("fVATSRangedLowHealthPercent:VATS", 5.0f);
}   // namespace ns_init_fVATSRangedLowHealthPercent

// @f4 0x142ab6f30
namespace ns_init_fVATSRangedPercentMin {
// src: PC_PDB_2019 0x142ab6f30: fVATSRangedPercentMin. One definition, two functions: its dynamic initializer 0x142ab6f30 and its atexit
// destructor 0x142be98c0.
SettingT<INISettingCollection> fVATSRangedPercentMin("fVATSRangedPercentMin:VATS", 50.0f);
}   // namespace ns_init_fVATSRangedPercentMin

// @f4 0x142ab6fa0
namespace ns_init_fVATSRangedPercentSneakKill {
// src: PC_PDB_2019 0x142ab6fa0: fVATSRangedPercentSneakKill. One definition, two functions: its dynamic initializer 0x142ab6fa0 and its atexit
// destructor 0x142be9900.
SettingT<INISettingCollection> fVATSRangedPercentSneakKill("fVATSRangedPercentSneakKill:VATS", 20.0f);
}   // namespace ns_init_fVATSRangedPercentSneakKill

// @f4 0x142ab7010
namespace ns_init_fVATSRangedPercentTargetNoThreat {
// src: PC_PDB_2019 0x142ab7010: fVATSRangedPercentTargetNoThreat. One definition, two functions: its dynamic initializer 0x142ab7010 and its atexit
// destructor 0x142be9940.
SettingT<INISettingCollection> fVATSRangedPercentTargetNoThreat("fVATSRangedPercentTargetNoThreat:VATS", 10.0f);
}   // namespace ns_init_fVATSRangedPercentTargetNoThreat

// @f4 0x142ab7080
namespace ns_init_fVATSRangedTargetLowLevelMult {
// src: PC_PDB_2019 0x142ab7080: fVATSRangedTargetLowLevelMult. One definition, two functions: its dynamic initializer 0x142ab7080 and its atexit
// destructor 0x142be9980.
SettingT<INISettingCollection> fVATSRangedTargetLowLevelMult("fVATSRangedTargetLowLevelMult:VATS", 0.3f);
}   // namespace ns_init_fVATSRangedTargetLowLevelMult

// @f4 0x142ab70f0
namespace ns_init_fVATSReloadMinTimeMult {
// src: PC_PDB_2019 0x142ab70f0: fVATSReloadMinTimeMult. One definition, two functions: its dynamic initializer 0x142ab70f0 and its atexit
// destructor 0x142be99c0.
SettingT<INISettingCollection> fVATSReloadMinTimeMult("fVATSReloadMinTimeMult:VATS", 0.66f);
}   // namespace ns_init_fVATSReloadMinTimeMult

// @f4 0x142ab7160
namespace ns_init_fVATSSightedEnterSec {
// src: PC_PDB_2019 0x142ab7160: fVATSSightedEnterSec. One definition, two functions: its dynamic initializer 0x142ab7160 and its atexit
// destructor 0x142be9a00.
SettingT<INISettingCollection> fVATSSightedEnterSec("fVATSSightedEnterSec:VATS", 0.5f);
}   // namespace ns_init_fVATSSightedEnterSec

// @f4 0x142ab72b0
namespace ns_init_fVatsLightColorR {
// src: PC_PDB_2019 0x142ab72b0: fVatsLightColorR. One definition, two functions: its dynamic initializer 0x142ab72b0 and its atexit
// destructor 0x142be9ac0.
SettingT<INISettingCollection> fVatsLightColorR("fVatsLightColorR:VATS", 0.7f);
}   // namespace ns_init_fVatsLightColorR
