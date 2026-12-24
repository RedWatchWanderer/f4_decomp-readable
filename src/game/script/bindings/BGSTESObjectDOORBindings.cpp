// Functions of game/script/bindings/BGSTESObjectDOORBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1413fab70
namespace ns_GameScript_BindTESObjectDOORTypeToScript {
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

// Reports entry 32 as "Door".  src: STRING "Door"
void GameScript_BindTESObjectDOORTypeToScript(Holder* holder)
{
    holder->sink->Report(32, "Door");
}
}   // namespace ns_GameScript_BindTESObjectDOORTypeToScript

// @f4 0x142adb910
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectDOORBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectDOORBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectDOORBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectDOORBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectDOORBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectDOORBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectDOORBindings

// @f4 0x142adb940
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectDOORBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectDOORBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectDOORBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectDOORBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectDOORBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectDOORBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectDOORBindings

// @f4 0x142adb970
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectDOORBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectDOORBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectDOORBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectDOORBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectDOORBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectDOORBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectDOORBindings

// @f4 0x142adb9a0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectDOORBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectDOORBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectDOORBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectDOORBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectDOORBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectDOORBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectDOORBindings

// @f4 0x142adb9d0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings

// @f4 0x142bfa600
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectDOORBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectDOORBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectDOORBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectDOORBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectDOORBindings

// @f4 0x142bfa610
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectDOORBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectDOORBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectDOORBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectDOORBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectDOORBindings

// @f4 0x142bfa620
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectDOORBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectDOORBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectDOORBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectDOORBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectDOORBindings

// @f4 0x142bfa630
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectDOORBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectDOORBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectDOORBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectDOORBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectDOORBindings

// @f4 0x142bfa640
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectDOORBindings
