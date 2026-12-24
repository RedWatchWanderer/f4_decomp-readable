// Functions of shared/ai/BGSAIWorldLocationUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1406a33f0
namespace ns_lambda_66c3cf42_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_66c3cf42_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_66c3cf42_operator_call

// @f4 0x1406a3470
namespace ns_lambda_3268fd54_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3268fd54_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3268fd54_operator_call

// @f4 0x1406a3540
namespace ns_lambda_83452b6d_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_83452b6d_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_83452b6d_operator_call

// @f4 0x1406a3590
namespace ns_lambda_83452b6d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_83452b6d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_83452b6d_helper_func_cdecl

// @f4 0x1406a3610
namespace ns_lambda_f32eb202_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_f32eb202_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_f32eb202_operator_call

// @f4 0x1406a3630
namespace ns_lambda_f32eb202_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f32eb202_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_f32eb202_helper_func_cdecl

// @f4 0x142a55f60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils

// @f4 0x142a55f70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_2

// @f4 0x142a55f80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_3

// @f4 0x142a55f90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_4

// @f4 0x142a55fa0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationUtils {
extern unsigned char EmptyIdentifierSC_BGSAIWorldLocationUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSAIWorldLocationUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationUtils

// @f4 0x142bb8390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils

// @f4 0x142bb83a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_2

// @f4 0x142bb83b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_3

// @f4 0x142bb83c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSAIWorldLocationUtils_4
