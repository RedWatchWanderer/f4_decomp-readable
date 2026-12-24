// Functions of game/script/bindings/BGSTESObjectSTATBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1414467d0
namespace ns_GameScript_BindTESObjectSTATTypeToScript {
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

// Reports entry 36 as "Static".  src: STRING "Static"
void GameScript_BindTESObjectSTATTypeToScript(Holder* holder)
{
    holder->sink->Report(36, "Static");
}
}   // namespace ns_GameScript_BindTESObjectSTATTypeToScript

// @f4 0x142adc440
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectSTATBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESObjectSTATBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectSTATBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectSTATBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESObjectSTATBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectSTATBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESObjectSTATBindings

// @f4 0x142adc470
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectSTATBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESObjectSTATBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectSTATBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectSTATBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESObjectSTATBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectSTATBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESObjectSTATBindings

// @f4 0x142adc4a0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectSTATBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESObjectSTATBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectSTATBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESObjectSTATBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESObjectSTATBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectSTATBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESObjectSTATBindings

// @f4 0x142adc4d0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectSTATBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESObjectSTATBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectSTATBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESObjectSTATBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESObjectSTATBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectSTATBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESObjectSTATBindings

// @f4 0x142adc500
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings

// @f4 0x142bfad00
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectSTATBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESObjectSTATBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectSTATBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESObjectSTATBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESObjectSTATBindings

// @f4 0x142bfad10
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectSTATBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESObjectSTATBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectSTATBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESObjectSTATBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESObjectSTATBindings

// @f4 0x142bfad20
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectSTATBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESObjectSTATBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectSTATBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESObjectSTATBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESObjectSTATBindings

// @f4 0x142bfad30
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectSTATBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESObjectSTATBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectSTATBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESObjectSTATBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESObjectSTATBindings

// @f4 0x142bfad40
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESObjectSTATBindings
