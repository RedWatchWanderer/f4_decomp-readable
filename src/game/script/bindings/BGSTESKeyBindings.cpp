// Functions of game/script/bindings/BGSTESKeyBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x1413f21e0
namespace ns_GameScript_BindTESKeyTypeToScript {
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

// Reports entry 47 as "Key".  src: STRING "Key"
void GameScript_BindTESKeyTypeToScript(Holder* holder)
{
    holder->sink->Report(47, "Key");
}
}   // namespace ns_GameScript_BindTESKeyTypeToScript

// @f4 0x142adacf0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESKeyBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESKeyBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESKeyBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESKeyBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESKeyBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESKeyBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESKeyBindings

// @f4 0x142adad20
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESKeyBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESKeyBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESKeyBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESKeyBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESKeyBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESKeyBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESKeyBindings

// @f4 0x142adad50
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESKeyBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESKeyBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESKeyBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESKeyBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESKeyBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESKeyBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESKeyBindings

// @f4 0x142adad80
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESKeyBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESKeyBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESKeyBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESKeyBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESKeyBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESKeyBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESKeyBindings

// @f4 0x142adadb0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESKeyBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESKeyBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESKeyBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESKeyBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESKeyBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESKeyBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESKeyBindings

// @f4 0x142bfa1d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESKeyBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESKeyBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESKeyBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESKeyBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESKeyBindings

// @f4 0x142bfa1e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESKeyBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESKeyBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESKeyBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESKeyBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESKeyBindings

// @f4 0x142bfa1f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESKeyBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESKeyBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESKeyBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESKeyBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESKeyBindings

// @f4 0x142bfa200
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESKeyBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESKeyBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESKeyBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESKeyBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESKeyBindings

// @f4 0x142bfa210
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESKeyBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESKeyBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESKeyBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESKeyBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESKeyBindings
