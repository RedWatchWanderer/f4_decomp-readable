// Functions of game/script/bindings/BGSTESIdleFormBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <intrin.h>

// @f4 0x1413f1300
namespace ns_GameScript_BindTESIdleFormTypeToScript {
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

// Reports entry 81 as "Idle".  src: STRING "Idle"
void GameScript_BindTESIdleFormTypeToScript(Holder* holder)
{
    holder->sink->Report(81, "Idle");
}
}   // namespace ns_GameScript_BindTESIdleFormTypeToScript

// @f4 0x142adab10
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESIdleFormBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESIdleFormBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings

// @f4 0x142adab40
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESIdleFormBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESIdleFormBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings

// @f4 0x142adab70
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESIdleFormBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESIdleFormBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings

// @f4 0x142adaba0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESIdleFormBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESIdleFormBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings

// @f4 0x142adabd0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings

// @f4 0x142bfa130
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESIdleFormBindings

// @f4 0x142bfa140
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESIdleFormBindings

// @f4 0x142bfa150
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESIdleFormBindings

// @f4 0x142bfa160
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESIdleFormBindings

// @f4 0x142bfa170
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESIdleFormBindings
