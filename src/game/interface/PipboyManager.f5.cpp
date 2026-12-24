// Functions of game/interface/PipboyManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8ff10
namespace ns_init_fPipboy3DItemPAScale {
// src: PC_PDB_2019 0x142a8ff10: fPipboy3DItemPAScale. One definition, two functions: its dynamic initializer 0x142a8ff10 and its atexit
// destructor 0x142bd2c60.
SettingT<INISettingCollection> fPipboy3DItemPAScale("fPipboy3DItemScreenScale:Interface", 0.5f);
}   // namespace ns_init_fPipboy3DItemPAScale

// @f4 0x142a8ff80
namespace ns_init_fPipboy3DItemPAScreenPosX {
// src: PC_PDB_2019 0x142a8ff80: fPipboy3DItemPAScreenPosX. One definition, two functions: its dynamic initializer 0x142a8ff80 and its atexit
// destructor 0x142bd2ca0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.7f);
}   // namespace ns_init_fPipboy3DItemPAScreenPosX

// @f4 0x142a8fff0
namespace ns_init_fPipboy3DItemPAScreenPosY {
// src: PC_PDB_2019 0x142a8fff0: fPipboy3DItemPAScreenPosY. One definition, two functions: its dynamic initializer 0x142a8fff0 and its atexit
// destructor 0x142bd2ce0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.4f);
}   // namespace ns_init_fPipboy3DItemPAScreenPosY

// @f4 0x142a90060
namespace ns_init_fPipboy3DItemScale {
// src: PC_PDB_2019 0x142a90060: fPipboy3DItemScale. One definition, two functions: its dynamic initializer 0x142a90060 and its atexit
// destructor 0x142bd2d20.
SettingT<INISettingCollection> fPipboy3DItemScale("fPipboy3DItemScreenScale:Interface", 0.6f);
}   // namespace ns_init_fPipboy3DItemScale

// @f4 0x142a900d0
namespace ns_init_fPipboy3DItemScreenPosX {
// src: PC_PDB_2019 0x142a900d0: fPipboy3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a900d0 and its atexit
// destructor 0x142bd2d60.
SettingT<INISettingCollection> fPipboy3DItemScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.72f);
}   // namespace ns_init_fPipboy3DItemScreenPosX

// @f4 0x142a90140
namespace ns_init_fPipboy3DItemScreenPosY {
// src: PC_PDB_2019 0x142a90140: fPipboy3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a90140 and its atexit
// destructor 0x142bd2da0.
SettingT<INISettingCollection> fPipboy3DItemScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.35f);
}   // namespace ns_init_fPipboy3DItemScreenPosY

// @f4 0x142a901b0
namespace ns_init_fPipboyFlickerBrightness {
// src: PC_PDB_2019 0x142a901b0: fPipboyFlickerBrightness. One definition, two functions: its dynamic initializer 0x142a901b0 and its atexit
// destructor 0x142bd2de0.
SettingT<INISettingCollection> fPipboyFlickerBrightness("fPipboyFlickerBrightness:Pipboy", -0.1f);
}   // namespace ns_init_fPipboyFlickerBrightness

// @f4 0x142a90220
namespace ns_init_fPipboyFlickerDelayMax {
// src: PC_PDB_2019 0x142a90220: fPipboyFlickerDelayMax. One definition, two functions: its dynamic initializer 0x142a90220 and its atexit
// destructor 0x142bd2e20.
SettingT<INISettingCollection> fPipboyFlickerDelayMax("fPipboyFlickerDelayMax:Pipboy", 25.0f);
}   // namespace ns_init_fPipboyFlickerDelayMax

// @f4 0x142a90290
namespace ns_init_fPipboyFlickerDelayMin {
// src: PC_PDB_2019 0x142a90290: fPipboyFlickerDelayMin. One definition, two functions: its dynamic initializer 0x142a90290 and its atexit
// destructor 0x142bd2e60.
SettingT<INISettingCollection> fPipboyFlickerDelayMin("fPipboyFlickerDelayMin:Pipboy", 15.0f);
}   // namespace ns_init_fPipboyFlickerDelayMin

// @f4 0x142a90300
namespace ns_init_fPipboyFlickerDurationMax {
// src: PC_PDB_2019 0x142a90300: fPipboyFlickerDurationMax. One definition, two functions: its dynamic initializer 0x142a90300 and its atexit
// destructor 0x142bd2ea0.
SettingT<INISettingCollection> fPipboyFlickerDurationMax("fPipboyFlickerDurationMax:Pipboy", 0.6f);
}   // namespace ns_init_fPipboyFlickerDurationMax

// @f4 0x142a90370
namespace ns_init_fPipboyFlickerDurationMin {
// src: PC_PDB_2019 0x142a90370: fPipboyFlickerDurationMin. One definition, two functions: its dynamic initializer 0x142a90370 and its atexit
// destructor 0x142bd2ee0.
SettingT<INISettingCollection> fPipboyFlickerDurationMin("fPipboyFlickerDurationMin:Pipboy", 0.1f);
}   // namespace ns_init_fPipboyFlickerDurationMin

// @f4 0x142a90450
namespace ns_init_fPipboyLargeBurstFadeRate {
// src: PC_PDB_2019 0x142a90450: fPipboyLargeBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90450 and its atexit
// destructor 0x142bd2f60.
SettingT<INISettingCollection> fPipboyLargeBurstFadeRate("fPipboyLargeBurstFadeRate:Pipboy", 4.0f);
}   // namespace ns_init_fPipboyLargeBurstFadeRate

// @f4 0x142a904c0
namespace ns_init_fPipboyLargeBurstIntensity {
// src: PC_PDB_2019 0x142a904c0: fPipboyLargeBurstIntensity. One definition, two functions: its dynamic initializer 0x142a904c0 and its atexit
// destructor 0x142bd2fa0.
SettingT<INISettingCollection> fPipboyLargeBurstIntensity("fPipboyLargeBurstIntensity:Pipboy", 1.0f);
}   // namespace ns_init_fPipboyLargeBurstIntensity

// @f4 0x142a90530
namespace ns_init_fPipboyLoopFadeTimeSeconds {
// src: PC_PDB_2019 0x142a90530: fPipboyLoopFadeTimeSeconds. One definition, two functions: its dynamic initializer 0x142a90530 and its atexit
// destructor 0x142bd2fe0.
SettingT<INISettingCollection> fPipboyLoopFadeTimeSeconds("fPipboyLoopFadeTimeSeconds:Pipboy", 0.5f);
}   // namespace ns_init_fPipboyLoopFadeTimeSeconds

// @f4 0x142a905a0
namespace ns_init_fPipboyMouseAdjust {
// src: PC_PDB_2019 0x142a905a0: fPipboyMouseAdjust. One definition, two functions: its dynamic initializer 0x142a905a0 and its atexit
// destructor 0x142bd3020.
SettingT<INISettingCollection> fPipboyMouseAdjust("fPipboyMouseAdjust:Pipboy", 0.1f);
}   // namespace ns_init_fPipboyMouseAdjust

// @f4 0x142a90610
namespace ns_init_fPipboyMouseRotateSpeed {
// src: PC_PDB_2019 0x142a90610: fPipboyMouseRotateSpeed. One definition, two functions: its dynamic initializer 0x142a90610 and its atexit
// destructor 0x142bd3060.
SettingT<INISettingCollection> fPipboyMouseRotateSpeed("fPipboyMouseRotateSpeed:Pipboy", 0.000125f);
}   // namespace ns_init_fPipboyMouseRotateSpeed

// @f4 0x142a906f0
namespace ns_init_fPipboyPulseRate {
// src: PC_PDB_2019 0x142a906f0: fPipboyPulseRate. One definition, two functions: its dynamic initializer 0x142a906f0 and its atexit
// destructor 0x142bd30e0.
SettingT<INISettingCollection> fPipboyPulseRate("fPipboyPulseRate:Pipboy", 0.5f);
}   // namespace ns_init_fPipboyPulseRate

// @f4 0x142a90760
namespace ns_init_fPipboyRotateFollowSpeed {
// src: PC_PDB_2019 0x142a90760: fPipboyRotateFollowSpeed. One definition, two functions: its dynamic initializer 0x142a90760 and its atexit
// destructor 0x142bd3120.
SettingT<INISettingCollection> fPipboyRotateFollowSpeed("fPipboyRotateFollowSpeed:Pipboy", 1.1f);
}   // namespace ns_init_fPipboyRotateFollowSpeed

// @f4 0x142a907d0
namespace ns_init_fPipboyRotateSpeed {
// src: PC_PDB_2019 0x142a907d0: fPipboyRotateSpeed. One definition, two functions: its dynamic initializer 0x142a907d0 and its atexit
// destructor 0x142bd3160.
SettingT<INISettingCollection> fPipboyRotateSpeed("fPipboyRotateSpeed:Pipboy", 0.5f);
}   // namespace ns_init_fPipboyRotateSpeed

// @f4 0x142a90840
namespace ns_init_fPipboyScanlineFrequency {
// src: PC_PDB_2019 0x142a90840: fPipboyScanlineFrequency. One definition, two functions: its dynamic initializer 0x142a90840 and its atexit
// destructor 0x142bd31a0.
SettingT<INISettingCollection> fPipboyScanlineFrequency("fScanlineFrequency:Pipboy", 200.0f);
}   // namespace ns_init_fPipboyScanlineFrequency

// @f4 0x142a908b0
namespace ns_init_fPipboyScreenDiffuseIntensity {
// src: PC_PDB_2019 0x142a908b0: fPipboyScreenDiffuseIntensity. One definition, two functions: its dynamic initializer 0x142a908b0 and its atexit
// destructor 0x142bd31e0.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensity("fPipboyScreenDiffuseIntensity:Display", 0.15f);
}   // namespace ns_init_fPipboyScreenDiffuseIntensity

// @f4 0x142a90920
namespace ns_init_fPipboyScreenDiffuseIntensityPA {
// src: PC_PDB_2019 0x142a90920: fPipboyScreenDiffuseIntensityPA. One definition, two functions: its dynamic initializer 0x142a90920 and its atexit
// destructor 0x142bd3220.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensityPA("fPipboyScreenDiffuseIntensityPA:Display", 1.0f);
}   // namespace ns_init_fPipboyScreenDiffuseIntensityPA

// @f4 0x142a90990
namespace ns_init_fPipboyScreenEmitIntensity {
// src: PC_PDB_2019 0x142a90990: fPipboyScreenEmitIntensity. One definition, two functions: its dynamic initializer 0x142a90990 and its atexit
// destructor 0x142bd3260.
SettingT<INISettingCollection> fPipboyScreenEmitIntensity("fPipboyScreenEmitIntensity:Display", 1.25f);
}   // namespace ns_init_fPipboyScreenEmitIntensity

// @f4 0x142a90a00
namespace ns_init_fPipboyScreenEmitIntensityPA {
// src: PC_PDB_2019 0x142a90a00: fPipboyScreenEmitIntensityPA. One definition, two functions: its dynamic initializer 0x142a90a00 and its atexit
// destructor 0x142bd32a0.
SettingT<INISettingCollection> fPipboyScreenEmitIntensityPA("fPipboyScreenEmitIntensityPA:Display", 3.0f);
}   // namespace ns_init_fPipboyScreenEmitIntensityPA

// @f4 0x142a90a70
namespace ns_init_fPipboyShudderDuration {
// src: PC_PDB_2019 0x142a90a70: fPipboyShudderDuration. One definition, two functions: its dynamic initializer 0x142a90a70 and its atexit
// destructor 0x142bd32e0.
SettingT<INISettingCollection> fPipboyShudderDuration("fPipboyShudderDuration:Pipboy", 16.0f);
}   // namespace ns_init_fPipboyShudderDuration

// @f4 0x142a90ae0
namespace ns_init_fPipboyShudderIntensity {
// src: PC_PDB_2019 0x142a90ae0: fPipboyShudderIntensity. One definition, two functions: its dynamic initializer 0x142a90ae0 and its atexit
// destructor 0x142bd3320.
SettingT<INISettingCollection> fPipboyShudderIntensity("fPipboyShudderIntensity:Pipboy", 0.2f);
}   // namespace ns_init_fPipboyShudderIntensity

// @f4 0x142a90bc0
namespace ns_init_fPipboySmallBurstIntensity {
// src: PC_PDB_2019 0x142a90bc0: fPipboySmallBurstIntensity. One definition, two functions: its dynamic initializer 0x142a90bc0 and its atexit
// destructor 0x142bd33a0.
SettingT<INISettingCollection> fPipboySmallBurstIntensity("fPipboySmallBurstIntensity:Pipboy", 0.25f);
}   // namespace ns_init_fPipboySmallBurstIntensity

// @f4 0x142a90c30
namespace ns_init_fPipboyVerticalHoldCount {
// src: PC_PDB_2019 0x142a90c30: fPipboyVerticalHoldCount. One definition, two functions: its dynamic initializer 0x142a90c30 and its atexit
// destructor 0x142bd33e0.
SettingT<INISettingCollection> fPipboyVerticalHoldCount("fPipboyVerticalHoldCount:Pipboy", 3.0f);
}   // namespace ns_init_fPipboyVerticalHoldCount

// @f4 0x142a90ca0
namespace ns_init_fPipboyVerticalHoldRate {
// src: PC_PDB_2019 0x142a90ca0: fPipboyVerticalHoldRate. One definition, two functions: its dynamic initializer 0x142a90ca0 and its atexit
// destructor 0x142bd3420.
SettingT<INISettingCollection> fPipboyVerticalHoldRate("fPipboyVerticalHoldRate:Pipboy", 8.0f);
}   // namespace ns_init_fPipboyVerticalHoldRate

// @f4 0x142a90d10
namespace ns_init_fPipboyVerticalScanDelayMax {
// src: PC_PDB_2019 0x142a90d10: fPipboyVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x142a90d10 and its atexit
// destructor 0x142bd3460.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMax("fPipboyVerticalScanDelayMax:Pipboy", 10.0f);
}   // namespace ns_init_fPipboyVerticalScanDelayMax

// @f4 0x142a90d80
namespace ns_init_fPipboyVerticalScanDelayMin {
// src: PC_PDB_2019 0x142a90d80: fPipboyVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x142a90d80 and its atexit
// destructor 0x142bd34a0.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMin("fPipboyVerticalScanDelayMin:Pipboy", 3.0f);
}   // namespace ns_init_fPipboyVerticalScanDelayMin

// @f4 0x142a90df0
namespace ns_init_fPipboyVerticalScanRate {
// src: PC_PDB_2019 0x142a90df0: fPipboyVerticalScanRate. One definition, two functions: its dynamic initializer 0x142a90df0 and its atexit
// destructor 0x142bd34e0.
SettingT<INISettingCollection> fPipboyVerticalScanRate("fPipboyVerticalScanRate:Pipboy", 0.5f);
}   // namespace ns_init_fPipboyVerticalScanRate
