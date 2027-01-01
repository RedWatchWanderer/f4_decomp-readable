// Functions of game/script/bindings/BGSBGSVoiceTypeBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <intrin.h>
#include "BSScript_IVirtualMachine.h"

// @f4 0x1413b8f40  game/script/bindings/BGSBGSVoiceTypeBindings.cpp:18
// src: STRING "VoiceType" (the script object type name it passes); reasoned name. It forwards the type id 0x65 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSVoiceTypeTypeToScript(void** owner)
{
    void* vm = *owner;
    reinterpret_cast<BSScript::IVirtualMachine*>(vm)->RegisterObjectType(0x65, "VoiceType");
}

// @f4 0x142ad8620  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSVoiceTypeBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSVoiceTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSVoiceTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSVoiceTypeBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSVoiceTypeBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSVoiceTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSVoiceTypeBindings

// @f4 0x142ad8650  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSVoiceTypeBindings {
extern unsigned char sEmptyStateNameC_BGSBGSVoiceTypeBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSVoiceTypeBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSVoiceTypeBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSVoiceTypeBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSVoiceTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSVoiceTypeBindings

// @f4 0x142ad8680  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSVoiceTypeBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSVoiceTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSVoiceTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSVoiceTypeBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSVoiceTypeBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSVoiceTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSVoiceTypeBindings

// @f4 0x142ad86b0  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSVoiceTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSVoiceTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSVoiceTypeBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSVoiceTypeBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSVoiceTypeBindings);
}

// @f4 0x142ad86e0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings

// @f4 0x142bf9330
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSVoiceTypeBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSBGSVoiceTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSVoiceTypeBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSVoiceTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSVoiceTypeBindings

// @f4 0x142bf9340
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSVoiceTypeBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSBGSVoiceTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSVoiceTypeBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSVoiceTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSVoiceTypeBindings

// @f4 0x142bf9350
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSBGSVoiceTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSVoiceTypeBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSVoiceTypeBindings); }

// @f4 0x142bf9360
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSVoiceTypeBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSBGSVoiceTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSVoiceTypeBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSVoiceTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSVoiceTypeBindings

// @f4 0x142bf9370
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSVoiceTypeBindings
