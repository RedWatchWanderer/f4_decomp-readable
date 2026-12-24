// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x142a996f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_5

// @f4 0x142a99700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAudio_6

// @f4 0x142a99710
namespace ns_init_AcousticChildLock {
extern int AcousticChildLock_uiLockCount;

void init_AcousticChildLock()
{
    AcousticChildLock_uiLockCount = 0;
}
}   // namespace ns_init_AcousticChildLock

// @f4 0x142a99720
namespace ns_init_AcousticChildMarkerMap {
void atexit_AcousticChildMarkerMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AcousticChildMarkerMap()
{
    atexit_atonexit(atexit_AcousticChildMarkerMap);
}
}   // namespace ns_init_AcousticChildMarkerMap

// @f4 0x142a99730
namespace ns_init_TESAudio_DuckingMgmt_ActiveDuckingTypes {
void atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESAudio_DuckingMgmt_ActiveDuckingTypes()
{
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_ActiveDuckingTypes

// @f4 0x142a99740
namespace ns_init_AllAudioPauseLock {
extern int AllAudioPauseLock_uiLockCount;

void init_AllAudioPauseLock()
{
    AllAudioPauseLock_uiLockCount = 0;
}
}   // namespace ns_init_AllAudioPauseLock

// @f4 0x142a99750
namespace ns_init_MenuModeHandler_AudioIgnoresMenu {
void atexit_MenuModeHandler_AudioIgnoresMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MenuModeHandler_AudioIgnoresMenu()
{
    atexit_atonexit(atexit_MenuModeHandler_AudioIgnoresMenu);
}
}   // namespace ns_init_MenuModeHandler_AudioIgnoresMenu

// @f4 0x142a99760
namespace ns_init_AudioVolumeSettings {
extern unsigned char AudioVolumeSettings[];
void AudioPrefSetting_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_AudioVolumeSettings();

void init_AudioVolumeSettings()
{
    void* cur = AudioVolumeSettings;
    int cur2 = 7;
    do
    {
        AudioPrefSetting_ctor(cur);
        cur = (uint8_t*)cur + 0x50;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_atonexit(atexit_AudioVolumeSettings);
}
}   // namespace ns_init_AudioVolumeSettings

// @f4 0x142a997a0
namespace ns_init_CatPrefApplier {
void atexit_CatPrefApplier();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CatPrefApplier_2 is statically initialised with the `anonymous namespace'::CategoryPrefSettingApplier vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CategoryPrefSettingApplier object.
int RegisterExitDestructor_CategoryPrefSettingApplier()
{
    return atexit_atonexit(atexit_CatPrefApplier);
}
}   // namespace ns_init_CatPrefApplier

// @f4 0x142a997b0
namespace ns_init_CellSpaceListener {
void atexit_CellSpaceListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CellSpaceListener_2 is statically initialised with the `anonymous namespace'::CellAcousticSpaceListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CellAcousticSpaceListener object.
int RegisterExitDestructor_CellAcousticSpaceListener()
{
    return atexit_atonexit(atexit_CellSpaceListener);
}
}   // namespace ns_init_CellSpaceListener

// @f4 0x142a997c0
namespace ns_init_CurrentRegionSounds {
void atexit_CurrentRegionSounds();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CurrentRegionSounds()
{
    atexit_atonexit(atexit_CurrentRegionSounds);
}
}   // namespace ns_init_CurrentRegionSounds

// @f4 0x142a997d0
namespace ns_init_DEG_15_TESAudio {
extern float DEG_1_TESAudio;
extern float real_41700000;
extern float DEG_15_TESAudio;

void init_DEG_15_TESAudio()
{
	DEG_15_TESAudio = real_41700000 * DEG_1_TESAudio;
}
}   // namespace ns_init_DEG_15_TESAudio

// @f4 0x142a997f0
namespace ns_init_DEG_1_TESAudio {
extern float DEG_TO_RAD_TESAudio;
extern float DEG_1_TESAudio;

void init_DEG_1_TESAudio()
{
    DEG_1_TESAudio = DEG_TO_RAD_TESAudio;
}
}   // namespace ns_init_DEG_1_TESAudio

// @f4 0x142a99810
namespace ns_init_TESAudio_DuckingMgmt_DialogueAttenSettings {
extern unsigned char TESAudio_DuckingMgmt_DialogueAttenSettings[];
void TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_atonexit(void (*)());
void atexit_TESAudio_DuckingMgmt_DialogueAttenSettings();

void init_TESAudio_DuckingMgmt_DialogueAttenSettings()
{
    TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_DialogueAttenSettings, "fDialogue", -12.0f, -12.0f, -12.0f, -12.0f);
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_DialogueAttenSettings);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_DialogueAttenSettings

// @f4 0x142a99850
namespace ns_init_TESAudio_DuckingMgmt_DuckingLock {
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];
void BSReadWriteLock_ctor(void*);

void init_TESAudio_DuckingMgmt_DuckingLock()
{
    BSReadWriteLock_ctor(TESAudio_DuckingMgmt_DuckingLock);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_DuckingLock

// @f4 0x142a99860
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESAudio {
extern unsigned char EmptyIdentifierSC_TESAudio[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESAudio()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESAudio, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESAudio

// @f4 0x142a99870
namespace ns_init_TESAudio_DuckingMgmt_HighlightAttenSettings {
extern unsigned char TESAudio_DuckingMgmt_HighlightAttenSettings[];

void TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_atonexit(void (*)());
void atexit_TESAudio_DuckingMgmt_HighlightAttenSettings();

void init_TESAudio_DuckingMgmt_HighlightAttenSettings()
{
    TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_HighlightAttenSettings, "fHighlight", -3.0f, 0.0f, -6.0f, 0.0f);
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_HighlightAttenSettings);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_HighlightAttenSettings

// @f4 0x142a998c0
namespace ns_init_HighlightSpeech {
extern int HighlightSpeech_usAttenuation_4;
extern void* HighlightSpeech_usAttenuation_0;
void atexit_atonexit(void (*)());
void atexit_HighlightSpeech();

void init_HighlightSpeech()
{
    HighlightSpeech_usAttenuation_0 = 0;
    HighlightSpeech_usAttenuation_4 = 0;
    atexit_atonexit(atexit_HighlightSpeech);
}
}   // namespace ns_init_HighlightSpeech

// @f4 0x142a998e0
namespace ns_init_TESAudio_DuckingMgmt_HolotapeAttenSettings {
extern unsigned char TESAudio_DuckingMgmt_HolotapeAttenSettings[];

void TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_atonexit(void (*)());
void atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings();

void init_TESAudio_DuckingMgmt_HolotapeAttenSettings()
{
    TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_HolotapeAttenSettings, "fHolotape", -12.0f, 0.0f, -12.0f, -12.0f);
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_HolotapeAttenSettings

// @f4 0x142a99920
namespace ns_init_InitialLoadListener {
void atexit_InitialLoadListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object InitialLoadListener_2 is statically initialised with the `anonymous namespace'::TESAudioInitialLoadListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TESAudioInitialLoadListener object.
int RegisterExitDestructor_TESAudioInitialLoadListener()
{
    return atexit_atonexit(atexit_InitialLoadListener);
}
}   // namespace ns_init_InitialLoadListener

// @f4 0x142a99930
namespace ns_init_TESAudio_DuckingMgmt_InterestingAttenSettings {
extern unsigned char TESAudio_DuckingMgmt_InterestingAttenSettings[];

void TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_atonexit(void (*)());
void atexit_TESAudio_DuckingMgmt_InterestingAttenSettings();

void init_TESAudio_DuckingMgmt_InterestingAttenSettings()
{
    TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_InterestingAttenSettings, "fInteresting", -6.0f, 0.0f, -6.0f, 0.0f);
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_InterestingAttenSettings);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_InterestingAttenSettings

// @f4 0x142a99970
namespace ns_init_MenuModeHandler_MenuListener {
void atexit_MenuModeHandler_MenuListener();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MenuModeHandler_MenuListener()
{
    return atexit_atonexit(atexit_MenuModeHandler_MenuListener);
}
}   // namespace ns_init_MenuModeHandler_MenuListener

// @f4 0x142a99980
namespace ns_init_NonHighlightSpeech {
extern int NonHighlightSpeech_usAttenuation_4;
extern void* NonHighlightSpeech_usAttenuation_0;
void atexit_atonexit(void (*)());
void atexit_NonHighlightSpeech();

void init_NonHighlightSpeech()
{
    NonHighlightSpeech_usAttenuation_0 = 0;
    NonHighlightSpeech_usAttenuation_4 = 0;
    atexit_atonexit(atexit_NonHighlightSpeech);
}
}   // namespace ns_init_NonHighlightSpeech

// @f4 0x142a999a0
namespace ns_init_PlayerOPMMgr_OPMArray {
extern unsigned char PlayerOPMMgr_OPMArray[];
extern unsigned char PlayerOPMMgr_OPMArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_PlayerOPMMgr_OPMArray();

void init_PlayerOPMMgr_OPMArray()
{
    BSTArrayHeapAllocator_ctor(PlayerOPMMgr_OPMArray);
    BSTArrayBase_ctor(PlayerOPMMgr_OPMArray_iSize);
    atexit_atonexit(atexit_PlayerOPMMgr_OPMArray);
}
}   // namespace ns_init_PlayerOPMMgr_OPMArray

// @f4 0x142a999d0
namespace ns_init_MenuModeHandler_PausableUICats {
void atexit_MenuModeHandler_PausableUICats();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MenuModeHandler_PausableUICats()
{
    atexit_atonexit(atexit_MenuModeHandler_PausableUICats);
}
}   // namespace ns_init_MenuModeHandler_PausableUICats

// @f4 0x142a999e0
namespace ns_init_MenuModeHandler_PausesRadio {
void atexit_MenuModeHandler_PausesRadio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MenuModeHandler_PausesRadio()
{
    atexit_atonexit(atexit_MenuModeHandler_PausesRadio);
}
}   // namespace ns_init_MenuModeHandler_PausesRadio

// @f4 0x142a999f0
namespace ns_init_MenuModeHandler_PlayerIgnoresMenu {
void atexit_MenuModeHandler_PlayerIgnoresMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MenuModeHandler_PlayerIgnoresMenu()
{
    atexit_atonexit(atexit_MenuModeHandler_PlayerIgnoresMenu);
}
}   // namespace ns_init_MenuModeHandler_PlayerIgnoresMenu

// @f4 0x142a99a00
namespace ns_init_TESAudio_RepeaterMap {
void atexit_TESAudio_RepeaterMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESAudio_RepeaterMap()
{
    atexit_atonexit(atexit_TESAudio_RepeaterMap);
}
}   // namespace ns_init_TESAudio_RepeaterMap

// @f4 0x142a99a10
namespace ns_init_TESAudio_SnapQueue {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char TESAudio_SnapQueue[];
extern unsigned char TESAudio_SnapQueue_part[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TESAudio_SnapQueue();

void init_TESAudio_SnapQueue()
{
    BSTArrayHeapAllocator_ctor(TESAudio_SnapQueue);
    BSTArrayBase_ctor(TESAudio_SnapQueue_part);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = TESAudio_SnapQueue;
        BSTArrayBase_InitialReserve(TESAudio_SnapQueue_part, &tmp, 0, 0x10);
    }
    atexit_atonexit(atexit_TESAudio_SnapQueue);
}
}   // namespace ns_init_TESAudio_SnapQueue

// @f4 0x142a99a70
namespace ns_init_TESAudio_SnapTransitionM {
void atexit_TESAudio_SnapTransitionM();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESAudio_SnapTransitionM()
{
    atexit_atonexit(atexit_TESAudio_SnapTransitionM);
}
}   // namespace ns_init_TESAudio_SnapTransitionM

// @f4 0x142a99a80
namespace ns_init_TESAudio_SnapshotLock {
extern int TESAudio_SnapshotLock_part;

void init_TESAudio_SnapshotLock()
{
    TESAudio_SnapshotLock_part = 0;
}
}   // namespace ns_init_TESAudio_SnapshotLock

// @f4 0x142a99a90
namespace ns_init_SpaceLock {
extern int SpaceLock_uiLockCount;

void init_SpaceLock()
{
    SpaceLock_uiLockCount = 0;
}
}   // namespace ns_init_SpaceLock

// @f4 0x142a99aa0
namespace ns_init_TESAudio_VoiceCategoryMgmt_SpeakingA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char TESAudio_VoiceCategoryMgmt_SpeakingA[];
extern unsigned char TESAudio_VoiceCategoryMgmt_SpeakingA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TESAudio_VoiceCategoryMgmt_SpeakingA();

void init_TESAudio_VoiceCategoryMgmt_SpeakingA()
{
    BSTArrayHeapAllocator_ctor(TESAudio_VoiceCategoryMgmt_SpeakingA);
    BSTArrayBase_ctor(TESAudio_VoiceCategoryMgmt_SpeakingA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = TESAudio_VoiceCategoryMgmt_SpeakingA;
        BSTArrayBase_InitialReserve(TESAudio_VoiceCategoryMgmt_SpeakingA_iSize, &tmp, 8, 8);
    }
    atexit_atonexit(atexit_TESAudio_VoiceCategoryMgmt_SpeakingA);
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_SpeakingA

// @f4 0x142a99b00
namespace ns_init_TESAudio_VoiceCategoryMgmt_SpeechLock {
extern int TESAudio_VoiceCategoryMgmt_SpeechLock_uiLockCount;

void init_TESAudio_VoiceCategoryMgmt_SpeechLock()
{
    TESAudio_VoiceCategoryMgmt_SpeechLock_uiLockCount = 0;
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_SpeechLock

// @f4 0x142a99b10
namespace ns_init_PlayerOPMMgr_TheHotloadRefresher {
void atexit_PlayerOPMMgr_TheHotloadRefresher();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object PlayerOPMMgr_TheHotloadRefresher is statically initialised with the `anonymous namespace'::PlayerOPMMgr::HotloadRefresher vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerOPMMgr::HotloadRefresher object.
int RegisterExitDestructor_PlayerOPMMgr_HotloadRefresher()
{
    return atexit_atonexit(atexit_PlayerOPMMgr_TheHotloadRefresher);
}
}   // namespace ns_init_PlayerOPMMgr_TheHotloadRefresher

// @f4 0x142a99b20
namespace ns_init_bRegionSoundsEnabled {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bRegionSoundsEnabled_2;   // INISetting "bRegionSoundsEnabled:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bRegionSoundsEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegionSoundsEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bRegionSoundsEnabled:Audio" (the key of the setting at bRegionSoundsEnabled_2)
void InitINISetting_bRegionSoundsEnabled_Audio()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bRegionSoundsEnabled_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bRegionSoundsEnabled);
}
}   // namespace ns_init_bRegionSoundsEnabled

// @f4 0x142a99b80
namespace ns_init_fASFadeInTime {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fASFadeInTime_2;
void SettingDestructor_fASFadeInTime_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fASFadeInTime:Audio"
void InitINISetting_fASFadeInTime_Audio()
{
    INISettingCollection::Register(&fASFadeInTime_2, 1.5f);
    atexit_atonexit(SettingDestructor_fASFadeInTime_Audio);
}
}   // namespace ns_init_fASFadeInTime

// @f4 0x142a99db0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESAudio {
extern float fHk2BSScaleSC_TESAudio;
extern float fBS2HkScaleSC_TESAudio;

float init_bhkConvert_fBS2HkScaleSC_TESAudio()
{
    fBS2HkScaleSC_TESAudio = 1.0f / fHk2BSScaleSC_TESAudio;
    return 1.0f / fHk2BSScaleSC_TESAudio;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESAudio

// @f4 0x142a99f20
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESAudio {
extern float DEG_15_TESAudio;
extern float fMaxAngleToConsiderForwardC_TESAudio;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESAudio()
{
    fMaxAngleToConsiderForwardC_TESAudio = DEG_15_TESAudio;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESAudio

// @f4 0x142a9a1e0
namespace ns_init_fRegionLoopFadeInTime {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fRegionLoopFadeInTime_2;
void SettingDestructor_fRegionLoopFadeInTime_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRegionLoopFadeInTime:Audio"
void InitINISetting_fRegionLoopFadeInTime_Audio()
{
    INISettingCollection::Register(&fRegionLoopFadeInTime_2, 6.0f);
    atexit_atonexit(SettingDestructor_fRegionLoopFadeInTime_Audio);
}
}   // namespace ns_init_fRegionLoopFadeInTime

// @f4 0x142a9a250
namespace ns_init_fRegionLoopFadeOutTime {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fRegionLoopFadeOutTime_2;
void SettingDestructor_fRegionLoopFadeOutTime_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRegionLoopFadeOutTime:Audio"
void InitINISetting_fRegionLoopFadeOutTime_Audio()
{
    INISettingCollection::Register(&fRegionLoopFadeOutTime_2, 8.0f);
    atexit_atonexit(SettingDestructor_fRegionLoopFadeOutTime_Audio);
}
}   // namespace ns_init_fRegionLoopFadeOutTime

// @f4 0x142a9a410
namespace ns_init_fRegionUpdateTimeSecC {
extern float fSecondsPerMillisecondC_TESAudio;
extern float real_43fa0000;
extern float fRegionUpdateTimeSecC;

void init_fRegionUpdateTimeSecC()
{
	fRegionUpdateTimeSecC = real_43fa0000 * fSecondsPerMillisecondC_TESAudio;
}
}   // namespace ns_init_fRegionUpdateTimeSecC

// @f4 0x142a9a4a0
namespace ns_init_Movement_Constants_fSmallAngleS_TESAudio {
extern float DEG_1_TESAudio;
extern float fSmallAngleS_TESAudio;

void init_Movement_Constants_fSmallAngleS_TESAudio()
{
    fSmallAngleS_TESAudio = DEG_1_TESAudio;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESAudio

// @f4 0x142a9a4c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESAudio {
extern float DEG_1_TESAudio;
extern float fSmallAngleSpeedS_TESAudio;

void init_Movement_Constants_fSmallAngleSpeedS_TESAudio()
{
    fSmallAngleSpeedS_TESAudio = DEG_1_TESAudio;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESAudio

// @f4 0x142a9a550
namespace ns_init_TESAudio_fSnapshotTransitionSecsQuick {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting TESAudio_fSnapshotTransitionSecsQuick;
void SettingDestructor_fSnapshotTransitionSecsQuick_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSnapshotTransitionSecsQuick:Audio"
void InitINISetting_fSnapshotTransitionSecsQuick_Audio()
{
    INISettingCollection::Register(&TESAudio_fSnapshotTransitionSecsQuick, 0.125f);
    atexit_atonexit(SettingDestructor_fSnapshotTransitionSecsQuick_Audio);
}
}   // namespace ns_init_TESAudio_fSnapshotTransitionSecsQuick

// @f4 0x142a9a5c0
namespace ns_init_TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs;
void SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fVoiceCategoryChangeFadeSecs:Audio"
void InitINISetting_fVoiceCategoryChangeFadeSecs_Audio()
{
    INISettingCollection::Register(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs, 1.0f);
    atexit_atonexit(SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio);
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs

// @f4 0x142a9a630
namespace ns_init_hCurrentSpaceRef {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int hCurrentSpaceRef_2;

void init_hCurrentSpaceRef()
{
	hCurrentSpaceRef_2 = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_hCurrentSpaceRef

// @f4 0x142a9a640
namespace ns_init_uAudioThreadSleepTimeGameMode {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uAudioThreadSleepTimeGameMode_2;   // INISetting "uAudioThreadSleepTimeGameMode:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uAudioThreadSleepTimeGameMode();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uAudioThreadSleepTimeGameMode:Audio": registers it with the INISettingCollection.
// src: STRING "uAudioThreadSleepTimeGameMode:Audio" (the key of the setting at uAudioThreadSleepTimeGameMode_2)
void InitINISetting_uAudioThreadSleepTimeGameMode_Audio()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uAudioThreadSleepTimeGameMode_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_uAudioThreadSleepTimeGameMode);
}
}   // namespace ns_init_uAudioThreadSleepTimeGameMode

// @f4 0x142a9a6a0
namespace ns_init_uAudioThreadSleepTimeMenuMode {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uAudioThreadSleepTimeMenuMode_2;   // INISetting "uAudioThreadSleepTimeMenuMode:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uAudioThreadSleepTimeMenuMode();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uAudioThreadSleepTimeMenuMode:Audio": registers it with the INISettingCollection.
// src: STRING "uAudioThreadSleepTimeMenuMode:Audio" (the key of the setting at uAudioThreadSleepTimeMenuMode_2)
void InitINISetting_uAudioThreadSleepTimeMenuMode_Audio()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uAudioThreadSleepTimeMenuMode_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_uAudioThreadSleepTimeMenuMode);
}
}   // namespace ns_init_uAudioThreadSleepTimeMenuMode

// @f4 0x142a9a700
namespace ns_init_uRegionSoundsAllowedPerUpdate {
// Static initializer: with the thread's context value temporarily set to 99, registers the descriptor at
// uRegionSoundsAllowedPerUpdate_2 with the registry singleton, then queues its exit-time teardown.

extern __declspec(thread) int32_t etMemContextS_2;

struct Registry
{
	virtual void Unk00();
	virtual void Register(const void* a_descriptor);
};

extern Registry* SettingT_INISettingCollection_pCollection;

struct Descriptor
{
	uint64_t unk00;  // 00
};

extern Descriptor uRegionSoundsAllowedPerUpdate_2;

void SettingT_INISettingCollection_InitCollection();
void atexit_uRegionSoundsAllowedPerUpdate();
int atexit_atonexit(void (*a_func)());

void init_uRegionSoundsAllowedPerUpdate()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&uRegionSoundsAllowedPerUpdate_2);
	etMemContextS_2 = saved;
	atexit_atonexit(atexit_uRegionSoundsAllowedPerUpdate);
}
}   // namespace ns_init_uRegionSoundsAllowedPerUpdate

// @f4 0x142a9a760
namespace ns_init_uWeaponSoundOverlapFadeMSecs {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting uWeaponSoundOverlapFadeMSecs_2;
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int32_t etMemContextS_2;

void SettingT_INISettingCollection_InitCollection();
void atexit_uWeaponSoundOverlapFadeMSecs();
void atexit_atonexit(void (*cleanup)());

void init_uWeaponSoundOverlapFadeMSecs()
{
    int32_t* context = &etMemContextS_2;
    int32_t previous = etMemContextS_2;
    *context = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&uWeaponSoundOverlapFadeMSecs_2);
    *context = previous;
    return atexit_atonexit(atexit_uWeaponSoundOverlapFadeMSecs);
}
}   // namespace ns_init_uWeaponSoundOverlapFadeMSecs

// @f4 0x142a9a7c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESAudio {
extern float fBS2HkScaleSC_TESAudio;
extern float vBS2HkScaleSC_TESAudio;
extern float vBS2HkScaleSC_m128_f32_1_TESAudio;
extern float vBS2HkScaleSC_m128_f32_2_TESAudio;

void init_bhkConvert_vBS2HkScaleSC_TESAudio()
{
	vBS2HkScaleSC_TESAudio = fBS2HkScaleSC_TESAudio;
	vBS2HkScaleSC_m128_f32_1_TESAudio = fBS2HkScaleSC_TESAudio;
	vBS2HkScaleSC_m128_f32_2_TESAudio = fBS2HkScaleSC_TESAudio;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESAudio

// @f4 0x142a9a7f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESAudio {
extern float fHk2BSScaleSC_TESAudio;
extern float vHk2BSScaleSC_TESAudio;
extern float vHk2BSScaleSC_m128_f32_1_TESAudio;
extern float vHk2BSScaleSC_m128_f32_2_TESAudio;

void init_bhkConvert_vHk2BSScaleSC_TESAudio()
{
	vHk2BSScaleSC_TESAudio = fHk2BSScaleSC_TESAudio;
	vHk2BSScaleSC_m128_f32_1_TESAudio = fHk2BSScaleSC_TESAudio;
	vHk2BSScaleSC_m128_f32_2_TESAudio = fHk2BSScaleSC_TESAudio;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESAudio

// @f4 0x142bd6520
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAudio {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAudio

// @f4 0x142bd6580
namespace ns_atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_InstancedIni_IILookupMap_at_8;
void BSTScatterTableBase_dtor_TESAudio_5(void *object);

void atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap() { BSTScatterTableBase_dtor_TESAudio_5(&TESAudio_DuckingMgmt_InstancedIni_IILookupMap_at_8); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap

// @f4 0x142bd6590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio

// @f4 0x142bd65a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_2

// @f4 0x142bd65b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_3

// @f4 0x142bd65c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_4

// @f4 0x142bd65d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_5

// @f4 0x142bd65e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAudio_6

// @f4 0x142bd65f0
namespace ns_atexit_AcousticChildMarkerMap {
extern unsigned char AcousticChildMarkerMap_at_8[];
void BSTScatterTableBase_KillTable_TESAudio(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_TESAudio(void*);
void BSTScatterTableKernel_NoOpFunctor_TESAudio();

void atexit_AcousticChildMarkerMap()
{
    BSTScatterTableBase_KillTable_TESAudio(AcousticChildMarkerMap_at_8, BSTScatterTableKernel_NoOpFunctor_TESAudio, 1);
    BSTScatterTableKernel_dtor_TESAudio(AcousticChildMarkerMap_at_8);
}
}   // namespace ns_atexit_AcousticChildMarkerMap

// @f4 0x142bd6620
namespace ns_atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8;
void BSTScatterTableBase_dtor_TESAudio_6(void *object);

void atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes() { BSTScatterTableBase_dtor_TESAudio_6(&TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes

// @f4 0x142bd6630
namespace ns_atexit_MenuModeHandler_AudioIgnoresMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuModeHandler_AudioIgnoresMenu_at_8;
void BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(void *object);

void atexit_MenuModeHandler_AudioIgnoresMenu() { BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(&MenuModeHandler_AudioIgnoresMenu_at_8); }
}   // namespace ns_atexit_MenuModeHandler_AudioIgnoresMenu

// @f4 0x142bd6640
namespace ns_atexit_AudioVolumeSettings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char INIPrefSettingCollection_vftable[];
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern unsigned char AllAudioPauseLock_2[];

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void Setting_dtor(void*);

struct VTable
{
    void* entry0;
    void* entry8;
    void (*Remove)(void*, void*);
};

struct SettingObj
{
    VTable** vtbl;
};

static inline INIPrefSettingCollection* ConstructCollection(void* mem, void* collectionVtbl)
{
    (*(void**)((uint8_t*)mem + 0x110)) = nullptr;
    (*(uint8_t*)((uint8_t*)mem + 8)) = 0;
    (*(void**)((uint8_t*)mem + 0x118)) = nullptr;
    (*(void**)((uint8_t*)mem + 0x120)) = nullptr;
    (&((SettingObj*)mem)->vtbl)[0] = (VTable**)collectionVtbl;
    return (INIPrefSettingCollection*)mem;
}

static inline void InitCollection(void* collectionVtbl)
{
    if (!SettingT_INIPrefSettingCollection_pCollection)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x128, 0, 0);
        SettingT_INIPrefSettingCollection_pCollection = mem ? ConstructCollection(mem, collectionVtbl) : nullptr;
    }
}

void atexit_AudioVolumeSettings()
{
    SettingObj* setting = (SettingObj*)AllAudioPauseLock_2;
    int i = 7;
    void* settingVtbl = SettingT_INIPrefSettingCollection_vftable;
    void* collectionVtbl = INIPrefSettingCollection_vftable;

    do
    {
        setting = (SettingObj*)((uint8_t*)setting - 0x50);
        (&((SettingObj*)((uint8_t*)setting + 0x18))->vtbl)[0] = (VTable**)settingVtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        InitCollection(collectionVtbl);
        VTable* vtbl = *(VTable**)SettingT_INIPrefSettingCollection_pCollection;
        vtbl->Remove(SettingT_INIPrefSettingCollection_pCollection, (uint8_t*)setting + 0x18);
        Setting_dtor((uint8_t*)setting + 0x18);

        (&setting->vtbl)[0] = (VTable**)settingVtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        InitCollection(collectionVtbl);
        VTable* vtbl2 = *(VTable**)SettingT_INIPrefSettingCollection_pCollection;
        vtbl2->Remove(SettingT_INIPrefSettingCollection_pCollection, setting);
        Setting_dtor(setting);
    } while (--i >= 0);
}
}   // namespace ns_atexit_AudioVolumeSettings

// @f4 0x142bd67c0
namespace ns_atexit_CatPrefApplier {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_vftable_3;
extern void* CatPrefApplier_2;

void atexit_CatPrefApplier()
{
    CatPrefApplier_2 = &BSTEventSink_vftable_3;
}
}   // namespace ns_atexit_CatPrefApplier

// @f4 0x142bd67d0
namespace ns_atexit_CellSpaceListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BGSActorCellEvent_vftable;
extern void* CellSpaceListener_2;

void atexit_CellSpaceListener()
{
    CellSpaceListener_2 = &BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_atexit_CellSpaceListener

// @f4 0x142bd67e0
namespace ns_atexit_CurrentRegionSounds {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CurrentRegionSounds_at_8;
void BSTScatterTableBase_dtor_TESAudio(void *object);

void atexit_CurrentRegionSounds() { BSTScatterTableBase_dtor_TESAudio(&CurrentRegionSounds_at_8); }
}   // namespace ns_atexit_CurrentRegionSounds

// @f4 0x142bd67f0
namespace ns_atexit_TESAudio_DuckingMgmt_DialogueAttenSettings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_DialogueAttenSettings;
void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void atexit_TESAudio_DuckingMgmt_DialogueAttenSettings() { TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_DialogueAttenSettings); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_DialogueAttenSettings

// @f4 0x142bd6800
namespace ns_atexit_TESAudio_DuckingMgmt_HighlightAttenSettings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_HighlightAttenSettings;
void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void atexit_TESAudio_DuckingMgmt_HighlightAttenSettings() { TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_HighlightAttenSettings); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_HighlightAttenSettings

// @f4 0x142bd6810
namespace ns_atexit_HighlightSpeech {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSISoundCategory_vftable;
extern void* HighlightSpeech;

void atexit_HighlightSpeech()
{
    HighlightSpeech = &BSISoundCategory_vftable;
}
}   // namespace ns_atexit_HighlightSpeech

// @f4 0x142bd6820
namespace ns_atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_HolotapeAttenSettings;
void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings() { TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_HolotapeAttenSettings); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings

// @f4 0x142bd6830
namespace ns_atexit_InitialLoadListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MainStatus_StageEvent_vftable;
extern void* InitialLoadListener_2;

void atexit_InitialLoadListener()
{
    InitialLoadListener_2 = &BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_InitialLoadListener

// @f4 0x142bd6840
namespace ns_atexit_TESAudio_DuckingMgmt_InterestingAttenSettings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_InterestingAttenSettings;
void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void atexit_TESAudio_DuckingMgmt_InterestingAttenSettings() { TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_InterestingAttenSettings); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_InterestingAttenSettings

// @f4 0x142bd6850
namespace ns_atexit_MenuModeHandler_MenuListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MenuModeCounterChangedEvent_vftable;
extern void* MenuModeHandler_MenuListener;

void atexit_MenuModeHandler_MenuListener()
{
    MenuModeHandler_MenuListener = &BSTEventSink_MenuModeCounterChangedEvent_vftable;
}
}   // namespace ns_atexit_MenuModeHandler_MenuListener

// @f4 0x142bd6860
namespace ns_atexit_NonHighlightSpeech {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSISoundCategory_vftable;
extern void* NonHighlightSpeech;

void atexit_NonHighlightSpeech()
{
    NonHighlightSpeech = &BSISoundCategory_vftable;
}
}   // namespace ns_atexit_NonHighlightSpeech

// @f4 0x142bd6870
namespace ns_atexit_PlayerOPMMgr_OPMArray {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray PlayerOPMMgr_OPMArray;
void BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_PlayerOPMMgr_OPMArray()
{
    if (PlayerOPMMgr_OPMArray.heap.data) {
        BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_DestructItems(&PlayerOPMMgr_OPMArray, 0, PlayerOPMMgr_OPMArray.base.size);
        PlayerOPMMgr_OPMArray.heap.Deallocate();
        PlayerOPMMgr_OPMArray.base.size = 0;
    }
    BSTArrayBase_dtor(&PlayerOPMMgr_OPMArray.base);
    BSTArrayHeapAllocator_dtor(&PlayerOPMMgr_OPMArray.heap);
}
}   // namespace ns_atexit_PlayerOPMMgr_OPMArray

// @f4 0x142bd68d0
namespace ns_atexit_MenuModeHandler_PausableUICats {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuModeHandler_PausableUICats_at_8;
void BSTScatterTableBase_dtor_TESAudio_2(void *object);

void atexit_MenuModeHandler_PausableUICats() { BSTScatterTableBase_dtor_TESAudio_2(&MenuModeHandler_PausableUICats_at_8); }
}   // namespace ns_atexit_MenuModeHandler_PausableUICats

// @f4 0x142bd68e0
namespace ns_atexit_MenuModeHandler_PausesRadio {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuModeHandler_PausesRadio_at_8;
void BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(void *object);

void atexit_MenuModeHandler_PausesRadio() { BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(&MenuModeHandler_PausesRadio_at_8); }
}   // namespace ns_atexit_MenuModeHandler_PausesRadio

// @f4 0x142bd68f0
namespace ns_atexit_MenuModeHandler_PlayerIgnoresMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuModeHandler_PlayerIgnoresMenu_at_8;
void BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(void *object);

void atexit_MenuModeHandler_PlayerIgnoresMenu() { BSTScatterTableBase_dtor_TESScriptFunctions_Console_2(&MenuModeHandler_PlayerIgnoresMenu_at_8); }
}   // namespace ns_atexit_MenuModeHandler_PlayerIgnoresMenu

// @f4 0x142bd6900
namespace ns_atexit_TESAudio_RepeaterMap {
extern unsigned char TESAudio_UpdateRepeaterRefs_data[];
void BSTScatterTableBase_KillTable_TESAudio_2(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_TESAudio_2(void*);
void BSTScatterTableKernel_NoOpFunctor_TESAudio_2();

void atexit_TESAudio_RepeaterMap()
{
    BSTScatterTableBase_KillTable_TESAudio_2(TESAudio_UpdateRepeaterRefs_data, BSTScatterTableKernel_NoOpFunctor_TESAudio_2, 1);
    BSTScatterTableKernel_dtor_TESAudio_2(TESAudio_UpdateRepeaterRefs_data);
}
}   // namespace ns_atexit_TESAudio_RepeaterMap

// @f4 0x142bd6930
namespace ns_atexit_TESAudio_SnapQueue {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray TESAudio_SnapQueue;
void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_TESAudio_SnapQueue()
{
    if (TESAudio_SnapQueue.heap.data) {
        BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_DestructItems(&TESAudio_SnapQueue, 0, TESAudio_SnapQueue.base.size);
        TESAudio_SnapQueue.heap.Deallocate();
        TESAudio_SnapQueue.base.size = 0;
    }
    BSTArrayBase_dtor(&TESAudio_SnapQueue.base);
    BSTArrayHeapAllocator_dtor(&TESAudio_SnapQueue.heap);
}
}   // namespace ns_atexit_TESAudio_SnapQueue

// @f4 0x142bd6990
namespace ns_atexit_TESAudio_SnapTransitionM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char lambda_b8533e12_operator_call_data;
void BSTScatterTableBase_dtor_TESAudio_3(void *object);

void atexit_TESAudio_SnapTransitionM() { BSTScatterTableBase_dtor_TESAudio_3(&lambda_b8533e12_operator_call_data); }
}   // namespace ns_atexit_TESAudio_SnapTransitionM

// @f4 0x142bd69a0
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_SpeakingA {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Shared state with an intrusive count in its first field; torn down by TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor.
struct SharedState
{
    volatile long refCount;
};

void TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor(SharedState* state);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Counted pointer to a shared state.
struct SharedStatePointer
{
    SharedState* state;

    ~SharedStatePointer()
    {
        SharedState* held = state;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
        {
            TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor(held);
            GameHeapFree(held);
        }
    }
};

// BSTArray<SharedStatePointer>.
struct SharedStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SharedStatePointer* items() const { return static_cast<SharedStatePointer*>(data); }
};

extern SharedStateArray TESAudio_VoiceCategoryMgmt_SpeakingA;

// Exit-time destructor of the global array: releases every element, frees the block, then runs the base destructors.
void atexit_TESAudio_VoiceCategoryMgmt_SpeakingA()
{
    if (TESAudio_VoiceCategoryMgmt_SpeakingA.data)
    {
        SharedStatePointer* elements = TESAudio_VoiceCategoryMgmt_SpeakingA.items();
        uint32_t count = TESAudio_VoiceCategoryMgmt_SpeakingA.size;
        for (uint32_t index = 0; index < count; ++index)
            elements[index].~SharedStatePointer();
        TESAudio_VoiceCategoryMgmt_SpeakingA.Deallocate();
        TESAudio_VoiceCategoryMgmt_SpeakingA.size = 0;
    }
    BSTArrayBase_dtor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
    BSTArrayHeapAllocator_dtor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_SpeakingA

// @f4 0x142bd6a60
namespace ns_atexit_PlayerOPMMgr_TheHotloadRefresher {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BGSHotloadCompletedEvent_vftable;
extern void* PlayerOPMMgr_TheHotloadRefresher;

void atexit_PlayerOPMMgr_TheHotloadRefresher()
{
    PlayerOPMMgr_TheHotloadRefresher = &BSTEventSink_BGSHotloadCompletedEvent_vftable;
}
}   // namespace ns_atexit_PlayerOPMMgr_TheHotloadRefresher

// @f4 0x142bd6a70
namespace ns_atexit_bRegionSoundsEnabled {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "bRegionSoundsEnabled:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bRegionSoundsEnabled_2;

void SettingDestructor_bRegionSoundsEnabled_Audio()
{
    bRegionSoundsEnabled_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&bRegionSoundsEnabled_2);

    Setting_dtor(&bRegionSoundsEnabled_2);
}
}   // namespace ns_atexit_bRegionSoundsEnabled

// @f4 0x142bd6ab0
namespace ns_atexit_fASFadeInTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fASFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fASFadeInTime_2;

void SettingDestructor_fASFadeInTime_Audio()
{
    fASFadeInTime_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fASFadeInTime_2);

    Setting_dtor(&fASFadeInTime_2);
}
}   // namespace ns_atexit_fASFadeInTime

// @f4 0x142bd6af0
namespace ns_atexit_fASFadeOutTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fASFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fASFadeOutTime_2;

void SettingDestructor_fASFadeOutTime_Audio()
{
    fASFadeOutTime_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fASFadeOutTime_2);

    Setting_dtor(&fASFadeOutTime_2);
}
}   // namespace ns_atexit_fASFadeOutTime

// @f4 0x142bd6b30
namespace ns_atexit_fASWeatherFadeInSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fASWeatherFadeInSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fASWeatherFadeInSecs_2;

void SettingDestructor_fASWeatherFadeInSecs_Audio()
{
    fASWeatherFadeInSecs_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fASWeatherFadeInSecs_2);

    Setting_dtor(&fASWeatherFadeInSecs_2);
}
}   // namespace ns_atexit_fASWeatherFadeInSecs

// @f4 0x142bd6b70
namespace ns_atexit_fASWeatherFadeOutSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fASWeatherFadeOutSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fASWeatherFadeOutSecs_2;

void SettingDestructor_fASWeatherFadeOutSecs_Audio()
{
    fASWeatherFadeOutSecs_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fASWeatherFadeOutSecs_2);

    Setting_dtor(&fASWeatherFadeOutSecs_2);
}
}   // namespace ns_atexit_fASWeatherFadeOutSecs

// @f4 0x142bd6bb0
namespace ns_atexit_TESAudio_fAudioMasterVolume {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fAudioMasterVolume:AudioMenu" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_fAudioMasterVolume;

void SettingDestructor_fAudioMasterVolume_AudioMenu()
{
    TESAudio_fAudioMasterVolume = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&TESAudio_fAudioMasterVolume);

    Setting_dtor(&TESAudio_fAudioMasterVolume);
}
}   // namespace ns_atexit_TESAudio_fAudioMasterVolume

// @f4 0x142bd6bf0
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fDialogueDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs;

void SettingDestructor_fDialogueDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs

// @f4 0x142bd6c30
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fInterestingDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs;

void SettingDestructor_fInterestingDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs

// @f4 0x142bd6c70
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fInterestingHighlightRadius:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius;

void SettingDestructor_fInterestingHighlightRadius_Audio()
{
    TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius

// @f4 0x142bd6cb0
namespace ns_atexit_fMenuModeFadeInTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fMenuModeFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fMenuModeFadeInTime_2;

void SettingDestructor_fMenuModeFadeInTime_Audio()
{
    fMenuModeFadeInTime_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fMenuModeFadeInTime_2);

    Setting_dtor(&fMenuModeFadeInTime_2);
}
}   // namespace ns_atexit_fMenuModeFadeInTime

// @f4 0x142bd6cf0
namespace ns_atexit_fMenuModeFadeOutTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fMenuModeFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fMenuModeFadeOutTime_2;

void SettingDestructor_fMenuModeFadeOutTime_Audio()
{
    fMenuModeFadeOutTime_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fMenuModeFadeOutTime_2);

    Setting_dtor(&fMenuModeFadeOutTime_2);
}
}   // namespace ns_atexit_fMenuModeFadeOutTime

// @f4 0x142bd6d30
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fNearbyDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs;

void SettingDestructor_fNearbyDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs

// @f4 0x142bd6d70
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fNearbyHighlightRadius:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius;

void SettingDestructor_fNearbyHighlightRadius_Audio()
{
    TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius

// @f4 0x142bd6db0
namespace ns_atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fNonDialogVoiceDuckingFadeIn:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn;

void SettingDestructor_fNonDialogVoiceDuckingFadeIn_Audio()
{
    TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);

    Setting_dtor(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);
}
}   // namespace ns_atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn

// @f4 0x142bd6df0
namespace ns_atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fNonDialogVoiceDuckingFadeOut:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut;

void SettingDestructor_fNonDialogVoiceDuckingFadeOut_Audio()
{
    TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);

    Setting_dtor(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);
}
}   // namespace ns_atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut

// @f4 0x142bd6e30
namespace ns_atexit_fRegionLoopFadeInTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionLoopFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionLoopFadeInTime_2;

void SettingDestructor_fRegionLoopFadeInTime_Audio()
{
    fRegionLoopFadeInTime_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionLoopFadeInTime_2);

    Setting_dtor(&fRegionLoopFadeInTime_2);
}
}   // namespace ns_atexit_fRegionLoopFadeInTime

// @f4 0x142bd6e70
namespace ns_atexit_fRegionLoopFadeOutTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionLoopFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionLoopFadeOutTime_2;

void SettingDestructor_fRegionLoopFadeOutTime_Audio()
{
    fRegionLoopFadeOutTime_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionLoopFadeOutTime_2);

    Setting_dtor(&fRegionLoopFadeOutTime_2);
}
}   // namespace ns_atexit_fRegionLoopFadeOutTime

// @f4 0x142bd6eb0
namespace ns_atexit_fRegionSoundPlacementBase {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionRandomSoundPlacementBase:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionSoundPlacementBase;

void SettingDestructor_fRegionRandomSoundPlacementBase_Audio()
{
    fRegionSoundPlacementBase = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionSoundPlacementBase);

    Setting_dtor(&fRegionSoundPlacementBase);
}
}   // namespace ns_atexit_fRegionSoundPlacementBase

// @f4 0x142bd6ef0
namespace ns_atexit_fRegionSoundPlacementRandomOffset {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionSoundPlacementRandomOffset:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionSoundPlacementRandomOffset_2;

void SettingDestructor_fRegionSoundPlacementRandomOffset_Audio()
{
    fRegionSoundPlacementRandomOffset_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionSoundPlacementRandomOffset_2);

    Setting_dtor(&fRegionSoundPlacementRandomOffset_2);
}
}   // namespace ns_atexit_fRegionSoundPlacementRandomOffset

// @f4 0x142bd6f30
namespace ns_atexit_fRegionSoundPlacementZOffset {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionSoundPlacementZOffset:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionSoundPlacementZOffset_2;

void SettingDestructor_fRegionSoundPlacementZOffset_Audio()
{
    fRegionSoundPlacementZOffset_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionSoundPlacementZOffset_2);

    Setting_dtor(&fRegionSoundPlacementZOffset_2);
}
}   // namespace ns_atexit_fRegionSoundPlacementZOffset

// @f4 0x142bd6f70
namespace ns_atexit_fReverbTransitionTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fReverbTransitionTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fReverbTransitionTime_2;

void SettingDestructor_fReverbTransitionTime_Audio()
{
    fReverbTransitionTime_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fReverbTransitionTime_2);

    Setting_dtor(&fReverbTransitionTime_2);
}
}   // namespace ns_atexit_fReverbTransitionTime

// @f4 0x142bd6fb0
namespace ns_atexit_TESAudio_fSnapshotTransitionSecsDefault {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSnapshotTransitionSecsDefault:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_fSnapshotTransitionSecsDefault;

void SettingDestructor_fSnapshotTransitionSecsDefault_Audio()
{
    TESAudio_fSnapshotTransitionSecsDefault = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_fSnapshotTransitionSecsDefault);

    Setting_dtor(&TESAudio_fSnapshotTransitionSecsDefault);
}
}   // namespace ns_atexit_TESAudio_fSnapshotTransitionSecsDefault

// @f4 0x142bd6ff0
namespace ns_atexit_TESAudio_fSnapshotTransitionSecsQuick {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSnapshotTransitionSecsQuick:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_fSnapshotTransitionSecsQuick;

void SettingDestructor_fSnapshotTransitionSecsQuick_Audio()
{
    TESAudio_fSnapshotTransitionSecsQuick = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_fSnapshotTransitionSecsQuick);

    Setting_dtor(&TESAudio_fSnapshotTransitionSecsQuick);
}
}   // namespace ns_atexit_TESAudio_fSnapshotTransitionSecsQuick

// @f4 0x142bd7030
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fVoiceCategoryChangeFadeSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs;

void SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs

// @f4 0x142bd7070
namespace ns_atexit_BSTSingletonImplicit_instance_TESAudio {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSTEventSink_BGSActorCellEvent_vftable[];
extern unsigned char BSTEventSink_BGSActorDeathEvent_vftable[];
extern void* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance;
extern void* instance_at_8_TESAudio;

void* atexit_BSTSingletonImplicit_instance_TESAudio()
{
    instance_at_8_TESAudio = BSTEventSink_BGSActorDeathEvent_vftable;
    BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance = BSTEventSink_BGSActorCellEvent_vftable;
    return BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_TESAudio

// @f4 0x142bd7090
namespace ns_atexit_uAudioThreadSleepTimeGameMode {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "uAudioThreadSleepTimeGameMode:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uAudioThreadSleepTimeGameMode_2;

void SettingDestructor_uAudioThreadSleepTimeGameMode_Audio()
{
    uAudioThreadSleepTimeGameMode_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&uAudioThreadSleepTimeGameMode_2);

    Setting_dtor(&uAudioThreadSleepTimeGameMode_2);
}
}   // namespace ns_atexit_uAudioThreadSleepTimeGameMode

// @f4 0x142bd70d0
namespace ns_atexit_uAudioThreadSleepTimeMenuMode {
struct IniSetting
{
    const void* const* dispatch;
};

struct IniSettingCollection;

struct IniSettingCollectionDispatch
{
    void (*otherMethods[2])();
    void (*remove)(IniSettingCollection* collection, IniSetting* setting);
};

struct IniSettingCollection
{
    const IniSettingCollectionDispatch* dispatch;
};

extern const void* const SettingT_INISettingCollection_vftable[];
extern IniSetting uAudioThreadSleepTimeMenuMode_2;
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(IniSetting* setting);

void atexit_uAudioThreadSleepTimeMenuMode()
{
    uAudioThreadSleepTimeMenuMode_2.dispatch = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    IniSettingCollection* collection = SettingT_INISettingCollection_pCollection;
    collection->dispatch->remove(collection, &uAudioThreadSleepTimeMenuMode_2);
    Setting_dtor(&uAudioThreadSleepTimeMenuMode_2);
}
}   // namespace ns_atexit_uAudioThreadSleepTimeMenuMode

// @f4 0x142bd7110
namespace ns_atexit_uRegionSoundsAllowedPerUpdate {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "uRegionSoundsAllowedPerUpdate:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uRegionSoundsAllowedPerUpdate_2;

void SettingDestructor_uRegionSoundsAllowedPerUpdate_Audio()
{
    uRegionSoundsAllowedPerUpdate_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&uRegionSoundsAllowedPerUpdate_2);

    Setting_dtor(&uRegionSoundsAllowedPerUpdate_2);
}
}   // namespace ns_atexit_uRegionSoundsAllowedPerUpdate

// @f4 0x142bd7150
namespace ns_atexit_uWeaponSoundOverlapFadeMSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "uWeaponSoundOverlapFadeMSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uWeaponSoundOverlapFadeMSecs_2;

void SettingDestructor_uWeaponSoundOverlapFadeMSecs_Audio()
{
    uWeaponSoundOverlapFadeMSecs_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&uWeaponSoundOverlapFadeMSecs_2);

    Setting_dtor(&uWeaponSoundOverlapFadeMSecs_2);
}
}   // namespace ns_atexit_uWeaponSoundOverlapFadeMSecs
