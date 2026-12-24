// Functions of game/script/bindings/BGSTESAmmoBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413e8f40
namespace ns_GameScript_BindTESAmmoTypeToScript {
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

// Reports entry 44 as "Ammo".  src: STRING "Ammo"
void GameScript_BindTESAmmoTypeToScript(Holder* holder)
{
    holder->sink->Report(44, "Ammo");
}
}   // namespace ns_GameScript_BindTESAmmoTypeToScript

// @f4 0x142ad9fa0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESAmmoBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESAmmoBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings

// @f4 0x142ad9fd0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings {
class BSFixedString;

void BSFixedString_ctor_char(BSFixedString* string, const char* text); // constructor
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings();                                         // exit-time destructor of the string
int  atexit_atonexit(void (*function)());                       // atexit

extern BSFixedString sEmptyStateNameC_BGSTESAmmoBindings;

// Static initialiser: an empty fixed string.
int init_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSTESAmmoBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings

// @f4 0x142ada000
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESAmmoBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESAmmoBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings

// @f4 0x142ada030
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESAmmoBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESAmmoBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings

// @f4 0x142ada060
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESAmmoBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESAmmoBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings

// @f4 0x142bf9cd0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESAmmoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESAmmoBindings

// @f4 0x142bf9ce0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESAmmoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESAmmoBindings

// @f4 0x142bf9cf0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESAmmoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESAmmoBindings

// @f4 0x142bf9d00
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESAmmoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESAmmoBindings

// @f4 0x142bf9d10
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESAmmoBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESAmmoBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESAmmoBindings
