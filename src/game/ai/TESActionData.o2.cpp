// Functions of game/ai/TESActionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142aade50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData

// @f4 0x142aade80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESActionData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESActionData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESActionData

// @f4 0x142aade90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESActionData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESActionData();

void init_BSResource_StreamerTraits_MaxKeyValue_TESActionData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESActionData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESActionData

// @f4 0x142aadea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESActionData_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESActionData_2();

void init_BSResource_StreamerTraits_MaxKeyValue_TESActionData_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESActionData_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESActionData_2

// @f4 0x142aadeb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESActionData_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESActionData_3();

void init_BSResource_StreamerTraits_MaxKeyValue_TESActionData_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESActionData_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESActionData_3

// @f4 0x142aadec0
namespace ns_init_DEG_15_TESActionData {
extern float DEG_1_TESActionData;
extern float real_41700000;
extern float DEG_15_TESActionData;

void init_DEG_15_TESActionData()
{
	DEG_15_TESActionData = real_41700000 * DEG_1_TESActionData;
}
}   // namespace ns_init_DEG_15_TESActionData

// @f4 0x142aadee0
namespace ns_init_DEG_1_TESActionData {
extern float DEG_TO_RAD_TESActionData;
extern float DEG_1_TESActionData;

void init_DEG_1_TESActionData()
{
    DEG_1_TESActionData = DEG_TO_RAD_TESActionData;
}
}   // namespace ns_init_DEG_1_TESActionData

// @f4 0x142aadf00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESActionData {
extern unsigned char EmptyIdentifierSC_TESActionData[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESActionData()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESActionData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESActionData

// @f4 0x142aadf10
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESActionData {
extern float fHk2BSScaleSC_TESActionData;
extern float fBS2HkScaleSC_TESActionData;

float init_bhkConvert_fBS2HkScaleSC_TESActionData()
{
    fBS2HkScaleSC_TESActionData = 1.0f / fHk2BSScaleSC_TESActionData;
    return 1.0f / fHk2BSScaleSC_TESActionData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESActionData

// @f4 0x142aadf30
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActionData {
extern float DEG_15_TESActionData;
extern float fMaxAngleToConsiderForwardC_TESActionData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActionData()
{
    fMaxAngleToConsiderForwardC_TESActionData = DEG_15_TESActionData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActionData

// @f4 0x142aadf50
namespace ns_init_Movement_Constants_fSmallAngleS_TESActionData {
extern float DEG_1_TESActionData;
extern float fSmallAngleS_TESActionData;

void init_Movement_Constants_fSmallAngleS_TESActionData()
{
    fSmallAngleS_TESActionData = DEG_1_TESActionData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESActionData

// @f4 0x142aadf70
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActionData {
extern float DEG_1_TESActionData;
extern float fSmallAngleSpeedS_TESActionData;

void init_Movement_Constants_fSmallAngleSpeedS_TESActionData()
{
    fSmallAngleSpeedS_TESActionData = DEG_1_TESActionData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActionData

// @f4 0x142aadf90
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESActionData {
extern float fBS2HkScaleSC_TESActionData;
extern float vBS2HkScaleSC_TESActionData;
extern float vBS2HkScaleSC_m128_f32_1_TESActionData;
extern float vBS2HkScaleSC_m128_f32_2_TESActionData;

void init_bhkConvert_vBS2HkScaleSC_TESActionData()
{
	vBS2HkScaleSC_TESActionData = fBS2HkScaleSC_TESActionData;
	vBS2HkScaleSC_m128_f32_1_TESActionData = fBS2HkScaleSC_TESActionData;
	vBS2HkScaleSC_m128_f32_2_TESActionData = fBS2HkScaleSC_TESActionData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESActionData

// @f4 0x142aadfc0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESActionData {
extern float fHk2BSScaleSC_TESActionData;
extern float vHk2BSScaleSC_TESActionData;
extern float vHk2BSScaleSC_m128_f32_1_TESActionData;
extern float vHk2BSScaleSC_m128_f32_2_TESActionData;

void init_bhkConvert_vHk2BSScaleSC_TESActionData()
{
	vHk2BSScaleSC_TESActionData = fHk2BSScaleSC_TESActionData;
	vHk2BSScaleSC_m128_f32_1_TESActionData = fHk2BSScaleSC_TESActionData;
	vHk2BSScaleSC_m128_f32_2_TESActionData = fHk2BSScaleSC_TESActionData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESActionData
