// Functions of shared/pathfinding/movement/MovementHandlerAgentAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1429be760
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven

// @f4 0x1429be790
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven

// @f4 0x1429be7a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven_2

// @f4 0x1429be7b0
namespace ns_init_DEG_15_MovementHandlerAgentAnimationDriven {
extern float DEG_1_MovementHandlerAgentAnimationDriven;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentAnimationDriven;

void init_DEG_15_MovementHandlerAgentAnimationDriven()
{
	DEG_15_MovementHandlerAgentAnimationDriven = real_41700000 * DEG_1_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentAnimationDriven

// @f4 0x1429be7d0
namespace ns_init_DEG_1_MovementHandlerAgentAnimationDriven {
extern float DEG_TO_RAD_MovementHandlerAgentAnimationDriven;
extern float DEG_1_MovementHandlerAgentAnimationDriven;

void init_DEG_1_MovementHandlerAgentAnimationDriven()
{
    DEG_1_MovementHandlerAgentAnimationDriven = DEG_TO_RAD_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentAnimationDriven

// @f4 0x1429be7f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentAnimationDriven {
extern unsigned char EmptyIdentifierSC_MovementHandlerAgentAnimationDriven[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentAnimationDriven()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_MovementHandlerAgentAnimationDriven, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentAnimationDriven

// @f4 0x1429be920
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven {
extern float DEG_15_MovementHandlerAgentAnimationDriven;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven = DEG_15_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven

// @f4 0x1429be940
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnimationDriven {
extern float DEG_1_MovementHandlerAgentAnimationDriven;
extern float fSmallAngleS_MovementHandlerAgentAnimationDriven;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnimationDriven()
{
    fSmallAngleS_MovementHandlerAgentAnimationDriven = DEG_1_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnimationDriven

// @f4 0x1429be960
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven {
extern float DEG_1_MovementHandlerAgentAnimationDriven;
extern float fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven()
{
    fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven = DEG_1_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven

// @f4 0x142b61760
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven

// @f4 0x142b617c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven

// @f4 0x142b617d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentAnimationDriven_2

// @f4 0x142b617e0
namespace ns_atexit_autoRegisterMovementHandlerAgentAnimationDriven {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentAnimationDriven;

void atexit_autoRegisterMovementHandlerAgentAnimationDriven()
{
    autoRegisterMovementHandlerAgentAnimationDriven = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentAnimationDriven

// @f4 0x142b617f0
namespace ns_atexit_BSTSingletonImplicit_instance_MovementHandlerAgentAnimationDriven {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_MovementHandlerAgentAnimationDriven;
void BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven(void *object);

void atexit_BSTSingletonImplicit_instance_MovementHandlerAgentAnimationDriven() { BSTScatterTableBase_dtor_MovementHandlerAgentAnimationDriven(&instance_at_8_MovementHandlerAgentAnimationDriven); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MovementHandlerAgentAnimationDriven

// @f4 0x142b61800
namespace ns_atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentAnimationDriven;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentAnimationDriven); }
}   // namespace ns_atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString
