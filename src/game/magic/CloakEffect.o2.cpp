// Functions of game/magic/CloakEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142a948e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect

// @f4 0x142a94910
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CloakEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CloakEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CloakEffect

// @f4 0x142a94920
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect

// @f4 0x142a94930
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_2

// @f4 0x142a94940
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_3

// @f4 0x142a94950
namespace ns_init_DEG_15_CloakEffect {
extern float DEG_1_CloakEffect;
extern float real_41700000;
extern float DEG_15_CloakEffect;

void init_DEG_15_CloakEffect()
{
	DEG_15_CloakEffect = real_41700000 * DEG_1_CloakEffect;
}
}   // namespace ns_init_DEG_15_CloakEffect

// @f4 0x142a94970
namespace ns_init_DEG_1_CloakEffect {
extern float DEG_TO_RAD_CloakEffect;
extern float DEG_1_CloakEffect;

void init_DEG_1_CloakEffect()
{
    DEG_1_CloakEffect = DEG_TO_RAD_CloakEffect;
}
}   // namespace ns_init_DEG_1_CloakEffect

// @f4 0x142a94990
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CloakEffect {
extern unsigned char EmptyIdentifierSC_CloakEffect[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CloakEffect()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CloakEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CloakEffect

// @f4 0x142a949a0
namespace ns_init_cloakRegistrar {
extern unsigned char cloakRegistrar[];

void CloakEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, int64_t);

void init_cloakRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(cloakRegistrar, 35, CloakEffect_Instantiate, 0, 0);
}
}   // namespace ns_init_cloakRegistrar

// @f4 0x142a949d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CloakEffect {
extern float fHk2BSScaleSC_CloakEffect;
extern float fBS2HkScaleSC_CloakEffect;

float init_bhkConvert_fBS2HkScaleSC_CloakEffect()
{
    fBS2HkScaleSC_CloakEffect = 1.0f / fHk2BSScaleSC_CloakEffect;
    return 1.0f / fHk2BSScaleSC_CloakEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CloakEffect

// @f4 0x142a94a60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CloakEffect {
extern float DEG_15_CloakEffect;
extern float fMaxAngleToConsiderForwardC_CloakEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CloakEffect()
{
    fMaxAngleToConsiderForwardC_CloakEffect = DEG_15_CloakEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CloakEffect

// @f4 0x142a94a80
namespace ns_init_Movement_Constants_fSmallAngleS_CloakEffect {
extern float DEG_1_CloakEffect;
extern float fSmallAngleS_CloakEffect;

void init_Movement_Constants_fSmallAngleS_CloakEffect()
{
    fSmallAngleS_CloakEffect = DEG_1_CloakEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CloakEffect

// @f4 0x142a94aa0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CloakEffect {
extern float DEG_1_CloakEffect;
extern float fSmallAngleSpeedS_CloakEffect;

void init_Movement_Constants_fSmallAngleSpeedS_CloakEffect()
{
    fSmallAngleSpeedS_CloakEffect = DEG_1_CloakEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CloakEffect

// @f4 0x142a94ac0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CloakEffect {
extern float fBS2HkScaleSC_CloakEffect;
extern float vBS2HkScaleSC_CloakEffect;
extern float vBS2HkScaleSC_m128_f32_1_CloakEffect;
extern float vBS2HkScaleSC_m128_f32_2_CloakEffect;

void init_bhkConvert_vBS2HkScaleSC_CloakEffect()
{
	vBS2HkScaleSC_CloakEffect = fBS2HkScaleSC_CloakEffect;
	vBS2HkScaleSC_m128_f32_1_CloakEffect = fBS2HkScaleSC_CloakEffect;
	vBS2HkScaleSC_m128_f32_2_CloakEffect = fBS2HkScaleSC_CloakEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CloakEffect

// @f4 0x142a94af0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CloakEffect {
extern float fHk2BSScaleSC_CloakEffect;
extern float vHk2BSScaleSC_CloakEffect;
extern float vHk2BSScaleSC_m128_f32_1_CloakEffect;
extern float vHk2BSScaleSC_m128_f32_2_CloakEffect;

void init_bhkConvert_vHk2BSScaleSC_CloakEffect()
{
	vHk2BSScaleSC_CloakEffect = fHk2BSScaleSC_CloakEffect;
	vHk2BSScaleSC_m128_f32_1_CloakEffect = fHk2BSScaleSC_CloakEffect;
	vHk2BSScaleSC_m128_f32_2_CloakEffect = fHk2BSScaleSC_CloakEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CloakEffect

// @f4 0x142bd4a10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CloakEffect

// @f4 0x142bd4a70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect

// @f4 0x142bd4a80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_2

// @f4 0x142bd4a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CloakEffect_3
