// Functions of shared/havok/LoadedAreaBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1429d9770
namespace ns_init_LoadedAreaBound_BroadphaseExitSet {
extern uint8_t atexit_LoadedAreaBound_BroadphaseExitSet;
void* atexit_atonexit(void*);

void* init_LoadedAreaBound_BroadphaseExitSet(void) {
    return atexit_atonexit(&atexit_LoadedAreaBound_BroadphaseExitSet);
}
}   // namespace ns_init_LoadedAreaBound_BroadphaseExitSet

// @f4 0x1429d9780
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound

// @f4 0x1429d97b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LoadedAreaBound {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LoadedAreaBound(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LoadedAreaBound

// @f4 0x1429d97c0
namespace ns_init_LoadedAreaBound_HitListS {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char LoadedAreaBound_HitListS[];
extern unsigned char LoadedAreaBound_HitListS_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoadedAreaBound_HitListS();

void init_LoadedAreaBound_HitListS()
{
    BSTArrayHeapAllocator_ctor(LoadedAreaBound_HitListS);
    BSTArrayBase_ctor(LoadedAreaBound_HitListS_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = LoadedAreaBound_HitListS;
        BSTArrayBase_InitialReserve(LoadedAreaBound_HitListS_iSize, &tmp, 8 + 2, 8);
    }
    atexit_atonexit(atexit_LoadedAreaBound_HitListS);
}
}   // namespace ns_init_LoadedAreaBound_HitListS

// @f4 0x1429d9820
namespace ns_init_LoadedAreaBound_MaxExtent {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float LoadedAreaBound_MaxExtent;
extern float LoadedAreaBound_MaxExtent_y;
extern float LoadedAreaBound_MaxExtent_z;

void init_LoadedAreaBound_MaxExtent()
{
    LoadedAreaBound_MaxExtent = NiPoint3_ZERO_2;
    LoadedAreaBound_MaxExtent_y = NiPoint3_ZERO_y;
    LoadedAreaBound_MaxExtent_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_LoadedAreaBound_MaxExtent

// @f4 0x1429d9860
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound

// @f4 0x1429d9870
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_2

// @f4 0x1429d9880
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_3

// @f4 0x1429d9890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_4

// @f4 0x1429d98a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_5

// @f4 0x1429d98b0
namespace ns_init_LoadedAreaBound_MinExtent {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float LoadedAreaBound_MinExtent;
extern float LoadedAreaBound_MinExtent_y;
extern float LoadedAreaBound_MinExtent_z;

void init_LoadedAreaBound_MinExtent()
{
    LoadedAreaBound_MinExtent = NiPoint3_ZERO_2;
    LoadedAreaBound_MinExtent_y = NiPoint3_ZERO_y;
    LoadedAreaBound_MinExtent_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_LoadedAreaBound_MinExtent

// @f4 0x1429d98f0
namespace ns_init_DEG_15_LoadedAreaBound {
extern float DEG_1_LoadedAreaBound;
extern float real_41700000;
extern float DEG_15_LoadedAreaBound;

void init_DEG_15_LoadedAreaBound()
{
	DEG_15_LoadedAreaBound = real_41700000 * DEG_1_LoadedAreaBound;
}
}   // namespace ns_init_DEG_15_LoadedAreaBound

// @f4 0x1429d9910
namespace ns_init_DEG_1_LoadedAreaBound {
extern float DEG_TO_RAD_LoadedAreaBound;
extern float DEG_1_LoadedAreaBound;

void init_DEG_1_LoadedAreaBound()
{
    DEG_1_LoadedAreaBound = DEG_TO_RAD_LoadedAreaBound;
}
}   // namespace ns_init_DEG_1_LoadedAreaBound

// @f4 0x1429d9930
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LoadedAreaBound {
extern unsigned char EmptyIdentifierSC_LoadedAreaBound[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LoadedAreaBound()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_LoadedAreaBound, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LoadedAreaBound

// @f4 0x1429d9940
namespace ns_init_activateVelC {
extern __m128 xmm_000000003c23d70a0000000000000000;
extern __m128 activateVelC;

// src: REASONED; Copies the static scalar value.
void init_activateVelC() {
    activateVelC = xmm_000000003c23d70a0000000000000000;
}
}   // namespace ns_init_activateVelC

// @f4 0x1429d9950
namespace ns_init_bhkConvert_fBS2HkScaleSC_LoadedAreaBound {
extern float fHk2BSScaleSC_LoadedAreaBound;
extern float fBS2HkScaleSC_LoadedAreaBound;

float init_bhkConvert_fBS2HkScaleSC_LoadedAreaBound()
{
    fBS2HkScaleSC_LoadedAreaBound = 1.0f / fHk2BSScaleSC_LoadedAreaBound;
    return 1.0f / fHk2BSScaleSC_LoadedAreaBound;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LoadedAreaBound

// @f4 0x1429d9970
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LoadedAreaBound {
extern float DEG_15_LoadedAreaBound;
extern float fMaxAngleToConsiderForwardC_LoadedAreaBound;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LoadedAreaBound()
{
    fMaxAngleToConsiderForwardC_LoadedAreaBound = DEG_15_LoadedAreaBound;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LoadedAreaBound

// @f4 0x1429d9990
namespace ns_init_Movement_Constants_fSmallAngleS_LoadedAreaBound {
extern float DEG_1_LoadedAreaBound;
extern float fSmallAngleS_LoadedAreaBound;

void init_Movement_Constants_fSmallAngleS_LoadedAreaBound()
{
    fSmallAngleS_LoadedAreaBound = DEG_1_LoadedAreaBound;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LoadedAreaBound

// @f4 0x1429d99b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LoadedAreaBound {
extern float DEG_1_LoadedAreaBound;
extern float fSmallAngleSpeedS_LoadedAreaBound;

void init_Movement_Constants_fSmallAngleSpeedS_LoadedAreaBound()
{
    fSmallAngleSpeedS_LoadedAreaBound = DEG_1_LoadedAreaBound;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LoadedAreaBound

// @f4 0x1429d99d0
namespace ns_init_spUnitBoxShapeS {
void atexit_spUnitBoxShapeS();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spUnitBoxShapeS()
{
    atexit_atonexit(atexit_spUnitBoxShapeS);
}
}   // namespace ns_init_spUnitBoxShapeS

// @f4 0x1429d99e0
namespace ns_init_bhkConvert_vBS2HkScaleSC_LoadedAreaBound {
extern float fBS2HkScaleSC_LoadedAreaBound;
extern float vBS2HkScaleSC_LoadedAreaBound;
extern float vBS2HkScaleSC_m128_f32_1_LoadedAreaBound;
extern float vBS2HkScaleSC_m128_f32_2_LoadedAreaBound;

void init_bhkConvert_vBS2HkScaleSC_LoadedAreaBound()
{
	vBS2HkScaleSC_LoadedAreaBound = fBS2HkScaleSC_LoadedAreaBound;
	vBS2HkScaleSC_m128_f32_1_LoadedAreaBound = fBS2HkScaleSC_LoadedAreaBound;
	vBS2HkScaleSC_m128_f32_2_LoadedAreaBound = fBS2HkScaleSC_LoadedAreaBound;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_LoadedAreaBound

// @f4 0x1429d9a10
namespace ns_init_bhkConvert_vHk2BSScaleSC_LoadedAreaBound {
extern float fHk2BSScaleSC_LoadedAreaBound;
extern float vHk2BSScaleSC_LoadedAreaBound;
extern float vHk2BSScaleSC_m128_f32_1_LoadedAreaBound;
extern float vHk2BSScaleSC_m128_f32_2_LoadedAreaBound;

void init_bhkConvert_vHk2BSScaleSC_LoadedAreaBound()
{
	vHk2BSScaleSC_LoadedAreaBound = fHk2BSScaleSC_LoadedAreaBound;
	vHk2BSScaleSC_m128_f32_1_LoadedAreaBound = fHk2BSScaleSC_LoadedAreaBound;
	vHk2BSScaleSC_m128_f32_2_LoadedAreaBound = fHk2BSScaleSC_LoadedAreaBound;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LoadedAreaBound
