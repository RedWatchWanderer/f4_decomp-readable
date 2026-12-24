// Functions of game/ai/combat/CombatAIFormulas_RangedMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142ac2490
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement

// @f4 0x142ac24c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_RangedMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_RangedMovement()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas_RangedMovement

// @f4 0x142ac24d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement

// @f4 0x142ac24e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_2

// @f4 0x142ac24f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_3

// @f4 0x142ac2500
namespace ns_init_DEG_15_CombatAIFormulas_RangedMovement {
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas_RangedMovement;

void init_DEG_15_CombatAIFormulas_RangedMovement()
{
	DEG_15_CombatAIFormulas_RangedMovement = real_41700000 * DEG_1_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_DEG_15_CombatAIFormulas_RangedMovement

// @f4 0x142ac2520
namespace ns_init_DEG_1_CombatAIFormulas_RangedMovement {
extern float DEG_TO_RAD_CombatAIFormulas_RangedMovement;
extern float DEG_1_CombatAIFormulas_RangedMovement;

void init_DEG_1_CombatAIFormulas_RangedMovement()
{
    DEG_1_CombatAIFormulas_RangedMovement = DEG_TO_RAD_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas_RangedMovement

// @f4 0x142ac2540
namespace ns_init_DEG_90_CombatAIFormulas_RangedMovement {
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float real_42b40000;
extern float DEG_90_CombatAIFormulas_RangedMovement;

void init_DEG_90_CombatAIFormulas_RangedMovement()
{
	DEG_90_CombatAIFormulas_RangedMovement = real_42b40000 * DEG_1_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_DEG_90_CombatAIFormulas_RangedMovement

// @f4 0x142ac2560
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_RangedMovement {
extern unsigned char EmptyIdentifierSC_CombatAIFormulas_RangedMovement[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_RangedMovement()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatAIFormulas_RangedMovement, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas_RangedMovement

// @f4 0x142ac2570
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_RangedMovement {
extern float fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
extern float fBS2HkScaleSC_CombatAIFormulas_RangedMovement;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_RangedMovement()
{
    fBS2HkScaleSC_CombatAIFormulas_RangedMovement = 1.0f / fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas_RangedMovement

// @f4 0x142ac2590
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement {
extern float DEG_15_CombatAIFormulas_RangedMovement;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement = DEG_15_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas_RangedMovement

// @f4 0x142ac25b0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_RangedMovement {
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float fSmallAngleS_CombatAIFormulas_RangedMovement;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas_RangedMovement()
{
    fSmallAngleS_CombatAIFormulas_RangedMovement = DEG_1_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas_RangedMovement

// @f4 0x142ac25d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_RangedMovement {
extern float DEG_1_CombatAIFormulas_RangedMovement;
extern float fSmallAngleSpeedS_CombatAIFormulas_RangedMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_RangedMovement()
{
    fSmallAngleSpeedS_CombatAIFormulas_RangedMovement = DEG_1_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas_RangedMovement

// @f4 0x142ac25f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_RangedMovement {
extern float fBS2HkScaleSC_CombatAIFormulas_RangedMovement;
extern float vBS2HkScaleSC_CombatAIFormulas_RangedMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_RangedMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_RangedMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_RangedMovement()
{
	vBS2HkScaleSC_CombatAIFormulas_RangedMovement = fBS2HkScaleSC_CombatAIFormulas_RangedMovement;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas_RangedMovement = fBS2HkScaleSC_CombatAIFormulas_RangedMovement;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas_RangedMovement = fBS2HkScaleSC_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas_RangedMovement

// @f4 0x142ac2620
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_RangedMovement {
extern float fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
extern float vHk2BSScaleSC_CombatAIFormulas_RangedMovement;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_RangedMovement;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_RangedMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_RangedMovement()
{
	vHk2BSScaleSC_CombatAIFormulas_RangedMovement = fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas_RangedMovement = fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas_RangedMovement = fHk2BSScaleSC_CombatAIFormulas_RangedMovement;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas_RangedMovement

// @f4 0x142bee3c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas_RangedMovement

// @f4 0x142bee420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement

// @f4 0x142bee430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_2

// @f4 0x142bee440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatAIFormulas_RangedMovement_3
