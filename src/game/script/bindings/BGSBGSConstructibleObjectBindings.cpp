// Functions of game/script/bindings/BGSBGSConstructibleObjectBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1413a6570  game/script/bindings/BGSBGSConstructibleObjectBindings.cpp:18
// src: PDB 1.10.155 name GameScript::BindBGSConstructibleObjectTypeToScript.
// The "ConstructibleObject" form type name, kept as a plain data blob.  src: string in the executable

// The registry that receives a form type and its name.
class FormTypeRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual bool RegisterObjectType(uint32_t uiType, const char* pcName);  // 0x38
};

// The object whose first member holds the registry.
struct FormTypeOwner
{
    FormTypeRegistry* pPtr;  // 0x00
};

// Registers the ConstructibleObject form type (0x8F) with the registry.
void GameScript_BindBGSConstructibleObjectTypeToScript(FormTypeOwner* pOwner)
{
    pOwner->pPtr->RegisterObjectType(0x8F, "ConstructibleObject");
}

// @f4 0x142ad6690  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSConstructibleObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSConstructibleObjectBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142ad66c0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings {
extern unsigned char sEmptyStateNameC_BGSBGSConstructibleObjectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSConstructibleObjectBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142ad66f0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSConstructibleObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSConstructibleObjectBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142ad6720  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSConstructibleObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSConstructibleObjectBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings);
}

// @f4 0x142ad6750  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142bf8750
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSConstructibleObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142bf8760
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSConstructibleObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142bf8770
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSConstructibleObjectBindings); }

// @f4 0x142bf8780
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSConstructibleObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSConstructibleObjectBindings

// @f4 0x142bf8790
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSConstructibleObjectBindings
