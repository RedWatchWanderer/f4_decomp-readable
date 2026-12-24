// Functions of shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1429be980
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429be9b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429be9c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation_2

// @f4 0x1429be9d0
namespace ns_init_DEG_15_MovementHandlerAgentGraphDrivenAnimation {
extern float DEG_1_MovementHandlerAgentGraphDrivenAnimation;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentGraphDrivenAnimation;

void init_DEG_15_MovementHandlerAgentGraphDrivenAnimation()
{
	DEG_15_MovementHandlerAgentGraphDrivenAnimation = real_41700000 * DEG_1_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429be9f0
namespace ns_init_DEG_1_MovementHandlerAgentGraphDrivenAnimation {
extern float DEG_TO_RAD_MovementHandlerAgentGraphDrivenAnimation;
extern float DEG_1_MovementHandlerAgentGraphDrivenAnimation;

void init_DEG_1_MovementHandlerAgentGraphDrivenAnimation()
{
    DEG_1_MovementHandlerAgentGraphDrivenAnimation = DEG_TO_RAD_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429bea10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentGraphDrivenAnimation {
extern unsigned char EmptyIdentifierSC_MovementHandlerAgentGraphDrivenAnimation[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentGraphDrivenAnimation()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_MovementHandlerAgentGraphDrivenAnimation, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429beb40
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation {
extern float DEG_15_MovementHandlerAgentGraphDrivenAnimation;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation = DEG_15_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429beb60
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentGraphDrivenAnimation {
extern float DEG_1_MovementHandlerAgentGraphDrivenAnimation;
extern float fSmallAngleS_MovementHandlerAgentGraphDrivenAnimation;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentGraphDrivenAnimation()
{
    fSmallAngleS_MovementHandlerAgentGraphDrivenAnimation = DEG_1_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429beb80
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation {
extern float DEG_1_MovementHandlerAgentGraphDrivenAnimation;
extern float fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation()
{
    fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation = DEG_1_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x142b61810
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x142b61870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x142b61880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementHandlerAgentGraphDrivenAnimation_2

// @f4 0x142b61890
namespace ns_atexit_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven;

void atexit_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven()
{
    autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x142b618a0
namespace ns_atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentGraphDrivenAnimation;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentGraphDrivenAnimation); }
}   // namespace ns_atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString
