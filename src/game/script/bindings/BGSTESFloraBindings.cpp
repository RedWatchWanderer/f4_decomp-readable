// Functions of game/script/bindings/BGSTESFloraBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413edca0
namespace ns_GameScript_BindTESFloraTypeToScript {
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

// Reports entry 41 as "Flora".  src: STRING "Flora"
void GameScript_BindTESFloraTypeToScript(Holder* holder)
{
    holder->sink->Report(41, "Flora");
}
}   // namespace ns_GameScript_BindTESFloraTypeToScript

// @f4 0x142ada720
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESFloraBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESFloraBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFloraBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESFloraBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESFloraBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFloraBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESFloraBindings

// @f4 0x142ada750
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESFloraBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESFloraBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFloraBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESFloraBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESFloraBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFloraBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESFloraBindings

// @f4 0x142ada780
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESFloraBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESFloraBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESFloraBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESFloraBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESFloraBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESFloraBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESFloraBindings

// @f4 0x142ada7b0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESFloraBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESFloraBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESFloraBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESFloraBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESFloraBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESFloraBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESFloraBindings

// @f4 0x142ada7e0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFloraBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESFloraBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFloraBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFloraBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESFloraBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFloraBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFloraBindings

// @f4 0x142bf9fd0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFloraBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESFloraBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFloraBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESFloraBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESFloraBindings

// @f4 0x142bf9fe0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFloraBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESFloraBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFloraBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESFloraBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESFloraBindings

// @f4 0x142bf9ff0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESFloraBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESFloraBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESFloraBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESFloraBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESFloraBindings

// @f4 0x142bfa000
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESFloraBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESFloraBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESFloraBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESFloraBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESFloraBindings

// @f4 0x142bfa010
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFloraBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESFloraBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFloraBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESFloraBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESFloraBindings
