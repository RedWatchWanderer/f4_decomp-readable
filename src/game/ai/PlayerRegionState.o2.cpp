// Functions of game/ai/PlayerRegionState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142aad010
namespace ns_init_DEG_1_PlayerRegionState {
extern float DEG_TO_RAD_PlayerRegionState;
extern float DEG_1_PlayerRegionState;

void init_DEG_1_PlayerRegionState()
{
    DEG_1_PlayerRegionState = DEG_TO_RAD_PlayerRegionState;
}
}   // namespace ns_init_DEG_1_PlayerRegionState

// @f4 0x142aad030
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerRegionState {
extern unsigned char EmptyIdentifierSC_PlayerRegionState[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerRegionState()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_PlayerRegionState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerRegionState

// @f4 0x142aad040
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerRegionState {
extern float fHk2BSScaleSC_PlayerRegionState;
extern float fBS2HkScaleSC_PlayerRegionState;

float init_bhkConvert_fBS2HkScaleSC_PlayerRegionState()
{
    fBS2HkScaleSC_PlayerRegionState = 1.0f / fHk2BSScaleSC_PlayerRegionState;
    return 1.0f / fHk2BSScaleSC_PlayerRegionState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerRegionState

// @f4 0x142aad060
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerRegionState {
extern float DEG_15_PlayerRegionState;
extern float fMaxAngleToConsiderForwardC_PlayerRegionState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerRegionState()
{
    fMaxAngleToConsiderForwardC_PlayerRegionState = DEG_15_PlayerRegionState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerRegionState

// @f4 0x142aad080
namespace ns_init_Movement_Constants_fSmallAngleS_PlayerRegionState {
extern float DEG_1_PlayerRegionState;
extern float fSmallAngleS_PlayerRegionState;

void init_Movement_Constants_fSmallAngleS_PlayerRegionState()
{
    fSmallAngleS_PlayerRegionState = DEG_1_PlayerRegionState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PlayerRegionState

// @f4 0x142aad0a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerRegionState {
extern float DEG_1_PlayerRegionState;
extern float fSmallAngleSpeedS_PlayerRegionState;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerRegionState()
{
    fSmallAngleSpeedS_PlayerRegionState = DEG_1_PlayerRegionState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerRegionState

// @f4 0x142aad0c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerRegionState {
extern float fBS2HkScaleSC_PlayerRegionState;
extern float vBS2HkScaleSC_PlayerRegionState;
extern float vBS2HkScaleSC_m128_f32_1_PlayerRegionState;
extern float vBS2HkScaleSC_m128_f32_2_PlayerRegionState;

void init_bhkConvert_vBS2HkScaleSC_PlayerRegionState()
{
	vBS2HkScaleSC_PlayerRegionState = fBS2HkScaleSC_PlayerRegionState;
	vBS2HkScaleSC_m128_f32_1_PlayerRegionState = fBS2HkScaleSC_PlayerRegionState;
	vBS2HkScaleSC_m128_f32_2_PlayerRegionState = fBS2HkScaleSC_PlayerRegionState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerRegionState

// @f4 0x142aad0f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerRegionState {
extern float fHk2BSScaleSC_PlayerRegionState;
extern float vHk2BSScaleSC_PlayerRegionState;
extern float vHk2BSScaleSC_m128_f32_1_PlayerRegionState;
extern float vHk2BSScaleSC_m128_f32_2_PlayerRegionState;

void init_bhkConvert_vHk2BSScaleSC_PlayerRegionState()
{
	vHk2BSScaleSC_PlayerRegionState = fHk2BSScaleSC_PlayerRegionState;
	vHk2BSScaleSC_m128_f32_1_PlayerRegionState = fHk2BSScaleSC_PlayerRegionState;
	vHk2BSScaleSC_m128_f32_2_PlayerRegionState = fHk2BSScaleSC_PlayerRegionState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerRegionState
