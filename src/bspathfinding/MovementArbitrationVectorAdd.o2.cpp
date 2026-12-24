// Functions of bspathfinding/MovementArbitrationVectorAdd in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b40b40
namespace ns_init_DEG_15_MovementArbitrationVectorAdd {
extern float DEG_1_MovementArbitrationVectorAdd;
extern float DEG_15_MovementArbitrationVectorAdd;

// Derives one global setting from another at startup.
void init_DEG_15_MovementArbitrationVectorAdd()
{
    DEG_15_MovementArbitrationVectorAdd = DEG_1_MovementArbitrationVectorAdd * 15.0f;
}
}   // namespace ns_init_DEG_15_MovementArbitrationVectorAdd

// @f4 0x142b40b60
namespace ns_init_DEG_1_MovementArbitrationVectorAdd {
extern float DEG_TO_RAD_MovementArbitrationVectorAdd;
extern float DEG_1_MovementArbitrationVectorAdd;

void init_DEG_1_MovementArbitrationVectorAdd()
{
    DEG_1_MovementArbitrationVectorAdd = DEG_TO_RAD_MovementArbitrationVectorAdd;
}
}   // namespace ns_init_DEG_1_MovementArbitrationVectorAdd

// @f4 0x142b40b80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementArbitrationVectorAdd {
extern float DEG_15_MovementArbitrationVectorAdd;
extern float fMaxAngleToConsiderForwardC_MovementArbitrationVectorAdd;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementArbitrationVectorAdd()
{
    fMaxAngleToConsiderForwardC_MovementArbitrationVectorAdd = DEG_15_MovementArbitrationVectorAdd;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementArbitrationVectorAdd

// @f4 0x142b40ba0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementArbitrationVectorAdd {
extern float DEG_1_MovementArbitrationVectorAdd;
extern float fSmallAngleS_MovementArbitrationVectorAdd;

void init_Movement_Constants_fSmallAngleS_MovementArbitrationVectorAdd()
{
    fSmallAngleS_MovementArbitrationVectorAdd = DEG_1_MovementArbitrationVectorAdd;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementArbitrationVectorAdd

// @f4 0x142b40bc0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementArbitrationVectorAdd {
extern float DEG_1_MovementArbitrationVectorAdd;
extern float fSmallAngleSpeedS_MovementArbitrationVectorAdd;

void init_Movement_Constants_fSmallAngleSpeedS_MovementArbitrationVectorAdd()
{
    fSmallAngleSpeedS_MovementArbitrationVectorAdd = DEG_1_MovementArbitrationVectorAdd;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementArbitrationVectorAdd
