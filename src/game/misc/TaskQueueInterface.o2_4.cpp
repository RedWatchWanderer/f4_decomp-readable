// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x142aa4010
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TaskQueueInterface {
extern float DEG_1_TaskQueueInterface;
extern float fSmallAngleSpeedS_TaskQueueInterface;

void init_Movement_Constants_fSmallAngleSpeedS_TaskQueueInterface()
{
    fSmallAngleSpeedS_TaskQueueInterface = DEG_1_TaskQueueInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TaskQueueInterface

// @f4 0x142aa4030
namespace ns_init_bhkConvert_vBS2HkScaleSC_TaskQueueInterface {
extern float fBS2HkScaleSC_TaskQueueInterface;
extern float vBS2HkScaleSC_TaskQueueInterface;
extern float vBS2HkScaleSC_m128_f32_1_TaskQueueInterface;
extern float vBS2HkScaleSC_m128_f32_2_TaskQueueInterface;

void init_bhkConvert_vBS2HkScaleSC_TaskQueueInterface()
{
	vBS2HkScaleSC_TaskQueueInterface = fBS2HkScaleSC_TaskQueueInterface;
	vBS2HkScaleSC_m128_f32_1_TaskQueueInterface = fBS2HkScaleSC_TaskQueueInterface;
	vBS2HkScaleSC_m128_f32_2_TaskQueueInterface = fBS2HkScaleSC_TaskQueueInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TaskQueueInterface

// @f4 0x142aa4060
namespace ns_init_bhkConvert_vHk2BSScaleSC_TaskQueueInterface {
extern float fHk2BSScaleSC_TaskQueueInterface;
extern float vHk2BSScaleSC_TaskQueueInterface;
extern float vHk2BSScaleSC_m128_f32_1_TaskQueueInterface;
extern float vHk2BSScaleSC_m128_f32_2_TaskQueueInterface;

void init_bhkConvert_vHk2BSScaleSC_TaskQueueInterface()
{
	vHk2BSScaleSC_TaskQueueInterface = fHk2BSScaleSC_TaskQueueInterface;
	vHk2BSScaleSC_m128_f32_1_TaskQueueInterface = fHk2BSScaleSC_TaskQueueInterface;
	vHk2BSScaleSC_m128_f32_2_TaskQueueInterface = fHk2BSScaleSC_TaskQueueInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TaskQueueInterface
