// Functions of game/script/bindings/BGSTESObjectARMOBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>

// @f4 0x1413f7b30
namespace ns_GameScript_BindTESObjectARMOTypeToScript {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 29 as "Armor".  src: STRING "Armor"
void GameScript_BindTESObjectARMOTypeToScript(Holder* holder)
{
    holder->sink->Report(29, "Armor");
}
}   // namespace ns_GameScript_BindTESObjectARMOTypeToScript

// @f4 0x142adb4f0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectARMOBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectARMOBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectARMOBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectARMOBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectARMOBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectARMOBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectARMOBindings

// @f4 0x142adb520
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectARMOBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectARMOBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectARMOBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectARMOBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectARMOBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectARMOBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectARMOBindings

// @f4 0x142adb550
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectARMOBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectARMOBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectARMOBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectARMOBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectARMOBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectARMOBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectARMOBindings

// @f4 0x142adb580
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectARMOBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectARMOBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectARMOBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectARMOBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectARMOBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectARMOBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectARMOBindings

// @f4 0x142adb5b0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings

// @f4 0x142bfa480
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectARMOBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectARMOBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectARMOBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectARMOBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectARMOBindings

// @f4 0x142bfa490
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectARMOBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectARMOBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectARMOBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectARMOBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectARMOBindings

// @f4 0x142bfa4a0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectARMOBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectARMOBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectARMOBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectARMOBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectARMOBindings

// @f4 0x142bfa4b0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectARMOBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectARMOBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectARMOBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectARMOBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectARMOBindings

// @f4 0x142bfa4c0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectARMOBindings
