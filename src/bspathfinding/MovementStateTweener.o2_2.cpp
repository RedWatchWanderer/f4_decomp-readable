// Functions of bspathfinding/MovementStateTweener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x142b3eec0
namespace ns_init_DEG_15_MovementStateTweener {
extern float DEG_1_MovementStateTweener;
extern float real_41700000;
extern float DEG_15_MovementStateTweener;

void init_DEG_15_MovementStateTweener()
{
	DEG_15_MovementStateTweener = real_41700000 * DEG_1_MovementStateTweener;
}
}   // namespace ns_init_DEG_15_MovementStateTweener

// @f4 0x142b3eee0
namespace ns_init_DEG_1_MovementStateTweener {
extern float DEG_TO_RAD_MovementStateTweener;
extern float DEG_1_MovementStateTweener;

void init_DEG_1_MovementStateTweener()
{
    DEG_1_MovementStateTweener = DEG_TO_RAD_MovementStateTweener;
}
}   // namespace ns_init_DEG_1_MovementStateTweener

// @f4 0x142b3f020
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateTweener {
extern float DEG_15_MovementStateTweener;
extern float fMaxAngleToConsiderForwardC_MovementStateTweener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateTweener()
{
    fMaxAngleToConsiderForwardC_MovementStateTweener = DEG_15_MovementStateTweener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateTweener

// @f4 0x142b3f040
namespace ns_init_Movement_Constants_fSmallAngleS_MovementStateTweener {
extern float DEG_1_MovementStateTweener;
extern float fSmallAngleS_MovementStateTweener;

void init_Movement_Constants_fSmallAngleS_MovementStateTweener()
{
    fSmallAngleS_MovementStateTweener = DEG_1_MovementStateTweener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementStateTweener

// @f4 0x142b3f060
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementStateTweener {
extern float DEG_1_MovementStateTweener;
extern float fSmallAngleSpeedS_MovementStateTweener;

void init_Movement_Constants_fSmallAngleSpeedS_MovementStateTweener()
{
    fSmallAngleSpeedS_MovementStateTweener = DEG_1_MovementStateTweener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementStateTweener

// @f4 0x142c03c20
namespace ns_atexit_autoRegisterMovementStateTweener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementStateTweener;

void atexit_autoRegisterMovementStateTweener()
{
    autoRegisterMovementStateTweener = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementStateTweener

// @f4 0x142c03c30
namespace ns_atexit_MovementStateTweener_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementStateTweener;
void BSFixedString_dtor(void *object);

void atexit_MovementStateTweener_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementStateTweener); }
}   // namespace ns_atexit_MovementStateTweener_QClassAgentType_typeString
