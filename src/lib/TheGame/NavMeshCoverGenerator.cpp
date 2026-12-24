// Functions of lib/TheGame/NavMeshCoverGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140286540
namespace ns_lambda_3917b636_operator_call_NavMeshCoverGenerator {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_NavMeshCoverGenerator(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_NavMeshCoverGenerator

// @f4 0x140286590
namespace ns_lambda_4b841932_operator_call_NavMeshCoverGenerator {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_NavMeshCoverGenerator(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_NavMeshCoverGenerator

// @f4 0x1402865f0
namespace ns_lambda_54f4aa33_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_54f4aa33_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_54f4aa33_operator_call

// @f4 0x140286670
namespace ns_lambda_1c05a36c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1c05a36c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_1c05a36c_operator_call

// @f4 0x140286720
namespace ns_lambda_6e341358_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e341358_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_6e341358_operator_call

// @f4 0x140286770
namespace ns_lambda_6e341358_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e341358_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_6e341358_helper_func_cdecl

// @f4 0x1402867f0
namespace ns_lambda_a517cd24_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_a517cd24_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_a517cd24_operator_call

// @f4 0x140286810
namespace ns_lambda_a517cd24_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_a517cd24_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_a517cd24_helper_func_cdecl

// @f4 0x1429bf230
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator

// @f4 0x1429bf260
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMeshCoverGenerator {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMeshCoverGenerator(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMeshCoverGenerator

// @f4 0x1429bf270
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator

// @f4 0x1429bf280
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_2

// @f4 0x1429bf290
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_3

// @f4 0x1429bf2a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_4

// @f4 0x1429bf2b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_5

// @f4 0x1429bf2c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_6 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_6;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_6(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_6

// @f4 0x1429bf2d0
namespace ns_init_DEG_15_NavMeshCoverGenerator {
extern float DEG_1_NavMeshCoverGenerator;
extern float real_41700000;
extern float DEG_15_NavMeshCoverGenerator;

void init_DEG_15_NavMeshCoverGenerator()
{
	DEG_15_NavMeshCoverGenerator = real_41700000 * DEG_1_NavMeshCoverGenerator;
}
}   // namespace ns_init_DEG_15_NavMeshCoverGenerator

// @f4 0x1429bf2f0
namespace ns_init_DEG_1_NavMeshCoverGenerator {
extern float DEG_TO_RAD_NavMeshCoverGenerator;
extern float DEG_1_NavMeshCoverGenerator;

void init_DEG_1_NavMeshCoverGenerator()
{
    DEG_1_NavMeshCoverGenerator = DEG_TO_RAD_NavMeshCoverGenerator;
}
}   // namespace ns_init_DEG_1_NavMeshCoverGenerator

// @f4 0x1429bf310
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshCoverGenerator {
extern unsigned char EmptyIdentifierSC_NavMeshCoverGenerator[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshCoverGenerator()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_NavMeshCoverGenerator, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshCoverGenerator

// @f4 0x1429bf320
namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshCoverGenerator {
extern float fHk2BSScaleSC_NavMeshCoverGenerator;
extern float fBS2HkScaleSC_NavMeshCoverGenerator;

float init_bhkConvert_fBS2HkScaleSC_NavMeshCoverGenerator()
{
    fBS2HkScaleSC_NavMeshCoverGenerator = 1.0f / fHk2BSScaleSC_NavMeshCoverGenerator;
    return 1.0f / fHk2BSScaleSC_NavMeshCoverGenerator;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshCoverGenerator

// @f4 0x1429bf340
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshCoverGenerator {
extern float DEG_15_NavMeshCoverGenerator;
extern float fMaxAngleToConsiderForwardC_NavMeshCoverGenerator;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshCoverGenerator()
{
    fMaxAngleToConsiderForwardC_NavMeshCoverGenerator = DEG_15_NavMeshCoverGenerator;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshCoverGenerator

// @f4 0x1429bf360
namespace ns_init_Movement_Constants_fSmallAngleS_NavMeshCoverGenerator {
extern float DEG_1_NavMeshCoverGenerator;
extern float fSmallAngleS_NavMeshCoverGenerator;

void init_Movement_Constants_fSmallAngleS_NavMeshCoverGenerator()
{
    fSmallAngleS_NavMeshCoverGenerator = DEG_1_NavMeshCoverGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_NavMeshCoverGenerator

// @f4 0x1429bf380
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshCoverGenerator {
extern float DEG_1_NavMeshCoverGenerator;
extern float fSmallAngleSpeedS_NavMeshCoverGenerator;

void init_Movement_Constants_fSmallAngleSpeedS_NavMeshCoverGenerator()
{
    fSmallAngleSpeedS_NavMeshCoverGenerator = DEG_1_NavMeshCoverGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshCoverGenerator

// @f4 0x1429bf3a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMeshCoverGenerator {
extern "C" float fBS2HkScaleSC_NavMeshCoverGenerator;
extern "C" float vBS2HkScaleSC_NavMeshCoverGenerator;
extern "C" float vBS2HkScaleSC_m128_f32_1_NavMeshCoverGenerator;
extern "C" float vBS2HkScaleSC_m128_f32_2_NavMeshCoverGenerator;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_NavMeshCoverGenerator()
{
    float v = fBS2HkScaleSC_NavMeshCoverGenerator;
    vBS2HkScaleSC_NavMeshCoverGenerator = v;
    vBS2HkScaleSC_m128_f32_1_NavMeshCoverGenerator = v;
    vBS2HkScaleSC_m128_f32_2_NavMeshCoverGenerator = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NavMeshCoverGenerator

// @f4 0x1429bf3d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMeshCoverGenerator {
extern "C" float fHk2BSScaleSC_NavMeshCoverGenerator;
extern "C" float vHk2BSScaleSC_NavMeshCoverGenerator;
extern "C" float vHk2BSScaleSC_m128_f32_1_NavMeshCoverGenerator;
extern "C" float vHk2BSScaleSC_m128_f32_2_NavMeshCoverGenerator;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_NavMeshCoverGenerator()
{
    float v = fHk2BSScaleSC_NavMeshCoverGenerator;
    vHk2BSScaleSC_NavMeshCoverGenerator = v;
    vHk2BSScaleSC_m128_f32_1_NavMeshCoverGenerator = v;
    vHk2BSScaleSC_m128_f32_2_NavMeshCoverGenerator = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMeshCoverGenerator

// @f4 0x142b61b20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshCoverGenerator

// @f4 0x142b61b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator

// @f4 0x142b61b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_2

// @f4 0x142b61ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_3

// @f4 0x142b61bb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_4

// @f4 0x142b61bc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_5

// @f4 0x142b61bd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NavMeshCoverGenerator_6
