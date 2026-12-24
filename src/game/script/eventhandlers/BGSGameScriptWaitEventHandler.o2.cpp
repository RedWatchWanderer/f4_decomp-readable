// Functions of game/script/eventhandlers/BGSGameScriptWaitEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf270
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptWaitEventHandler {
extern unsigned char EmptyIdentifierSC_BGSGameScriptWaitEventHandler[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptWaitEventHandler()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameScriptWaitEventHandler, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptWaitEventHandler

// @f4 0x142adf280
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptWaitEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptWaitEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptWaitEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptWaitEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptWaitEventHandler

// @f4 0x142adf2a0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptWaitEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptWaitEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf2d0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptWaitEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptWaitEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf300
namespace ns_init_sOnPlayerWaitStartEventC {
class BSFixedString;
extern BSFixedString sOnPlayerWaitStartEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerWaitStartEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerWaitStart" event literal.
void InitializeOnPlayerWaitStartFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerWaitStartEventC, "OnPlayerWaitStart");
    atexit_atonexit(atexit_sOnPlayerWaitStartEventC);
}
}   // namespace ns_init_sOnPlayerWaitStartEventC

// @f4 0x142adf330
namespace ns_init_sOnPlayerWaitStopEventC {
class BSFixedString;
extern BSFixedString sOnPlayerWaitStopEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerWaitStopEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerWaitStop" event literal.
void InitializeOnPlayerWaitStopFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerWaitStopEventC, "OnPlayerWaitStop");
    atexit_atonexit(atexit_sOnPlayerWaitStopEventC);
}
}   // namespace ns_init_sOnPlayerWaitStopEventC

// @f4 0x142adf360
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptWaitEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptWaitEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf390
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptWaitEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptWaitEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf3c0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptWaitEventHandler

// @f4 0x142adf3f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptWaitEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptWaitEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptWaitEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptWaitEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptWaitEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptWaitEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptWaitEventHandler = fBS2HkScaleSC_BGSGameScriptWaitEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptWaitEventHandler = fBS2HkScaleSC_BGSGameScriptWaitEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptWaitEventHandler = fBS2HkScaleSC_BGSGameScriptWaitEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptWaitEventHandler

// @f4 0x142adf420
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptWaitEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptWaitEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptWaitEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptWaitEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptWaitEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptWaitEventHandler = fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptWaitEventHandler = fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptWaitEventHandler = fHk2BSScaleSC_BGSGameScriptWaitEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptWaitEventHandler
