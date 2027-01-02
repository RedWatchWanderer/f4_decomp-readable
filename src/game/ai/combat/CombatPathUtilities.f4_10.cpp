// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathRequestStraightPath.h"
#include "combat/CombatPathDestinationLocation.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/CombatPathRequestWeightedMultiGoal.h"
#include "combat/CombatPathDestinationLocations.h"
#include "combat/CombatPathDestinationRefs.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationFollowActor.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatPathRequestFlight.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/CombatPathDestinationRef.h"
#include "combat/CombatPathRequestFlyingAttack.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathRequestHover.h"
#include "combat/CombatPathRequestLanding.h"
#include "combat/CombatPathRequestMultiGoal.h"
#include "combat/CombatPathRequestOrbit.h"
#include "combat/CombatPathRequestRotatePath.h"
#include "combat/CombatPathRequestStandard.h"

// @f4 0x14123abd0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123ac00  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::UpdateDestination();

// @f4 0x14123ac30  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::UpdateDestination();

// @f4 0x14123ac80  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::UpdateDestination();

// @f4 0x14123acd0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::UpdateDestination();

// @f4 0x14123ad20  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123ad50  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::UpdateDestination();

// @f4 0x14123ada0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14123add0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14123ae00  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123ae30  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::UpdateDestination();

// @f4 0x14123ae60  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::UpdateDestination();

// @f4 0x14123aeb0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123aee0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123af10  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::UpdateDestination();

// @f4 0x14123af60  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123af90  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::UpdateDestination();

// @f4 0x14123afe0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123b010  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::UpdateDestination();

// @f4 0x14123b040  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::UpdateDestination();

// @f4 0x14123b090  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::UpdateDestination();

// @f4 0x14123b0e0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::UpdateDestination();

// @f4 0x14123b130  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123b160  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::UpdateDestination();

// @f4 0x14123b1b0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14123b1e0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14123b210  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123b240  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::UpdateDestination();

// @f4 0x14123b270  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::UpdateDestination();

// @f4 0x14123b2c0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123b2f0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123b320  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::UpdateDestination();

// @f4 0x14123b370  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123b3a0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::UpdateDestination();

// @f4 0x14123b3f0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123b420  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::UpdateDestination();

// @f4 0x14123b450  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::UpdateDestination();
