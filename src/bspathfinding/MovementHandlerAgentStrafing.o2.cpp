// Functions of bspathfinding/MovementHandlerAgentStrafing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142c03a40
namespace ns_atexit_autoRegisterMovementHandlerAgentStrafing {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentStrafing;

void atexit_autoRegisterMovementHandlerAgentStrafing()
{
    autoRegisterMovementHandlerAgentStrafing = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentStrafing

// @f4 0x142c03a50
namespace ns_atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentStrafing;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentStrafing); }
}   // namespace ns_atexit_MovementHandlerAgentStrafing_QClassAgentType_typeString
