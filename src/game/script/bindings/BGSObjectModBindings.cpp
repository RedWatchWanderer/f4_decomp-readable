// Functions of game/script/bindings/BGSObjectModBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14147f720
namespace ns_BGSObjectModBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSObjectModBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSObjectModBindings_lambda_3917b636_operator_call

// @f4 0x14147f770
namespace ns_BGSObjectModBindings_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectModBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSObjectModBindings_lambda_4b841932_operator_call

// @f4 0x14147f7c0
namespace ns_GameScript_BindObjectModTypeToScript {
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

// Reports entry 144 as "ObjectMod".  src: STRING "ObjectMod"
void GameScript_BindObjectModTypeToScript(Holder* holder)
{
    holder->sink->Report(144, "ObjectMod");
}
}   // namespace ns_GameScript_BindObjectModTypeToScript

// @f4 0x142adf160
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSObjectModBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings

// @f4 0x142adf190
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSObjectModBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSObjectModBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings

// @f4 0x142adf1c0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSObjectModBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings

// @f4 0x142adf1f0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSObjectModBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSObjectModBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSObjectModBindings

// @f4 0x142adf220
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSObjectModBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSObjectModBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings

// @f4 0x142bfbd00
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSObjectModBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSObjectModBindings

// @f4 0x142bfbd10
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSObjectModBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSObjectModBindings

// @f4 0x142bfbd20
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSObjectModBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSObjectModBindings

// @f4 0x142bfbd30
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings() { BSFixedString_dtor(&sStateVarNameC_BGSObjectModBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSObjectModBindings

// @f4 0x142bfbd40
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSObjectModBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSObjectModBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSObjectModBindings
