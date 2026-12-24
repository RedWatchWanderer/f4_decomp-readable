// Functions of game/interface/UISaveLoadStaticData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1412be010
namespace ns_lambda_a2aa8df5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a2aa8df5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_a2aa8df5_helper_func_cdecl

// @f4 0x1412be070
namespace ns_lambda_e6f52dd9_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_e6f52dd9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_e6f52dd9_operator_call

// @f4 0x1412be090
namespace ns_lambda_e6f52dd9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool lambda_e6f52dd9_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, entry);
    return true;
}
}   // namespace ns_lambda_e6f52dd9_helper_func_cdecl

// @f4 0x1412be0c0
namespace ns_lambda_6b06fcbc_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_6b06fcbc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_6b06fcbc_operator_call

// @f4 0x1412be0e0
namespace ns_lambda_6b06fcbc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool lambda_6b06fcbc_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, entry);
    return true;
}
}   // namespace ns_lambda_6b06fcbc_helper_func_cdecl

// @f4 0x1412be130
namespace ns_lambda_806926fc_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_806926fc_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_806926fc_operator_call

// @f4 0x1412be180
namespace ns_lambda_806926fc_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_806926fc_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_806926fc_helper_func_cdecl

// @f4 0x1412be200
namespace ns_lambda_5c80f889_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_5c80f889_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_5c80f889_operator_call

// @f4 0x1412be220
namespace ns_lambda_5c80f889_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_5c80f889_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_5c80f889_helper_func_cdecl

// @f4 0x142ad1560
namespace ns_init_DEG_15_UISaveLoadStaticData {
extern float DEG_1_UISaveLoadStaticData;
extern float DEG_15_UISaveLoadStaticData;

// Derives one global setting from another at startup.
void init_DEG_15_UISaveLoadStaticData()
{
    DEG_15_UISaveLoadStaticData = DEG_1_UISaveLoadStaticData * 15.0f;
}
}   // namespace ns_init_DEG_15_UISaveLoadStaticData

// @f4 0x142ad1580
namespace ns_init_DEG_1_UISaveLoadStaticData {
extern float DEG_TO_RAD_UISaveLoadStaticData;
extern float DEG_1_UISaveLoadStaticData;

void init_DEG_1_UISaveLoadStaticData()
{
    DEG_1_UISaveLoadStaticData = DEG_TO_RAD_UISaveLoadStaticData;
}
}   // namespace ns_init_DEG_1_UISaveLoadStaticData

// @f4 0x142ad15a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_UISaveLoadStaticData {
extern unsigned char EmptyIdentifierSC_UISaveLoadStaticData[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_UISaveLoadStaticData()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_UISaveLoadStaticData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_UISaveLoadStaticData

// @f4 0x142ad15b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_UISaveLoadStaticData {
extern float fHk2BSScaleSC_UISaveLoadStaticData;
extern float fBS2HkScaleSC_UISaveLoadStaticData;

// src: reasoned name; caches the reciprocal of a floating-point configuration value.
void InitializeReciprocalConfigurationValue()
{
    fBS2HkScaleSC_UISaveLoadStaticData = 1.0f / fHk2BSScaleSC_UISaveLoadStaticData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_UISaveLoadStaticData

// @f4 0x142ad15d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_UISaveLoadStaticData {
extern float DEG_15_UISaveLoadStaticData;
extern float fMaxAngleToConsiderForwardC_UISaveLoadStaticData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_UISaveLoadStaticData()
{
    fMaxAngleToConsiderForwardC_UISaveLoadStaticData = DEG_15_UISaveLoadStaticData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_UISaveLoadStaticData

// @f4 0x142ad15f0
namespace ns_init_Movement_Constants_fSmallAngleS_UISaveLoadStaticData {
extern float DEG_1_UISaveLoadStaticData;
extern float fSmallAngleS_UISaveLoadStaticData;

void init_Movement_Constants_fSmallAngleS_UISaveLoadStaticData()
{
    fSmallAngleS_UISaveLoadStaticData = DEG_1_UISaveLoadStaticData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_UISaveLoadStaticData

// @f4 0x142ad1610
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UISaveLoadStaticData {
extern float DEG_1_UISaveLoadStaticData;
extern float fSmallAngleSpeedS_UISaveLoadStaticData;

void init_Movement_Constants_fSmallAngleSpeedS_UISaveLoadStaticData()
{
    fSmallAngleSpeedS_UISaveLoadStaticData = DEG_1_UISaveLoadStaticData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UISaveLoadStaticData

// @f4 0x142ad1630
namespace ns_init_bhkConvert_vBS2HkScaleSC_UISaveLoadStaticData {
extern float fBS2HkScaleSC_UISaveLoadStaticData;
extern float vBS2HkScaleSC_UISaveLoadStaticData;
extern float vBS2HkScaleSC_m128_f32_1_UISaveLoadStaticData;
extern float vBS2HkScaleSC_m128_f32_2_UISaveLoadStaticData;

void init_bhkConvert_vBS2HkScaleSC_UISaveLoadStaticData()
{
	vBS2HkScaleSC_UISaveLoadStaticData = fBS2HkScaleSC_UISaveLoadStaticData;
	vBS2HkScaleSC_m128_f32_1_UISaveLoadStaticData = fBS2HkScaleSC_UISaveLoadStaticData;
	vBS2HkScaleSC_m128_f32_2_UISaveLoadStaticData = fBS2HkScaleSC_UISaveLoadStaticData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_UISaveLoadStaticData

// @f4 0x142ad1660
namespace ns_init_bhkConvert_vHk2BSScaleSC_UISaveLoadStaticData {
extern float fHk2BSScaleSC_UISaveLoadStaticData;
extern float vHk2BSScaleSC_UISaveLoadStaticData;
extern float vHk2BSScaleSC_m128_f32_1_UISaveLoadStaticData;
extern float vHk2BSScaleSC_m128_f32_2_UISaveLoadStaticData;

void init_bhkConvert_vHk2BSScaleSC_UISaveLoadStaticData()
{
	vHk2BSScaleSC_UISaveLoadStaticData = fHk2BSScaleSC_UISaveLoadStaticData;
	vHk2BSScaleSC_m128_f32_1_UISaveLoadStaticData = fHk2BSScaleSC_UISaveLoadStaticData;
	vHk2BSScaleSC_m128_f32_2_UISaveLoadStaticData = fHk2BSScaleSC_UISaveLoadStaticData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_UISaveLoadStaticData

// @f4 0x142bf6930
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadStaticData {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadStaticData()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadStaticData
