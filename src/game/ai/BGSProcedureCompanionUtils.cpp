// Functions of game/ai/BGSProcedureCompanionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142a6e690
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils

// @f4 0x142a6e6c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureCompanionUtils {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureCompanionUtils()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureCompanionUtils

// @f4 0x142a6e6d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils

// @f4 0x142a6e6e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_2

// @f4 0x142a6e6f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_3

// @f4 0x142a6e700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_4

// @f4 0x142a6e710
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_5

// @f4 0x142a6e720
namespace ns_init_DEG_15_BGSProcedureCompanionUtils {
extern float DEG_1_BGSProcedureCompanionUtils;
extern float DEG_15_BGSProcedureCompanionUtils;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureCompanionUtils()
{
    DEG_15_BGSProcedureCompanionUtils = DEG_1_BGSProcedureCompanionUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureCompanionUtils

// @f4 0x142a6e740
namespace ns_init_DEG_1_BGSProcedureCompanionUtils {
extern float DEG_TO_RAD_BGSProcedureCompanionUtils;
extern float DEG_1_BGSProcedureCompanionUtils;

void init_DEG_1_BGSProcedureCompanionUtils()
{
    DEG_1_BGSProcedureCompanionUtils = DEG_TO_RAD_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_DEG_1_BGSProcedureCompanionUtils

// @f4 0x142a6e760
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureCompanionUtils {
extern unsigned char EmptyIdentifierSC_BGSProcedureCompanionUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureCompanionUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSProcedureCompanionUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureCompanionUtils

// @f4 0x142a6e830
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureCompanionUtils {
extern float fHk2BSScaleSC_BGSProcedureCompanionUtils;
extern float fBS2HkScaleSC_BGSProcedureCompanionUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureCompanionUtils()
{
    fBS2HkScaleSC_BGSProcedureCompanionUtils = 1.0f / fHk2BSScaleSC_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureCompanionUtils

// @f4 0x142a6e930
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils {
extern float DEG_15_BGSProcedureCompanionUtils;
extern float fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils()
{
    fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils = DEG_15_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureCompanionUtils

// @f4 0x142a6eaa0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureCompanionUtils {
extern float DEG_1_BGSProcedureCompanionUtils;
extern float fSmallAngleS_BGSProcedureCompanionUtils;

void init_Movement_Constants_fSmallAngleS_BGSProcedureCompanionUtils()
{
    fSmallAngleS_BGSProcedureCompanionUtils = DEG_1_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureCompanionUtils

// @f4 0x142a6eac0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureCompanionUtils {
extern float DEG_1_BGSProcedureCompanionUtils;
extern float fSmallAngleSpeedS_BGSProcedureCompanionUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureCompanionUtils()
{
    fSmallAngleSpeedS_BGSProcedureCompanionUtils = DEG_1_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureCompanionUtils

// @f4 0x142a6eae0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureCompanionUtils {
extern float fBS2HkScaleSC_BGSProcedureCompanionUtils;
extern float vBS2HkScaleSC_BGSProcedureCompanionUtils;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureCompanionUtils;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureCompanionUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureCompanionUtils()
{
    vBS2HkScaleSC_BGSProcedureCompanionUtils = fBS2HkScaleSC_BGSProcedureCompanionUtils;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureCompanionUtils = fBS2HkScaleSC_BGSProcedureCompanionUtils;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureCompanionUtils = fBS2HkScaleSC_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureCompanionUtils

// @f4 0x142a6eb10
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureCompanionUtils {
extern float fHk2BSScaleSC_BGSProcedureCompanionUtils;
extern float vHk2BSScaleSC_BGSProcedureCompanionUtils;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureCompanionUtils;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureCompanionUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureCompanionUtils()
{
    vHk2BSScaleSC_BGSProcedureCompanionUtils = fHk2BSScaleSC_BGSProcedureCompanionUtils;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureCompanionUtils = fHk2BSScaleSC_BGSProcedureCompanionUtils;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureCompanionUtils = fHk2BSScaleSC_BGSProcedureCompanionUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureCompanionUtils

// @f4 0x142bc3750
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureCompanionUtils

// @f4 0x142bc37b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils

// @f4 0x142bc37c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_2

// @f4 0x142bc37d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_3

// @f4 0x142bc37e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_4

// @f4 0x142bc37f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureCompanionUtils_5
