// Functions of game/script/bindings/BGSTESCombatStyleBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413e8f80
namespace ns_GameScript_BindTESCombatStyleTypeToScript {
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

// Reports entry 83 as "CombatStyle".  src: STRING "CombatStyle"
void GameScript_BindTESCombatStyleTypeToScript(Holder* holder)
{
    holder->sink->Report(83, "CombatStyle");
}
}   // namespace ns_GameScript_BindTESCombatStyleTypeToScript

// @f4 0x142ada180
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESCombatStyleBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESCombatStyleBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESCombatStyleBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESCombatStyleBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESCombatStyleBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESCombatStyleBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESCombatStyleBindings

// @f4 0x142ada1b0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESCombatStyleBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESCombatStyleBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESCombatStyleBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESCombatStyleBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESCombatStyleBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESCombatStyleBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESCombatStyleBindings

// @f4 0x142ada1e0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESCombatStyleBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESCombatStyleBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESCombatStyleBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESCombatStyleBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESCombatStyleBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESCombatStyleBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESCombatStyleBindings

// @f4 0x142ada210
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESCombatStyleBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESCombatStyleBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESCombatStyleBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESCombatStyleBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESCombatStyleBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESCombatStyleBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESCombatStyleBindings

// @f4 0x142ada240
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings

// @f4 0x142bf9d70
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESCombatStyleBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESCombatStyleBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESCombatStyleBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESCombatStyleBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESCombatStyleBindings

// @f4 0x142bf9d80
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESCombatStyleBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESCombatStyleBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESCombatStyleBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESCombatStyleBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESCombatStyleBindings

// @f4 0x142bf9d90
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESCombatStyleBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESCombatStyleBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESCombatStyleBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESCombatStyleBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESCombatStyleBindings

// @f4 0x142bf9da0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESCombatStyleBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESCombatStyleBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESCombatStyleBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESCombatStyleBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESCombatStyleBindings

// @f4 0x142bf9db0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESCombatStyleBindings
