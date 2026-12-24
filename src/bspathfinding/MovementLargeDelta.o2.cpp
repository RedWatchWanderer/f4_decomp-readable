// Functions of bspathfinding/MovementLargeDelta in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b39a00
namespace ns_init_DEG_135_MovementLargeDelta {
extern float DEG_1_MovementLargeDelta;
extern float real_43070000;
extern float DEG_135_MovementLargeDelta;

void init_DEG_135_MovementLargeDelta()
{
	DEG_135_MovementLargeDelta = real_43070000 * DEG_1_MovementLargeDelta;
}
}   // namespace ns_init_DEG_135_MovementLargeDelta

// @f4 0x142b39a20
namespace ns_init_DEG_15_MovementLargeDelta {
extern float DEG_1_MovementLargeDelta;
extern float real_41700000;
extern float DEG_15_MovementLargeDelta;

void init_DEG_15_MovementLargeDelta()
{
	DEG_15_MovementLargeDelta = real_41700000 * DEG_1_MovementLargeDelta;
}
}   // namespace ns_init_DEG_15_MovementLargeDelta

// @f4 0x142b39a40
namespace ns_init_DEG_1_MovementLargeDelta {
extern float DEG_TO_RAD_MovementLargeDelta;
extern float DEG_1_MovementLargeDelta;

void init_DEG_1_MovementLargeDelta()
{
    DEG_1_MovementLargeDelta = DEG_TO_RAD_MovementLargeDelta;
}
}   // namespace ns_init_DEG_1_MovementLargeDelta

// @f4 0x142b39a60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementLargeDelta {
extern float DEG_15_MovementLargeDelta;
extern float fMaxAngleToConsiderForwardC_MovementLargeDelta;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementLargeDelta()
{
    fMaxAngleToConsiderForwardC_MovementLargeDelta = DEG_15_MovementLargeDelta;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementLargeDelta

// @f4 0x142b39a80
namespace ns_init_fMaxForwardAngleSC {
extern float DEG_TO_RAD_MovementLargeDelta;
extern float real_41700000;
extern float fMaxForwardAngleSC_MovementLargeDelta;

void init_fMaxForwardAngleSC()
{
	fMaxForwardAngleSC_MovementLargeDelta = real_41700000 * DEG_TO_RAD_MovementLargeDelta;
}
}   // namespace ns_init_fMaxForwardAngleSC

// @f4 0x142b39aa0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementLargeDelta {
extern float DEG_1_MovementLargeDelta;
extern float fSmallAngleS_MovementLargeDelta;

void init_Movement_Constants_fSmallAngleS_MovementLargeDelta()
{
    fSmallAngleS_MovementLargeDelta = DEG_1_MovementLargeDelta;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementLargeDelta

// @f4 0x142b39ac0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementLargeDelta {
extern float DEG_1_MovementLargeDelta;
extern float fSmallAngleSpeedS_MovementLargeDelta;

void init_Movement_Constants_fSmallAngleSpeedS_MovementLargeDelta()
{
    fSmallAngleSpeedS_MovementLargeDelta = DEG_1_MovementLargeDelta;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementLargeDelta
