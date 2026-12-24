// Functions of shared/tesforms/world/TESObjectREFR_Sync in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1429ce670
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Sync {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Sync();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Sync() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Sync);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Sync

// @f4 0x1429ce6a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_Sync {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_Sync()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR_Sync

// @f4 0x1429ce6b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync

// @f4 0x1429ce6c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_2

// @f4 0x1429ce6d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_3

// @f4 0x1429ce6e0
namespace ns_init_TESObjectREFRSync_REFRSyncController_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t TESObjectREFRSync_REFRSyncController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string REFRSyncController; registers this Gamebryo type.
void RegisterType_REFRSyncController()
{
    NiRTTI_ctor(&TESObjectREFRSync_REFRSyncController_ms_RTTI, "REFRSyncController", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_TESObjectREFRSync_REFRSyncController_ms_RTTI

// @f4 0x1429ce700
namespace ns_init_DEG_15_TESObjectREFR_Sync {
extern float DEG_1_TESObjectREFR_Sync;
extern float real_41700000;
extern float DEG_15_TESObjectREFR_Sync;

void init_DEG_15_TESObjectREFR_Sync()
{
	DEG_15_TESObjectREFR_Sync = real_41700000 * DEG_1_TESObjectREFR_Sync;
}
}   // namespace ns_init_DEG_15_TESObjectREFR_Sync

// @f4 0x1429ce720
namespace ns_init_DEG_1_TESObjectREFR_Sync {
extern float DEG_TO_RAD_TESObjectREFR_Sync;
extern float DEG_1_TESObjectREFR_Sync;

void init_DEG_1_TESObjectREFR_Sync()
{
    DEG_1_TESObjectREFR_Sync = DEG_TO_RAD_TESObjectREFR_Sync;
}
}   // namespace ns_init_DEG_1_TESObjectREFR_Sync

// @f4 0x1429ce740
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_Sync {
extern unsigned char EmptyIdentifierSC_TESObjectREFR_Sync[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_Sync()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESObjectREFR_Sync, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR_Sync

// @f4 0x1429ce750
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Sync {
extern float fHk2BSScaleSC_TESObjectREFR_Sync;
extern float fBS2HkScaleSC_TESObjectREFR_Sync;

float init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Sync()
{
    fBS2HkScaleSC_TESObjectREFR_Sync = 1.0f / fHk2BSScaleSC_TESObjectREFR_Sync;
    return 1.0f / fHk2BSScaleSC_TESObjectREFR_Sync;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR_Sync

// @f4 0x1429ce770
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR_Sync {
extern float DEG_15_TESObjectREFR_Sync;
extern float fMaxAngleToConsiderForwardC_TESObjectREFR_Sync;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR_Sync()
{
    fMaxAngleToConsiderForwardC_TESObjectREFR_Sync = DEG_15_TESObjectREFR_Sync;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR_Sync

// @f4 0x1429ce790
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectREFR_Sync {
extern float DEG_1_TESObjectREFR_Sync;
extern float fSmallAngleS_TESObjectREFR_Sync;

void init_Movement_Constants_fSmallAngleS_TESObjectREFR_Sync()
{
    fSmallAngleS_TESObjectREFR_Sync = DEG_1_TESObjectREFR_Sync;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectREFR_Sync

// @f4 0x1429ce7b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_Sync {
extern float DEG_1_TESObjectREFR_Sync;
extern float fSmallAngleSpeedS_TESObjectREFR_Sync;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_Sync()
{
    fSmallAngleSpeedS_TESObjectREFR_Sync = DEG_1_TESObjectREFR_Sync;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR_Sync

// @f4 0x1429ce7d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Sync {
extern "C" float fBS2HkScaleSC_TESObjectREFR_Sync;
extern "C" float vBS2HkScaleSC_TESObjectREFR_Sync;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectREFR_Sync;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectREFR_Sync;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Sync()
{
    float v = fBS2HkScaleSC_TESObjectREFR_Sync;
    vBS2HkScaleSC_TESObjectREFR_Sync = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectREFR_Sync = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectREFR_Sync = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR_Sync

// @f4 0x1429ce800
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Sync {
extern "C" float fHk2BSScaleSC_TESObjectREFR_Sync;
extern "C" float vHk2BSScaleSC_TESObjectREFR_Sync;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectREFR_Sync;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectREFR_Sync;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Sync()
{
    float v = fHk2BSScaleSC_TESObjectREFR_Sync;
    vHk2BSScaleSC_TESObjectREFR_Sync = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectREFR_Sync = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectREFR_Sync = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR_Sync

// @f4 0x142b6ab60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Sync {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR_Sync

// @f4 0x142b6abc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync

// @f4 0x142b6abd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_2

// @f4 0x142b6abe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectREFR_Sync_3
