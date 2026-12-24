// Functions of shared/nvflex/callbacks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140255110
namespace ns_lambda_7cdf9bbe_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7cdf9bbe_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_7cdf9bbe_operator_call

// @f4 0x140255190
namespace ns_lambda_db680ba2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_db680ba2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_db680ba2_operator_call

// @f4 0x140255220
namespace ns_lambda_5ebbf27c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ebbf27c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_5ebbf27c_operator_call

// @f4 0x140255270
namespace ns_lambda_5ebbf27c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ebbf27c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_5ebbf27c_helper_func_cdecl

// @f4 0x1402552f0
namespace ns_lambda_5bb5c81b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_5bb5c81b_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_5bb5c81b_operator_call

// @f4 0x140255310
namespace ns_lambda_5bb5c81b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_5bb5c81b_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_5bb5c81b_helper_func_cdecl

// @f4 0x1429bd160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_callbacks {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_callbacks(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_callbacks

// @f4 0x1429bd170
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_callbacks_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_callbacks_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_callbacks_2

// @f4 0x1429bd180
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_callbacks {
extern unsigned char EmptyIdentifierSC_callbacks[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_callbacks()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_callbacks, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_callbacks

// @f4 0x1429bd190
namespace ns_init_NVFlex_default_collisionDistance_callbacks {
extern float default_radius_callbacks;
extern float real_3f000000;
extern float default_collisionDistance_callbacks;

void init_NVFlex_default_collisionDistance_callbacks()
{
	default_collisionDistance_callbacks = real_3f000000 * default_radius_callbacks;
}
}   // namespace ns_init_NVFlex_default_collisionDistance_callbacks

// @f4 0x1429bd1b0
namespace ns_init_NVFlex_default_gravity_callbacks {
extern float fHk2BSScaleSC_callbacks;
extern float real_c11cf5c3;
extern float default_gravity_callbacks;

void init_NVFlex_default_gravity_callbacks()
{
	default_gravity_callbacks = real_c11cf5c3 * fHk2BSScaleSC_callbacks;
}
}   // namespace ns_init_NVFlex_default_gravity_callbacks

// @f4 0x1429bd1d0
namespace ns_init_NVFlex_default_maxSpeed_callbacks {
extern float fHk2BSScaleSC_callbacks;
extern float real_42480000;
extern float default_maxSpeed_callbacks;

void init_NVFlex_default_maxSpeed_callbacks()
{
	default_maxSpeed_callbacks = real_42480000 * fHk2BSScaleSC_callbacks;
}
}   // namespace ns_init_NVFlex_default_maxSpeed_callbacks

// @f4 0x1429bd1f0
namespace ns_init_NVFlex_default_radius_callbacks {
extern float fHk2BSScaleSC_callbacks;
extern float real_3d4ccccd;
extern float default_radius_callbacks;

void init_NVFlex_default_radius_callbacks()
{
	default_radius_callbacks = real_3d4ccccd * fHk2BSScaleSC_callbacks;
}
}   // namespace ns_init_NVFlex_default_radius_callbacks

// @f4 0x1429bd210
namespace ns_init_NVFlex_default_sleepThreshold_callbacks {
extern float default_radius_callbacks;
extern float real_3e99999a;
extern float default_sleepThreshold_callbacks;

void init_NVFlex_default_sleepThreshold_callbacks()
{
	default_sleepThreshold_callbacks = real_3e99999a * default_radius_callbacks;
}
}   // namespace ns_init_NVFlex_default_sleepThreshold_callbacks

// @f4 0x1429bd230
namespace ns_init_NVFlex_default_solidRestDistance_callbacks {
extern float default_radius_callbacks;
extern float default_solidRestDistance_callbacks;

void init_NVFlex_default_solidRestDistance_callbacks()
{
    default_solidRestDistance_callbacks = default_radius_callbacks;
}
}   // namespace ns_init_NVFlex_default_solidRestDistance_callbacks

// @f4 0x1429bd250
namespace ns_init_bhkConvert_fBS2HkScaleSC_callbacks {
extern float fHk2BSScaleSC_callbacks;
extern float fBS2HkScaleSC_callbacks;

float init_bhkConvert_fBS2HkScaleSC_callbacks()
{
    fBS2HkScaleSC_callbacks = 1.0f / fHk2BSScaleSC_callbacks;
    return 1.0f / fHk2BSScaleSC_callbacks;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_callbacks

// @f4 0x1429bd270
namespace ns_init_bhkConvert_vBS2HkScaleSC_callbacks {
extern "C" float fBS2HkScaleSC_callbacks;
extern "C" float vBS2HkScaleSC_callbacks;
extern "C" float vBS2HkScaleSC_m128_f32_1_callbacks;
extern "C" float vBS2HkScaleSC_m128_f32_2_callbacks;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_callbacks()
{
    float v = fBS2HkScaleSC_callbacks;
    vBS2HkScaleSC_callbacks = v;
    vBS2HkScaleSC_m128_f32_1_callbacks = v;
    vBS2HkScaleSC_m128_f32_2_callbacks = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_callbacks

// @f4 0x1429bd2a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_callbacks {
extern "C" float fHk2BSScaleSC_callbacks;
extern "C" float vHk2BSScaleSC_callbacks;
extern "C" float vHk2BSScaleSC_m128_f32_1_callbacks;
extern "C" float vHk2BSScaleSC_m128_f32_2_callbacks;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_callbacks()
{
    float v = fHk2BSScaleSC_callbacks;
    vHk2BSScaleSC_callbacks = v;
    vHk2BSScaleSC_m128_f32_1_callbacks = v;
    vHk2BSScaleSC_m128_f32_2_callbacks = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_callbacks

// @f4 0x142b60b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks

// @f4 0x142b60ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_callbacks_2
