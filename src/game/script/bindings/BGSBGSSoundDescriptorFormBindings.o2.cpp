// Functions of game/script/bindings/BGSBGSSoundDescriptorFormBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfb0c0
namespace ns_atexit_GameScript_bScriptSoundsEnabled {
// Vftable of SettingT<INISettingCollection>.  // src: PDB 1.10.155
extern const unsigned char SettingT_INISettingCollection_vftable[];

struct Setting
{
    const unsigned char* vftable; // 0x00
};

// GameScript::anonymous namespace::bScriptSoundsEnabled  // src: PDB 1.10.155
extern Setting GameScript_bScriptSoundsEnabled;

// SettingT<INISettingCollection>::InitCollection  // src: PDB 1.10.155
extern void SettingT_INISettingCollection_InitCollection(void);
// Setting::~Setting  // src: PDB 1.10.155
extern void Setting_dtor(Setting* setting);

struct Collection
{
    virtual void unk0() = 0;                   // 0x00
    virtual void unk1() = 0;                   // 0x08
    virtual void Remove(Setting* setting) = 0; // 0x10
};

// SettingT<INISettingCollection>::pCollection  // src: PDB 1.10.155
extern Collection* SettingT_INISettingCollection_pCollection;

// GameScript::anonymous namespace::dynamic atexit destructor for
// 'bScriptSoundsEnabled'  // src: PDB 1.10.155
void atexit_GameScript_bScriptSoundsEnabled(void)
{
    GameScript_bScriptSoundsEnabled.vftable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&GameScript_bScriptSoundsEnabled);
    Setting_dtor(&GameScript_bScriptSoundsEnabled);
}
}   // namespace ns_atexit_GameScript_bScriptSoundsEnabled

// @f4 0x142bfb100
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142bfb110
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142bfb120
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142bfb130
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundDescriptorFormBindings

// @f4 0x142bfb140
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundDescriptorFormBindings
