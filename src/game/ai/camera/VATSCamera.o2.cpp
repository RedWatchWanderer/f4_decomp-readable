// Functions of game/ai/camera/VATSCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142a6f680
namespace ns_init_DEG_15_VATSCamera {
extern float DEG_1_VATSCamera;
extern float DEG_15_VATSCamera;

// Derives one global setting from another at startup.
void init_DEG_15_VATSCamera()
{
    DEG_15_VATSCamera = DEG_1_VATSCamera * 15.0f;
}
}   // namespace ns_init_DEG_15_VATSCamera

// @f4 0x142a6f6a0
namespace ns_init_DEG_1_VATSCamera {
extern float DEG_TO_RAD_VATSCamera;
extern float DEG_1_VATSCamera;

void init_DEG_1_VATSCamera()
{
    DEG_1_VATSCamera = DEG_TO_RAD_VATSCamera;
}
}   // namespace ns_init_DEG_1_VATSCamera

// @f4 0x142a6f6c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCamera {
extern float DEG_15_VATSCamera;
extern float fMaxAngleToConsiderForwardC_VATSCamera;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCamera()
{
    fMaxAngleToConsiderForwardC_VATSCamera = DEG_15_VATSCamera;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCamera

// @f4 0x142a6f6e0
namespace ns_init_Movement_Constants_fSmallAngleS_VATSCamera {
extern float DEG_1_VATSCamera;
extern float fSmallAngleS_VATSCamera;

void init_Movement_Constants_fSmallAngleS_VATSCamera()
{
    fSmallAngleS_VATSCamera = DEG_1_VATSCamera;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VATSCamera

// @f4 0x142a6f700
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCamera {
extern float DEG_1_VATSCamera;
extern float fSmallAngleSpeedS_VATSCamera;

void init_Movement_Constants_fSmallAngleSpeedS_VATSCamera()
{
    fSmallAngleSpeedS_VATSCamera = DEG_1_VATSCamera;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCamera
