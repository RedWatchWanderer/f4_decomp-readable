// Functions of game/script/bindings/BGSBGSOutfitBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>
#include "BSScript_IVirtualMachine.h"

// @f4 0x1413b1860  game/script/bindings/BGSBGSOutfitBindings.cpp:20
// src: STRING "Outfit" (the script object type name it passes); reasoned name. It forwards the type id 0x80 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSOutfitTypeToScript(void** owner)
{
    void* vm = *owner;
    reinterpret_cast<BSScript::IVirtualMachine*>(vm)->RegisterObjectType(0x80, "Outfit");
}

// @f4 0x142ad76f0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSOutfitBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSOutfitBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSOutfitBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSOutfitBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSOutfitBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSOutfitBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSOutfitBindings

// @f4 0x142ad7720  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSOutfitBindings {
extern unsigned char sEmptyStateNameC_BGSBGSOutfitBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSOutfitBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSOutfitBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSOutfitBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSOutfitBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSOutfitBindings

// @f4 0x142ad7750  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSOutfitBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSOutfitBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSOutfitBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSOutfitBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSOutfitBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSOutfitBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSOutfitBindings

// @f4 0x142ad7780  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSOutfitBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSOutfitBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSOutfitBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSOutfitBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSOutfitBindings);
}

// @f4 0x142ad77b0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings

// @f4 0x142bf8cd0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSOutfitBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSBGSOutfitBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSOutfitBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSOutfitBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSOutfitBindings

// @f4 0x142bf8ce0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSOutfitBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSBGSOutfitBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSOutfitBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSOutfitBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSOutfitBindings

// @f4 0x142bf8cf0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSBGSOutfitBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSOutfitBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSOutfitBindings); }

// @f4 0x142bf8d00
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSOutfitBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSBGSOutfitBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSOutfitBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSOutfitBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSOutfitBindings

// @f4 0x142bf8d10
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSOutfitBindings
