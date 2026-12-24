// Functions of game/ai/animation/BSPassByTargetTriggerModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142ab4040
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4070
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSPassByTargetTriggerModifierInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSPassByTargetTriggerModifierInterface()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4080
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface();

void init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4090
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_2

// @f4 0x142ab40a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_3();

void init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_3

// @f4 0x142ab40b0
namespace ns_init_DEG_15_BSPassByTargetTriggerModifierInterface {
extern float DEG_1_BSPassByTargetTriggerModifierInterface;
extern float DEG_15_BSPassByTargetTriggerModifierInterface;

// Derives one global setting from another at startup.
void init_DEG_15_BSPassByTargetTriggerModifierInterface()
{
    DEG_15_BSPassByTargetTriggerModifierInterface = DEG_1_BSPassByTargetTriggerModifierInterface * 15.0f;
}
}   // namespace ns_init_DEG_15_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab40d0
namespace ns_init_DEG_1_BSPassByTargetTriggerModifierInterface {
extern float DEG_TO_RAD_BSPassByTargetTriggerModifierInterface;
extern float DEG_1_BSPassByTargetTriggerModifierInterface;

void init_DEG_1_BSPassByTargetTriggerModifierInterface()
{
    DEG_1_BSPassByTargetTriggerModifierInterface = DEG_TO_RAD_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_DEG_1_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab40f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSPassByTargetTriggerModifierInterface {
extern unsigned char EmptyIdentifierSC_BSPassByTargetTriggerModifierInterface[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSPassByTargetTriggerModifierInterface()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSPassByTargetTriggerModifierInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4100
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface {
extern float fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
extern float fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface()
{
    fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface = 1.0f / fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4120
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface {
extern float DEG_15_BSPassByTargetTriggerModifierInterface;
extern float fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface()
{
    fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface = DEG_15_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4140
namespace ns_init_Movement_Constants_fSmallAngleS_BSPassByTargetTriggerModifierInterface {
extern float DEG_1_BSPassByTargetTriggerModifierInterface;
extern float fSmallAngleS_BSPassByTargetTriggerModifierInterface;

void init_Movement_Constants_fSmallAngleS_BSPassByTargetTriggerModifierInterface()
{
    fSmallAngleS_BSPassByTargetTriggerModifierInterface = DEG_1_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4160
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface {
extern float DEG_1_BSPassByTargetTriggerModifierInterface;
extern float fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface;

void init_Movement_Constants_fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface()
{
    fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface = DEG_1_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4180
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface {
extern float fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
extern float vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
extern float vBS2HkScaleSC_m128_f32_1_BSPassByTargetTriggerModifierInterface;
extern float vBS2HkScaleSC_m128_f32_2_BSPassByTargetTriggerModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface()
{
    vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface = fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
    vBS2HkScaleSC_m128_f32_1_BSPassByTargetTriggerModifierInterface = fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
    vBS2HkScaleSC_m128_f32_2_BSPassByTargetTriggerModifierInterface = fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab41b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface {
extern float fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
extern float vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
extern float vHk2BSScaleSC_m128_f32_1_BSPassByTargetTriggerModifierInterface;
extern float vHk2BSScaleSC_m128_f32_2_BSPassByTargetTriggerModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface()
{
    vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface = fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
    vHk2BSScaleSC_m128_f32_1_BSPassByTargetTriggerModifierInterface = fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
    vHk2BSScaleSC_m128_f32_2_BSPassByTargetTriggerModifierInterface = fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface

// @f4 0x142be8010
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface {
// Compiler intrinsic for the atomic count-down on an engine object.
extern "C" long _InterlockedDecrement(long volatile* value);

// A handle-referenced engine object.  The reference count shares its dword
// with the object's handle index, which the table validation reads from the
// upper bits.  src: RTTI (BSHandleRefObject)
class BSHandleRefObject {
public:
    BSHandleRefObject();
    virtual ~BSHandleRefObject();   // +0x00, vtable slot 0
    virtual void DeleteThis();      // +0x00, vtable slot 1
    long refCountAndIndex;          // +0x08
};

// One slot of the process-wide reference handle table: a flags word and the
// object the handle points at.  src: reasoned name (handle table entry)
struct ReferenceHandleEntry {
    uint32_t flags;                  // +0x00
    uint32_t pad04;                  // +0x04
    BSHandleRefObject* object;       // +0x08
};

// The reference handle table, one 16-byte entry per 21-bit handle index.
extern "C" ReferenceHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

// Drops the handle's reference to every object still registered in the
// reference handle table, from the last entry back to the first, and deletes
// the objects whose reference count reaches zero.
// src: reasoned name (reference handle table release at shutdown)
void ReleaseAllReferenceHandles()
{
    int index = 0x1fffff;
    ReferenceHandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + 0x200000;
    for (; index >= 0; --index) {
        BSHandleRefObject* object = (--entry)->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCountAndIndex) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface

// @f4 0x142be8070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface

// @f4 0x142be8080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_2

// @f4 0x142be8090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSPassByTargetTriggerModifierInterface_3
