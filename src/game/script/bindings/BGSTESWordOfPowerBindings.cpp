// Functions of game/script/bindings/BGSTESWordOfPowerBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>
#include <intrin.h>
#include <cstdint>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414517c0
namespace ns_GameScript_BindTESWordOfPowerTypeToScript {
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

// Reports entry 122 as "WordOfPower".  src: STRING "WordOfPower"
void GameScript_BindTESWordOfPowerTypeToScript(Holder* holder)
{
    holder->sink->Report(122, "WordOfPower");
}
}   // namespace ns_GameScript_BindTESWordOfPowerTypeToScript

// @f4 0x142add450
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESWordOfPowerBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESWordOfPowerBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWordOfPowerBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESWordOfPowerBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESWordOfPowerBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWordOfPowerBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESWordOfPowerBindings

// @f4 0x142add480
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESWordOfPowerBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESWordOfPowerBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWordOfPowerBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESWordOfPowerBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESWordOfPowerBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWordOfPowerBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESWordOfPowerBindings

// @f4 0x142add4b0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESWordOfPowerBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESWordOfPowerBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESWordOfPowerBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESWordOfPowerBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESWordOfPowerBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESWordOfPowerBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESWordOfPowerBindings

// @f4 0x142add4e0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESWordOfPowerBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESWordOfPowerBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESWordOfPowerBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESWordOfPowerBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESWordOfPowerBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESWordOfPowerBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESWordOfPowerBindings

// @f4 0x142add510
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings

// @f4 0x142bfb2c0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWordOfPowerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESWordOfPowerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWordOfPowerBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESWordOfPowerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWordOfPowerBindings

// @f4 0x142bfb2d0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWordOfPowerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESWordOfPowerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWordOfPowerBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESWordOfPowerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWordOfPowerBindings

// @f4 0x142bfb2e0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESWordOfPowerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESWordOfPowerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESWordOfPowerBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESWordOfPowerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESWordOfPowerBindings

// @f4 0x142bfb2f0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESWordOfPowerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESWordOfPowerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESWordOfPowerBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESWordOfPowerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESWordOfPowerBindings

// @f4 0x142bfb300
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWordOfPowerBindings
