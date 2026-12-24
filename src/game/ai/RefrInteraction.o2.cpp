// Functions of game/ai/RefrInteraction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142aadc60
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction

// @f4 0x142aadc90
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RefrInteraction {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RefrInteraction()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RefrInteraction

// @f4 0x142aadca0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction();

void init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction

// @f4 0x142aadcb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_2();

void init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_2

// @f4 0x142aadcc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_3();

void init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_3

// @f4 0x142aadcd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_4();

void init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_4

// @f4 0x142aadce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_5();

void init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_5

// @f4 0x142aadcf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_6 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_6();

void init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_RefrInteraction_6

// @f4 0x142aadd00
namespace ns_init_DEG_15_RefrInteraction {
extern float DEG_1_RefrInteraction;
extern float real_41700000;
extern float DEG_15_RefrInteraction;

void init_DEG_15_RefrInteraction()
{
	DEG_15_RefrInteraction = real_41700000 * DEG_1_RefrInteraction;
}
}   // namespace ns_init_DEG_15_RefrInteraction

// @f4 0x142aadd20
namespace ns_init_DEG_1_RefrInteraction {
extern float DEG_TO_RAD_RefrInteraction;
extern float DEG_1_RefrInteraction;

void init_DEG_1_RefrInteraction()
{
    DEG_1_RefrInteraction = DEG_TO_RAD_RefrInteraction;
}
}   // namespace ns_init_DEG_1_RefrInteraction

// @f4 0x142aadd40
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RefrInteraction {
extern unsigned char EmptyIdentifierSC_RefrInteraction[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RefrInteraction()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_RefrInteraction, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RefrInteraction

// @f4 0x142aadd50
namespace ns_init_bhkConvert_fBS2HkScaleSC_RefrInteraction {
extern float fHk2BSScaleSC_RefrInteraction;
extern float fBS2HkScaleSC_RefrInteraction;

float init_bhkConvert_fBS2HkScaleSC_RefrInteraction()
{
    fBS2HkScaleSC_RefrInteraction = 1.0f / fHk2BSScaleSC_RefrInteraction;
    return 1.0f / fHk2BSScaleSC_RefrInteraction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_RefrInteraction

// @f4 0x142aadd70
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RefrInteraction {
extern float DEG_15_RefrInteraction;
extern float fMaxAngleToConsiderForwardC_RefrInteraction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_RefrInteraction()
{
    fMaxAngleToConsiderForwardC_RefrInteraction = DEG_15_RefrInteraction;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RefrInteraction

// @f4 0x142aadd90
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction {
extern float DEG_15_RefrInteraction;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction = DEG_15_RefrInteraction;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction

// @f4 0x142aaddb0
namespace ns_init_Movement_Constants_fSmallAngleS_RefrInteraction {
extern float DEG_1_RefrInteraction;
extern float fSmallAngleS_RefrInteraction;

void init_Movement_Constants_fSmallAngleS_RefrInteraction()
{
    fSmallAngleS_RefrInteraction = DEG_1_RefrInteraction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_RefrInteraction

// @f4 0x142aaddd0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RefrInteraction {
extern float DEG_1_RefrInteraction;
extern float fSmallAngleSpeedS_RefrInteraction;

void init_Movement_Constants_fSmallAngleSpeedS_RefrInteraction()
{
    fSmallAngleSpeedS_RefrInteraction = DEG_1_RefrInteraction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RefrInteraction

// @f4 0x142aaddf0
namespace ns_init_bhkConvert_vBS2HkScaleSC_RefrInteraction {
extern float fBS2HkScaleSC_RefrInteraction;
extern float vBS2HkScaleSC_RefrInteraction;
extern float vBS2HkScaleSC_m128_f32_1_RefrInteraction;
extern float vBS2HkScaleSC_m128_f32_2_RefrInteraction;

void init_bhkConvert_vBS2HkScaleSC_RefrInteraction()
{
	vBS2HkScaleSC_RefrInteraction = fBS2HkScaleSC_RefrInteraction;
	vBS2HkScaleSC_m128_f32_1_RefrInteraction = fBS2HkScaleSC_RefrInteraction;
	vBS2HkScaleSC_m128_f32_2_RefrInteraction = fBS2HkScaleSC_RefrInteraction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_RefrInteraction

// @f4 0x142aade20
namespace ns_init_bhkConvert_vHk2BSScaleSC_RefrInteraction {
extern float fHk2BSScaleSC_RefrInteraction;
extern float vHk2BSScaleSC_RefrInteraction;
extern float vHk2BSScaleSC_m128_f32_1_RefrInteraction;
extern float vHk2BSScaleSC_m128_f32_2_RefrInteraction;

void init_bhkConvert_vHk2BSScaleSC_RefrInteraction()
{
	vHk2BSScaleSC_RefrInteraction = fHk2BSScaleSC_RefrInteraction;
	vHk2BSScaleSC_m128_f32_1_RefrInteraction = fHk2BSScaleSC_RefrInteraction;
	vHk2BSScaleSC_m128_f32_2_RefrInteraction = fHk2BSScaleSC_RefrInteraction;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_RefrInteraction
