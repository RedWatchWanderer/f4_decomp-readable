// Functions of lib/TheGame/BGSLOSGenHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1407fe4e0
namespace ns_lambda_76aa98d8_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_76aa98d8_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_76aa98d8_operator_call

// @f4 0x1407fe560
namespace ns_lambda_e65883e1_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e65883e1_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_e65883e1_operator_call

// @f4 0x1407fe5f0
namespace ns_lambda_6ececf4b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6ececf4b_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_6ececf4b_operator_call

// @f4 0x1407fe640
namespace ns_lambda_6ececf4b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6ececf4b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_6ececf4b_helper_func_cdecl

// @f4 0x1407fe6c0
namespace ns_lambda_54243cb7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_54243cb7_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_54243cb7_operator_call

// @f4 0x1407fe6e0
namespace ns_lambda_54243cb7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_54243cb7_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_54243cb7_helper_func_cdecl

// @f4 0x142a6b840
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok

// @f4 0x142a6b850
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_2

// @f4 0x142a6b860
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_3

// @f4 0x142a6b870
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_4

// @f4 0x142a6b880
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLOSGenHavok {
extern unsigned char EmptyIdentifierSC_BGSLOSGenHavok[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLOSGenHavok()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSLOSGenHavok, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLOSGenHavok

// @f4 0x142a6b890
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLOSGenHavok {
extern float fHk2BSScaleSC_BGSLOSGenHavok;
extern float fBS2HkScaleSC_BGSLOSGenHavok;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSLOSGenHavok()
{
    fBS2HkScaleSC_BGSLOSGenHavok = 1.0f / fHk2BSScaleSC_BGSLOSGenHavok;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLOSGenHavok

// @f4 0x142a6b8b0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenHavok {
extern float fBS2HkScaleSC_BGSLOSGenHavok;
extern float vBS2HkScaleSC_BGSLOSGenHavok;
extern float vBS2HkScaleSC_m128_f32_1_BGSLOSGenHavok;
extern float vBS2HkScaleSC_m128_f32_2_BGSLOSGenHavok;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSLOSGenHavok()
{
    vBS2HkScaleSC_BGSLOSGenHavok = fBS2HkScaleSC_BGSLOSGenHavok;
    vBS2HkScaleSC_m128_f32_1_BGSLOSGenHavok = fBS2HkScaleSC_BGSLOSGenHavok;
    vBS2HkScaleSC_m128_f32_2_BGSLOSGenHavok = fBS2HkScaleSC_BGSLOSGenHavok;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenHavok

// @f4 0x142a6b8e0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLOSGenHavok {
extern float fHk2BSScaleSC_BGSLOSGenHavok;
extern float vHk2BSScaleSC_BGSLOSGenHavok;
extern float vHk2BSScaleSC_m128_f32_1_BGSLOSGenHavok;
extern float vHk2BSScaleSC_m128_f32_2_BGSLOSGenHavok;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSLOSGenHavok()
{
    vHk2BSScaleSC_BGSLOSGenHavok = fHk2BSScaleSC_BGSLOSGenHavok;
    vHk2BSScaleSC_m128_f32_1_BGSLOSGenHavok = fHk2BSScaleSC_BGSLOSGenHavok;
    vHk2BSScaleSC_m128_f32_2_BGSLOSGenHavok = fHk2BSScaleSC_BGSLOSGenHavok;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLOSGenHavok

// @f4 0x142bc2320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok

// @f4 0x142bc2330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_2

// @f4 0x142bc2340
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_3

// @f4 0x142bc2350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenHavok_4
