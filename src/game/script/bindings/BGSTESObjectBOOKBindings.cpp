// Functions of game/script/bindings/BGSTESObjectBOOKBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>

// @f4 0x1413f7b50
namespace ns_GameScript_BindTESObjectBOOKTypeToScript {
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

// Reports entry 30 as "Book".  src: STRING "Book"
void GameScript_BindTESObjectBOOKTypeToScript(Holder* holder)
{
    holder->sink->Report(30, "Book");
}
}   // namespace ns_GameScript_BindTESObjectBOOKTypeToScript

// @f4 0x142adb5e0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectBOOKBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectBOOKBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings

// @f4 0x142adb610
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings {
extern unsigned char sEmptyStateNameC_BGSTESObjectBOOKBindings;
extern void BSFixedString_ctor_char(void* string, const char* text);
extern void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings();
extern int atexit_atonexit(void (*callback)());

// src: reasoned name; initializes an empty static string and registers its cleanup.
int InitializeStaticEmptyString()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSTESObjectBOOKBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings

// @f4 0x142adb640
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectBOOKBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectBOOKBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings

// @f4 0x142adb670
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectBOOKBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectBOOKBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings

// @f4 0x142adb6a0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings

// @f4 0x142bfa4d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectBOOKBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectBOOKBindings

// @f4 0x142bfa4e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectBOOKBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectBOOKBindings

// @f4 0x142bfa4f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectBOOKBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectBOOKBindings

// @f4 0x142bfa500
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectBOOKBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectBOOKBindings

// @f4 0x142bfa510
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectBOOKBindings
