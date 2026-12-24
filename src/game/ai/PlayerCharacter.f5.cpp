// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaa680
namespace ns_init_fDialogueCameraCollisionCheckDist {
// src: PC_PDB_2019 0x142aaa680: fDialogueCameraCollisionCheckDist. One definition, two functions: its dynamic initializer 0x142aaa680 and its atexit
// destructor 0x142be2ce0.
SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist("fDialogueCameraCollisionCheckDist:Interface", 128.0f);
}   // namespace ns_init_fDialogueCameraCollisionCheckDist

// @f4 0x142aaa6f0
namespace ns_init_fDialogueCameraResumeTime {
// src: PC_PDB_2019 0x142aaa6f0: fDialogueCameraResumeTime. One definition, two functions: its dynamic initializer 0x142aaa6f0 and its atexit
// destructor 0x142be2d20.
SettingT<INISettingCollection> fDialogueCameraResumeTime("fDialogueCameraResumeTime:Dialogue", 1.0f);
}   // namespace ns_init_fDialogueCameraResumeTime

// @f4 0x142aaa760
namespace ns_init_fDialogueRotationPitchOffset {
// src: PC_PDB_2019 0x142aaa760: fDialogueRotationPitchOffset. One definition, two functions: its dynamic initializer 0x142aaa760 and its atexit
// destructor 0x142be2d60.
SettingT<INISettingCollection> fDialogueRotationPitchOffset("fDialogueRotationPitchOffset:Dialogue", 0.2f);
}   // namespace ns_init_fDialogueRotationPitchOffset

// @f4 0x142aaa7d0
namespace ns_init_fDialogueRotationPitchOffsetFurniture {
// src: PC_PDB_2019 0x142aaa7d0: fDialogueRotationPitchOffsetFurniture. One definition, two functions: its dynamic initializer 0x142aaa7d0 and its atexit
// destructor 0x142be2da0.
SettingT<INISettingCollection> fDialogueRotationPitchOffsetFurniture("fDialogueRotationPitchOffsetFurniture:Dialogue", 0.2f);
}   // namespace ns_init_fDialogueRotationPitchOffsetFurniture

// @f4 0x142aaa840
namespace ns_init_fDialogueRotationSecs {
// src: PC_PDB_2019 0x142aaa840: fDialogueRotationSecs. One definition, two functions: its dynamic initializer 0x142aaa840 and its atexit
// destructor 0x142be2de0.
SettingT<INISettingCollection> fDialogueRotationSecs("fDialogueRotationSecs:Dialogue", 1.85f);
}   // namespace ns_init_fDialogueRotationSecs

// @f4 0x142aaa8b0
namespace ns_init_fEncumberedReminderTimer {
// src: PC_PDB_2019 0x142aaa8b0: fEncumberedReminderTimer. One definition, two functions: its dynamic initializer 0x142aaa8b0 and its atexit
// destructor 0x142be2e20.
SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);
}   // namespace ns_init_fEncumberedReminderTimer

// @f4 0x142aaa920
namespace ns_init_fFirstPersonLookAtVertOffset {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;
extern uint8_t fFirstPersonLookAtVertOffset_2;

void SettingT_GameSettingCollection_InitCollection();
void DestroyGameSetting_fFirstPersonLookAtVertOffset();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fFirstPersonLookAtVertOffset()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_GameSettingCollection_InitCollection();
	SettingT_GameSettingCollection_pCollection->Register(&fFirstPersonLookAtVertOffset_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyGameSetting_fFirstPersonLookAtVertOffset);
}
}   // namespace ns_init_fFirstPersonLookAtVertOffset

// @f4 0x142aaa990
namespace ns_init_fHorseClampAngle {
// src: PC_PDB_2019 0x142aaa990: fHorseClampAngle. One definition, two functions: its dynamic initializer 0x142aaa990 and its atexit
// destructor 0x142be2ea0.
SettingT<INISettingCollection> fHorseClampAngle("fHorseClampAngle:Controls", 10.0f);
}   // namespace ns_init_fHorseClampAngle

// @f4 0x142aaaa00
namespace ns_init_fIronSightsFOVRotateMult {
// src: PC_PDB_2019 0x142aaaa00: fIronSightsFOVRotateMult. One definition, two functions: its dynamic initializer 0x142aaaa00 and its atexit
// destructor 0x142be2ee0.
SettingT<INISettingCollection> fIronSightsFOVRotateMult("fIronSightsFOVRotateMult", 1.0f);
}   // namespace ns_init_fIronSightsFOVRotateMult

// @f4 0x142aaaa70
namespace ns_init_fIronSightsPitchSpeedRatio {
// src: PC_PDB_2019 0x142aaaa70: fIronSightsPitchSpeedRatio. One definition, two functions: its dynamic initializer 0x142aaaa70 and its atexit
// destructor 0x142be2f20.
SettingT<INISettingCollection> fIronSightsPitchSpeedRatio("fIronSightsPitchSpeedRatio:Controls", 0.8f);
}   // namespace ns_init_fIronSightsPitchSpeedRatio

// @f4 0x142aaab50
namespace ns_init_fLowHealthIModStrengthMax {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fLowHealthIModStrengthMax();
extern "C" uint8_t fLowHealthIModStrengthMax_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fLowHealthIModStrengthMax_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fLowHealthIModStrengthMax);
}
}   // namespace ns_init_fLowHealthIModStrengthMax

// @f4 0x142aaabc0
namespace ns_init_fLowHealthIModStrengthMin {
// dynamic initializer for 'fLowHealthIModStrengthMin'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // INISettingCollection instance
extern unsigned char fLowHealthIModStrengthMin_2[];                 // fLowHealthIModStrengthMin setting
extern "C" __declspec(thread) int etMemContextS_2;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the INI settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_fLowHealthIModStrengthMin();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_fLowHealthIModStrengthMin()
{
    int savedGuard = etMemContextS_2;
    etMemContextS_2 = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, fLowHealthIModStrengthMin_2);

    etMemContextS_2 = savedGuard;

    return atexit_atonexit((__int64)atexit_fLowHealthIModStrengthMin);
}
}   // namespace ns_init_fLowHealthIModStrengthMin

// @f4 0x142aaac30
namespace ns_init_fMapMarkerUpdateTime {
// src: PC_PDB_2019 0x142aaac30: fMapMarkerUpdateTime. One definition, two functions: its dynamic initializer 0x142aaac30 and its atexit
// destructor 0x142be3020.
SettingT<INISettingCollection> fMapMarkerUpdateTime("fMapMarkerUpdateTime:GamePlay", 0.05f);
}   // namespace ns_init_fMapMarkerUpdateTime

// @f4 0x142aaacc0
namespace ns_init_fMaxCommandTravelShiftMult {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fMaxCommandTravelShiftMult_2;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fMaxCommandTravelShiftMult_Pathing();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxCommandTravelShiftMult()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fMaxCommandTravelShiftMult_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fMaxCommandTravelShiftMult_Pathing);
}
}   // namespace ns_init_fMaxCommandTravelShiftMult

// @f4 0x142aaad50
namespace ns_init_fMaxDistanceToPathToFurnitureS {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMaxDistanceToPathToFurnitureS();
extern "C" uint8_t fMaxDistanceToPathToFurnitureS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMaxDistanceToPathToFurnitureS);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fMaxDistanceToPathToFurnitureS);
}
}   // namespace ns_init_fMaxDistanceToPathToFurnitureS

// @f4 0x142aaadc0
namespace ns_init_fPipboyEffectColorSaturationMesh {
// src: PC_PDB_2019 0x142aaadc0: fPipboyEffectColorSaturationMesh. One definition, two functions: its dynamic initializer 0x142aaadc0 and its atexit
// destructor 0x142be30e0.
SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh("fPipboyEffectColorSaturationMesh:Pipboy", 0.65f);
}   // namespace ns_init_fPipboyEffectColorSaturationMesh

// @f4 0x142aaaea0
namespace ns_init_fPipboyLightShadowDepthBias {
// src: PC_PDB_2019 0x142aaaea0: fPipboyLightShadowDepthBias. One definition, two functions: its dynamic initializer 0x142aaaea0 and its atexit
// destructor 0x142be3160.
SettingT<INISettingCollection> fPipboyLightShadowDepthBias("fPipboyLightShadowDepthBias", 8.0f);
}   // namespace ns_init_fPipboyLightShadowDepthBias

// @f4 0x142aaaf10
namespace ns_init_fPitchSpeedRatioSC {
// src: PC_PDB_2019 0x142aaaf10: fPitchSpeedRatioSC. One definition, two functions: its dynamic initializer 0x142aaaf10 and its atexit
// destructor 0x142be31a0.
SettingT<INISettingCollection> fPitchSpeedRatioSC("fPitchSpeedRatio:Controls", 0.5625f);
}   // namespace ns_init_fPitchSpeedRatioSC

// @f4 0x142aaaf80
namespace ns_init_fPlayerAutoReloadDelaySec {
// src: PC_PDB_2019 0x142aaaf80: fPlayerAutoReloadDelaySec. One definition, two functions: its dynamic initializer 0x142aaaf80 and its atexit
// destructor 0x142be31e0.
SettingT<INISettingCollection> fPlayerAutoReloadDelaySec("fPlayerAutoReloadDelaySec:Controls", 0.66f);
}   // namespace ns_init_fPlayerAutoReloadDelaySec

// @f4 0x142aaaff0
namespace ns_init_fPlayerCharacterDrawSheatheTimeoutG {
// src: PC_PDB_2019 0x142aaaff0: fPlayerCharacterDrawSheatheTimeoutG. One definition, two functions: its dynamic initializer 0x142aaaff0 and its atexit
// destructor 0x142be3220.
SettingT<INISettingCollection> fPlayerCharacterDrawSheatheTimeoutG("fPlayerCharacterDrawSheatheTimeout:Animation", 3.0f);
}   // namespace ns_init_fPlayerCharacterDrawSheatheTimeoutG

// @f4 0x142aab060
namespace ns_init_fPlayerDisableSprintingLoadingCellDistance {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPlayerDisableSprintingLoadingCellDistance();
extern "C" uint8_t fPlayerDisableSprintingLoadingCellDistance_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fPlayerDisableSprintingLoadingCellDistance_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPlayerDisableSprintingLoadingCellDistance);
}
}   // namespace ns_init_fPlayerDisableSprintingLoadingCellDistance

// @f4 0x142aab0d0
namespace ns_init_fPlayerFirstAccelerationDampenTimeS {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPlayerFirstAccelerationDampenTimeS();
extern "C" uint8_t fPlayerFirstAccelerationDampenTimeS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fPlayerFirstAccelerationDampenTimeS);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPlayerFirstAccelerationDampenTimeS);
}
}   // namespace ns_init_fPlayerFirstAccelerationDampenTimeS

// @f4 0x142aab140
namespace ns_init_fPlayerFirstDecelerationDampenTimeS {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPlayerFirstDecelerationDampenTimeS();
extern "C" uint8_t fPlayerFirstDecelerationDampenTimeS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fPlayerFirstDecelerationDampenTimeS);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPlayerFirstDecelerationDampenTimeS);
}
}   // namespace ns_init_fPlayerFirstDecelerationDampenTimeS

// @f4 0x142aab1b0
namespace ns_init_fPlayerFirstPowerArmorAccelerationDampenTimeS {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPlayerFirstPowerArmorAccelerationDampenTimeS();
extern "C" uint8_t fPlayerFirstPowerArmorAccelerationDampenTimeS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fPlayerFirstPowerArmorAccelerationDampenTimeS);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPlayerFirstPowerArmorAccelerationDampenTimeS);
}
}   // namespace ns_init_fPlayerFirstPowerArmorAccelerationDampenTimeS

// @f4 0x142aab370
namespace ns_init_fPlayerGrabThrowStrengthMult {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fPlayerGrabThrowStrengthMult_2;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPlayerGrabThrowStrengthMult()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fPlayerGrabThrowStrengthMult_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay);
}
}   // namespace ns_init_fPlayerGrabThrowStrengthMult

// @f4 0x142aab4c0
namespace ns_init_fPlayerThirdDecelerationDampenTimeS {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPlayerThirdDecelerationDampenTimeS();
extern "C" uint8_t fPlayerThirdDecelerationDampenTimeS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fPlayerThirdDecelerationDampenTimeS);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPlayerThirdDecelerationDampenTimeS);
}
}   // namespace ns_init_fPlayerThirdDecelerationDampenTimeS

// @f4 0x142aab530
namespace ns_init_fPlayerThirdPowerArmorAccelerationDampenTimeS {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fPlayerThirdPowerArmorAccelerationDampenTimeS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPlayerThirdPowerArmorAccelerationDampenTimeS()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fPlayerThirdPowerArmorAccelerationDampenTimeS);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls);
}
}   // namespace ns_init_fPlayerThirdPowerArmorAccelerationDampenTimeS

// @f4 0x142aab5a0
namespace ns_init_fPlayerThirdPowerArmorDecelerationDampenTimeS {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fPlayerThirdPowerArmorDecelerationDampenTimeS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPlayerThirdPowerArmorDecelerationDampenTimeS()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fPlayerThirdPowerArmorDecelerationDampenTimeS);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls);
}
}   // namespace ns_init_fPlayerThirdPowerArmorDecelerationDampenTimeS

// @f4 0x142aab610
namespace ns_init_fPlayerVelocityCacheTime {
// src: PC_PDB_2019 0x142aab610: fPlayerVelocityCacheTime. One definition, two functions: its dynamic initializer 0x142aab610 and its atexit
// destructor 0x142be35a0.
SettingT<GameSettingCollection> fPlayerVelocityCacheTime("fPlayerVelocityCacheTime", 0.05f);
}   // namespace ns_init_fPlayerVelocityCacheTime

// @f4 0x142aab680
namespace ns_init_fPlayerVelocitySampleInterval {
// src: PC_PDB_2019 0x142aab680: fPlayerVelocitySampleInterval. One definition, two functions: its dynamic initializer 0x142aab680 and its atexit
// destructor 0x142be35e0.
SettingT<GameSettingCollection> fPlayerVelocitySampleInterval("fPlayerVelocitySampleInterval", 0.05f);
}   // namespace ns_init_fPlayerVelocitySampleInterval

// @f4 0x142aab760
namespace ns_init_fSecondsToBlendOut1stPersonRotationOffset {
// src: PC_PDB_2019 0x142aab760: fSecondsToBlendOut1stPersonRotationOffset. One definition, two functions: its dynamic initializer 0x142aab760 and its atexit
// destructor 0x142be3660.
SettingT<INISettingCollection> fSecondsToBlendOut1stPersonRotationOffset("fSecondsToBlendOut1stPersonRotationOffset", 0.6f);
}   // namespace ns_init_fSecondsToBlendOut1stPersonRotationOffset

// @f4 0x142aab810
namespace ns_init_fSprintStopDirectionThresholdDegrees_G {
// src: PC_PDB_2019 0x142aab810: fSprintStopDirectionThresholdDegrees_G. One definition, two functions: its dynamic initializer 0x142aab810 and its atexit
// destructor 0x142be36a0.
SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G("fSprintStopDirectionThresholdDegrees:Controls", 33.0f);
}   // namespace ns_init_fSprintStopDirectionThresholdDegrees_G

// @f4 0x142aab880
namespace ns_init_fSprintStopSpeedPercentageThreshold_G {
// src: PC_PDB_2019 0x142aab880: fSprintStopSpeedPercentageThreshold_G. One definition, two functions: its dynamic initializer 0x142aab880 and its atexit
// destructor 0x142be36e0.
SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G("fSprintStopSpeedPercentageThreshold:Controls", 0.5f);
}   // namespace ns_init_fSprintStopSpeedPercentageThreshold_G

// @f4 0x142aab8f0
namespace ns_init_fTeleportPreloadDistance {
// src: PC_PDB_2019 0x142aab8f0: fTeleportPreloadDistance. One definition, two functions: its dynamic initializer 0x142aab8f0 and its atexit
// destructor 0x142be3720.
SettingT<INISettingCollection> fTeleportPreloadDistance("fTeleportPreloadDistance:General", 4096.0f);
}   // namespace ns_init_fTeleportPreloadDistance

// @f4 0x142aab960
namespace ns_init_fTooCloseToBorderDistance {
// src: PC_PDB_2019 0x142aab960: fTooCloseToBorderDistance. One definition, two functions: its dynamic initializer 0x142aab960 and its atexit
// destructor 0x142be3760.
SettingT<INISettingCollection> fTooCloseToBorderDistance("fTooCloseToBorderDistance:General", 1024.0f);
}   // namespace ns_init_fTooCloseToBorderDistance
