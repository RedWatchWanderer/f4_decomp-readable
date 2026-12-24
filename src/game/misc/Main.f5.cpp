// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa0bc0
namespace ns_init_fAudioRumblePowerAttackAdj {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fAudioRumblePowerAttackAdj_2;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fAudioRumblePowerAttackAdj_audio();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAudioRumblePowerAttackAdj()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fAudioRumblePowerAttackAdj_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fAudioRumblePowerAttackAdj_audio);
}
}   // namespace ns_init_fAudioRumblePowerAttackAdj

// @f4 0x142aa0c50
namespace ns_init_fDefaultMasterVolume {
// src: PC_PDB_2019 0x142aa0c50: fDefaultMasterVolume. One definition, two functions: its dynamic initializer 0x142aa0c50 and its atexit
// destructor 0x142bda830.
SettingT<INISettingCollection> fDefaultMasterVolume("fDefaultMasterVolume:Audio", 1.0f);
}   // namespace ns_init_fDefaultMasterVolume

// @f4 0x142aa0cc0
namespace ns_init_fHavokTauRatio {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fHavokTauRatio();
extern "C" uint8_t fHavokTauRatio_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fHavokTauRatio_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fHavokTauRatio);
}
}   // namespace ns_init_fHavokTauRatio

// @f4 0x142aa0d30
namespace ns_init_fLODFadeOutActorMultCity {
// src: PC_PDB_2019 0x142aa0d30: fLODFadeOutActorMultCity. One definition, two functions: its dynamic initializer 0x142aa0d30 and its atexit
// destructor 0x142bda8b0.
SettingT<INISettingCollection> fLODFadeOutActorMultCity("fLODFadeOutActorMultCity:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutActorMultCity

// @f4 0x142aa0da0
namespace ns_init_fLODFadeOutActorMultComplex {
// src: PC_PDB_2019 0x142aa0da0: fLODFadeOutActorMultComplex. One definition, two functions: its dynamic initializer 0x142aa0da0 and its atexit
// destructor 0x142bda8f0.
SettingT<INISettingCollection> fLODFadeOutActorMultComplex("fLODFadeOutActorMultComplex:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutActorMultComplex

// @f4 0x142aa0e10
namespace ns_init_fLODFadeOutActorMultInterior {
// src: PC_PDB_2019 0x142aa0e10: fLODFadeOutActorMultInterior. One definition, two functions: its dynamic initializer 0x142aa0e10 and its atexit
// destructor 0x142bda930.
SettingT<INISettingCollection> fLODFadeOutActorMultInterior("fLODFadeOutActorMultInterior:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutActorMultInterior

// @f4 0x142aa0e80
namespace ns_init_fLODFadeOutItemMultCity {
// src: PC_PDB_2019 0x142aa0e80: fLODFadeOutItemMultCity. One definition, two functions: its dynamic initializer 0x142aa0e80 and its atexit
// destructor 0x142bda970.
SettingT<INISettingCollection> fLODFadeOutItemMultCity("fLODFadeOutItemMultCity:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutItemMultCity

// @f4 0x142aa0ef0
namespace ns_init_fLODFadeOutItemMultComplex {
// src: PC_PDB_2019 0x142aa0ef0: fLODFadeOutItemMultComplex. One definition, two functions: its dynamic initializer 0x142aa0ef0 and its atexit
// destructor 0x142bda9b0.
SettingT<INISettingCollection> fLODFadeOutItemMultComplex("fLODFadeOutItemMultComplex:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutItemMultComplex

// @f4 0x142aa0f60
namespace ns_init_fLODFadeOutItemMultInterior {
// src: PC_PDB_2019 0x142aa0f60: fLODFadeOutItemMultInterior. One definition, two functions: its dynamic initializer 0x142aa0f60 and its atexit
// destructor 0x142bda9f0.
SettingT<INISettingCollection> fLODFadeOutItemMultInterior("fLODFadeOutItemMultInterior:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutItemMultInterior

// @f4 0x142aa0fd0
namespace ns_init_fLODFadeOutObjectMultCity {
// src: PC_PDB_2019 0x142aa0fd0: fLODFadeOutObjectMultCity. One definition, two functions: its dynamic initializer 0x142aa0fd0 and its atexit
// destructor 0x142bdaa30.
SettingT<INISettingCollection> fLODFadeOutObjectMultCity("fLODFadeOutObjectMultCity:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutObjectMultCity

// @f4 0x142aa1040
namespace ns_init_fLODFadeOutObjectMultComplex {
// src: PC_PDB_2019 0x142aa1040: fLODFadeOutObjectMultComplex. One definition, two functions: its dynamic initializer 0x142aa1040 and its atexit
// destructor 0x142bdaa70.
SettingT<INISettingCollection> fLODFadeOutObjectMultComplex("fLODFadeOutObjectMultComplex:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutObjectMultComplex

// @f4 0x142aa10b0
namespace ns_init_fLODFadeOutObjectMultInterior {
// src: PC_PDB_2019 0x142aa10b0: fLODFadeOutObjectMultInterior. One definition, two functions: its dynamic initializer 0x142aa10b0 and its atexit
// destructor 0x142bdaab0.
SettingT<INISettingCollection> fLODFadeOutObjectMultInterior("fLODFadeOutObjectMultInterior:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutObjectMultInterior

// @f4 0x142aa1120
namespace ns_init_fLODLandDropAmount {
// src: PC_PDB_2019 0x142aa1120: fLODLandDropAmount. One definition, two functions: its dynamic initializer 0x142aa1120 and its atexit
// destructor 0x142bdaaf0.
SettingT<INISettingCollection> fLODLandDropAmount("fLODLandDropAmount:LOD", 230.0f);
}   // namespace ns_init_fLODLandDropAmount

// @f4 0x142aa1190
namespace ns_init_fLODLandVerticalBias {
// src: PC_PDB_2019 0x142aa1190: fLODLandVerticalBias. One definition, two functions: its dynamic initializer 0x142aa1190 and its atexit
// destructor 0x142bdab30.
SettingT<INISettingCollection> fLODLandVerticalBias("fLODLandVerticalBias:LOD", 0.0f);
}   // namespace ns_init_fLODLandVerticalBias

// @f4 0x142aa1200
namespace ns_init_fLODTreeMipMapLODBiasINI {
// src: PC_PDB_2019 0x142aa1200: fLODTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1200 and its atexit
// destructor 0x142bdab70.
SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI("fLODTreeMipMapLODBias:SpeedTree", -0.75f);
}   // namespace ns_init_fLODTreeMipMapLODBiasINI

// @f4 0x142aa1270
namespace ns_init_fLocalTreeMipMapLODBiasINI {
// src: PC_PDB_2019 0x142aa1270: fLocalTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1270 and its atexit
// destructor 0x142bdabb0.
SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI("fLocalTreeMipMapLODBias:SpeedTree", -0.25f);
}   // namespace ns_init_fLocalTreeMipMapLODBiasINI

// @f4 0x142aa12e0
namespace ns_init_fMaxActorVegetationCollisionDistance {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMaxActorVegetationCollisionDistance();
extern "C" uint8_t fMaxActorVegetationCollisionDistance_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMaxActorVegetationCollisionDistance_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fMaxActorVegetationCollisionDistance);
}
}   // namespace ns_init_fMaxActorVegetationCollisionDistance

// @f4 0x142aa1390
namespace ns_init_fMaxFocusShadowMapDistance {
// src: PC_PDB_2019 0x142aa1390: fMaxFocusShadowMapDistance. One definition, two functions: its dynamic initializer 0x142aa1390 and its atexit
// destructor 0x142bdac30.
SettingT<INIPrefSettingCollection> fMaxFocusShadowMapDistance("fMaxFocusShadowMapDistance:Display", 450.0f);
}   // namespace ns_init_fMaxFocusShadowMapDistance

// @f4 0x142aa1400
namespace ns_init_fPlayerFlyMountCellUpdateCustomGridCenterSpeed {
// src: PC_PDB_2019 0x142aa1400: fPlayerFlyMountCellUpdateCustomGridCenterSpeed. One definition, two functions: its dynamic initializer 0x142aa1400 and its atexit
// destructor 0x142bdac70.
SettingT<INISettingCollection> fPlayerFlyMountCellUpdateCustomGridCenterSpeed("fPlayerFlyMountCellUpdateCustomGridCenterSpeed:General", 600.0f);
}   // namespace ns_init_fPlayerFlyMountCellUpdateCustomGridCenterSpeed

// @f4 0x142aa1470
namespace ns_init_fPlayerFlyMountMinSpeed {
// src: PC_PDB_2019 0x142aa1470: fPlayerFlyMountMinSpeed. One definition, two functions: its dynamic initializer 0x142aa1470 and its atexit
// destructor 0x142bdacb0.
SettingT<INISettingCollection> fPlayerFlyMountMinSpeed("fPlayerFlyMountMinSpeed:General", 0.4f);
}   // namespace ns_init_fPlayerFlyMountMinSpeed

// @f4 0x142aa14e0
namespace ns_init_fScopeScissorAmount {
// src: PC_PDB_2019 0x142aa14e0: fScopeScissorAmount. One definition, two functions: its dynamic initializer 0x142aa14e0 and its atexit
// destructor 0x142bdacf0.
SettingT<INISettingCollection> fScopeScissorAmount("fScopeScissorAmount:Display", 0.3f);
}   // namespace ns_init_fScopeScissorAmount

// @f4 0x142aa1590
namespace ns_init_fTaskQueueBudgetMS {
// src: PC_PDB_2019 0x142aa1590: fTaskQueueBudgetMS. One definition, two functions: its dynamic initializer 0x142aa1590 and its atexit
// destructor 0x142bdad30.
SettingT<INISettingCollection> fTaskQueueBudgetMS("fTaskQueueBudgetMS:General", 5.0f);
}   // namespace ns_init_fTaskQueueBudgetMS

// @f4 0x142aa1600
namespace ns_init_fVegetationCollisionActorBaseInfluence {
// src: PC_PDB_2019 0x142aa1600: fVegetationCollisionActorBaseInfluence. One definition, two functions: its dynamic initializer 0x142aa1600 and its atexit
// destructor 0x142bdad70.
SettingT<INISettingCollection> fVegetationCollisionActorBaseInfluence("fVegetationCollisionActorBaseInfluence:General", 1.5f);
}   // namespace ns_init_fVegetationCollisionActorBaseInfluence

// @f4 0x142aa1670
namespace ns_init_fVegetationCollisionPAMultiplier {
// src: PC_PDB_2019 0x142aa1670: fVegetationCollisionPAMultiplier. One definition, two functions: its dynamic initializer 0x142aa1670 and its atexit
// destructor 0x142bdadb0.
SettingT<INISettingCollection> fVegetationCollisionPAMultiplier("fVegetationCollisionPAMultiplier:General", 0.5f);
}   // namespace ns_init_fVegetationCollisionPAMultiplier

// @f4 0x142aa16e0
namespace ns_init_fVegetationCollisionRunningAttenuation {
// src: PC_PDB_2019 0x142aa16e0: fVegetationCollisionRunningAttenuation. One definition, two functions: its dynamic initializer 0x142aa16e0 and its atexit
// destructor 0x142bdadf0.
SettingT<INISettingCollection> fVegetationCollisionRunningAttenuation("fVegetationCollisionRunningAttenuation:General", 0.2f);
}   // namespace ns_init_fVegetationCollisionRunningAttenuation
