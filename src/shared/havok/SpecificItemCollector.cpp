// Functions of shared/havok/SpecificItemCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1429d9a40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector

// @f4 0x1429d9a70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SpecificItemCollector {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SpecificItemCollector(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SpecificItemCollector

// @f4 0x1429d9a80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector

// @f4 0x1429d9a90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_2

// @f4 0x1429d9aa0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_3

// @f4 0x1429d9ab0
namespace ns_init_DEG_15_SpecificItemCollector {
extern float DEG_1_SpecificItemCollector;
extern float real_41700000;
extern float DEG_15_SpecificItemCollector;

void init_DEG_15_SpecificItemCollector()
{
	DEG_15_SpecificItemCollector = real_41700000 * DEG_1_SpecificItemCollector;
}
}   // namespace ns_init_DEG_15_SpecificItemCollector

// @f4 0x1429d9ad0
namespace ns_init_DEG_1_SpecificItemCollector {
extern float DEG_TO_RAD_SpecificItemCollector;
extern float DEG_1_SpecificItemCollector;

void init_DEG_1_SpecificItemCollector()
{
    DEG_1_SpecificItemCollector = DEG_TO_RAD_SpecificItemCollector;
}
}   // namespace ns_init_DEG_1_SpecificItemCollector

// @f4 0x1429d9af0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SpecificItemCollector {
extern unsigned char EmptyIdentifierSC_SpecificItemCollector[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SpecificItemCollector()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_SpecificItemCollector, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SpecificItemCollector

// @f4 0x1429d9b00
namespace ns_init_bhkConvert_fBS2HkScaleSC_SpecificItemCollector {
extern float real_3f800000;
extern float fHk2BSScaleSC_SpecificItemCollector;
extern float fBS2HkScaleSC_SpecificItemCollector;

// Publishes the ratio of the two constants.
void init_bhkConvert_fBS2HkScaleSC_SpecificItemCollector()
{
    fBS2HkScaleSC_SpecificItemCollector = real_3f800000 / fHk2BSScaleSC_SpecificItemCollector;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SpecificItemCollector

// @f4 0x1429d9b20
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpecificItemCollector {
extern float DEG_15_SpecificItemCollector;
extern float fMaxAngleToConsiderForwardC_SpecificItemCollector;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SpecificItemCollector()
{
    fMaxAngleToConsiderForwardC_SpecificItemCollector = DEG_15_SpecificItemCollector;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpecificItemCollector

// @f4 0x1429d9b40
namespace ns_init_Movement_Constants_fSmallAngleS_SpecificItemCollector {
extern float DEG_1_SpecificItemCollector;
extern float fSmallAngleS_SpecificItemCollector;

void init_Movement_Constants_fSmallAngleS_SpecificItemCollector()
{
    fSmallAngleS_SpecificItemCollector = DEG_1_SpecificItemCollector;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SpecificItemCollector

// @f4 0x1429d9b60
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SpecificItemCollector {
extern float DEG_1_SpecificItemCollector;
extern float fSmallAngleSpeedS_SpecificItemCollector;

void init_Movement_Constants_fSmallAngleSpeedS_SpecificItemCollector()
{
    fSmallAngleSpeedS_SpecificItemCollector = DEG_1_SpecificItemCollector;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SpecificItemCollector

// @f4 0x1429d9b80
namespace ns_init_bhkConvert_vBS2HkScaleSC_SpecificItemCollector {
extern float fBS2HkScaleSC_SpecificItemCollector;
extern float vBS2HkScaleSC_SpecificItemCollector;
extern float vBS2HkScaleSC_m128_f32_1_SpecificItemCollector;
extern float vBS2HkScaleSC_m128_f32_2_SpecificItemCollector;

void init_bhkConvert_vBS2HkScaleSC_SpecificItemCollector()
{
	vBS2HkScaleSC_SpecificItemCollector = fBS2HkScaleSC_SpecificItemCollector;
	vBS2HkScaleSC_m128_f32_1_SpecificItemCollector = fBS2HkScaleSC_SpecificItemCollector;
	vBS2HkScaleSC_m128_f32_2_SpecificItemCollector = fBS2HkScaleSC_SpecificItemCollector;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SpecificItemCollector

// @f4 0x1429d9bb0
namespace ns_init_bhkConvert_vHk2BSScaleSC_SpecificItemCollector {
extern float fHk2BSScaleSC_SpecificItemCollector;
extern float vHk2BSScaleSC_SpecificItemCollector;
extern float vHk2BSScaleSC_m128_f32_1_SpecificItemCollector;
extern float vHk2BSScaleSC_m128_f32_2_SpecificItemCollector;

void init_bhkConvert_vHk2BSScaleSC_SpecificItemCollector()
{
	vHk2BSScaleSC_SpecificItemCollector = fHk2BSScaleSC_SpecificItemCollector;
	vHk2BSScaleSC_m128_f32_1_SpecificItemCollector = fHk2BSScaleSC_SpecificItemCollector;
	vHk2BSScaleSC_m128_f32_2_SpecificItemCollector = fHk2BSScaleSC_SpecificItemCollector;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SpecificItemCollector
