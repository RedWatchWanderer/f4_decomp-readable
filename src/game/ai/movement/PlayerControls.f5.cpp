// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab0310
namespace ns_init_FirstToThirdPersonAngularScalarSC {
// src: PC_PDB_2019 0x142ab0310: FirstToThirdPersonAngularScalarSC. One definition, two functions: its dynamic initializer 0x142ab0310 and its atexit
// destructor 0x142be58e0.
SettingT<INISettingCollection> FirstToThirdPersonAngularScalarSC("fFirstToThirdPersonAngularScalar:Controls", 4.0f);
}   // namespace ns_init_FirstToThirdPersonAngularScalarSC

// @f4 0x142ab03a0
namespace ns_init_MaxAngleToConsiderFullInputSC {
// src: PC_PDB_2019 0x142ab03a0: MaxAngleToConsiderFullInputSC. One definition, two functions: its dynamic initializer 0x142ab03a0 and its atexit
// destructor 0x142be5930.
SettingT<INISettingCollection> MaxAngleToConsiderFullInputSC("fMaxAngleToConsiderFullInput:Controls", 60.0f);
}   // namespace ns_init_MaxAngleToConsiderFullInputSC

// @f4 0x142ab0590
namespace ns_init_fAlternateFurnitureExitDelayS {
// src: PC_PDB_2019 0x142ab0590: fAlternateFurnitureExitDelayS. One definition, two functions: its dynamic initializer 0x142ab0590 and its atexit
// destructor 0x142be5bd0.
SettingT<INISettingCollection> fAlternateFurnitureExitDelayS("fAlternateFurnitureExitDelay:Controls", 0.4f);
}   // namespace ns_init_fAlternateFurnitureExitDelayS

// @f4 0x142ab0690
namespace ns_init_fDualCastChordTime {
// src: PC_PDB_2019 0x142ab0690: fDualCastChordTime. One definition, two functions: its dynamic initializer 0x142ab0690 and its atexit
// destructor 0x142be5c50.
SettingT<INISettingCollection> fDualCastChordTime("fDualCastChordTime:Controls", 0.05f);
}   // namespace ns_init_fDualCastChordTime

// @f4 0x142ab0700
namespace ns_init_fEnterWorkshopDelay {
// src: PC_PDB_2019 0x142ab0700: fEnterWorkshopDelay. One definition, two functions: its dynamic initializer 0x142ab0700 and its atexit
// destructor 0x142be5c90.
SettingT<INISettingCollection> fEnterWorkshopDelay("fEnterWorkshopDelay:Controls", 1.5f);
}   // namespace ns_init_fEnterWorkshopDelay

// @f4 0x142ab0770
namespace ns_init_fGamepadHeadingSensitivityDefault {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fGamepadHeadingSensitivityDefault();
extern "C" uint8_t fGamepadHeadingSensitivityDefault_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fGamepadHeadingSensitivityDefault_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fGamepadHeadingSensitivityDefault);
}
}   // namespace ns_init_fGamepadHeadingSensitivityDefault

// @f4 0x142ab0860
namespace ns_init_fGamepadLookAccelPitchMult {
// src: PC_PDB_2019 0x142ab0860: fGamepadLookAccelPitchMult. One definition, two functions: its dynamic initializer 0x142ab0860 and its atexit
// destructor 0x142be5d50.
SettingT<INISettingCollection> fGamepadLookAccelPitchMult("fGamepadLookAccelPitchMult:Controls", 3.0f);
}   // namespace ns_init_fGamepadLookAccelPitchMult

// @f4 0x142ab08d0
namespace ns_init_fGamepadLookAccelSec {
// src: PC_PDB_2019 0x142ab08d0: fGamepadLookAccelSec. One definition, two functions: its dynamic initializer 0x142ab08d0 and its atexit
// destructor 0x142be5d90.
SettingT<INISettingCollection> fGamepadLookAccelSec("fGamepadLookAccelSec:Controls", 1.1f);
}   // namespace ns_init_fGamepadLookAccelSec

// @f4 0x142ab0940
namespace ns_init_fGamepadLookAccelYawMult {
// src: PC_PDB_2019 0x142ab0940: fGamepadLookAccelYawMult. One definition, two functions: its dynamic initializer 0x142ab0940 and its atexit
// destructor 0x142be5dd0.
SettingT<INISettingCollection> fGamepadLookAccelYawMult("fGamepadLookAccelYawMult:Controls", 3.0f);
}   // namespace ns_init_fGamepadLookAccelYawMult

// @f4 0x142ab09b0
namespace ns_init_fGamepadLookMaxRotationSpring {
// src: PC_PDB_2019 0x142ab09b0: fGamepadLookMaxRotationSpring. One definition, two functions: its dynamic initializer 0x142ab09b0 and its atexit
// destructor 0x142be5e10.
SettingT<INISettingCollection> fGamepadLookMaxRotationSpring("fGamepadLookMaxRotationSpring:Controls", 20.0f);
}   // namespace ns_init_fGamepadLookMaxRotationSpring

// @f4 0x142ab0a20
namespace ns_init_fGamepadLookMultExponent {
// src: PC_PDB_2019 0x142ab0a20: fGamepadLookMultExponent. One definition, two functions: its dynamic initializer 0x142ab0a20 and its atexit
// destructor 0x142be5e50.
SettingT<INISettingCollection> fGamepadLookMultExponent("fGamepadLookMultExponent:Controls", 0.0f);
}   // namespace ns_init_fGamepadLookMultExponent

// @f4 0x142ab0a90
namespace ns_init_fHorseHeadingMovementMult_G {
// src: PC_PDB_2019 0x142ab0a90: fHorseHeadingMovementMult_G. One definition, two functions: its dynamic initializer 0x142ab0a90 and its atexit
// destructor 0x142be5e90.
SettingT<INISettingCollection> fHorseHeadingMovementMult_G("fHorseHeadingMovementMult:Controls", 0.75f);
}   // namespace ns_init_fHorseHeadingMovementMult_G

// @f4 0x142ab0b00
namespace ns_init_fInitialPowerAttackDelay_G {
// src: PC_PDB_2019 0x142ab0b00: fInitialPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b00 and its atexit
// destructor 0x142be5ed0.
SettingT<INISettingCollection> fInitialPowerAttackDelay_G("fInitialPowerAttackDelay:Controls", 0.3f);
}   // namespace ns_init_fInitialPowerAttackDelay_G

// @f4 0x142ab0b70
namespace ns_init_fInitialPowerBashDelay_G {
// src: PC_PDB_2019 0x142ab0b70: fInitialPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b70 and its atexit
// destructor 0x142be5f10.
SettingT<INISettingCollection> fInitialPowerBashDelay_G("fInitialPowerBashDelay:Controls", 0.3f);
}   // namespace ns_init_fInitialPowerBashDelay_G

// @f4 0x142ab0be0
namespace ns_init_fLookCurveSensitivityThreshold_G {
// src: PC_PDB_2019 0x142ab0be0: fLookCurveSensitivityThreshold_G. One definition, two functions: its dynamic initializer 0x142ab0be0 and its atexit
// destructor 0x142be5f50.
SettingT<INISettingCollection> fLookCurveSensitivityThreshold_G("fLookCurveSensitivityThreshold:Controls", 0.1f);
}   // namespace ns_init_fLookCurveSensitivityThreshold_G

// @f4 0x142ab0c50
namespace ns_init_fLookGraphCoefficient1 {
// src: PC_PDB_2019 0x142ab0c50: fLookGraphCoefficient1. One definition, two functions: its dynamic initializer 0x142ab0c50 and its atexit
// destructor 0x142be5f90.
SettingT<INISettingCollection> fLookGraphCoefficient1("fLookGraphCoefficient1:Controls", 0.115141f);
}   // namespace ns_init_fLookGraphCoefficient1

// @f4 0x142ab0cc0
namespace ns_init_fLookGraphCoefficient2 {
// src: PC_PDB_2019 0x142ab0cc0: fLookGraphCoefficient2. One definition, two functions: its dynamic initializer 0x142ab0cc0 and its atexit
// destructor 0x142be5fd0.
SettingT<INISettingCollection> fLookGraphCoefficient2("fLookGraphCoefficient2:Controls", -0.382666f);
}   // namespace ns_init_fLookGraphCoefficient2

// @f4 0x142ab0d30
namespace ns_init_fLookGraphCoefficient3 {
// src: PC_PDB_2019 0x142ab0d30: fLookGraphCoefficient3. One definition, two functions: its dynamic initializer 0x142ab0d30 and its atexit
// destructor 0x142be6010.
SettingT<INISettingCollection> fLookGraphCoefficient3("fLookGraphCoefficient3:Controls", 2.02865f);
}   // namespace ns_init_fLookGraphCoefficient3

// @f4 0x142ab0da0
namespace ns_init_fLookGraphCoefficient4 {
// src: PC_PDB_2019 0x142ab0da0: fLookGraphCoefficient4. One definition, two functions: its dynamic initializer 0x142ab0da0 and its atexit
// destructor 0x142be6050.
SettingT<INISettingCollection> fLookGraphCoefficient4("fLookGraphCoefficient4:Controls", -0.754499f);
}   // namespace ns_init_fLookGraphCoefficient4

// @f4 0x142ab0e10
namespace ns_init_fLookSnapToAxisStrength_G {
// src: PC_PDB_2019 0x142ab0e10: fLookSnapToAxisStrength_G. One definition, two functions: its dynamic initializer 0x142ab0e10 and its atexit
// destructor 0x142be6090.
SettingT<INISettingCollection> fLookSnapToAxisStrength_G("fLookSnapToAxisStrength:Controls", 0.15f);
}   // namespace ns_init_fLookSnapToAxisStrength_G

// @f4 0x142ab0ec0
namespace ns_init_fMouseHeadingNormalizeMax {
// src: PC_PDB_2019 0x142ab0ec0: fMouseHeadingNormalizeMax. One definition, two functions: its dynamic initializer 0x142ab0ec0 and its atexit
// destructor 0x142be60d0.
SettingT<INISettingCollection> fMouseHeadingNormalizeMax("fMouseHeadingNormalizeMax:Controls", 20.0f);
}   // namespace ns_init_fMouseHeadingNormalizeMax

// @f4 0x142ab0f30
namespace ns_init_fMouseHeadingSensitivityDefault {
// src: PC_PDB_2019 0x142ab0f30: fMouseHeadingSensitivityDefault. One definition, two functions: its dynamic initializer 0x142ab0f30 and its atexit
// destructor 0x142be6110.
SettingT<INISettingCollection> fMouseHeadingSensitivityDefault("fMouseHeadingSensitivityDefault:Controls", 0.03f);
}   // namespace ns_init_fMouseHeadingSensitivityDefault

// @f4 0x142ab0fa0
namespace ns_init_fMouseHeadingSensitivity_G {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMouseHeadingSensitivity_G();
extern "C" uint8_t fMouseHeadingSensitivity_G[];
extern "C" void** SettingT_INIPrefSettingCollection_pCollection;

// Initializes and registers the static INIPrefSetting entry.
// src: reasoned name
void RegisterINIPrefSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INIPrefSettingCollection_pCollection[0])[1])(SettingT_INIPrefSettingCollection_pCollection, &fMouseHeadingSensitivity_G);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fMouseHeadingSensitivity_G);
}
}   // namespace ns_init_fMouseHeadingSensitivity_G

// @f4 0x142ab1010
namespace ns_init_fMouseHeadingXScale {
// src: PC_PDB_2019 0x142ab1010: fMouseHeadingXScale. One definition, two functions: its dynamic initializer 0x142ab1010 and its atexit
// destructor 0x142be6190.
SettingT<INISettingCollection> fMouseHeadingXScale("fMouseHeadingXScale:Controls", 0.021f);
}   // namespace ns_init_fMouseHeadingXScale

// @f4 0x142ab1080
namespace ns_init_fMouseHeadingYScale {
// src: PC_PDB_2019 0x142ab1080: fMouseHeadingYScale. One definition, two functions: its dynamic initializer 0x142ab1080 and its atexit
// destructor 0x142be61d0.
SettingT<INISettingCollection> fMouseHeadingYScale("fMouseHeadingYScale:Controls", 0.021f);
}   // namespace ns_init_fMouseHeadingYScale

// @f4 0x142ab10f0
namespace ns_init_fMovementAxisDeadzone_G {
// src: PC_PDB_2019 0x142ab10f0: fMovementAxisDeadzone_G. One definition, two functions: its dynamic initializer 0x142ab10f0 and its atexit
// destructor 0x142be6210.
SettingT<INISettingCollection> fMovementAxisDeadzone_G("fMovementAxisDeadzone:Controls", 0.0f);
}   // namespace ns_init_fMovementAxisDeadzone_G

// @f4 0x142ab1160
namespace ns_init_fPowerArmorExitDelay {
// src: PC_PDB_2019 0x142ab1160: fPowerArmorExitDelay. One definition, two functions: its dynamic initializer 0x142ab1160 and its atexit
// destructor 0x142be6250.
SettingT<INISettingCollection> fPowerArmorExitDelay("fPowerArmorExitDelay:Controls", 0.4f);
}   // namespace ns_init_fPowerArmorExitDelay

// @f4 0x142ab11d0
namespace ns_init_fReloadReadyDelay {
// src: PC_PDB_2019 0x142ab11d0: fReloadReadyDelay. One definition, two functions: its dynamic initializer 0x142ab11d0 and its atexit
// destructor 0x142be6290.
SettingT<INISettingCollection> fReloadReadyDelay("fReloadReadyDelay:Controls", 0.4f);
}   // namespace ns_init_fReloadReadyDelay

// @f4 0x142ab1240
namespace ns_init_fReverseDirThreshold_G {
// src: PC_PDB_2019 0x142ab1240: fReverseDirThreshold_G. One definition, two functions: its dynamic initializer 0x142ab1240 and its atexit
// destructor 0x142be62d0.
SettingT<INISettingCollection> fReverseDirThreshold_G("fReverseDirThreshold:Controls", 0.3f);
}   // namespace ns_init_fReverseDirThreshold_G

// @f4 0x142ab12f0
namespace ns_init_fSubsequentPowerAttackDelay_G {
// src: PC_PDB_2019 0x142ab12f0: fSubsequentPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab12f0 and its atexit
// destructor 0x142be6310.
SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G("fSubsequentPowerAttackDelay:Controls", 2.0f);
}   // namespace ns_init_fSubsequentPowerAttackDelay_G

// @f4 0x142ab1360
namespace ns_init_fSubsequentPowerBashDelay_G {
// src: PC_PDB_2019 0x142ab1360: fSubsequentPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab1360 and its atexit
// destructor 0x142be6350.
SettingT<INISettingCollection> fSubsequentPowerBashDelay_G("fSubsequentPowerBashDelay:Controls", 2.0f);
}   // namespace ns_init_fSubsequentPowerBashDelay_G

// @f4 0x142ab13d0
namespace ns_init_fThrowDelay_G {
// src: PC_PDB_2019 0x142ab13d0: fThrowDelay_G. One definition, two functions: its dynamic initializer 0x142ab13d0 and its atexit
// destructor 0x142be6390.
SettingT<INISettingCollection> fThrowDelay_G("fThrowDelay:Controls", 0.3f);
}   // namespace ns_init_fThrowDelay_G

// @f4 0x142ab1440
namespace ns_init_fTogglePOVDelay {
// src: PC_PDB_2019 0x142ab1440: fTogglePOVDelay. One definition, two functions: its dynamic initializer 0x142ab1440 and its atexit
// destructor 0x142be63d0.
SettingT<INISettingCollection> fTogglePOVDelay("fTogglePOVDelay:Controls", 0.0f);
}   // namespace ns_init_fTogglePOVDelay

// @f4 0x142ab14b0
namespace ns_init_fTriggerLatchEngagePercent {
// src: PC_PDB_2019 0x142ab14b0: fTriggerLatchEngagePercent. One definition, two functions: its dynamic initializer 0x142ab14b0 and its atexit
// destructor 0x142be6410.
SettingT<INISettingCollection> fTriggerLatchEngagePercent("fTriggerLatchEngagePercent:Controls", 0.33f);
}   // namespace ns_init_fTriggerLatchEngagePercent

// @f4 0x142ab1520
namespace ns_init_fTriggerLatchReleasePercent {
// src: PC_PDB_2019 0x142ab1520: fTriggerLatchReleasePercent. One definition, two functions: its dynamic initializer 0x142ab1520 and its atexit
// destructor 0x142be6450.
SettingT<INISettingCollection> fTriggerLatchReleasePercent("fTriggerLatchReleasePercent:Controls", 0.15f);
}   // namespace ns_init_fTriggerLatchReleasePercent

// @f4 0x142ab1590
namespace ns_init_fZKeyDelay {
// src: PC_PDB_2019 0x142ab1590: fZKeyDelay. One definition, two functions: its dynamic initializer 0x142ab1590 and its atexit
// destructor 0x142be6490.
SettingT<INISettingCollection> fZKeyDelay("fZKeyDelay:Controls", 0.2f);
}   // namespace ns_init_fZKeyDelay
