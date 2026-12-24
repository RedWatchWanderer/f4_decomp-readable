// Functions of bspathfinding/MovementHandlerAgentDirectionPassThrough in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142b3e540
namespace ns_init_DEG_15_MovementHandlerAgentDirectionPassThrough {
extern float DEG_1_MovementHandlerAgentDirectionPassThrough;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentDirectionPassThrough;

void init_DEG_15_MovementHandlerAgentDirectionPassThrough()
{
	DEG_15_MovementHandlerAgentDirectionPassThrough = real_41700000 * DEG_1_MovementHandlerAgentDirectionPassThrough;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentDirectionPassThrough

// @f4 0x142b3e560
namespace ns_init_DEG_1_MovementHandlerAgentDirectionPassThrough {
extern float DEG_TO_RAD_MovementHandlerAgentDirectionPassThrough;
extern float DEG_1_MovementHandlerAgentDirectionPassThrough;

void init_DEG_1_MovementHandlerAgentDirectionPassThrough()
{
    DEG_1_MovementHandlerAgentDirectionPassThrough = DEG_TO_RAD_MovementHandlerAgentDirectionPassThrough;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentDirectionPassThrough

// @f4 0x142b3e6a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectionPassThrough {
extern float DEG_15_MovementHandlerAgentDirectionPassThrough;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectionPassThrough;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectionPassThrough()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectionPassThrough = DEG_15_MovementHandlerAgentDirectionPassThrough;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectionPassThrough

// @f4 0x142b3e6c0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentDirectionPassThrough {
extern float DEG_1_MovementHandlerAgentDirectionPassThrough;
extern float fSmallAngleS_MovementHandlerAgentDirectionPassThrough;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentDirectionPassThrough()
{
    fSmallAngleS_MovementHandlerAgentDirectionPassThrough = DEG_1_MovementHandlerAgentDirectionPassThrough;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentDirectionPassThrough

// @f4 0x142b3e6e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentDirectionPassThrough {
extern float DEG_1_MovementHandlerAgentDirectionPassThrough;
extern float fSmallAngleSpeedS_MovementHandlerAgentDirectionPassThrough;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentDirectionPassThrough()
{
    fSmallAngleSpeedS_MovementHandlerAgentDirectionPassThrough = DEG_1_MovementHandlerAgentDirectionPassThrough;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentDirectionPassThrough

// @f4 0x142c03a20
namespace ns_atexit_autoRegisterMovementHandlerAgentDirectionPassThrough {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentDirectionPassThrough;

void atexit_autoRegisterMovementHandlerAgentDirectionPassThrough()
{
    autoRegisterMovementHandlerAgentDirectionPassThrough = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentDirectionPassThrough

// @f4 0x142c03a30
namespace ns_atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentDirectionPassThrough;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentDirectionPassThrough); }
}   // namespace ns_atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString
