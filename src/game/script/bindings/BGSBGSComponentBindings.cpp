// Functions of game/script/bindings/BGSBGSComponentBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x141457200
namespace ns_GameScript_BindBGSComponentTypeToScript {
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

// Reports entry 8 as "Component".  src: STRING "Component"
void GameScript_BindBGSComponentTypeToScript(Holder* holder)
{
    holder->sink->Report(8, "Component");
}
}   // namespace ns_GameScript_BindBGSComponentTypeToScript

// @f4 0x142add750
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSBGSComponentBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSComponentBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings

// @f4 0x142add780
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings {
// init_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings: static initialiser for the "" node name string; schedules its
// release at exit.

extern BSFixedString sEmptyStateNameC_BGSBGSComponentBindings;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings();
int atexit_atonexit(void (*a_function)());

int init_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSBGSComponentBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings

// @f4 0x142add7b0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSBGSComponentBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSComponentBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings

// @f4 0x142add7e0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSBGSComponentBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSComponentBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings

// @f4 0x142add810
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSComponentBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSComponentBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings

// @f4 0x142bfb3e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSComponentBindings

// @f4 0x142bfb3f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSComponentBindings

// @f4 0x142bfb400
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSComponentBindings

// @f4 0x142bfb410
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSComponentBindings

// @f4 0x142bfb420
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSComponentBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSComponentBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSComponentBindings
