// Functions of game/ai/animation/BSDirectAtModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140f9ab30
namespace ns_lambda_3917b636_operator_call_BSDirectAtModifierInterface {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BSDirectAtModifierInterface(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSDirectAtModifierInterface

// @f4 0x140f9ab80
namespace ns_lambda_4b841932_operator_call_BSDirectAtModifierInterface {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BSDirectAtModifierInterface(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BSDirectAtModifierInterface

// @f4 0x140f9abd0
namespace ns_BSDirectAtModifierInterface_ctor {
extern "C" void BSIDirectAtModifierSingleton_ctor(void* self);
extern "C" void* BSDirectAtModifierInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_298;

struct BSDirectAtModifierInterface {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSDirectAtModifierInterface* BSDirectAtModifierInterface_ctor(BSDirectAtModifierInterface* self)
{
    BSIDirectAtModifierSingleton_ctor(self);
    void* p = &self->unk08;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_298 = static_cast<uint8_t*>(p) - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_298 = nullptr;
    }
    self->vtable = &BSDirectAtModifierInterface_vftable;
    return self;
}
}   // namespace ns_BSDirectAtModifierInterface_ctor

// @f4 0x142ab3ef0
namespace ns_init_DEG_15_BSDirectAtModifierInterface {
extern float DEG_1_BSDirectAtModifierInterface;
extern float DEG_15_BSDirectAtModifierInterface;

// Derives one global setting from another at startup.
void init_DEG_15_BSDirectAtModifierInterface()
{
    DEG_15_BSDirectAtModifierInterface = DEG_1_BSDirectAtModifierInterface * 15.0f;
}
}   // namespace ns_init_DEG_15_BSDirectAtModifierInterface

// @f4 0x142ab3f10
namespace ns_init_DEG_1_BSDirectAtModifierInterface {
extern float DEG_TO_RAD_BSDirectAtModifierInterface;
extern float DEG_1_BSDirectAtModifierInterface;

void init_DEG_1_BSDirectAtModifierInterface()
{
    DEG_1_BSDirectAtModifierInterface = DEG_TO_RAD_BSDirectAtModifierInterface;
}
}   // namespace ns_init_DEG_1_BSDirectAtModifierInterface

// @f4 0x142ab3f30
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSDirectAtModifierInterface {
extern unsigned char EmptyIdentifierSC_BSDirectAtModifierInterface[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSDirectAtModifierInterface()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSDirectAtModifierInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSDirectAtModifierInterface

// @f4 0x142ab3f40
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDirectAtModifierInterface {
extern float fHk2BSScaleSC_BSDirectAtModifierInterface;
extern float fBS2HkScaleSC_BSDirectAtModifierInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSDirectAtModifierInterface()
{
    fBS2HkScaleSC_BSDirectAtModifierInterface = 1.0f / fHk2BSScaleSC_BSDirectAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSDirectAtModifierInterface

// @f4 0x142ab3f60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDirectAtModifierInterface {
extern float DEG_15_BSDirectAtModifierInterface;
extern float fMaxAngleToConsiderForwardC_BSDirectAtModifierInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDirectAtModifierInterface()
{
    fMaxAngleToConsiderForwardC_BSDirectAtModifierInterface = DEG_15_BSDirectAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSDirectAtModifierInterface

// @f4 0x142ab3f80
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface {
extern float DEG_15_BSDirectAtModifierInterface;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface = DEG_15_BSDirectAtModifierInterface;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSDirectAtModifierInterface

// @f4 0x142ab3fa0
namespace ns_init_Movement_Constants_fSmallAngleS_BSDirectAtModifierInterface {
extern float DEG_1_BSDirectAtModifierInterface;
extern float fSmallAngleS_BSDirectAtModifierInterface;

void init_Movement_Constants_fSmallAngleS_BSDirectAtModifierInterface()
{
    fSmallAngleS_BSDirectAtModifierInterface = DEG_1_BSDirectAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSDirectAtModifierInterface

// @f4 0x142ab3fc0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDirectAtModifierInterface {
extern float DEG_1_BSDirectAtModifierInterface;
extern float fSmallAngleSpeedS_BSDirectAtModifierInterface;

void init_Movement_Constants_fSmallAngleSpeedS_BSDirectAtModifierInterface()
{
    fSmallAngleSpeedS_BSDirectAtModifierInterface = DEG_1_BSDirectAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSDirectAtModifierInterface

// @f4 0x142ab3fe0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDirectAtModifierInterface {
extern float fBS2HkScaleSC_BSDirectAtModifierInterface;
extern float vBS2HkScaleSC_BSDirectAtModifierInterface;
extern float vBS2HkScaleSC_m128_f32_1_BSDirectAtModifierInterface;
extern float vBS2HkScaleSC_m128_f32_2_BSDirectAtModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSDirectAtModifierInterface()
{
    vBS2HkScaleSC_BSDirectAtModifierInterface = fBS2HkScaleSC_BSDirectAtModifierInterface;
    vBS2HkScaleSC_m128_f32_1_BSDirectAtModifierInterface = fBS2HkScaleSC_BSDirectAtModifierInterface;
    vBS2HkScaleSC_m128_f32_2_BSDirectAtModifierInterface = fBS2HkScaleSC_BSDirectAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSDirectAtModifierInterface

// @f4 0x142ab4010
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDirectAtModifierInterface {
extern float fHk2BSScaleSC_BSDirectAtModifierInterface;
extern float vHk2BSScaleSC_BSDirectAtModifierInterface;
extern float vHk2BSScaleSC_m128_f32_1_BSDirectAtModifierInterface;
extern float vHk2BSScaleSC_m128_f32_2_BSDirectAtModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSDirectAtModifierInterface()
{
    vHk2BSScaleSC_BSDirectAtModifierInterface = fHk2BSScaleSC_BSDirectAtModifierInterface;
    vHk2BSScaleSC_m128_f32_1_BSDirectAtModifierInterface = fHk2BSScaleSC_BSDirectAtModifierInterface;
    vHk2BSScaleSC_m128_f32_2_BSDirectAtModifierInterface = fHk2BSScaleSC_BSDirectAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSDirectAtModifierInterface

// @f4 0x142be7f70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDirectAtModifierInterface {
// A handle-table slot: the object it points at; slots are 16 bytes apart.
struct HandleEntry {
    void* object;
    uint64_t pad08;
};

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;
};

extern HandleEntry BSTSingletonSDMBase_pinstanceS_3[];

// Releases every object still held by the global handle table.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDirectAtModifierInterface()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i)
    {
        --slot;
        RefObject* object = (RefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->refCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSDirectAtModifierInterface
