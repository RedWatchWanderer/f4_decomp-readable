// Functions of bspathfinding/PathFollowerStateKeepLastDirection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b408e0
namespace ns_init_DEG_15_PathFollowerStateKeepLastDirection {
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float DEG_15_PathFollowerStateKeepLastDirection;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateKeepLastDirection()
{
    DEG_15_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection * 15.0f;
}
}   // namespace ns_init_DEG_15_PathFollowerStateKeepLastDirection

// @f4 0x142b40900
namespace ns_init_DEG_1_PathFollowerStateKeepLastDirection {
extern float DEG_TO_RAD_PathFollowerStateKeepLastDirection;
extern float DEG_1_PathFollowerStateKeepLastDirection;

void init_DEG_1_PathFollowerStateKeepLastDirection()
{
    DEG_1_PathFollowerStateKeepLastDirection = DEG_TO_RAD_PathFollowerStateKeepLastDirection;
}
}   // namespace ns_init_DEG_1_PathFollowerStateKeepLastDirection

// @f4 0x142b40920
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection {
extern float DEG_15_PathFollowerStateKeepLastDirection;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection = DEG_15_PathFollowerStateKeepLastDirection;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection

// @f4 0x142b40940
namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateKeepLastDirection {
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float fSmallAngleS_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateKeepLastDirection()
{
    fSmallAngleS_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateKeepLastDirection

// @f4 0x142b40960
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateKeepLastDirection {
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float fSmallAngleSpeedS_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateKeepLastDirection()
{
    fSmallAngleSpeedS_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateKeepLastDirection
