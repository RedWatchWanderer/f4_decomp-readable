// Functions of game/script/bindings/BGSTESObjectCONTBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1413fab50
namespace ns_GameScript_BindTESObjectCONTTypeToScript {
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

// Reports entry 31 as "Container".  src: STRING "Container"
void GameScript_BindTESObjectCONTTypeToScript(Holder* holder)
{
    holder->sink->Report(31, "Container");
}
}   // namespace ns_GameScript_BindTESObjectCONTTypeToScript

// @f4 0x142adb820
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCONTBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectCONTBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCONTBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCONTBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectCONTBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCONTBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCONTBindings

// @f4 0x142adb850
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCONTBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectCONTBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCONTBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCONTBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectCONTBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCONTBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCONTBindings

// @f4 0x142adb880
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCONTBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectCONTBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCONTBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCONTBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectCONTBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCONTBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectCONTBindings

// @f4 0x142adb8b0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectCONTBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectCONTBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCONTBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectCONTBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectCONTBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCONTBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectCONTBindings

// @f4 0x142adb8e0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings

// @f4 0x142bfa5b0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCONTBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectCONTBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCONTBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectCONTBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectCONTBindings

// @f4 0x142bfa5c0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCONTBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectCONTBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCONTBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectCONTBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectCONTBindings

// @f4 0x142bfa5d0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCONTBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectCONTBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCONTBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectCONTBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectCONTBindings

// @f4 0x142bfa5e0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCONTBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectCONTBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCONTBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectCONTBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectCONTBindings

// @f4 0x142bfa5f0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectCONTBindings
