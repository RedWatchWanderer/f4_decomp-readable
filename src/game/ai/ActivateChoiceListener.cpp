// Functions of game/ai/ActivateChoiceListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdlib.h>
#include <math.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1408327d0
namespace ns_lambda_3917b636_operator_call_ActivateChoiceListener {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_ActivateChoiceListener(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_ActivateChoiceListener

// @f4 0x140832820
namespace ns_lambda_4b841932_operator_call_ActivateChoiceListener {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_ActivateChoiceListener(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_ActivateChoiceListener

// @f4 0x140832d30
namespace ns_lambda_e3ebcdff_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_e3ebcdff_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_e3ebcdff_operator_call

// @f4 0x140832db0
namespace ns_lambda_f48b7a1d_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_f48b7a1d_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_f48b7a1d_operator_call

// @f4 0x140832e30
namespace ns_lambda_049faf53_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_049faf53_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_049faf53_operator_call

// @f4 0x140832ec0
namespace ns_lambda_c95b46e5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c95b46e5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_c95b46e5_operator_call

// @f4 0x140832f10
namespace ns_lambda_c95b46e5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c95b46e5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_c95b46e5_helper_func_cdecl

// @f4 0x140832f90
namespace ns_lambda_6a70d508_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_6a70d508_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_6a70d508_operator_call

// @f4 0x140832fb0
namespace ns_lambda_6a70d508_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_6a70d508_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_6a70d508_helper_func_cdecl

// @f4 0x140832fe0
namespace ns_lambda_dda30439_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dda30439_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_dda30439_operator_call

// @f4 0x142a6dee0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener

// @f4 0x142a6df10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActivateChoiceListener {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActivateChoiceListener(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActivateChoiceListener

// @f4 0x142a6df20
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActivateChoiceListener {
struct Matrix34
{
    float entry[3][4];
};

extern Matrix34 Scaleform_Render_Matrix3x4_float_Identity;

// Sets Scaleform_Render_Matrix3x4_float_Identity to the identity rotation.
void init_Scaleform_Render_Matrix3x4_float_Identity_ActivateChoiceListener()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            Scaleform_Render_Matrix3x4_float_Identity.entry[row][column] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActivateChoiceListener

// @f4 0x142a6df70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener

// @f4 0x142a6df80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_2

// @f4 0x142a6df90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_3

// @f4 0x142a6dfa0
namespace ns_init_DEG_15_ActivateChoiceListener {
extern float DEG_1_ActivateChoiceListener;
extern float DEG_15_ActivateChoiceListener;

// Derives one global setting from another at startup.
void init_DEG_15_ActivateChoiceListener()
{
    DEG_15_ActivateChoiceListener = DEG_1_ActivateChoiceListener * 15.0f;
}
}   // namespace ns_init_DEG_15_ActivateChoiceListener

// @f4 0x142a6dfc0
namespace ns_init_DEG_1_ActivateChoiceListener {
extern float DEG_TO_RAD_ActivateChoiceListener;
extern float DEG_1_ActivateChoiceListener;

void init_DEG_1_ActivateChoiceListener()
{
    DEG_1_ActivateChoiceListener = DEG_TO_RAD_ActivateChoiceListener;
}
}   // namespace ns_init_DEG_1_ActivateChoiceListener

// @f4 0x142a6dfe0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActivateChoiceListener {
extern unsigned char EmptyIdentifierSC_ActivateChoiceListener[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActivateChoiceListener()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_ActivateChoiceListener, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActivateChoiceListener

// @f4 0x142a6dff0
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActivateChoiceListener {
extern float fHk2BSScaleSC_ActivateChoiceListener;
extern float fBS2HkScaleSC_ActivateChoiceListener;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ActivateChoiceListener()
{
    fBS2HkScaleSC_ActivateChoiceListener = 1.0f / fHk2BSScaleSC_ActivateChoiceListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActivateChoiceListener

// @f4 0x142a6e010
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActivateChoiceListener {
extern float DEG_15_ActivateChoiceListener;
extern float fMaxAngleToConsiderForwardC_ActivateChoiceListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActivateChoiceListener()
{
    fMaxAngleToConsiderForwardC_ActivateChoiceListener = DEG_15_ActivateChoiceListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActivateChoiceListener

// @f4 0x142a6e030
namespace ns_init_Movement_Constants_fSmallAngleS_ActivateChoiceListener {
extern float DEG_1_ActivateChoiceListener;
extern float fSmallAngleS_ActivateChoiceListener;

void init_Movement_Constants_fSmallAngleS_ActivateChoiceListener()
{
    fSmallAngleS_ActivateChoiceListener = DEG_1_ActivateChoiceListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActivateChoiceListener

// @f4 0x142a6e050
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActivateChoiceListener {
extern float DEG_1_ActivateChoiceListener;
extern float fSmallAngleSpeedS_ActivateChoiceListener;

void init_Movement_Constants_fSmallAngleSpeedS_ActivateChoiceListener()
{
    fSmallAngleSpeedS_ActivateChoiceListener = DEG_1_ActivateChoiceListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActivateChoiceListener

// @f4 0x142a6e070
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActivateChoiceListener {
extern float fBS2HkScaleSC_ActivateChoiceListener;
extern float vBS2HkScaleSC_ActivateChoiceListener;
extern float vBS2HkScaleSC_m128_f32_1_ActivateChoiceListener;
extern float vBS2HkScaleSC_m128_f32_2_ActivateChoiceListener;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ActivateChoiceListener()
{
    vBS2HkScaleSC_ActivateChoiceListener = fBS2HkScaleSC_ActivateChoiceListener;
    vBS2HkScaleSC_m128_f32_1_ActivateChoiceListener = fBS2HkScaleSC_ActivateChoiceListener;
    vBS2HkScaleSC_m128_f32_2_ActivateChoiceListener = fBS2HkScaleSC_ActivateChoiceListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActivateChoiceListener

// @f4 0x142a6e0a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActivateChoiceListener {
extern float fHk2BSScaleSC_ActivateChoiceListener;
extern float vHk2BSScaleSC_ActivateChoiceListener;
extern float vHk2BSScaleSC_m128_f32_1_ActivateChoiceListener;
extern float vHk2BSScaleSC_m128_f32_2_ActivateChoiceListener;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ActivateChoiceListener()
{
    vHk2BSScaleSC_ActivateChoiceListener = fHk2BSScaleSC_ActivateChoiceListener;
    vHk2BSScaleSC_m128_f32_1_ActivateChoiceListener = fHk2BSScaleSC_ActivateChoiceListener;
    vHk2BSScaleSC_m128_f32_2_ActivateChoiceListener = fHk2BSScaleSC_ActivateChoiceListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActivateChoiceListener

// @f4 0x142bc34c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActivateChoiceListener

// @f4 0x142bc3520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener

// @f4 0x142bc3530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_2

// @f4 0x142bc3540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActivateChoiceListener_3
