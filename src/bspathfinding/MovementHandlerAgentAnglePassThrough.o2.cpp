// Functions of bspathfinding/MovementHandlerAgentAnglePassThrough in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142547f30
namespace ns_MovementHandlerAgentAnglePassThrough_ctor {
extern void* MovementHandlerAgentAnglePassThrough_vftable[];
extern void* MovementHandlerAgentAnglePassThrough_vftable_2[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentAnglePassThrough_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = MovementHandlerAgentAnglePassThrough_vftable;
	apThis[3] = MovementHandlerAgentAnglePassThrough_vftable_2;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentAnglePassThrough_ctor

// @f4 0x142547f70
namespace ns_MovementHandlerAgentAnglePassThrough_GetAgentType {
extern int S4_MovementHandlerAgentAnglePassThrough;
extern unsigned char typeString_MovementHandlerAgentAnglePassThrough[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString();

void* MovementHandlerAgentAnglePassThrough_GetAgentType()
{
    if ((S4_MovementHandlerAgentAnglePassThrough & 1) == 0)
    {
        S4_MovementHandlerAgentAnglePassThrough = S4_MovementHandlerAgentAnglePassThrough | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAnglePassThrough, "Angle Pass Through");
        atexit_atonexit(atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_MovementHandlerAgentAnglePassThrough_GetAgentType

// @f4 0x142547fd0
namespace ns_MovementHandlerAgentAnglePassThrough_QClassAgentType {
extern int S4_MovementHandlerAgentAnglePassThrough;
extern unsigned char typeString_MovementHandlerAgentAnglePassThrough[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString();

void* MovementHandlerAgentAnglePassThrough_QClassAgentType()
{
    if ((S4_MovementHandlerAgentAnglePassThrough & 1) == 0)
    {
        S4_MovementHandlerAgentAnglePassThrough = S4_MovementHandlerAgentAnglePassThrough | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAnglePassThrough, "Angle Pass Through");
        atexit_atonexit(atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_MovementHandlerAgentAnglePassThrough_QClassAgentType

// @f4 0x142b3e380
namespace ns_init_DEG_15_MovementHandlerAgentAnglePassThrough {
extern float DEG_1_MovementHandlerAgentAnglePassThrough;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentAnglePassThrough;

void init_DEG_15_MovementHandlerAgentAnglePassThrough()
{
	DEG_15_MovementHandlerAgentAnglePassThrough = real_41700000 * DEG_1_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentAnglePassThrough

// @f4 0x142b3e3a0
namespace ns_init_DEG_1_MovementHandlerAgentAnglePassThrough {
extern float DEG_TO_RAD_MovementHandlerAgentAnglePassThrough;
extern float DEG_1_MovementHandlerAgentAnglePassThrough;

void init_DEG_1_MovementHandlerAgentAnglePassThrough()
{
    DEG_1_MovementHandlerAgentAnglePassThrough = DEG_TO_RAD_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentAnglePassThrough

// @f4 0x142b3e4e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough {
extern float DEG_15_MovementHandlerAgentAnglePassThrough;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough = DEG_15_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough

// @f4 0x142b3e500
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnglePassThrough {
extern float DEG_1_MovementHandlerAgentAnglePassThrough;
extern float fSmallAngleS_MovementHandlerAgentAnglePassThrough;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnglePassThrough()
{
    fSmallAngleS_MovementHandlerAgentAnglePassThrough = DEG_1_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnglePassThrough

// @f4 0x142b3e520
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough {
extern float DEG_1_MovementHandlerAgentAnglePassThrough;
extern float fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough()
{
    fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough = DEG_1_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough

// @f4 0x142c03a00
namespace ns_atexit_autoRegisterMovementHandlerAgentAnglePassThrough {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentAnglePassThrough;

void atexit_autoRegisterMovementHandlerAgentAnglePassThrough()
{
    autoRegisterMovementHandlerAgentAnglePassThrough = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentAnglePassThrough

// @f4 0x142c03a10
namespace ns_atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentAnglePassThrough;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentAnglePassThrough); }
}   // namespace ns_atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString
