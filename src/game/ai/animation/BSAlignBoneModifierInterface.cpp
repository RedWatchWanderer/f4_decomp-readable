// Functions of game/ai/animation/BSAlignBoneModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142a6e0d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface

// @f4 0x142a6e100
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSAlignBoneModifierInterface {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSAlignBoneModifierInterface(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSAlignBoneModifierInterface

// @f4 0x142a6e110
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface

// @f4 0x142a6e120
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_2

// @f4 0x142a6e130
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_3

// @f4 0x142a6e140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_4

// @f4 0x142a6e150
namespace ns_init_DEG_15_BSAlignBoneModifierInterface {
extern float DEG_1_BSAlignBoneModifierInterface;
extern float DEG_15_BSAlignBoneModifierInterface;

// Derives one global setting from another at startup.
void init_DEG_15_BSAlignBoneModifierInterface()
{
    DEG_15_BSAlignBoneModifierInterface = DEG_1_BSAlignBoneModifierInterface * 15.0f;
}
}   // namespace ns_init_DEG_15_BSAlignBoneModifierInterface

// @f4 0x142a6e170
namespace ns_init_DEG_1_BSAlignBoneModifierInterface {
extern float DEG_TO_RAD_BSAlignBoneModifierInterface;
extern float DEG_1_BSAlignBoneModifierInterface;

void init_DEG_1_BSAlignBoneModifierInterface()
{
    DEG_1_BSAlignBoneModifierInterface = DEG_TO_RAD_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_DEG_1_BSAlignBoneModifierInterface

// @f4 0x142a6e190
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAlignBoneModifierInterface {
extern unsigned char EmptyIdentifierSC_BSAlignBoneModifierInterface[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAlignBoneModifierInterface()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSAlignBoneModifierInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAlignBoneModifierInterface

// @f4 0x142a6e1a0
namespace ns_init_WeaponForeGripTargetRootC {
struct BSFixedString;
extern BSFixedString WeaponForeGripTargetRootC_BSAlignBoneModifierInterface;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_WeaponForeGripTargetRootC();
int atexit_atonexit(void (*function)());

// Builds the global "P-Foregrip" string and schedules its release.  src: STRING "P-Foregrip"
int init_WeaponForeGripTargetRootC()
{
    BSFixedString_ctor_char(&WeaponForeGripTargetRootC_BSAlignBoneModifierInterface, "P-Foregrip");
    return atexit_atonexit(atexit_WeaponForeGripTargetRootC);
}
}   // namespace ns_init_WeaponForeGripTargetRootC

// @f4 0x142a6e1d0
namespace ns_init_WeaponGripTargetRootC {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString WeaponGripTargetRootC_BSAlignBoneModifierInterface;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_WeaponGripTargetRootC();

// Static initializer: builds the "P-Grip" name and registers its release at exit.
void init_WeaponGripTargetRootC()
{
    BSFixedString_ctor_char(&WeaponGripTargetRootC_BSAlignBoneModifierInterface, "P-Grip");
    atexit_atonexit(atexit_WeaponGripTargetRootC);
}
}   // namespace ns_init_WeaponGripTargetRootC

// @f4 0x142a6e200
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSAlignBoneModifierInterface {
extern float fHk2BSScaleSC_BSAlignBoneModifierInterface;
extern float fBS2HkScaleSC_BSAlignBoneModifierInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSAlignBoneModifierInterface()
{
    fBS2HkScaleSC_BSAlignBoneModifierInterface = 1.0f / fHk2BSScaleSC_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSAlignBoneModifierInterface

// @f4 0x142a6e220
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface {
extern float DEG_15_BSAlignBoneModifierInterface;
extern float fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface()
{
    fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface = DEG_15_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface

// @f4 0x142a6e240
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface {
extern float DEG_15_BSAlignBoneModifierInterface;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface = DEG_15_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface

// @f4 0x142a6e260
namespace ns_init_Movement_Constants_fSmallAngleS_BSAlignBoneModifierInterface {
extern float DEG_1_BSAlignBoneModifierInterface;
extern float fSmallAngleS_BSAlignBoneModifierInterface;

void init_Movement_Constants_fSmallAngleS_BSAlignBoneModifierInterface()
{
    fSmallAngleS_BSAlignBoneModifierInterface = DEG_1_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSAlignBoneModifierInterface

// @f4 0x142a6e280
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSAlignBoneModifierInterface {
extern float DEG_1_BSAlignBoneModifierInterface;
extern float fSmallAngleSpeedS_BSAlignBoneModifierInterface;

void init_Movement_Constants_fSmallAngleSpeedS_BSAlignBoneModifierInterface()
{
    fSmallAngleSpeedS_BSAlignBoneModifierInterface = DEG_1_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSAlignBoneModifierInterface

// @f4 0x142a6e2a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSAlignBoneModifierInterface {
extern float fBS2HkScaleSC_BSAlignBoneModifierInterface;
extern float vBS2HkScaleSC_BSAlignBoneModifierInterface;
extern float vBS2HkScaleSC_m128_f32_1_BSAlignBoneModifierInterface;
extern float vBS2HkScaleSC_m128_f32_2_BSAlignBoneModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSAlignBoneModifierInterface()
{
    vBS2HkScaleSC_BSAlignBoneModifierInterface = fBS2HkScaleSC_BSAlignBoneModifierInterface;
    vBS2HkScaleSC_m128_f32_1_BSAlignBoneModifierInterface = fBS2HkScaleSC_BSAlignBoneModifierInterface;
    vBS2HkScaleSC_m128_f32_2_BSAlignBoneModifierInterface = fBS2HkScaleSC_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSAlignBoneModifierInterface

// @f4 0x142a6e2d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSAlignBoneModifierInterface {
extern float fHk2BSScaleSC_BSAlignBoneModifierInterface;
extern float vHk2BSScaleSC_BSAlignBoneModifierInterface;
extern float vHk2BSScaleSC_m128_f32_1_BSAlignBoneModifierInterface;
extern float vHk2BSScaleSC_m128_f32_2_BSAlignBoneModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSAlignBoneModifierInterface()
{
    vHk2BSScaleSC_BSAlignBoneModifierInterface = fHk2BSScaleSC_BSAlignBoneModifierInterface;
    vHk2BSScaleSC_m128_f32_1_BSAlignBoneModifierInterface = fHk2BSScaleSC_BSAlignBoneModifierInterface;
    vHk2BSScaleSC_m128_f32_2_BSAlignBoneModifierInterface = fHk2BSScaleSC_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSAlignBoneModifierInterface

// @f4 0x142bc3550
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface {
struct HandleObject
{
    virtual void Destroy(uint32_t flags);
    virtual void ReleaseHandle();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t handleState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[handleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* cursor = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + handleCount;
    do
    {
        HandleObject* object = (--cursor)->object;
        if (object && (_InterlockedDecrement(&object->referenceState) & 0x3ff) == 0)
            object->ReleaseHandle();
    }
    while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface

// @f4 0x142bc35b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface

// @f4 0x142bc35c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_2

// @f4 0x142bc35d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_3

// @f4 0x142bc35e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAlignBoneModifierInterface_4

// @f4 0x142bc35f0
namespace ns_atexit_WeaponForeGripTargetRootC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponForeGripTargetRootC_BSAlignBoneModifierInterface;
void BSFixedString_dtor(void *object);

void atexit_WeaponForeGripTargetRootC() { BSFixedString_dtor(&WeaponForeGripTargetRootC_BSAlignBoneModifierInterface); }
}   // namespace ns_atexit_WeaponForeGripTargetRootC

// @f4 0x142bc3600
namespace ns_atexit_WeaponGripTargetRootC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponGripTargetRootC_BSAlignBoneModifierInterface;
void BSFixedString_dtor(void *object);

void atexit_WeaponGripTargetRootC() { BSFixedString_dtor(&WeaponGripTargetRootC_BSAlignBoneModifierInterface); }
}   // namespace ns_atexit_WeaponGripTargetRootC
