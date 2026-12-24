// Functions of game/script/bindings/BGSTESRaceBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x14144d1d0
namespace ns_lambda_3917b636_operator_call_BGSTESRaceBindings {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BGSTESRaceBindings(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSTESRaceBindings

// @f4 0x14144d220
namespace ns_lambda_4b841932_operator_call_BGSTESRaceBindings {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSTESRaceBindings(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSTESRaceBindings

// @f4 0x14144d270
namespace ns_GameScript_BindTESRaceTypeToScript {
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

// Reports entry 17 as "Race".  src: STRING "Race"
void GameScript_BindTESRaceTypeToScript(Holder* holder)
{
    holder->sink->Report(17, "Race");
}
}   // namespace ns_GameScript_BindTESRaceTypeToScript

// @f4 0x14144d290
namespace ns_lambda_062ac3ec_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_062ac3ec_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_062ac3ec_ctor

// @f4 0x14144d2a0
namespace ns_lambda_062ac3ec_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_062ac3ec_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_062ac3ec_operator_call

// @f4 0x14144d330
namespace ns_lambda_87349f49_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87349f49_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_87349f49_operator_call

// @f4 0x14144d380
namespace ns_lambda_87349f49_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_87349f49_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_87349f49_helper_func_cdecl

// @f4 0x142adcbf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings

// @f4 0x142adcc00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings_2

// @f4 0x142adcc10
namespace ns_init_DEG_15_BGSTESRaceBindings {
extern float DEG_1_BGSTESRaceBindings;
extern float DEG_15_BGSTESRaceBindings;

void init_DEG_15_BGSTESRaceBindings()
{
    DEG_15_BGSTESRaceBindings = DEG_1_BGSTESRaceBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTESRaceBindings

// @f4 0x142adcc30
namespace ns_init_DEG_1_BGSTESRaceBindings {
extern float DEG_TO_RAD_BGSTESRaceBindings;
extern float DEG_1_BGSTESRaceBindings;

void init_DEG_1_BGSTESRaceBindings()
{
    DEG_1_BGSTESRaceBindings = DEG_TO_RAD_BGSTESRaceBindings;
}
}   // namespace ns_init_DEG_1_BGSTESRaceBindings

// @f4 0x142adcc50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESRaceBindings {
extern unsigned char EmptyIdentifierSC_BGSTESRaceBindings[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESRaceBindings()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSTESRaceBindings, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESRaceBindings

// @f4 0x142adcc60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESRaceBindings {
extern float DEG_15_BGSTESRaceBindings;
extern float fMaxAngleToConsiderForwardC_BGSTESRaceBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESRaceBindings()
{
    fMaxAngleToConsiderForwardC_BGSTESRaceBindings = DEG_15_BGSTESRaceBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESRaceBindings

// @f4 0x142adcc80
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESRaceBindings {
extern float DEG_1_BGSTESRaceBindings;
extern float fSmallAngleS_BGSTESRaceBindings;

void init_Movement_Constants_fSmallAngleS_BGSTESRaceBindings()
{
    fSmallAngleS_BGSTESRaceBindings = DEG_1_BGSTESRaceBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESRaceBindings

// @f4 0x142adcca0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESRaceBindings {
extern float DEG_1_BGSTESRaceBindings;
extern float fSmallAngleSpeedS_BGSTESRaceBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTESRaceBindings()
{
    fSmallAngleSpeedS_BGSTESRaceBindings = DEG_1_BGSTESRaceBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESRaceBindings

// @f4 0x142adccc0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESRaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESRaceBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings

// @f4 0x142adccf0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSTESRaceBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESRaceBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings

// @f4 0x142adcd20
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESRaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESRaceBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings

// @f4 0x142adcd50
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESRaceBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESRaceBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings

// @f4 0x142adcd80
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESRaceBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESRaceBindings, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings

// @f4 0x142bfaf90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings

// @f4 0x142bfafa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTESRaceBindings_2

// @f4 0x142bfafb0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESRaceBindings

// @f4 0x142bfafc0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESRaceBindings

// @f4 0x142bfafd0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESRaceBindings

// @f4 0x142bfafe0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESRaceBindings

// @f4 0x142bfaff0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESRaceBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESRaceBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESRaceBindings
