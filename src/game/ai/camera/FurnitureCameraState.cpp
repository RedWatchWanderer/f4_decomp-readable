// Functions of game/ai/camera/FurnitureCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1412472a0
namespace ns_lambda_f8540068_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f8540068_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_f8540068_operator_call

// @f4 0x141247320
namespace ns_lambda_f09d83ea_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f09d83ea_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_f09d83ea_operator_call

// @f4 0x1412473b0
namespace ns_lambda_f99ba986_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_f99ba986_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_f99ba986_operator_call

// @f4 0x1412473d0
namespace ns_lambda_f99ba986_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_f99ba986_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_f99ba986_helper_func_cdecl

// @f4 0x141247420
namespace ns_lambda_558d7aa4_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_558d7aa4_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_558d7aa4_operator_call

// @f4 0x141247470
namespace ns_lambda_558d7aa4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_558d7aa4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_558d7aa4_helper_func_cdecl

// @f4 0x142ac3950
namespace ns_init_DEG_15_FurnitureCameraState {
extern float DEG_1_FurnitureCameraState;
extern float real_41700000;
extern float DEG_15_FurnitureCameraState;

void init_DEG_15_FurnitureCameraState()
{
	DEG_15_FurnitureCameraState = real_41700000 * DEG_1_FurnitureCameraState;
}
}   // namespace ns_init_DEG_15_FurnitureCameraState

// @f4 0x142ac3970
namespace ns_init_DEG_1_FurnitureCameraState {
extern float DEG_TO_RAD_FurnitureCameraState;
extern float DEG_1_FurnitureCameraState;

void init_DEG_1_FurnitureCameraState()
{
    DEG_1_FurnitureCameraState = DEG_TO_RAD_FurnitureCameraState;
}
}   // namespace ns_init_DEG_1_FurnitureCameraState

// @f4 0x142ac3990
namespace ns_init_DEG_360_FurnitureCameraState {
extern float DEG_1_FurnitureCameraState;
extern float real_43b40000;
extern float DEG_360_FurnitureCameraState;

void init_DEG_360_FurnitureCameraState()
{
	DEG_360_FurnitureCameraState = real_43b40000 * DEG_1_FurnitureCameraState;
}
}   // namespace ns_init_DEG_360_FurnitureCameraState

// @f4 0x142ac39b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FurnitureCameraState {
extern unsigned char EmptyIdentifierSC_FurnitureCameraState[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FurnitureCameraState()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_FurnitureCameraState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FurnitureCameraState

// @f4 0x142ac39c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_FurnitureCameraState {
extern float fHk2BSScaleSC_FurnitureCameraState;
extern float fBS2HkScaleSC_FurnitureCameraState;

float init_bhkConvert_fBS2HkScaleSC_FurnitureCameraState()
{
    fBS2HkScaleSC_FurnitureCameraState = 1.0f / fHk2BSScaleSC_FurnitureCameraState;
    return 1.0f / fHk2BSScaleSC_FurnitureCameraState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FurnitureCameraState

// @f4 0x142ac3ac0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FurnitureCameraState {
extern float DEG_15_FurnitureCameraState;
extern float fMaxAngleToConsiderForwardC_FurnitureCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FurnitureCameraState()
{
    fMaxAngleToConsiderForwardC_FurnitureCameraState = DEG_15_FurnitureCameraState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FurnitureCameraState

// @f4 0x142ac3ae0
namespace ns_init_Movement_Constants_fSmallAngleS_FurnitureCameraState {
extern float DEG_1_FurnitureCameraState;
extern float fSmallAngleS_FurnitureCameraState;

void init_Movement_Constants_fSmallAngleS_FurnitureCameraState()
{
    fSmallAngleS_FurnitureCameraState = DEG_1_FurnitureCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FurnitureCameraState

// @f4 0x142ac3b00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FurnitureCameraState {
extern float DEG_1_FurnitureCameraState;
extern float fSmallAngleSpeedS_FurnitureCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_FurnitureCameraState()
{
    fSmallAngleSpeedS_FurnitureCameraState = DEG_1_FurnitureCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FurnitureCameraState

// @f4 0x142ac3dc0
namespace ns_init_bhkConvert_vBS2HkScaleSC_FurnitureCameraState {
extern float fBS2HkScaleSC_FurnitureCameraState;
extern float vBS2HkScaleSC_FurnitureCameraState;
extern float vBS2HkScaleSC_m128_f32_1_FurnitureCameraState;
extern float vBS2HkScaleSC_m128_f32_2_FurnitureCameraState;

void init_bhkConvert_vBS2HkScaleSC_FurnitureCameraState()
{
	vBS2HkScaleSC_FurnitureCameraState = fBS2HkScaleSC_FurnitureCameraState;
	vBS2HkScaleSC_m128_f32_1_FurnitureCameraState = fBS2HkScaleSC_FurnitureCameraState;
	vBS2HkScaleSC_m128_f32_2_FurnitureCameraState = fBS2HkScaleSC_FurnitureCameraState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FurnitureCameraState

// @f4 0x142ac3df0
namespace ns_init_bhkConvert_vHk2BSScaleSC_FurnitureCameraState {
extern float fHk2BSScaleSC_FurnitureCameraState;
extern float vHk2BSScaleSC_FurnitureCameraState[3];

// src: reasoned name (static initializer filling a global float triple from a shared constant)
void InitPoint()
{
    vHk2BSScaleSC_FurnitureCameraState[0] = fHk2BSScaleSC_FurnitureCameraState;
    vHk2BSScaleSC_FurnitureCameraState[1] = fHk2BSScaleSC_FurnitureCameraState;
    vHk2BSScaleSC_FurnitureCameraState[2] = fHk2BSScaleSC_FurnitureCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FurnitureCameraState

// @f4 0x142beed10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FurnitureCameraState {
// atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FurnitureCameraState: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        HandleRefCounted* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    HandleRefCounted* object;
    unsigned __int64 unk08;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FurnitureCameraState()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FurnitureCameraState

// @f4 0x142beeda0
namespace ns_atexit_FurnitureCameraState_Update_camTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char camTarget_FurnitureCameraState;
void BSFixedString_dtor(void *object);

void atexit_FurnitureCameraState_Update_camTarget() { BSFixedString_dtor(&camTarget_FurnitureCameraState); }
}   // namespace ns_atexit_FurnitureCameraState_Update_camTarget
