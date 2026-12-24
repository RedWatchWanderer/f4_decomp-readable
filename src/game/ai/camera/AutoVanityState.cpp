// Functions of game/ai/camera/AutoVanityState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142ac2650
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState

// @f4 0x142ac2680
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AutoVanityState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AutoVanityState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AutoVanityState

// @f4 0x142ac2690
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState

// @f4 0x142ac26a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_2

// @f4 0x142ac26b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_3

// @f4 0x142ac26c0
namespace ns_init_DEG_15_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float real_41700000;
extern float DEG_15_AutoVanityState;

void init_DEG_15_AutoVanityState()
{
	DEG_15_AutoVanityState = real_41700000 * DEG_1_AutoVanityState;
}
}   // namespace ns_init_DEG_15_AutoVanityState

// @f4 0x142ac26e0
namespace ns_init_DEG_1_AutoVanityState {
extern float DEG_TO_RAD_AutoVanityState;
extern float DEG_1_AutoVanityState;

void init_DEG_1_AutoVanityState()
{
    DEG_1_AutoVanityState = DEG_TO_RAD_AutoVanityState;
}
}   // namespace ns_init_DEG_1_AutoVanityState

// @f4 0x142ac2700
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AutoVanityState {
extern unsigned char EmptyIdentifierSC_AutoVanityState[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AutoVanityState()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AutoVanityState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AutoVanityState

// @f4 0x142ac2780
namespace ns_init_bhkConvert_fBS2HkScaleSC_AutoVanityState {
extern float fHk2BSScaleSC_AutoVanityState;
extern float fBS2HkScaleSC_AutoVanityState;

float init_bhkConvert_fBS2HkScaleSC_AutoVanityState()
{
    fBS2HkScaleSC_AutoVanityState = 1.0f / fHk2BSScaleSC_AutoVanityState;
    return 1.0f / fHk2BSScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AutoVanityState

// @f4 0x142ac2810
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState {
extern float DEG_15_AutoVanityState;
extern float fMaxAngleToConsiderForwardC_AutoVanityState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState()
{
    fMaxAngleToConsiderForwardC_AutoVanityState = DEG_15_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState

// @f4 0x142ac2830
namespace ns_init_Movement_Constants_fSmallAngleS_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float fSmallAngleS_AutoVanityState;

void init_Movement_Constants_fSmallAngleS_AutoVanityState()
{
    fSmallAngleS_AutoVanityState = DEG_1_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AutoVanityState

// @f4 0x142ac2850
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float fSmallAngleSpeedS_AutoVanityState;

void init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState()
{
    fSmallAngleSpeedS_AutoVanityState = DEG_1_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState

// @f4 0x142ac28e0
namespace ns_init_bhkConvert_vBS2HkScaleSC_AutoVanityState {
extern float fBS2HkScaleSC_AutoVanityState;
extern float vBS2HkScaleSC_AutoVanityState;
extern float vBS2HkScaleSC_m128_f32_1_AutoVanityState;
extern float vBS2HkScaleSC_m128_f32_2_AutoVanityState;

void init_bhkConvert_vBS2HkScaleSC_AutoVanityState()
{
	vBS2HkScaleSC_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
	vBS2HkScaleSC_m128_f32_1_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
	vBS2HkScaleSC_m128_f32_2_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AutoVanityState

// @f4 0x142ac2910
namespace ns_init_bhkConvert_vHk2BSScaleSC_AutoVanityState {
extern float fHk2BSScaleSC_AutoVanityState;
extern float vHk2BSScaleSC_AutoVanityState;
extern float vHk2BSScaleSC_m128_f32_1_AutoVanityState;
extern float vHk2BSScaleSC_m128_f32_2_AutoVanityState;

void init_bhkConvert_vHk2BSScaleSC_AutoVanityState()
{
	vHk2BSScaleSC_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
	vHk2BSScaleSC_m128_f32_1_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
	vHk2BSScaleSC_m128_f32_2_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AutoVanityState

// @f4 0x142bee450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState

// @f4 0x142bee4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState

// @f4 0x142bee4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_2

// @f4 0x142bee4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AutoVanityState_3
