// Functions of game/script/bindings/BGSTESWorldspaceBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>
#include <intrin.h>
#include <cstdint>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414517e0
namespace ns_GameScript_BindTESWorldSpaceTypeToScript {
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

// Reports entry 74 as "WorldSpace".  src: STRING "WorldSpace"
void GameScript_BindTESWorldSpaceTypeToScript(Holder* holder)
{
    holder->sink->Report(74, "WorldSpace");
}
}   // namespace ns_GameScript_BindTESWorldSpaceTypeToScript

// @f4 0x141451800
namespace ns_BGSTESWorldspaceBindings_lambda_f8d482c0_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSTESWorldspaceBindings_lambda_f8d482c0_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSTESWorldspaceBindings_lambda_f8d482c0_ctor

// @f4 0x141451810
namespace ns_BGSTESWorldspaceBindings_lambda_f8d482c0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESWorldspaceBindings_lambda_f8d482c0_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSTESWorldspaceBindings_lambda_f8d482c0_operator_call

// @f4 0x1414518a0
namespace ns_BGSTESWorldspaceBindings_lambda_3b2d56f8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESWorldspaceBindings_lambda_3b2d56f8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSTESWorldspaceBindings_lambda_3b2d56f8_operator_call

// @f4 0x1414518c0
namespace ns_BGSTESWorldspaceBindings_lambda_3b2d56f8_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSTESWorldspaceBindings_lambda_3b2d56f8_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSTESWorldspaceBindings_lambda_3b2d56f8_helper_func_cdecl

// @f4 0x142add570
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESWorldspaceBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESWorldspaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWorldspaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESWorldspaceBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESWorldspaceBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWorldspaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESWorldspaceBindings

// @f4 0x142add5a0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESWorldspaceBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESWorldspaceBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWorldspaceBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESWorldspaceBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESWorldspaceBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWorldspaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESWorldspaceBindings

// @f4 0x142add5d0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESWorldspaceBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESWorldspaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESWorldspaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESWorldspaceBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESWorldspaceBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESWorldspaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESWorldspaceBindings

// @f4 0x142add600
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESWorldspaceBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESWorldspaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESWorldspaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESWorldspaceBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESWorldspaceBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESWorldspaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESWorldspaceBindings

// @f4 0x142add630
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings

// @f4 0x142bfb340
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWorldspaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESWorldspaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWorldspaceBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESWorldspaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWorldspaceBindings

// @f4 0x142bfb350
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWorldspaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESWorldspaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWorldspaceBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESWorldspaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWorldspaceBindings

// @f4 0x142bfb360
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESWorldspaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESWorldspaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESWorldspaceBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESWorldspaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESWorldspaceBindings

// @f4 0x142bfb370
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESWorldspaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESWorldspaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESWorldspaceBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESWorldspaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESWorldspaceBindings

// @f4 0x142bfb380
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWorldspaceBindings
