// Functions of shared/ai/BGSAIOpsMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "types/BGSAIOperationsMeter.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x1406a2c70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIOpsMeter_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIOpsMeter_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSAIOpsMeter_lambda_3917b636_operator_call

// @f4 0x1406a2cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIOpsMeter_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSAIOpsMeter_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSAIOpsMeter_lambda_4b841932_operator_call

// @f4 0x1406a2d10  shared/ai/BGSAIOpsMeter.cpp:43
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern uint32_t iPathRequestsAllowedPerFrame_uValue_str;
extern uint32_t iEnumRefsAllowedPerFrame_uValue_str;
extern uint32_t iUpdateDetectionsAllowedPerFrame_uValue_str;

BGSAIOperationsMeter* BGSAIOperationsMeter_ctor(BGSAIOperationsMeter* self)
{
    BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter = reinterpret_cast<uint64_t>(self);
    self->uiPathRequestsAllowedThisFrame = 0;
    const uint32_t pathRequestsAllowedPerFrame = iPathRequestsAllowedPerFrame_uValue_str;
    self->uiPathRequestsDeniedTotal = 0;
    self->uiMaxPathRequestsAllowed = 0;
    self->uiPathRequestsAllowedPerFrame = pathRequestsAllowedPerFrame;
    self->uiPathRequestsDeniedThisFrame = 0;
    self->uiEnumRefsAllowedThisFrame = 0;
    const uint32_t enumRefsAllowedPerFrame = iEnumRefsAllowedPerFrame_uValue_str;
    self->uiEnumRefsDeniedThisFrame = 0;
    self->uiEnumRefsDeniedTotal = 0;
    self->uiEnumRefsAllowedPerFrame = enumRefsAllowedPerFrame;
    const uint32_t updateDetectionsAllowedPerFrame = iUpdateDetectionsAllowedPerFrame_uValue_str;
    self->uiUpdateDetectionsAllowedThisFrame = 0;
    self->uiUpdateDetectionsAllowedPerFrame = updateDetectionsAllowedPerFrame;
    self->uiWanderRequestsMade = 0;
    self->uiWanderExpensiveRequestsMade = 0;
    self->uiWanderPointsTried = 0;
    self->uiWanderWorstNumberOfPointsTried = 0;
    return self;
}

// @f4 0x1406a2d60  shared/ai/BGSAIOpsMeter.cpp:70
extern uint32_t iPathRequestsAllowedPerFrame_uValue_str;


void BGSAIOperationsMeter::NewFrame()
{
    uint32_t high = uiPathRequestsAllowedThisFrame;
    if (uiMaxPathRequestsAllowed > high)
        high = uiMaxPathRequestsAllowed;
    uiMaxPathRequestsAllowed = high;

    if (uiPathRequestsDeniedThisFrame > 0)
        ++uiPathRequestsAllowedPerFrame;
    else
        uiPathRequestsAllowedPerFrame = iPathRequestsAllowedPerFrame_uValue_str;

    uiPathRequestsAllowedThisFrame = 0;
    uiPathRequestsDeniedThisFrame = 0;
    uiEnumRefsAllowedThisFrame = 0;
    uiEnumRefsDeniedThisFrame = 0;
    uiUpdateDetectionsAllowedThisFrame = 0;
}

// @f4 0x1406a2db0  shared/ai/BGSAIOpsMeter.cpp:137
extern "C" void* pPlayer;
extern "C" bool PlayerCharacter_IsSleepingorResting(void* self);

struct BGSAIOperationsMeter_CheckPermissionForPathing_Struct {
    uint32_t unk00;
    uint32_t uiPathRequestsAllowedThisFrame;
    uint32_t uiPathRequestsAllowedPerFrame;
    uint32_t uiPathRequestsDeniedThisFrame;
    uint32_t uiPathRequestsUnskippableThisFrame;
    uint32_t uiPathRequestsDeniedTotal;
};

extern "C" bool BGSAIOperationsMeter_CheckPermissionForPathing(BGSAIOperationsMeter_CheckPermissionForPathing_Struct* self)
{
    uint32_t value = self->uiPathRequestsAllowedPerFrame;
    if (self->uiPathRequestsAllowedThisFrame >= value) {
        if (!PlayerCharacter_IsSleepingorResting(pPlayer)) {
            ++self->uiPathRequestsDeniedThisFrame;
            ++self->uiPathRequestsDeniedTotal;
            return false;
        }
    }
    return true;
}

// @f4 0x1406a2df0  shared/ai/BGSAIOpsMeter.cpp:157

// Updates the object's field in place.
void BGSAIOperationsMeter::LogPathing() { uiPathRequestsAllowedThisFrame++; }

// @f4 0x1406a2e00  shared/ai/BGSAIOpsMeter.cpp:167

bool BGSAIOperationsMeter::CheckAndLogPermissionForPathing()
{
    uint32_t cur = uiPathRequestsAllowedThisFrame;
    bool bresult = cur < uiPathRequestsAllowedPerFrame;
    if (bresult) {
        uiPathRequestsAllowedThisFrame = cur + 1;
    } else {
        uiPathRequestsDeniedThisFrame++;
        uiPathRequestsDeniedTotal++;
    }
    return bresult;
}

// @f4 0x1406a2e20  shared/ai/BGSAIOpsMeter.cpp:205

bool BGSAIOperationsMeter::CheckPermissionForEnumRefs()
{
    bool bresult = uiEnumRefsAllowedThisFrame < uiEnumRefsAllowedPerFrame;
    if (!bresult)
    {
        ++uiEnumRefsDeniedThisFrame;
        ++uiEnumRefsDeniedTotal;
    }
    return bresult;
}

// @f4 0x1406a2e40  shared/ai/BGSAIOpsMeter.cpp:222

// Updates the object's field in place.
void BGSAIOperationsMeter::LogEnumRefs() { uiEnumRefsAllowedThisFrame++; }

// @f4 0x1406a2e50  shared/ai/BGSAIOpsMeter.cpp:186
struct Obj
{
    int unk00;
    int uiPathRequestsAllowedThisFrame;
    int uiPathRequestsAllowedPerFrame;
    int uiPathRequestsDeniedThisFrame;
    int uiPathRequestsUnskippableThisFrame;
    int uiPathRequestsDeniedTotal;
    int uiMaxPathRequestsAllowed;
    unsigned int uiEnumRefsAllowedThisFrame;
    unsigned int uiEnumRefsAllowedPerFrame;
    int uiEnumRefsDeniedThisFrame;
    int uiEnumRefsDeniedTotal;
};

bool BGSAIOperationsMeter_CheckAndLogPermissionForEnumRefs(Obj* self)
{
    bool bresult = self->uiEnumRefsAllowedThisFrame < self->uiEnumRefsAllowedPerFrame;
    if (bresult)
        self->uiEnumRefsAllowedThisFrame++;
    else
    {
        self->uiEnumRefsDeniedThisFrame++;
        self->uiEnumRefsDeniedTotal++;
    }
    return bresult;
}

// @f4 0x1406a2e70  shared/ai/BGSAIOpsMeter.cpp:240

// Updates the object's field in place.
void BGSAIOperationsMeter::LogUpdateDetection() { uiUpdateDetectionsAllowedThisFrame++; }

// @f4 0x1406a2e80  shared/ai/BGSAIOpsMeter.cpp:231
bool BGSAIOperationsMeter_CheckPermissionForUpdateDetection(const BGSAIOperationsMeter* object) {
  const BGSAIOperationsMeter* bytes = object;
  uint32_t value = bytes->uiUpdateDetectionsAllowedPerFrame;
  return bytes->uiUpdateDetectionsAllowedThisFrame < value;
}

// @f4 0x1406a2e90  shared/ai/BGSAIOpsMeter.cpp:248
struct TargetStruct {
    uint8_t unk00[0x34];
    uint32_t uiWanderRequestsMade;
    uint32_t uiWanderExpensiveRequestsMade;
    uint32_t uiWanderPointsTried;
    uint32_t uiWanderWorstNumberOfPointsTried;
};

extern "C" void BGSAIOperationsMeter_LogWanderPointsTried(TargetStruct* self, uint32_t auiPointsTried) {
    self->uiWanderRequestsMade++;
    self->uiWanderPointsTried += auiPointsTried;

    if (auiPointsTried > self->uiWanderWorstNumberOfPointsTried) {
        self->uiWanderWorstNumberOfPointsTried = auiPointsTried;
    }

    if (auiPointsTried * 2 > self->uiWanderWorstNumberOfPointsTried) {
        self->uiWanderExpensiveRequestsMade++;
    }
}

// @f4 0x1406a2ec0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSAIOpsMeter_lambda_bb91451c_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}

// @f4 0x1406a2ed0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIOpsMeter_lambda_bb91451c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIOpsMeter_lambda_bb91451c_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSAIOpsMeter_lambda_bb91451c_operator_call

// @f4 0x1406a2f50  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAIOpsMeter_lambda_9b016173_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}

// @f4 0x1406a2fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIOpsMeter_lambda_5a2ac30a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAIOpsMeter_lambda_5a2ac30a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIOpsMeter_lambda_5a2ac30a_operator_call

// @f4 0x1406a3000  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSAIOpsMeter_lambda_5a2ac30a_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1406a3050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIOpsMeter_lambda_8d8294c7_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSAIOpsMeter_lambda_8d8294c7_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSAIOpsMeter_lambda_8d8294c7_operator_call

// @f4 0x1406a30a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIOpsMeter_lambda_8d8294c7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIOpsMeter_lambda_8d8294c7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAIOpsMeter_lambda_8d8294c7_helper_func_cdecl

// @f4 0x142a55c40  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIOpsMeter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIOpsMeter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIOpsMeter);
}

// @f4 0x142a55c70  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIOpsMeter(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a55c80  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter);
}

// @f4 0x142a55c90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter

// @f4 0x142a55ca0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter);
}

// @f4 0x142a55cb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSAIOpsMeter {
extern float DEG_1_BGSAIOpsMeter;
extern float DEG_15_BGSAIOpsMeter;

void init_DEG_15_BGSAIOpsMeter()
{
	DEG_15_BGSAIOpsMeter = 15.0f * DEG_1_BGSAIOpsMeter;
}
}   // namespace ns_init_DEG_15_BGSAIOpsMeter

// @f4 0x142a55cd0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSAIOpsMeter;
extern float DEG_1_BGSAIOpsMeter;

void init_DEG_1_BGSAIOpsMeter()
{
    DEG_1_BGSAIOpsMeter = DEG_TO_RAD_BGSAIOpsMeter;
}

// @f4 0x142a55cf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAIOpsMeter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIOpsMeter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAIOpsMeter, 0);
}

// @f4 0x142a55d00  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSAIOpsMeter;
extern float fBS2HkScaleSC_BGSAIOpsMeter;

void init_bhkConvert_fBS2HkScaleSC_BGSAIOpsMeter()
{
    fBS2HkScaleSC_BGSAIOpsMeter = 1.0f / fHk2BSScaleSC_BGSAIOpsMeter;
}

// @f4 0x142a55d20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIOpsMeter {
extern float DEG_15_BGSAIOpsMeter;
extern float fMaxAngleToConsiderForwardC_BGSAIOpsMeter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIOpsMeter()
{
    fMaxAngleToConsiderForwardC_BGSAIOpsMeter = DEG_15_BGSAIOpsMeter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSAIOpsMeter

// @f4 0x142a55d40  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSAIOpsMeter;
extern float fSmallAngleS_BGSAIOpsMeter;

void init_Movement_Constants_fSmallAngleS_BGSAIOpsMeter()
{
    fSmallAngleS_BGSAIOpsMeter = DEG_1_BGSAIOpsMeter;
}

// @f4 0x142a55d60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAIOpsMeter {
extern float DEG_1_BGSAIOpsMeter;
extern float fSmallAngleSpeedS_BGSAIOpsMeter;

void init_Movement_Constants_fSmallAngleSpeedS_BGSAIOpsMeter()
{
    fSmallAngleSpeedS_BGSAIOpsMeter = DEG_1_BGSAIOpsMeter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSAIOpsMeter

// @f4 0x142a55f00  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSAIOpsMeter;
extern float vBS2HkScaleSC_BGSAIOpsMeter;
extern float vBS2HkScaleSC_m128_f32_1_BGSAIOpsMeter;
extern float vBS2HkScaleSC_m128_f32_2_BGSAIOpsMeter;

void init_bhkConvert_vBS2HkScaleSC_BGSAIOpsMeter()
{
	vBS2HkScaleSC_BGSAIOpsMeter = fBS2HkScaleSC_BGSAIOpsMeter;
	vBS2HkScaleSC_m128_f32_1_BGSAIOpsMeter = fBS2HkScaleSC_BGSAIOpsMeter;
	vBS2HkScaleSC_m128_f32_2_BGSAIOpsMeter = fBS2HkScaleSC_BGSAIOpsMeter;
}

// @f4 0x142a55f30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAIOpsMeter {
extern float fHk2BSScaleSC_BGSAIOpsMeter;
extern float vHk2BSScaleSC_BGSAIOpsMeter;
extern float vHk2BSScaleSC_m128_f32_1_BGSAIOpsMeter;
extern float vHk2BSScaleSC_m128_f32_2_BGSAIOpsMeter;

void init_bhkConvert_vHk2BSScaleSC_BGSAIOpsMeter()
{
	vHk2BSScaleSC_BGSAIOpsMeter = fHk2BSScaleSC_BGSAIOpsMeter;
	vHk2BSScaleSC_m128_f32_1_BGSAIOpsMeter = fHk2BSScaleSC_BGSAIOpsMeter;
	vHk2BSScaleSC_m128_f32_2_BGSAIOpsMeter = fHk2BSScaleSC_BGSAIOpsMeter;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSAIOpsMeter

// @f4 0x142bb8200
// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = (1 << 21) - 1;
    NiPtrElem* p = reinterpret_cast<NiPtrElem*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject) + (1 << 21);
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bb8260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIOpsMeter

// @f4 0x142bb8270
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIOpsMeter()
{
}

// @f4 0x142bb8280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSAIOpsMeter
