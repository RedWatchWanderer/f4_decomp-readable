// Functions of lib/TheGame/BGSLOSGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1407fe0a0
namespace ns_lambda_3917b636_operator_call_BGSLOSGenerator {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BGSLOSGenerator(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSLOSGenerator

// @f4 0x1407fe0f0
namespace ns_lambda_4b841932_operator_call_BGSLOSGenerator {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_BGSLOSGenerator(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSLOSGenerator

// @f4 0x1407fe150
namespace ns_lambda_368e9aa6_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_368e9aa6_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_368e9aa6_operator_call

// @f4 0x1407fe1d0
namespace ns_lambda_f997f06e_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_f997f06e_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_f997f06e_operator_call

// @f4 0x1407fe2a0
namespace ns_lambda_5ee890d6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_5ee890d6_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_5ee890d6_operator_call

// @f4 0x1407fe2c0
namespace ns_lambda_5ee890d6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5ee890d6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_5ee890d6_helper_func_cdecl

// @f4 0x1407fe310
namespace ns_lambda_3c9d86aa_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_3c9d86aa_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_3c9d86aa_operator_call

// @f4 0x1407fe360
namespace ns_lambda_3c9d86aa_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3c9d86aa_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_3c9d86aa_helper_func_cdecl

// @f4 0x142a6b660
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator

// @f4 0x142a6b690
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLOSGenerator {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLOSGenerator(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLOSGenerator

// @f4 0x142a6b6a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator

// @f4 0x142a6b6b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_2

// @f4 0x142a6b6c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_3

// @f4 0x142a6b6d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_4

// @f4 0x142a6b6e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_5

// @f4 0x142a6b6f0
namespace ns_init_DEG_15_BGSLOSGenerator {
extern float DEG_1_BGSLOSGenerator;
extern float DEG_15_BGSLOSGenerator;

// Derives one global setting from another at startup.
void init_DEG_15_BGSLOSGenerator()
{
    DEG_15_BGSLOSGenerator = DEG_1_BGSLOSGenerator * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSLOSGenerator

// @f4 0x142a6b710
namespace ns_init_DEG_1_BGSLOSGenerator {
extern float DEG_TO_RAD_BGSLOSGenerator;
extern float DEG_1_BGSLOSGenerator;

void init_DEG_1_BGSLOSGenerator()
{
    DEG_1_BGSLOSGenerator = DEG_TO_RAD_BGSLOSGenerator;
}
}   // namespace ns_init_DEG_1_BGSLOSGenerator

// @f4 0x142a6b730
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLOSGenerator {
extern unsigned char EmptyIdentifierSC_BGSLOSGenerator[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLOSGenerator()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSLOSGenerator, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLOSGenerator

// @f4 0x142a6b740
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLOSGenerator {
extern float fHk2BSScaleSC_BGSLOSGenerator;
extern float fBS2HkScaleSC_BGSLOSGenerator;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSLOSGenerator()
{
    fBS2HkScaleSC_BGSLOSGenerator = 1.0f / fHk2BSScaleSC_BGSLOSGenerator;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLOSGenerator

// @f4 0x142a6b760
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLOSGenerator {
extern float DEG_15_BGSLOSGenerator;
extern float fMaxAngleToConsiderForwardC_BGSLOSGenerator;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLOSGenerator()
{
    fMaxAngleToConsiderForwardC_BGSLOSGenerator = DEG_15_BGSLOSGenerator;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLOSGenerator

// @f4 0x142a6b780
namespace ns_init_Movement_Constants_fSmallAngleS_BGSLOSGenerator {
extern float DEG_1_BGSLOSGenerator;
extern float fSmallAngleS_BGSLOSGenerator;

void init_Movement_Constants_fSmallAngleS_BGSLOSGenerator()
{
    fSmallAngleS_BGSLOSGenerator = DEG_1_BGSLOSGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSLOSGenerator

// @f4 0x142a6b7a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSLOSGenerator {
extern float DEG_1_BGSLOSGenerator;
extern float fSmallAngleSpeedS_BGSLOSGenerator;

void init_Movement_Constants_fSmallAngleSpeedS_BGSLOSGenerator()
{
    fSmallAngleSpeedS_BGSLOSGenerator = DEG_1_BGSLOSGenerator;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSLOSGenerator

// @f4 0x142a6b7c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenerator {
extern float fBS2HkScaleSC_BGSLOSGenerator;
extern float vBS2HkScaleSC_BGSLOSGenerator;
extern float vBS2HkScaleSC_m128_f32_1_BGSLOSGenerator;
extern float vBS2HkScaleSC_m128_f32_2_BGSLOSGenerator;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSLOSGenerator()
{
    vBS2HkScaleSC_BGSLOSGenerator = fBS2HkScaleSC_BGSLOSGenerator;
    vBS2HkScaleSC_m128_f32_1_BGSLOSGenerator = fBS2HkScaleSC_BGSLOSGenerator;
    vBS2HkScaleSC_m128_f32_2_BGSLOSGenerator = fBS2HkScaleSC_BGSLOSGenerator;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenerator

// @f4 0x142a6b7f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLOSGenerator {
extern float fHk2BSScaleSC_BGSLOSGenerator;
extern float vHk2BSScaleSC_BGSLOSGenerator;
extern float vHk2BSScaleSC_m128_f32_1_BGSLOSGenerator;
extern float vHk2BSScaleSC_m128_f32_2_BGSLOSGenerator;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSLOSGenerator()
{
    vHk2BSScaleSC_BGSLOSGenerator = fHk2BSScaleSC_BGSLOSGenerator;
    vHk2BSScaleSC_m128_f32_1_BGSLOSGenerator = fHk2BSScaleSC_BGSLOSGenerator;
    vHk2BSScaleSC_m128_f32_2_BGSLOSGenerator = fHk2BSScaleSC_BGSLOSGenerator;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLOSGenerator

// @f4 0x142bc2250
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLOSGenerator

// @f4 0x142bc22b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator

// @f4 0x142bc22c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_2

// @f4 0x142bc22d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_3

// @f4 0x142bc22e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_4

// @f4 0x142bc22f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSLOSGenerator_5
