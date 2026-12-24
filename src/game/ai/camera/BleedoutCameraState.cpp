// Functions of game/ai/camera/BleedoutCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142ac2940
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState

// @f4 0x142ac2970
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BleedoutCameraState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BleedoutCameraState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BleedoutCameraState

// @f4 0x142ac2980
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState

// @f4 0x142ac2990
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_2

// @f4 0x142ac29a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_3

// @f4 0x142ac29b0
namespace ns_init_DEG_15_BleedoutCameraState {
extern float DEG_1_BleedoutCameraState;
extern float real_41700000;
extern float DEG_15_BleedoutCameraState;

void init_DEG_15_BleedoutCameraState()
{
	DEG_15_BleedoutCameraState = real_41700000 * DEG_1_BleedoutCameraState;
}
}   // namespace ns_init_DEG_15_BleedoutCameraState

// @f4 0x142ac29d0
namespace ns_init_DEG_1_BleedoutCameraState {
extern float DEG_TO_RAD_BleedoutCameraState;
extern float DEG_1_BleedoutCameraState;

void init_DEG_1_BleedoutCameraState()
{
    DEG_1_BleedoutCameraState = DEG_TO_RAD_BleedoutCameraState;
}
}   // namespace ns_init_DEG_1_BleedoutCameraState

// @f4 0x142ac29f0
namespace ns_init_DEG_45_BleedoutCameraState {
extern float DEG_1_BleedoutCameraState;
extern float real_42340000;
extern float DEG_45_BleedoutCameraState;

void init_DEG_45_BleedoutCameraState()
{
	DEG_45_BleedoutCameraState = real_42340000 * DEG_1_BleedoutCameraState;
}
}   // namespace ns_init_DEG_45_BleedoutCameraState

// @f4 0x142ac2a10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BleedoutCameraState {
extern unsigned char EmptyIdentifierSC_BleedoutCameraState[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BleedoutCameraState()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BleedoutCameraState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BleedoutCameraState

// @f4 0x142ac2a20
namespace ns_init_bhkConvert_fBS2HkScaleSC_BleedoutCameraState {
extern float fHk2BSScaleSC_BleedoutCameraState;
extern float fBS2HkScaleSC_BleedoutCameraState;

float init_bhkConvert_fBS2HkScaleSC_BleedoutCameraState()
{
    fBS2HkScaleSC_BleedoutCameraState = 1.0f / fHk2BSScaleSC_BleedoutCameraState;
    return 1.0f / fHk2BSScaleSC_BleedoutCameraState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BleedoutCameraState

// @f4 0x142ac2a40
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BleedoutCameraState {
extern float DEG_15_BleedoutCameraState;
extern float fMaxAngleToConsiderForwardC_BleedoutCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BleedoutCameraState()
{
    fMaxAngleToConsiderForwardC_BleedoutCameraState = DEG_15_BleedoutCameraState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BleedoutCameraState

// @f4 0x142ac2a60
namespace ns_init_Movement_Constants_fSmallAngleS_BleedoutCameraState {
extern float DEG_1_BleedoutCameraState;
extern float fSmallAngleS_BleedoutCameraState;

void init_Movement_Constants_fSmallAngleS_BleedoutCameraState()
{
    fSmallAngleS_BleedoutCameraState = DEG_1_BleedoutCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BleedoutCameraState

// @f4 0x142ac2a80
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BleedoutCameraState {
extern float DEG_1_BleedoutCameraState;
extern float fSmallAngleSpeedS_BleedoutCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_BleedoutCameraState()
{
    fSmallAngleSpeedS_BleedoutCameraState = DEG_1_BleedoutCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BleedoutCameraState

// @f4 0x142ac2b00
namespace ns_init_bhkConvert_vBS2HkScaleSC_BleedoutCameraState {
extern float fBS2HkScaleSC_BleedoutCameraState;
extern float vBS2HkScaleSC_BleedoutCameraState;
extern float vBS2HkScaleSC_m128_f32_1_BleedoutCameraState;
extern float vBS2HkScaleSC_m128_f32_2_BleedoutCameraState;

void init_bhkConvert_vBS2HkScaleSC_BleedoutCameraState()
{
	vBS2HkScaleSC_BleedoutCameraState = fBS2HkScaleSC_BleedoutCameraState;
	vBS2HkScaleSC_m128_f32_1_BleedoutCameraState = fBS2HkScaleSC_BleedoutCameraState;
	vBS2HkScaleSC_m128_f32_2_BleedoutCameraState = fBS2HkScaleSC_BleedoutCameraState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BleedoutCameraState

// @f4 0x142ac2b30
namespace ns_init_bhkConvert_vHk2BSScaleSC_BleedoutCameraState {
extern float fHk2BSScaleSC_BleedoutCameraState;
extern float vHk2BSScaleSC_BleedoutCameraState;
extern float vHk2BSScaleSC_m128_f32_1_BleedoutCameraState;
extern float vHk2BSScaleSC_m128_f32_2_BleedoutCameraState;

void init_bhkConvert_vHk2BSScaleSC_BleedoutCameraState()
{
	vHk2BSScaleSC_BleedoutCameraState = fHk2BSScaleSC_BleedoutCameraState;
	vHk2BSScaleSC_m128_f32_1_BleedoutCameraState = fHk2BSScaleSC_BleedoutCameraState;
	vHk2BSScaleSC_m128_f32_2_BleedoutCameraState = fHk2BSScaleSC_BleedoutCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BleedoutCameraState

// @f4 0x142bee5a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BleedoutCameraState

// @f4 0x142bee600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState

// @f4 0x142bee610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_2

// @f4 0x142bee620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BleedoutCameraState_3
