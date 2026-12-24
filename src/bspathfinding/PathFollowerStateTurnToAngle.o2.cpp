// Functions of bspathfinding/PathFollowerStateTurnToAngle in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b40aa0
namespace ns_init_DEG_15_PathFollowerStateTurnToAngle {
extern float DEG_1_PathFollowerStateTurnToAngle;
extern float DEG_15_PathFollowerStateTurnToAngle;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateTurnToAngle()
{
    DEG_15_PathFollowerStateTurnToAngle = DEG_1_PathFollowerStateTurnToAngle * 15.0f;
}
}   // namespace ns_init_DEG_15_PathFollowerStateTurnToAngle

// @f4 0x142b40ac0
namespace ns_init_DEG_1_PathFollowerStateTurnToAngle {
extern "C" float DEG_TO_RAD_PathFollowerStateTurnToAngle;
extern "C" float DEG_1_PathFollowerStateTurnToAngle;

void init_DEG_1_PathFollowerStateTurnToAngle()
{
    float val = DEG_TO_RAD_PathFollowerStateTurnToAngle;
    DEG_1_PathFollowerStateTurnToAngle = val;
}
}   // namespace ns_init_DEG_1_PathFollowerStateTurnToAngle

// @f4 0x142b40ae0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateTurnToAngle {
extern float DEG_15_PathFollowerStateTurnToAngle;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateTurnToAngle;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateTurnToAngle()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateTurnToAngle = DEG_15_PathFollowerStateTurnToAngle;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateTurnToAngle

// @f4 0x142b40b00
namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateTurnToAngle {
extern "C" float DEG_1_PathFollowerStateTurnToAngle;
extern "C" float fSmallAngleS_PathFollowerStateTurnToAngle;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateTurnToAngle()
{
    float val = DEG_1_PathFollowerStateTurnToAngle;
    fSmallAngleS_PathFollowerStateTurnToAngle = val;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateTurnToAngle

// @f4 0x142b40b20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateTurnToAngle {
extern float DEG_1_PathFollowerStateTurnToAngle;
extern float fSmallAngleSpeedS_PathFollowerStateTurnToAngle;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateTurnToAngle()
{
    fSmallAngleSpeedS_PathFollowerStateTurnToAngle = DEG_1_PathFollowerStateTurnToAngle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateTurnToAngle
