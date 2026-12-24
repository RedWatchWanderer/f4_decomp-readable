// Functions of game/script/bindings/BGSBGSHazardBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1413a8260
namespace ns_GameScript_BindBGSHazardTypeToScript {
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

// Reports entry 52 as "Hazard".  src: STRING "Hazard"
void GameScript_BindBGSHazardTypeToScript(Holder* holder)
{
    holder->sink->Report(52, "Hazard");
}
}   // namespace ns_GameScript_BindBGSHazardTypeToScript

// @f4 0x142ad6b00
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSHazardBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSHazardBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHazardBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSHazardBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSHazardBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHazardBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSHazardBindings

// @f4 0x142ad6b30
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSHazardBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSHazardBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHazardBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSHazardBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSHazardBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHazardBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSHazardBindings

// @f4 0x142ad6b60
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSHazardBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSHazardBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSHazardBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSHazardBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSHazardBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSHazardBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSHazardBindings

// @f4 0x142ad6b90
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSHazardBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSHazardBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSHazardBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSHazardBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSHazardBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSHazardBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSHazardBindings

// @f4 0x142ad6bc0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHazardBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSHazardBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHazardBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHazardBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSHazardBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHazardBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHazardBindings

// @f4 0x142bf88d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHazardBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSHazardBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHazardBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSHazardBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSHazardBindings

// @f4 0x142bf88e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHazardBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSHazardBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHazardBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSHazardBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSHazardBindings

// @f4 0x142bf88f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSHazardBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSHazardBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSHazardBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSHazardBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSHazardBindings

// @f4 0x142bf8900
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSHazardBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSHazardBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSHazardBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSHazardBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSHazardBindings

// @f4 0x142bf8910
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHazardBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSHazardBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHazardBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSHazardBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSHazardBindings
