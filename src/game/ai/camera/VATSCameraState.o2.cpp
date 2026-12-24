// Functions of game/ai/camera/VATSCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142ac6250
namespace ns_init_DEG_15_VATSCameraState {
extern float DEG_1_VATSCameraState;
extern float real_41700000;
extern float DEG_15_VATSCameraState;

void init_DEG_15_VATSCameraState()
{
	DEG_15_VATSCameraState = real_41700000 * DEG_1_VATSCameraState;
}
}   // namespace ns_init_DEG_15_VATSCameraState

// @f4 0x142ac6270
namespace ns_init_DEG_1_VATSCameraState {
extern float DEG_TO_RAD_VATSCameraState;
extern float DEG_1_VATSCameraState;

void init_DEG_1_VATSCameraState()
{
    DEG_1_VATSCameraState = DEG_TO_RAD_VATSCameraState;
}
}   // namespace ns_init_DEG_1_VATSCameraState

// @f4 0x142ac6290
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_VATSCameraState {
extern unsigned char EmptyIdentifierSC_VATSCameraState[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VATSCameraState()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_VATSCameraState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_VATSCameraState

// @f4 0x142ac62a0
namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSCameraState {
extern float fHk2BSScaleSC_VATSCameraState;
extern float fBS2HkScaleSC_VATSCameraState;

float init_bhkConvert_fBS2HkScaleSC_VATSCameraState()
{
    fBS2HkScaleSC_VATSCameraState = 1.0f / fHk2BSScaleSC_VATSCameraState;
    return 1.0f / fHk2BSScaleSC_VATSCameraState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSCameraState

// @f4 0x142ac6330
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraState {
extern float DEG_15_VATSCameraState;
extern float fMaxAngleToConsiderForwardC_VATSCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraState()
{
    fMaxAngleToConsiderForwardC_VATSCameraState = DEG_15_VATSCameraState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraState

// @f4 0x142ac6350
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState {
extern float DEG_15_VATSCameraState;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState = DEG_15_VATSCameraState;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState

// @f4 0x142ac6370
namespace ns_init_Movement_Constants_fSmallAngleS_VATSCameraState {
extern float DEG_1_VATSCameraState;
extern float fSmallAngleS_VATSCameraState;

void init_Movement_Constants_fSmallAngleS_VATSCameraState()
{
    fSmallAngleS_VATSCameraState = DEG_1_VATSCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VATSCameraState

// @f4 0x142ac6390
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCameraState {
extern float DEG_1_VATSCameraState;
extern float fSmallAngleSpeedS_VATSCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_VATSCameraState()
{
    fSmallAngleSpeedS_VATSCameraState = DEG_1_VATSCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCameraState

// @f4 0x142ac6420
namespace ns_init_bhkConvert_vBS2HkScaleSC_VATSCameraState {
extern float fBS2HkScaleSC_VATSCameraState;
extern float vBS2HkScaleSC_VATSCameraState;
extern float vBS2HkScaleSC_m128_f32_1_VATSCameraState;
extern float vBS2HkScaleSC_m128_f32_2_VATSCameraState;

void init_bhkConvert_vBS2HkScaleSC_VATSCameraState()
{
	vBS2HkScaleSC_VATSCameraState = fBS2HkScaleSC_VATSCameraState;
	vBS2HkScaleSC_m128_f32_1_VATSCameraState = fBS2HkScaleSC_VATSCameraState;
	vBS2HkScaleSC_m128_f32_2_VATSCameraState = fBS2HkScaleSC_VATSCameraState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_VATSCameraState

// @f4 0x142ac6450
namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSCameraState {
extern float fHk2BSScaleSC_VATSCameraState;
extern float vHk2BSScaleSC_VATSCameraState;
extern float vHk2BSScaleSC_m128_f32_1_VATSCameraState;
extern float vHk2BSScaleSC_m128_f32_2_VATSCameraState;

void init_bhkConvert_vHk2BSScaleSC_VATSCameraState()
{
	vHk2BSScaleSC_VATSCameraState = fHk2BSScaleSC_VATSCameraState;
	vHk2BSScaleSC_m128_f32_1_VATSCameraState = fHk2BSScaleSC_VATSCameraState;
	vHk2BSScaleSC_m128_f32_2_VATSCameraState = fHk2BSScaleSC_VATSCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSCameraState
