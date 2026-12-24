// Functions of game/script/bindings/BGSBGSNoteBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1413b1750
namespace ns_GameScript_BindBGSNoteTypeToScript {
// Item-category registry; slot 7 registers a form type under a display name.
class CategoryRegistry
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Register(uint32_t formType, const char* name);    // 0x38
};

struct RegistrarContext
{
    void GameScript_BindBGSNoteTypeToScript();

    CategoryRegistry* registry;   // 0x00
};

// Registers form type 0x32 as "Holotape".
void RegistrarContext::GameScript_BindBGSNoteTypeToScript()
{
    registry->Register(0x32, "Holotape");
}
}   // namespace ns_GameScript_BindBGSNoteTypeToScript

// @f4 0x1413b1770
namespace ns_BGSBGSNoteBindings_lambda_82ecf6d7_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSBGSNoteBindings_lambda_82ecf6d7_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSBGSNoteBindings_lambda_82ecf6d7_ctor

// @f4 0x1413b1780
namespace ns_BGSBGSNoteBindings_lambda_82ecf6d7_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSBGSNoteBindings_lambda_82ecf6d7_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSBGSNoteBindings_lambda_82ecf6d7_operator_call

// @f4 0x1413b1810
namespace ns_BGSBGSNoteBindings_lambda_bc90249a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSNoteBindings_lambda_bc90249a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSBGSNoteBindings_lambda_bc90249a_operator_call

// @f4 0x1413b1830
namespace ns_BGSBGSNoteBindings_lambda_bc90249a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSBGSNoteBindings_lambda_bc90249a_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSBGSNoteBindings_lambda_bc90249a_helper_func_cdecl

// @f4 0x142ad7600
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSNoteBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSNoteBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSNoteBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSNoteBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSNoteBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSNoteBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSNoteBindings

// @f4 0x142ad7630
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSNoteBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSNoteBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSNoteBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSNoteBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSNoteBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSNoteBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSNoteBindings

// @f4 0x142ad7660
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSNoteBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSNoteBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSNoteBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSNoteBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSNoteBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSNoteBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSNoteBindings

// @f4 0x142ad7690
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSNoteBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSNoteBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSNoteBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSNoteBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSNoteBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSNoteBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSNoteBindings

// @f4 0x142ad76c0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSNoteBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSNoteBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSNoteBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSNoteBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSNoteBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSNoteBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSNoteBindings

// @f4 0x142bf8c80
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSNoteBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSNoteBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSNoteBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSNoteBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSNoteBindings

// @f4 0x142bf8c90
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSNoteBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSNoteBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSNoteBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSNoteBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSNoteBindings

// @f4 0x142bf8ca0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSNoteBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSNoteBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSNoteBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSNoteBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSNoteBindings

// @f4 0x142bf8cb0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSNoteBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSNoteBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSNoteBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSNoteBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSNoteBindings

// @f4 0x142bf8cc0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSNoteBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSNoteBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSNoteBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSNoteBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSNoteBindings
