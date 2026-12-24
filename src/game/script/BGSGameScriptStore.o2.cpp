// Functions of game/script/BGSGameScriptStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142ad47e0
namespace ns_init_GameScript_kScriptID {
extern unsigned char GameScript_kScriptID[];
void BSResource_ID_ctor_char(void*, const char*);

void init_GameScript_kScriptID()
{
    BSResource_ID_ctor_char(GameScript_kScriptID, ".pex");
}
}   // namespace ns_init_GameScript_kScriptID

// @f4 0x142ad4800
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptStore;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptStore, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore

// @f4 0x142ad4830
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptStore[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptStore, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore

// @f4 0x142ad4860
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptStore;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptStore, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore

// @f4 0x142ad4890
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptStore {
struct FixedString
{
    const char* entry;
};

extern FixedString sStateVarNameC_BGSGameScriptStore;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore();
void atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptStore, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptStore

// @f4 0x142ad48c0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptStore[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptStore, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore

// @f4 0x142bf7ae0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptStore;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptStore

// @f4 0x142bf7af0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptStore;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptStore

// @f4 0x142bf7b00
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptStore;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptStore

// @f4 0x142bf7b10
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptStore;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptStore

// @f4 0x142bf7b20
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptStore;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptStore);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptStore
