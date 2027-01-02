// Settings of the player, game/ai/PlayerCharacter.cpp in the original source (src: PDB 1.10.155; the values and keys are the game's).
// Each definition makes two functions: the one that registers the setting at the start of the game, whose address stands above it, and
// the one that removes it at the end.
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaa680  game/ai/PlayerCharacter.cpp:11573
SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist("fDialogueCameraCollisionCheckDist:Interface", 128.0f);

// @f4 0x142aaa6f0  game/ai/PlayerCharacter.cpp:507
SettingT<INISettingCollection> fDialogueCameraResumeTime("fDialogueCameraResumeTime:Dialogue", 1.0f);

// @f4 0x142aaa760  game/ai/PlayerCharacter.cpp:376
SettingT<INISettingCollection> fDialogueRotationPitchOffset("fDialogueRotationPitchOffset:Dialogue", 0.2f);

// @f4 0x142aaa7d0  game/ai/PlayerCharacter.cpp:377
SettingT<INISettingCollection> fDialogueRotationPitchOffsetFurniture("fDialogueRotationPitchOffsetFurniture:Dialogue", 0.2f);

// @f4 0x142aaa840  game/ai/PlayerCharacter.cpp:375
SettingT<INISettingCollection> fDialogueRotationSecs("fDialogueRotationSecs:Dialogue", 1.85f);

// @f4 0x142aaa8b0  game/ai/PlayerCharacter.cpp:15191
SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);

// @f4 0x142aaa920  game/ai/PlayerCharacter.cpp:661
namespace {
SettingT<GameSettingCollection> fFirstPersonLookAtVertOffset("fFirstPersonLookAtVertOffset", 0.0f);
}

// @f4 0x142aaa990  game/ai/PlayerCharacter.cpp:618
SettingT<INISettingCollection> fHorseClampAngle("fHorseClampAngle:Controls", 10.0f);

// @f4 0x142aaaa00  game/ai/PlayerCharacter.cpp:615
SettingT<INISettingCollection> fIronSightsFOVRotateMult("fIronSightsFOVRotateMult", 1.0f);

// @f4 0x142aaaa70  game/ai/PlayerCharacter.cpp:613
SettingT<INISettingCollection> fIronSightsPitchSpeedRatio("fIronSightsPitchSpeedRatio:Controls", 0.8f);

// @f4 0x142aaab50  game/ai/PlayerCharacter.cpp:11980
namespace {
SettingT<INISettingCollection> fLowHealthIModStrengthMax("fLowHealthIModStrengthMax:Display", 1.5f);
}

// @f4 0x142aaabc0  game/ai/PlayerCharacter.cpp:11979
namespace {
SettingT<INISettingCollection> fLowHealthIModStrengthMin("fLowHealthIModStrengthMin:Display", 0.8f);
}

// @f4 0x142aaac30  game/ai/PlayerCharacter.cpp:348
SettingT<INISettingCollection> fMapMarkerUpdateTime("fMapMarkerUpdateTime:GamePlay", 0.05f);

// @f4 0x142aaacc0  game/ai/PlayerCharacter.cpp:14891
SettingT<INISettingCollection> fMaxCommandTravelShiftMult("fMaxCommandTravelShiftMult:Pathing", 1.5f);

// @f4 0x142aaad50  game/ai/PlayerCharacter.cpp:502
namespace {
SettingT<INISettingCollection> fMaxDistanceToPathToFurnitureS("fMaxDistanceToPathToFurniture:Pathing", 500.0f);
}

// @f4 0x142aaadc0  game/ai/PlayerCharacter.cpp:15932
SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh("fPipboyEffectColorSaturationMesh:Pipboy", 0.65f);

// @f4 0x142aaaea0  game/ai/PlayerCharacter.cpp:623
SettingT<INISettingCollection> fPipboyLightShadowDepthBias("fPipboyLightShadowDepthBias", 8.0f);

// @f4 0x142aaaf10  game/ai/PlayerCharacter.cpp:612
SettingT<INISettingCollection> fPitchSpeedRatioSC("fPitchSpeedRatio:Controls", 0.5625f);

// @f4 0x142aaaf80  game/ai/PlayerCharacter.cpp:626
SettingT<INISettingCollection> fPlayerAutoReloadDelaySec("fPlayerAutoReloadDelaySec:Controls", 0.66f);

// @f4 0x142aaaff0  game/ai/PlayerCharacter.cpp:364
SettingT<INISettingCollection> fPlayerCharacterDrawSheatheTimeoutG("fPlayerCharacterDrawSheatheTimeout:Animation", 3.0f);

// @f4 0x142aab060  game/ai/PlayerCharacter.cpp:373
SettingT<INISettingCollection> fPlayerDisableSprintingLoadingCellDistance("fPlayerDisableSprintingLoadingCellDistance:GamePlay", 4096.0f);

// @f4 0x142aab0d0  game/ai/PlayerCharacter.cpp:494
namespace {
SettingT<INISettingCollection> fPlayerFirstAccelerationDampenTimeS("fPlayerFirstAccelerationDampenTime:Controls", 0.25f);
}

// @f4 0x142aab140  game/ai/PlayerCharacter.cpp:495
namespace {
SettingT<INISettingCollection> fPlayerFirstDecelerationDampenTimeS("fPlayerFirstDecelerationDampenTime:Controls", 0.05f);
}

// @f4 0x142aab1b0  game/ai/PlayerCharacter.cpp:496
namespace {
SettingT<INISettingCollection> fPlayerFirstPowerArmorAccelerationDampenTimeS("fPlayerFirstPowerArmorAccelerationDampenTime:Controls", 0.35f);
}

// @f4 0x142aab370  game/ai/PlayerCharacter.cpp:9562
namespace {
SettingT<INISettingCollection> fPlayerGrabThrowStrengthMult("fPlayerGrabThrowStrengthMult:Gameplay", 500.0f);
}

// @f4 0x142aab4c0  game/ai/PlayerCharacter.cpp:491
namespace {
SettingT<INISettingCollection> fPlayerThirdDecelerationDampenTimeS("fPlayerThirdDecelerationDampenTime:Controls", 0.05f);
}

// @f4 0x142aab530  game/ai/PlayerCharacter.cpp:492
namespace {
SettingT<INISettingCollection> fPlayerThirdPowerArmorAccelerationDampenTimeS("fPlayerThirdPowerArmorAccelerationDampenTime:Controls", 0.35f);
}

// @f4 0x142aab5a0  game/ai/PlayerCharacter.cpp:493
namespace {
SettingT<INISettingCollection> fPlayerThirdPowerArmorDecelerationDampenTimeS("fPlayerThirdPowerArmorDecelerationDampenTime:Controls", 0.1f);
}

// @f4 0x142aab610  game/ai/PlayerCharacter.cpp:367
SettingT<GameSettingCollection> fPlayerVelocityCacheTime("fPlayerVelocityCacheTime", 0.05f);

// @f4 0x142aab680  game/ai/PlayerCharacter.cpp:366
SettingT<GameSettingCollection> fPlayerVelocitySampleInterval("fPlayerVelocitySampleInterval", 0.05f);

// @f4 0x142aab760  game/ai/PlayerCharacter.cpp:621
SettingT<INISettingCollection> fSecondsToBlendOut1stPersonRotationOffset("fSecondsToBlendOut1stPersonRotationOffset", 0.6f);

// @f4 0x142aab810  game/ai/PlayerCharacter.cpp:504
SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G("fSprintStopDirectionThresholdDegrees:Controls", 33.0f);

// @f4 0x142aab880  game/ai/PlayerCharacter.cpp:505
SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G("fSprintStopSpeedPercentageThreshold:Controls", 0.5f);

// @f4 0x142aab8f0  game/ai/PlayerCharacter.cpp:351
SettingT<INISettingCollection> fTeleportPreloadDistance("fTeleportPreloadDistance:General", 4096.0f);

// @f4 0x142aab960  game/ai/PlayerCharacter.cpp:383
SettingT<INISettingCollection> fTooCloseToBorderDistance("fTooCloseToBorderDistance:General", 1024.0f);
