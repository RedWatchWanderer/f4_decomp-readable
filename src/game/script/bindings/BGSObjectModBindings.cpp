// Functions of game/script/bindings/BGSObjectModBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf160
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSObjectModBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings

// @f4 0x142adf190
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSObjectModBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSObjectModBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings

// @f4 0x142adf1c0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSObjectModBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings

// @f4 0x142adf1f0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSObjectModBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings

// @f4 0x142adf220
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSObjectModBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSObjectModBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings
