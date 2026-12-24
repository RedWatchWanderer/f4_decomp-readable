// Functions of shared/facegen/BSFaceGenAnimationData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a51be0
namespace ns_init_fAllowedBlendLipMorphOutSpeedPerSecond {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fAllowedBlendLipMorphOutSpeedPerSecond();
extern "C" uint8_t fAllowedBlendLipMorphOutSpeedPerSecond_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fAllowedBlendLipMorphOutSpeedPerSecond_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fAllowedBlendLipMorphOutSpeedPerSecond);
}
}   // namespace ns_init_fAllowedBlendLipMorphOutSpeedPerSecond

// @f4 0x142a51c70
namespace ns_init_fBlendInTimeAtStartOfLine {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBlendInTimeAtStartOfLine();
extern "C" uint8_t fBlendInTimeAtStartOfLine_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fBlendInTimeAtStartOfLine_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fBlendInTimeAtStartOfLine);
}
}   // namespace ns_init_fBlendInTimeAtStartOfLine

// @f4 0x142a51ce0
namespace ns_init_fBlendInTimeAtStartOfLineGenerated {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBlendInTimeAtStartOfLineGenerated();
extern "C" uint8_t fBlendInTimeAtStartOfLineGenerated[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fBlendInTimeAtStartOfLineGenerated);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fBlendInTimeAtStartOfLineGenerated);
}
}   // namespace ns_init_fBlendInTimeAtStartOfLineGenerated

// @f4 0x142a51d50
namespace ns_init_fBlendInTimeAtStartOfLineGeneratedLips {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;
extern uint8_t fBlendInTimeAtStartOfLineGeneratedLips_2;

void SettingT_GameSettingCollection_InitCollection();
void DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBlendInTimeAtStartOfLineGeneratedLips()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_GameSettingCollection_InitCollection();
	SettingT_GameSettingCollection_pCollection->Register(&fBlendInTimeAtStartOfLineGeneratedLips_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips);
}
}   // namespace ns_init_fBlendInTimeAtStartOfLineGeneratedLips

// @f4 0x142a51dc0
namespace ns_init_fBlendOutTimeAtEndOfLine {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;
extern uint8_t fBlendOutTimeAtEndOfLine_2;

void SettingT_GameSettingCollection_InitCollection();
void DestroyGameSetting_fBlendOutTimeAtEndOfLine();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBlendOutTimeAtEndOfLine()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_GameSettingCollection_InitCollection();
	SettingT_GameSettingCollection_pCollection->Register(&fBlendOutTimeAtEndOfLine_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyGameSetting_fBlendOutTimeAtEndOfLine);
}
}   // namespace ns_init_fBlendOutTimeAtEndOfLine

// @f4 0x142a51e30
namespace ns_init_fBlinkDelayMax {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBlinkDelayMax();
extern "C" uint8_t fBlinkDelayMax_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fBlinkDelayMax_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fBlinkDelayMax);
}
}   // namespace ns_init_fBlinkDelayMax

// @f4 0x142a51ea0
namespace ns_init_fBlinkDelayMin {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBlinkDelayMin();
extern "C" uint8_t fBlinkDelayMin_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fBlinkDelayMin_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fBlinkDelayMin);
}
}   // namespace ns_init_fBlinkDelayMin

// @f4 0x142a51f10
namespace ns_init_fBlinkDownTime {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBlinkDownTime();
extern "C" uint8_t fBlinkDownTime_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fBlinkDownTime_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fBlinkDownTime);
}
}   // namespace ns_init_fBlinkDownTime

// @f4 0x142a51f80
namespace ns_init_fBlinkUpTime {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBlinkUpTime();
extern "C" uint8_t fBlinkUpTime_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fBlinkUpTime_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fBlinkUpTime);
}
}   // namespace ns_init_fBlinkUpTime

// @f4 0x142a51ff0
namespace ns_init_fDefaultDialogueEmotionTransitionTime {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fDefaultDialogueEmotionTransitionTime();
extern "C" uint8_t fDefaultDialogueEmotionTransitionTime_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fDefaultDialogueEmotionTransitionTime_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fDefaultDialogueEmotionTransitionTime);
}
}   // namespace ns_init_fDefaultDialogueEmotionTransitionTime

// @f4 0x142a52060
namespace ns_init_fDefaultEmotionTransitionTime {
extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
	~MemoryContextScope() { etMemContextS_2 = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the singleton
extern unsigned char fDefaultEmotionTransitionTime_2[];         // the setting object
void SettingT_GameSettingCollection_InitCollection();                          // creates the singleton on first use
void DestroyGameSetting_fDefaultEmotionTransitionTime();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fDefaultEmotionTransitionTime" (the key of the setting at fDefaultEmotionTransitionTime_2)
void InitGameSetting_fDefaultEmotionTransitionTime()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_GameSettingCollection_InitCollection();
		SettingT_GameSettingCollection_pCollection->Add(fDefaultEmotionTransitionTime_2);
	}
	atexit_atonexit(DestroyGameSetting_fDefaultEmotionTransitionTime);
}
}   // namespace ns_init_fDefaultEmotionTransitionTime

// @f4 0x142a520d0
namespace ns_init_fEyeAnimDownMaxTexCoordOffset {
// src: PC_PDB_2019 0x142a520d0: fEyeAnimDownMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a520d0 and its atexit
// destructor 0x142bb6590.
SettingT<GameSettingCollection> fEyeAnimDownMaxTexCoordOffset("fEyeAnimDownMaxTexCoordOffset", -0.1f);
}   // namespace ns_init_fEyeAnimDownMaxTexCoordOffset

// @f4 0x142a52140
namespace ns_init_fEyeAnimLeftRightMaxTexCoordOffset {
// src: PC_PDB_2019 0x142a52140: fEyeAnimLeftRightMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52140 and its atexit
// destructor 0x142bb65d0.
SettingT<GameSettingCollection> fEyeAnimLeftRightMaxTexCoordOffset("fEyeAnimLeftRightMaxTexCoordOffset", 0.2f);
}   // namespace ns_init_fEyeAnimLeftRightMaxTexCoordOffset

// @f4 0x142a521b0
namespace ns_init_fEyeAnimUpMaxTexCoordOffset {
// src: PC_PDB_2019 0x142a521b0: fEyeAnimUpMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a521b0 and its atexit
// destructor 0x142bb6610.
SettingT<GameSettingCollection> fEyeAnimUpMaxTexCoordOffset("fEyeAnimUpMaxTexCoordOffset", 0.1f);
}   // namespace ns_init_fEyeAnimUpMaxTexCoordOffset

// @f4 0x142a52220
namespace ns_init_fEyeDownMaximumAngleDegrees {
// src: PC_PDB_2019 0x142a52220: fEyeDownMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52220 and its atexit
// destructor 0x142bb6650.
SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees("fEyeDownMaximumAngleDegrees", -24.0f);
}   // namespace ns_init_fEyeDownMaximumAngleDegrees

// @f4 0x142a52290
namespace ns_init_fEyeDownMaximumSaccadeCoordOffset {
// src: PC_PDB_2019 0x142a52290: fEyeDownMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52290 and its atexit
// destructor 0x142bb6690.
SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset("fEyeDownMaximumSaccadeCoordOffset", -0.03f);
}   // namespace ns_init_fEyeDownMaximumSaccadeCoordOffset

// @f4 0x142a52300
namespace ns_init_fEyeDownMaximumTexCoordOffset {
// src: PC_PDB_2019 0x142a52300: fEyeDownMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52300 and its atexit
// destructor 0x142bb66d0.
SettingT<GameSettingCollection> fEyeDownMaximumTexCoordOffset("fEyeDownMaximumTexCoordOffset", -0.1f);
}   // namespace ns_init_fEyeDownMaximumTexCoordOffset

// @f4 0x142a52370
namespace ns_init_fEyeDownReleaseOnExtents {
// src: PC_PDB_2019 0x142a52370: fEyeDownReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52370 and its atexit
// destructor 0x142bb6710.
SettingT<GameSettingCollection> fEyeDownReleaseOnExtents("fEyeDownReleaseOnExtents", -0.08f);
}   // namespace ns_init_fEyeDownReleaseOnExtents

// @f4 0x142a523e0
namespace ns_init_fEyeForceBlinkMaxTime {
// src: PC_PDB_2019 0x142a523e0: fEyeForceBlinkMaxTime. One definition, two functions: its dynamic initializer 0x142a523e0 and its atexit
// destructor 0x142bb6750.
SettingT<GameSettingCollection> fEyeForceBlinkMaxTime("fEyeForceBlinkMaxTime", 6.0f);
}   // namespace ns_init_fEyeForceBlinkMaxTime

// @f4 0x142a52450
namespace ns_init_fEyeForceBlinkMinTexCoordOffset {
// src: PC_PDB_2019 0x142a52450: fEyeForceBlinkMinTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52450 and its atexit
// destructor 0x142bb6790.
SettingT<GameSettingCollection> fEyeForceBlinkMinTexCoordOffset("fEyeForceBlinkMinTexCoordOffset", 0.04f);
}   // namespace ns_init_fEyeForceBlinkMinTexCoordOffset

// @f4 0x142a524c0
namespace ns_init_fEyeHoldTimeDuringSpeaking {
// src: PC_PDB_2019 0x142a524c0: fEyeHoldTimeDuringSpeaking. One definition, two functions: its dynamic initializer 0x142a524c0 and its atexit
// destructor 0x142bb67d0.
SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking("fEyeHoldTimeDuringSpeaking", 3.5f);
}   // namespace ns_init_fEyeHoldTimeDuringSpeaking

// @f4 0x142a525a0
namespace ns_init_fEyeLeftRightMaximumSaccadeCoordOffset {
// src: PC_PDB_2019 0x142a525a0: fEyeLeftRightMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a525a0 and its atexit
// destructor 0x142bb6850.
SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset("fEyeLeftRightMaximumSaccadeCoordOffset", 0.07f);
}   // namespace ns_init_fEyeLeftRightMaximumSaccadeCoordOffset

// @f4 0x142a52610
namespace ns_init_fEyeLeftRightMaximumTexCoordOffset {
// src: PC_PDB_2019 0x142a52610: fEyeLeftRightMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52610 and its atexit
// destructor 0x142bb6890.
SettingT<GameSettingCollection> fEyeLeftRightMaximumTexCoordOffset("fEyeLeftRightMaximumTexCoordOffset", 0.2f);
}   // namespace ns_init_fEyeLeftRightMaximumTexCoordOffset

// @f4 0x142a52680
namespace ns_init_fEyeLeftRightReleaseOnExtents {
// src: PC_PDB_2019 0x142a52680: fEyeLeftRightReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52680 and its atexit
// destructor 0x142bb68d0.
SettingT<GameSettingCollection> fEyeLeftRightReleaseOnExtents("fEyeLeftRightReleaseOnExtents", 0.16f);
}   // namespace ns_init_fEyeLeftRightReleaseOnExtents

// @f4 0x142a526f0
namespace ns_init_fEyeMaxTimeOnSaccadeBeforeTransition {
// src: PC_PDB_2019 0x142a526f0: fEyeMaxTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a526f0 and its atexit
// destructor 0x142bb6910.
SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition("fEyeMaxTimeOnSaccadeBeforeTransition", 0.9f);
}   // namespace ns_init_fEyeMaxTimeOnSaccadeBeforeTransition

// @f4 0x142a52840
namespace ns_init_fEyeMinTimeOnTargetBeforeSaccade {
// src: PC_PDB_2019 0x142a52840: fEyeMinTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52840 and its atexit
// destructor 0x142bb69d0.
SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade("fEyeMinTimeOnTargetBeforeSaccade", 1.2f);
}   // namespace ns_init_fEyeMinTimeOnTargetBeforeSaccade

// @f4 0x142a52920
namespace ns_init_fEyeProjectionMult {
// src: PC_PDB_2019 0x142a52920: fEyeProjectionMult. One definition, two functions: its dynamic initializer 0x142a52920 and its atexit
// destructor 0x142bb6a50.
SettingT<GameSettingCollection> fEyeProjectionMult("fEyeProjectionMult", 0.25f);
}   // namespace ns_init_fEyeProjectionMult

// @f4 0x142a52990
namespace ns_init_fEyeTrackTimeToDiscomfort {
// src: PC_PDB_2019 0x142a52990: fEyeTrackTimeToDiscomfort. One definition, two functions: its dynamic initializer 0x142a52990 and its atexit
// destructor 0x142bb6a90.
SettingT<GameSettingCollection> fEyeTrackTimeToDiscomfort("fEyeTrackTimeToDiscomfort", 0.25f);
}   // namespace ns_init_fEyeTrackTimeToDiscomfort

// @f4 0x142a52a00
namespace ns_init_fEyeTrackTimeToRestAfterDiscomfort {
// src: PC_PDB_2019 0x142a52a00: fEyeTrackTimeToRestAfterDiscomfort. One definition, two functions: its dynamic initializer 0x142a52a00 and its atexit
// destructor 0x142bb6ad0.
SettingT<GameSettingCollection> fEyeTrackTimeToRestAfterDiscomfort("fEyeTrackTimeToRestAfterDiscomfort", 0.5f);
}   // namespace ns_init_fEyeTrackTimeToRestAfterDiscomfort

// @f4 0x142a52b50
namespace ns_init_fEyeUpMaximumSaccadeCoordOffset {
// src: PC_PDB_2019 0x142a52b50: fEyeUpMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52b50 and its atexit
// destructor 0x142bb6b90.
SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset("fEyeUpMaximumSaccadeCoordOffset", 0.0f);
}   // namespace ns_init_fEyeUpMaximumSaccadeCoordOffset

// @f4 0x142a52c30
namespace ns_init_fEyeUpReleaseOnExtents {
// src: PC_PDB_2019 0x142a52c30: fEyeUpReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52c30 and its atexit
// destructor 0x142bb6c10.
SettingT<GameSettingCollection> fEyeUpReleaseOnExtents("fEyeUpReleaseOnExtents", 0.07f);
}   // namespace ns_init_fEyeUpReleaseOnExtents

// @f4 0x142a52ca0
namespace ns_init_fFGBlinkClosedValue {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fFGBlinkClosedValue();
extern "C" uint8_t fFGBlinkClosedValue_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fFGBlinkClosedValue_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fFGBlinkClosedValue);
}
}   // namespace ns_init_fFGBlinkClosedValue

// @f4 0x142a52d10
namespace ns_init_fLidsFollowingEyesScale {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fLidsFollowingEyesScale();
extern "C" uint8_t fLidsFollowingEyesScale_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fLidsFollowingEyesScale_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fLidsFollowingEyesScale);
}
}   // namespace ns_init_fLidsFollowingEyesScale

// @f4 0x142a52dc0
namespace ns_init_fMaxEyeSaccadePerSecondTexCoords {
// src: PC_PDB_2019 0x142a52dc0: fMaxEyeSaccadePerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52dc0 and its atexit
// destructor 0x142bb6cd0.
SettingT<GameSettingCollection> fMaxEyeSaccadePerSecondTexCoords("fMaxEyeSaccadePerSecondTexCoords", 1.6f);
}   // namespace ns_init_fMaxEyeSaccadePerSecondTexCoords

// @f4 0x142a52e30
namespace ns_init_fMaxLeftRightEyeMovementPerSecondTexCoords {
// src: PC_PDB_2019 0x142a52e30: fMaxLeftRightEyeMovementPerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52e30 and its atexit
// destructor 0x142bb6d10.
SettingT<GameSettingCollection> fMaxLeftRightEyeMovementPerSecondTexCoords("fMaxLeftRightEyeMovementPerSecondTexCoords", 2.0f);
}   // namespace ns_init_fMaxLeftRightEyeMovementPerSecondTexCoords

// @f4 0x142a52ea0
namespace ns_init_fMaxUpDownEyeMovementPerSecondTexCoords {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMaxUpDownEyeMovementPerSecondTexCoords();
extern "C" uint8_t fMaxUpDownEyeMovementPerSecondTexCoords_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fMaxUpDownEyeMovementPerSecondTexCoords_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fMaxUpDownEyeMovementPerSecondTexCoords);
}
}   // namespace ns_init_fMaxUpDownEyeMovementPerSecondTexCoords

// @f4 0x142a52f50
namespace ns_init_fSpeechDelay {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSpeechDelay();
extern "C" uint8_t fSpeechDelay_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fSpeechDelay_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fSpeechDelay);
}
}   // namespace ns_init_fSpeechDelay

// @f4 0x142a52fc0
namespace ns_init_fTimeBetweenHeadtrackSelectAndEyeMove {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fTimeBetweenHeadtrackSelectAndEyeMove();
extern "C" uint8_t fTimeBetweenHeadtrackSelectAndEyeMove_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fTimeBetweenHeadtrackSelectAndEyeMove_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fTimeBetweenHeadtrackSelectAndEyeMove);
}
}   // namespace ns_init_fTimeBetweenHeadtrackSelectAndEyeMove

// @f4 0x142a53030
namespace ns_init_fVATSEmotionTransitionTime {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fVATSEmotionTransitionTime();
extern "C" uint8_t fVATSEmotionTransitionTime_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fVATSEmotionTransitionTime_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fVATSEmotionTransitionTime);
}
}   // namespace ns_init_fVATSEmotionTransitionTime
