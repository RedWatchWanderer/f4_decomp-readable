// Functions of game/ai/animation/BSLookAtModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142a6e300
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface

// @f4 0x142a6e330
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSLookAtModifierInterface {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSLookAtModifierInterface(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSLookAtModifierInterface

// @f4 0x142a6e340
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface

// @f4 0x142a6e350
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_2

// @f4 0x142a6e360
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_3

// @f4 0x142a6e370
namespace ns_init_DEG_15_BSLookAtModifierInterface {
extern float DEG_1_BSLookAtModifierInterface;
extern float DEG_15_BSLookAtModifierInterface;

// Derives one global setting from another at startup.
void init_DEG_15_BSLookAtModifierInterface()
{
    DEG_15_BSLookAtModifierInterface = DEG_1_BSLookAtModifierInterface * 15.0f;
}
}   // namespace ns_init_DEG_15_BSLookAtModifierInterface

// @f4 0x142a6e390
namespace ns_init_DEG_1_BSLookAtModifierInterface {
extern float DEG_TO_RAD_BSLookAtModifierInterface;
extern float DEG_1_BSLookAtModifierInterface;

void init_DEG_1_BSLookAtModifierInterface()
{
    DEG_1_BSLookAtModifierInterface = DEG_TO_RAD_BSLookAtModifierInterface;
}
}   // namespace ns_init_DEG_1_BSLookAtModifierInterface

// @f4 0x142a6e3b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSLookAtModifierInterface {
extern unsigned char EmptyIdentifierSC_BSLookAtModifierInterface[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSLookAtModifierInterface()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSLookAtModifierInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSLookAtModifierInterface

// @f4 0x142a6e3c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSLookAtModifierInterface {
extern float fHk2BSScaleSC_BSLookAtModifierInterface;
extern float fBS2HkScaleSC_BSLookAtModifierInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSLookAtModifierInterface()
{
    fBS2HkScaleSC_BSLookAtModifierInterface = 1.0f / fHk2BSScaleSC_BSLookAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSLookAtModifierInterface

// @f4 0x142a6e3e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLookAtModifierInterface {
extern float DEG_15_BSLookAtModifierInterface;
extern float fMaxAngleToConsiderForwardC_BSLookAtModifierInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLookAtModifierInterface()
{
    fMaxAngleToConsiderForwardC_BSLookAtModifierInterface = DEG_15_BSLookAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLookAtModifierInterface

// @f4 0x142a6e400
namespace ns_init_Movement_Constants_fSmallAngleS_BSLookAtModifierInterface {
extern float DEG_1_BSLookAtModifierInterface;
extern float fSmallAngleS_BSLookAtModifierInterface;

void init_Movement_Constants_fSmallAngleS_BSLookAtModifierInterface()
{
    fSmallAngleS_BSLookAtModifierInterface = DEG_1_BSLookAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSLookAtModifierInterface

// @f4 0x142a6e420
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSLookAtModifierInterface {
extern float DEG_1_BSLookAtModifierInterface;
extern float fSmallAngleSpeedS_BSLookAtModifierInterface;

void init_Movement_Constants_fSmallAngleSpeedS_BSLookAtModifierInterface()
{
    fSmallAngleSpeedS_BSLookAtModifierInterface = DEG_1_BSLookAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSLookAtModifierInterface

// @f4 0x142a6e440
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSLookAtModifierInterface {
extern float fBS2HkScaleSC_BSLookAtModifierInterface;
extern float vBS2HkScaleSC_BSLookAtModifierInterface;
extern float vBS2HkScaleSC_m128_f32_1_BSLookAtModifierInterface;
extern float vBS2HkScaleSC_m128_f32_2_BSLookAtModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSLookAtModifierInterface()
{
    vBS2HkScaleSC_BSLookAtModifierInterface = fBS2HkScaleSC_BSLookAtModifierInterface;
    vBS2HkScaleSC_m128_f32_1_BSLookAtModifierInterface = fBS2HkScaleSC_BSLookAtModifierInterface;
    vBS2HkScaleSC_m128_f32_2_BSLookAtModifierInterface = fBS2HkScaleSC_BSLookAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSLookAtModifierInterface

// @f4 0x142a6e470
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSLookAtModifierInterface {
extern float fHk2BSScaleSC_BSLookAtModifierInterface;
extern float vHk2BSScaleSC_BSLookAtModifierInterface;
extern float vHk2BSScaleSC_m128_f32_1_BSLookAtModifierInterface;
extern float vHk2BSScaleSC_m128_f32_2_BSLookAtModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSLookAtModifierInterface()
{
    vHk2BSScaleSC_BSLookAtModifierInterface = fHk2BSScaleSC_BSLookAtModifierInterface;
    vHk2BSScaleSC_m128_f32_1_BSLookAtModifierInterface = fHk2BSScaleSC_BSLookAtModifierInterface;
    vHk2BSScaleSC_m128_f32_2_BSLookAtModifierInterface = fHk2BSScaleSC_BSLookAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSLookAtModifierInterface

// @f4 0x142bc3610
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface

// @f4 0x142bc3670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface

// @f4 0x142bc3680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_2

// @f4 0x142bc3690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSLookAtModifierInterface_3
