// Functions of shared/havok/TESTrapListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1429d9d80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrapListener

// @f4 0x1429d9db0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTrapListener {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTrapListener(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTrapListener

// @f4 0x1429d9dc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener

// @f4 0x1429d9dd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_2

// @f4 0x1429d9de0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_3

// @f4 0x1429d9df0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_4

// @f4 0x1429d9e00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrapListener_5

// @f4 0x1429d9e10
namespace ns_init_ActiveTriggers_ActiveTriggersA {
extern unsigned char ActiveTriggers_ActiveTriggersA[];
extern unsigned char ActiveTriggers_ActiveTriggersA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ActiveTriggers_ActiveTriggersA();

void init_ActiveTriggers_ActiveTriggersA()
{
    BSTArrayHeapAllocator_ctor(ActiveTriggers_ActiveTriggersA);
    BSTArrayBase_ctor(ActiveTriggers_ActiveTriggersA_iSize);
    atexit_atonexit(atexit_ActiveTriggers_ActiveTriggersA);
}
}   // namespace ns_init_ActiveTriggers_ActiveTriggersA

// @f4 0x1429d9e40
namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESTrapListener {
extern uint8_t atexit_BSAttachTechniques_AttachTechniqueM_TESTrapListener;
void* atexit_atonexit(void*);

void* init_BSAttachTechniques_AttachTechniqueM_TESTrapListener(void) {
    return atexit_atonexit(&atexit_BSAttachTechniques_AttachTechniqueM_TESTrapListener);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESTrapListener

// @f4 0x1429d9e50
namespace ns_init_DEG_15_TESTrapListener {
extern float DEG_1_TESTrapListener;
extern float real_41700000;
extern float DEG_15_TESTrapListener;

void init_DEG_15_TESTrapListener()
{
	DEG_15_TESTrapListener = real_41700000 * DEG_1_TESTrapListener;
}
}   // namespace ns_init_DEG_15_TESTrapListener

// @f4 0x1429d9e70
namespace ns_init_DEG_1_TESTrapListener {
extern float DEG_TO_RAD_TESTrapListener;
extern float DEG_1_TESTrapListener;

void init_DEG_1_TESTrapListener()
{
    DEG_1_TESTrapListener = DEG_TO_RAD_TESTrapListener;
}
}   // namespace ns_init_DEG_1_TESTrapListener

// @f4 0x1429d9e90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESTrapListener {
extern unsigned char EmptyIdentifierSC_TESTrapListener[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESTrapListener()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESTrapListener, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESTrapListener

// @f4 0x1429d9ea0
namespace ns_init_ActiveTriggers_TriggerDataLock {
extern int ActiveTriggers_TriggerDataLock_uiLockCount;

void init_ActiveTriggers_TriggerDataLock()
{
    ActiveTriggers_TriggerDataLock_uiLockCount = 0;
}
}   // namespace ns_init_ActiveTriggers_TriggerDataLock

// @f4 0x1429d9eb0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTrapListener {
extern float fHk2BSScaleSC_TESTrapListener;
extern float fBS2HkScaleSC_TESTrapListener;

float init_bhkConvert_fBS2HkScaleSC_TESTrapListener()
{
    fBS2HkScaleSC_TESTrapListener = 1.0f / fHk2BSScaleSC_TESTrapListener;
    return 1.0f / fHk2BSScaleSC_TESTrapListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTrapListener

// @f4 0x1429d9ed0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrapListener {
extern float DEG_15_TESTrapListener;
extern float fMaxAngleToConsiderForwardC_TESTrapListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrapListener()
{
    fMaxAngleToConsiderForwardC_TESTrapListener = DEG_15_TESTrapListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrapListener

// @f4 0x1429d9ef0
namespace ns_init_Movement_Constants_fSmallAngleS_TESTrapListener {
extern float DEG_1_TESTrapListener;
extern float fSmallAngleS_TESTrapListener;

void init_Movement_Constants_fSmallAngleS_TESTrapListener()
{
    fSmallAngleS_TESTrapListener = DEG_1_TESTrapListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESTrapListener

// @f4 0x1429d9f10
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTrapListener {
extern float DEG_1_TESTrapListener;
extern float fSmallAngleSpeedS_TESTrapListener;

void init_Movement_Constants_fSmallAngleSpeedS_TESTrapListener()
{
    fSmallAngleSpeedS_TESTrapListener = DEG_1_TESTrapListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTrapListener
