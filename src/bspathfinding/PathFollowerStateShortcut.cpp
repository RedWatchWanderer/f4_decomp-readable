// Functions of bspathfinding/PathFollowerStateShortcut in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b40980
namespace ns_init_DEG_15_PathFollowerStateShortcut {
extern float DEG_1_PathFollowerStateShortcut;
extern float DEG_15_PathFollowerStateShortcut;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateShortcut()
{
    DEG_15_PathFollowerStateShortcut = DEG_1_PathFollowerStateShortcut * 15.0f;
}
}   // namespace ns_init_DEG_15_PathFollowerStateShortcut

// @f4 0x142b409a0
namespace ns_init_DEG_1_PathFollowerStateShortcut {
extern float DEG_TO_RAD_PathFollowerStateShortcut;
extern float DEG_1_PathFollowerStateShortcut;

void init_DEG_1_PathFollowerStateShortcut()
{
    DEG_1_PathFollowerStateShortcut = DEG_TO_RAD_PathFollowerStateShortcut;
}
}   // namespace ns_init_DEG_1_PathFollowerStateShortcut

// @f4 0x142b409c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_PathFollowerStateShortcut {
extern float fHk2BSScaleSC_PathFollowerStateShortcut;
extern float fBS2HkScaleSC_PathFollowerStateShortcut;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PathFollowerStateShortcut()
{
    fBS2HkScaleSC_PathFollowerStateShortcut = 1.0f / fHk2BSScaleSC_PathFollowerStateShortcut;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PathFollowerStateShortcut

// @f4 0x142b409e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateShortcut {
extern float DEG_15_PathFollowerStateShortcut;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateShortcut;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateShortcut()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateShortcut = DEG_15_PathFollowerStateShortcut;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateShortcut

// @f4 0x142b40a00
namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateShortcut {
extern float DEG_1_PathFollowerStateShortcut;
extern float fSmallAngleS_PathFollowerStateShortcut;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateShortcut()
{
    fSmallAngleS_PathFollowerStateShortcut = DEG_1_PathFollowerStateShortcut;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateShortcut

// @f4 0x142b40a20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateShortcut {
extern float DEG_1_PathFollowerStateShortcut;
extern float fSmallAngleSpeedS_PathFollowerStateShortcut;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateShortcut()
{
    fSmallAngleSpeedS_PathFollowerStateShortcut = DEG_1_PathFollowerStateShortcut;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateShortcut

// @f4 0x142b40a40
namespace ns_init_bhkConvert_vBS2HkScaleSC_PathFollowerStateShortcut {
extern float fBS2HkScaleSC_PathFollowerStateShortcut;
extern float vBS2HkScaleSC_PathFollowerStateShortcut;
extern float vBS2HkScaleSC_m128_f32_1_PathFollowerStateShortcut;
extern float vBS2HkScaleSC_m128_f32_2_PathFollowerStateShortcut;

void init_bhkConvert_vBS2HkScaleSC_PathFollowerStateShortcut()
{
	vBS2HkScaleSC_PathFollowerStateShortcut = fBS2HkScaleSC_PathFollowerStateShortcut;
	vBS2HkScaleSC_m128_f32_1_PathFollowerStateShortcut = fBS2HkScaleSC_PathFollowerStateShortcut;
	vBS2HkScaleSC_m128_f32_2_PathFollowerStateShortcut = fBS2HkScaleSC_PathFollowerStateShortcut;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PathFollowerStateShortcut

// @f4 0x142b40a70
namespace ns_init_bhkConvert_vHk2BSScaleSC_PathFollowerStateShortcut {
extern float fHk2BSScaleSC_PathFollowerStateShortcut;
extern float vHk2BSScaleSC_PathFollowerStateShortcut;
extern float vHk2BSScaleSC_m128_f32_1_PathFollowerStateShortcut;
extern float vHk2BSScaleSC_m128_f32_2_PathFollowerStateShortcut;

void init_bhkConvert_vHk2BSScaleSC_PathFollowerStateShortcut()
{
	vHk2BSScaleSC_PathFollowerStateShortcut = fHk2BSScaleSC_PathFollowerStateShortcut;
	vHk2BSScaleSC_m128_f32_1_PathFollowerStateShortcut = fHk2BSScaleSC_PathFollowerStateShortcut;
	vHk2BSScaleSC_m128_f32_2_PathFollowerStateShortcut = fHk2BSScaleSC_PathFollowerStateShortcut;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PathFollowerStateShortcut
