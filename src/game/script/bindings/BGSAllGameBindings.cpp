// Functions of game/script/bindings/BGSAllGameBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x1413e6bc0  game/script/bindings/BGSAllGameBindings.cpp:18
struct ScriptVirtualMachine;

extern void GameScript_BindTESFormTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindAlchemyItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSActionTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSAssociationTypeTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSComponentTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSConstructibleObjectTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSEncounterZoneTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSExplosionTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSHazardTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSHeadPartTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSIdleMarkerTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSImpactDataSetTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSInstanceNamingRulesTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSKeywordTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocationTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocationRefTypeTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMessageTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMusicTypeTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSNoteTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSOutfitTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSProjectileTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSReferenceEffectTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSceneTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSShaderParticleGeometryDataTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundCategoryTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundCategorySnapshotTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundOutputTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSTerminalTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSTalkingActivatorTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSTextureSetTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSVoiceTypeTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindEffectSettingTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindEnchantmentItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindIngredientItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindSpellItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindScrollItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESAmmoTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESClassTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESCombatStyleTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESEffectShaderTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFactionTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFloraTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFurnitureTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESGlobalTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESIdleFormTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESImageSpaceModifierTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESKeyTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevCharacterTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevSpellTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESNPCTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectACTITypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectARMOTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectBOOKTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectCELLTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectCONTTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectDOORTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectLIGHTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectMISCTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectREFRTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectSTATTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectWEAPTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESPackageTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESQuestTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESRaceTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESShoutTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundDescriptorFormTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESSoulGemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESTopicTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESTopicInfoTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESWordOfPowerTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActorTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSBaseAliasTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSRefAliasTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSRefCollectionAliasTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocAliasTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindListFormTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActiveEffectTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESWeatherTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSPerkTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESWorldSpaceTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMovableStaticTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBSInputEnableLayerTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActorValueTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindObjectModTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSCameraShotTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindScriptObjectToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindGameToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindUtilityToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindDebugToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindMathToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFormToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectMISCToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSInstanceNamingRulesToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSKeywordToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocationToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMessageToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMusicTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSReferenceEffectToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSceneToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSShaderParticleGeometryDataToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundCategoryToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundCategorySnapshotToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSTerminalToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindEffectSettingToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESEffectShaderToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFactionToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFurnitureToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESGlobalToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESImageSpaceModifierToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevCharacterToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevSpellToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESNPCToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectACTIToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectCELLToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectREFRToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectWEAPToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESPackageToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESQuestToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundDescriptorFormToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESTopicToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESTopicInfoToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActorToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSBaseAliasToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSRefAliasToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSRefCollectionAliasToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocAliasToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindListFormToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindSpellItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindScrollItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActiveEffectToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESWeatherToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSPerkToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindIngredientItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindAlchemyItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindEnchantmentItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSEncounterZoneToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBSInputEnableLayerToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActorValueToScript(ScriptVirtualMachine** vm);

void GameScript_BindEverythingToScript(ScriptVirtualMachine** apVM) {
    GameScript_BindTESFormTypeToScript(apVM);
    GameScript_BindAlchemyItemTypeToScript(apVM);
    GameScript_BindBGSActionTypeToScript(apVM);
    GameScript_BindBGSAssociationTypeTypeToScript(apVM);
    GameScript_BindBGSComponentTypeToScript(apVM);
    GameScript_BindBGSConstructibleObjectTypeToScript(apVM);
    GameScript_BindBGSEncounterZoneTypeToScript(apVM);
    GameScript_BindBGSExplosionTypeToScript(apVM);
    GameScript_BindBGSHazardTypeToScript(apVM);
    GameScript_BindBGSHeadPartTypeToScript(apVM);
    GameScript_BindBGSIdleMarkerTypeToScript(apVM);
    GameScript_BindBGSImpactDataSetTypeToScript(apVM);
    GameScript_BindBGSInstanceNamingRulesTypeToScript(apVM);
    GameScript_BindBGSKeywordTypeToScript(apVM);
    GameScript_BindBGSLocationTypeToScript(apVM);
    GameScript_BindBGSLocationRefTypeTypeToScript(apVM);
    GameScript_BindBGSMessageTypeToScript(apVM);
    GameScript_BindBGSMusicTypeTypeToScript(apVM);
    GameScript_BindBGSNoteTypeToScript(apVM);
    GameScript_BindBGSOutfitTypeToScript(apVM);
    GameScript_BindBGSProjectileTypeToScript(apVM);
    GameScript_BindBGSReferenceEffectTypeToScript(apVM);
    GameScript_BindBGSSceneTypeToScript(apVM);
    GameScript_BindBGSShaderParticleGeometryDataTypeToScript(apVM);
    GameScript_BindBGSSoundCategoryTypeToScript(apVM);
    GameScript_BindBGSSoundCategorySnapshotTypeToScript(apVM);
    GameScript_BindBGSSoundOutputTypeToScript(apVM);
    GameScript_BindBGSTerminalTypeToScript(apVM);
    GameScript_BindBGSTalkingActivatorTypeToScript(apVM);
    GameScript_BindBGSTextureSetTypeToScript(apVM);
    GameScript_BindBGSVoiceTypeTypeToScript(apVM);
    GameScript_BindEffectSettingTypeToScript(apVM);
    GameScript_BindEnchantmentItemTypeToScript(apVM);
    GameScript_BindIngredientItemTypeToScript(apVM);
    GameScript_BindSpellItemTypeToScript(apVM);
    GameScript_BindScrollItemTypeToScript(apVM);
    GameScript_BindTESAmmoTypeToScript(apVM);
    GameScript_BindTESClassTypeToScript(apVM);
    GameScript_BindTESCombatStyleTypeToScript(apVM);
    GameScript_BindTESEffectShaderTypeToScript(apVM);
    GameScript_BindTESFactionTypeToScript(apVM);
    GameScript_BindTESFloraTypeToScript(apVM);
    GameScript_BindTESFurnitureTypeToScript(apVM);
    GameScript_BindTESGlobalTypeToScript(apVM);
    GameScript_BindTESIdleFormTypeToScript(apVM);
    GameScript_BindTESImageSpaceModifierTypeToScript(apVM);
    GameScript_BindTESKeyTypeToScript(apVM);
    GameScript_BindTESLevCharacterTypeToScript(apVM);
    GameScript_BindTESLevItemTypeToScript(apVM);
    GameScript_BindTESLevSpellTypeToScript(apVM);
    GameScript_BindTESNPCTypeToScript(apVM);
    GameScript_BindTESObjectACTITypeToScript(apVM);
    GameScript_BindTESObjectARMOTypeToScript(apVM);
    GameScript_BindTESObjectBOOKTypeToScript(apVM);
    GameScript_BindTESObjectCELLTypeToScript(apVM);
    GameScript_BindTESObjectCONTTypeToScript(apVM);
    GameScript_BindTESObjectDOORTypeToScript(apVM);
    GameScript_BindTESObjectLIGHTypeToScript(apVM);
    GameScript_BindTESObjectMISCTypeToScript(apVM);
    GameScript_BindTESObjectREFRTypeToScript(apVM);
    GameScript_BindTESObjectSTATTypeToScript(apVM);
    GameScript_BindTESObjectWEAPTypeToScript(apVM);
    GameScript_BindTESPackageTypeToScript(apVM);
    GameScript_BindTESQuestTypeToScript(apVM);
    GameScript_BindTESRaceTypeToScript(apVM);
    GameScript_BindTESShoutTypeToScript(apVM);
    GameScript_BindBGSSoundDescriptorFormTypeToScript(apVM);
    GameScript_BindTESSoulGemTypeToScript(apVM);
    GameScript_BindTESTopicTypeToScript(apVM);
    GameScript_BindTESTopicInfoTypeToScript(apVM);
    GameScript_BindTESWordOfPowerTypeToScript(apVM);
    GameScript_BindActorTypeToScript(apVM);
    GameScript_BindBGSBaseAliasTypeToScript(apVM);
    GameScript_BindBGSRefAliasTypeToScript(apVM);
    GameScript_BindBGSRefCollectionAliasTypeToScript(apVM);
    GameScript_BindBGSLocAliasTypeToScript(apVM);
    GameScript_BindListFormTypeToScript(apVM);
    GameScript_BindActiveEffectTypeToScript(apVM);
    GameScript_BindTESWeatherTypeToScript(apVM);
    GameScript_BindBGSPerkTypeToScript(apVM);
    GameScript_BindTESWorldSpaceTypeToScript(apVM);
    GameScript_BindBGSMovableStaticTypeToScript(apVM);
    GameScript_BindBSInputEnableLayerTypeToScript(apVM);
    GameScript_BindActorValueTypeToScript(apVM);
    GameScript_BindObjectModTypeToScript(apVM);
    GameScript_BindBGSCameraShotTypeToScript(apVM);
    GameScript_BindScriptObjectToScript(apVM);
    GameScript_BindGameToScript(apVM);
    GameScript_BindUtilityToScript(apVM);
    GameScript_BindDebugToScript(apVM);
    GameScript_BindMathToScript(apVM);
    GameScript_BindTESFormToScript(apVM);
    GameScript_BindTESObjectMISCToScript(apVM);
    GameScript_BindBGSInstanceNamingRulesToScript(apVM);
    GameScript_BindBGSKeywordToScript(apVM);
    GameScript_BindBGSLocationToScript(apVM);
    GameScript_BindBGSMessageToScript(apVM);
    GameScript_BindBGSMusicTypeToScript(apVM);
    GameScript_BindBGSReferenceEffectToScript(apVM);
    GameScript_BindBGSSceneToScript(apVM);
    GameScript_BindBGSShaderParticleGeometryDataToScript(apVM);
    GameScript_BindBGSSoundCategoryToScript(apVM);
    GameScript_BindBGSSoundCategorySnapshotToScript(apVM);
    GameScript_BindBGSTerminalToScript(apVM);
    GameScript_BindEffectSettingToScript(apVM);
    GameScript_BindTESEffectShaderToScript(apVM);
    GameScript_BindTESFactionToScript(apVM);
    GameScript_BindTESFurnitureToScript(apVM);
    GameScript_BindTESGlobalToScript(apVM);
    GameScript_BindTESImageSpaceModifierToScript(apVM);
    GameScript_BindTESLevCharacterToScript(apVM);
    GameScript_BindTESLevItemToScript(apVM);
    GameScript_BindTESLevSpellToScript(apVM);
    GameScript_BindTESNPCToScript(apVM);
    GameScript_BindTESObjectACTIToScript(apVM);
    GameScript_BindTESObjectCELLToScript(apVM);
    GameScript_BindTESObjectREFRToScript(apVM);
    GameScript_BindTESObjectWEAPToScript(apVM);
    GameScript_BindTESPackageToScript(apVM);
    GameScript_BindTESQuestToScript(apVM);
    GameScript_BindBGSSoundDescriptorFormToScript(apVM);
    GameScript_BindTESTopicToScript(apVM);
    GameScript_BindTESTopicInfoToScript(apVM);
    GameScript_BindActorToScript(apVM);
    GameScript_BindBGSBaseAliasToScript(apVM);
    GameScript_BindBGSRefAliasToScript(apVM);
    GameScript_BindBGSRefCollectionAliasToScript(apVM);
    GameScript_BindBGSLocAliasToScript(apVM);
    GameScript_BindListFormToScript(apVM);
    GameScript_BindSpellItemToScript(apVM);
    GameScript_BindScrollItemToScript(apVM);
    GameScript_BindActiveEffectToScript(apVM);
    GameScript_BindTESWeatherToScript(apVM);
    GameScript_BindBGSPerkToScript(apVM);
    GameScript_BindIngredientItemToScript(apVM);
    GameScript_BindAlchemyItemToScript(apVM);
    GameScript_BindEnchantmentItemToScript(apVM);
    GameScript_BindBGSEncounterZoneToScript(apVM);
    GameScript_BindBSInputEnableLayerToScript(apVM);
    GameScript_BindActorValueToScript(apVM);
}

// @f4 0x1413e7040  game/script/bindings/BGSAllGameBindings.cpp:169
void GameScript_CleanupActorBindings(void*);
void GameScript_CleanupDebugBindings(void*);
void GameScript_CleanupTESObjectREFRBindings(void*);
void GameScript_CleanupTESQuestBindings(void*);
void GameScript_CleanupBGSSoundDescriptorFormBindings(void*);

void GameScript_CleanupAllBindings(void* apVM)
{
    GameScript_CleanupTESObjectREFRBindings(apVM);
    GameScript_CleanupActorBindings(apVM);
    GameScript_CleanupTESQuestBindings(apVM);
    GameScript_CleanupBGSSoundDescriptorFormBindings(apVM);
    GameScript_CleanupDebugBindings(apVM);
}

// @f4 0x1413e7080  game/script/bindings/BGSAllGameBindings.cpp:180
void GameScript_ClearTESObjectREFRBindingData();

void GameScript_ClearAllBindingData(void)
{
    GameScript_ClearTESObjectREFRBindingData();
    return;
}

// @f4 0x1413e7090  game/script/bindings/BGSAllGameBindings.cpp:187
void GameScript_SaveTESObjectREFRBindingData();

void GameScript_SaveAllBindingData(void)
{
    GameScript_SaveTESObjectREFRBindingData();
    return;
}

// @f4 0x1413e70a0  game/script/bindings/BGSAllGameBindings.cpp:195
void GameScript_LoadTESObjectREFRBindingData();

void GameScript_LoadAllBindingData(void)
{
    GameScript_LoadTESObjectREFRBindingData();
    return;
}

// @f4 0x142ad9bc0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSAllGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSAllGameBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings

// @f4 0x142ad9bf0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings {
extern unsigned char sEmptyStateNameC_BGSAllGameBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSAllGameBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings

// @f4 0x142ad9c20  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSAllGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSAllGameBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings

// @f4 0x142ad9c50  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSAllGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSAllGameBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings);
}

// @f4 0x142ad9c80  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSAllGameBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSAllGameBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings

// @f4 0x142bf9b60
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSAllGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings

// @f4 0x142bf9b70
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSAllGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings

// @f4 0x142bf9b80
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSAllGameBindings); }

// @f4 0x142bf9b90
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings() { BSFixedString_dtor(&sStateVarNameC_BGSAllGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings

// @f4 0x142bf9ba0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSAllGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings
