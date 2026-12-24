// Functions of game/script/eventhandlers/BGSGameScriptDistanceEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf000
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptDistanceEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptDistanceEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf030
namespace ns_init_sOnDistanceGreaterThanEvent {
class BSFixedString;
extern BSFixedString sOnDistanceGreaterThanEvent;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDistanceGreaterThanEvent();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDistanceGreaterThan" event literal.
void InitializeOnDistanceGreaterThanFixedString()
{
    BSFixedString_ctor_char(&sOnDistanceGreaterThanEvent, "OnDistanceGreaterThan");
    atexit_atonexit(atexit_sOnDistanceGreaterThanEvent);
}
}   // namespace ns_init_sOnDistanceGreaterThanEvent

// @f4 0x142adf060
namespace ns_init_sOnDistanceLessThanEvent {
class BSFixedString;
extern BSFixedString sOnDistanceLessThanEvent;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDistanceLessThanEvent();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDistanceLessThan" event literal.
void InitializeOnDistanceLessThanFixedString()
{
    BSFixedString_ctor_char(&sOnDistanceLessThanEvent, "OnDistanceLessThan");
    atexit_atonexit(atexit_sOnDistanceLessThanEvent);
}
}   // namespace ns_init_sOnDistanceLessThanEvent

// @f4 0x142adf090
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptDistanceEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptDistanceEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf0c0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptDistanceEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptDistanceEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf0f0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptDistanceEventHandler

// @f4 0x142adf120
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptDistanceEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptDistanceEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptDistanceEventHandler
