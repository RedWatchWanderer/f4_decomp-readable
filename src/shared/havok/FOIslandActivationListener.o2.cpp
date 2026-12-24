// Functions of shared/havok/FOIslandActivationListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1429d9200
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOIslandActivationListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOIslandActivationListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOIslandActivationListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOIslandActivationListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FOIslandActivationListener

// @f4 0x1429d9230
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOIslandActivationListener {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOIslandActivationListener(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FOIslandActivationListener

// @f4 0x1429d9240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener

// @f4 0x1429d9250
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_2

// @f4 0x1429d9260
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_3

// @f4 0x1429d9270
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_4

// @f4 0x1429d9280
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_5

// @f4 0x1429d9290
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_6 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_6;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_6(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_FOIslandActivationListener_6

// @f4 0x1429d92a0
namespace ns_init_DEG_15_FOIslandActivationListener {
extern float DEG_1_FOIslandActivationListener;
extern float real_41700000;
extern float DEG_15_FOIslandActivationListener;

void init_DEG_15_FOIslandActivationListener()
{
    DEG_15_FOIslandActivationListener = real_41700000 * DEG_1_FOIslandActivationListener;
}
}   // namespace ns_init_DEG_15_FOIslandActivationListener

// @f4 0x1429d92c0
namespace ns_init_DEG_1_FOIslandActivationListener {
extern float DEG_TO_RAD_FOIslandActivationListener;
extern float DEG_1_FOIslandActivationListener;

void init_DEG_1_FOIslandActivationListener()
{
    DEG_1_FOIslandActivationListener = DEG_TO_RAD_FOIslandActivationListener;
}
}   // namespace ns_init_DEG_1_FOIslandActivationListener

// @f4 0x1429d92e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FOIslandActivationListener {
extern unsigned char EmptyIdentifierSC_FOIslandActivationListener[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FOIslandActivationListener()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_FOIslandActivationListener, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FOIslandActivationListener

// @f4 0x1429d92f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_FOIslandActivationListener {
extern float fHk2BSScaleSC_FOIslandActivationListener;
extern float fBS2HkScaleSC_FOIslandActivationListener;

float init_bhkConvert_fBS2HkScaleSC_FOIslandActivationListener()
{
    fBS2HkScaleSC_FOIslandActivationListener = 1.0f / fHk2BSScaleSC_FOIslandActivationListener;
    return 1.0f / fHk2BSScaleSC_FOIslandActivationListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FOIslandActivationListener

// @f4 0x1429d9310
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FOIslandActivationListener {
extern float DEG_15_FOIslandActivationListener;
extern float fMaxAngleToConsiderForwardC_FOIslandActivationListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FOIslandActivationListener()
{
    fMaxAngleToConsiderForwardC_FOIslandActivationListener = DEG_15_FOIslandActivationListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FOIslandActivationListener

// @f4 0x1429d9330
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener {
extern float DEG_15_FOIslandActivationListener;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener = DEG_15_FOIslandActivationListener;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FOIslandActivationListener

// @f4 0x1429d9350
namespace ns_init_Movement_Constants_fSmallAngleS_FOIslandActivationListener {
extern float DEG_1_FOIslandActivationListener;
extern float fSmallAngleS_FOIslandActivationListener;

void init_Movement_Constants_fSmallAngleS_FOIslandActivationListener()
{
    fSmallAngleS_FOIslandActivationListener = DEG_1_FOIslandActivationListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FOIslandActivationListener

// @f4 0x1429d9370
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOIslandActivationListener {
extern float DEG_1_FOIslandActivationListener;
extern float fSmallAngleSpeedS_FOIslandActivationListener;

void init_Movement_Constants_fSmallAngleSpeedS_FOIslandActivationListener()
{
    fSmallAngleSpeedS_FOIslandActivationListener = DEG_1_FOIslandActivationListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FOIslandActivationListener

// @f4 0x1429d9390
namespace ns_init_bhkConvert_vBS2HkScaleSC_FOIslandActivationListener {
extern float fBS2HkScaleSC_FOIslandActivationListener;
extern float vBS2HkScaleSC_FOIslandActivationListener;
extern float vBS2HkScaleSC_m128_f32_1_FOIslandActivationListener;
extern float vBS2HkScaleSC_m128_f32_2_FOIslandActivationListener;

void init_bhkConvert_vBS2HkScaleSC_FOIslandActivationListener()
{
	vBS2HkScaleSC_FOIslandActivationListener = fBS2HkScaleSC_FOIslandActivationListener;
	vBS2HkScaleSC_m128_f32_1_FOIslandActivationListener = fBS2HkScaleSC_FOIslandActivationListener;
	vBS2HkScaleSC_m128_f32_2_FOIslandActivationListener = fBS2HkScaleSC_FOIslandActivationListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FOIslandActivationListener

// @f4 0x1429d93c0
namespace ns_init_bhkConvert_vHk2BSScaleSC_FOIslandActivationListener {
extern float fHk2BSScaleSC_FOIslandActivationListener;
extern float vHk2BSScaleSC_FOIslandActivationListener;
extern float vHk2BSScaleSC_m128_f32_1_FOIslandActivationListener;
extern float vHk2BSScaleSC_m128_f32_2_FOIslandActivationListener;

void init_bhkConvert_vHk2BSScaleSC_FOIslandActivationListener()
{
	vHk2BSScaleSC_FOIslandActivationListener = fHk2BSScaleSC_FOIslandActivationListener;
	vHk2BSScaleSC_m128_f32_1_FOIslandActivationListener = fHk2BSScaleSC_FOIslandActivationListener;
	vHk2BSScaleSC_m128_f32_2_FOIslandActivationListener = fHk2BSScaleSC_FOIslandActivationListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FOIslandActivationListener
