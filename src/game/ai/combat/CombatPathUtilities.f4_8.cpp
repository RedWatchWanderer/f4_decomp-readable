// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathRequestWeightedMultiGoal.h"
#include "combat/CombatPathDestinationRefs.h"
#include "CombatPathT.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationFollowActor.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatPathRequestFlight.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/CombatPathDestinationRef.h"
#include "combat/CombatPathRequestFlyingAttack.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathRequestHover.h"
#include "combat/CombatPathRequestLanding.h"
#include "combat/CombatPathRequestMultiGoal.h"
#include "combat/CombatPathDestinationLocations.h"
#include "combat/CombatPathRequestOrbit.h"
#include "combat/CombatPathRequestRotatePath.h"
#include "combat/CombatPathRequestStandard.h"
#include "combat/CombatPathRequestStraightPath.h"
#include "CombatSharedPathT.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingRequestStandard.h"

// @f4 0x141227a10  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathDestination(unsigned int);

// @f4 0x141227a80  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathDestination(unsigned int);

// @f4 0x141227af0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathDestination(unsigned int);

// @f4 0x141227b60  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141227bd0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathDestination(unsigned int);

// @f4 0x141227c40  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x141227cb0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x141227d20  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141227d90  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathDestination(unsigned int);

// @f4 0x141227e00  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathDestination(unsigned int);

// @f4 0x141227e70  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141227ee0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141227f50  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathDestination(unsigned int);

// @f4 0x141227fc0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141228030  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathDestination(unsigned int);

// @f4 0x1412280a0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141228110  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathDestination(unsigned int);

// @f4 0x141228180  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathDestination(unsigned int);

// @f4 0x1412281f0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathRequest(unsigned int);

// @f4 0x141228230  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathRequest(unsigned int);

// @f4 0x1412282a0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228310  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathRequest(unsigned int);

// @f4 0x141228380  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x1412283f0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x141228460  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x1412284d0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathRequest(unsigned int);

// @f4 0x141228540  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathRequest(unsigned int);

// @f4 0x1412285b0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228620  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228690  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathRequest(unsigned int);

// @f4 0x141228700  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228770  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathRequest(unsigned int);

// @f4 0x1412287e0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228850  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathRequest(unsigned int);

// @f4 0x1412288c0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathRequest(unsigned int);

// @f4 0x141228930  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathRequest(unsigned int);

// @f4 0x141228970  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathRequest(unsigned int);

// @f4 0x1412289e0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228a50  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathRequest(unsigned int);

// @f4 0x141228ac0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x141228b30  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x141228ba0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228c10  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathRequest(unsigned int);

// @f4 0x141228c80  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathRequest(unsigned int);

// @f4 0x141228cf0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228d60  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228dd0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathRequest(unsigned int);

// @f4 0x141228e40  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228eb0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathRequest(unsigned int);

// @f4 0x141228f20  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141228f90  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathRequest(unsigned int);

// @f4 0x141229000  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathRequest(unsigned int);

// @f4 0x141229070  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathRequest(unsigned int);

// @f4 0x1412290b0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathRequest(unsigned int);

// @f4 0x141229120  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141229190  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathRequest(unsigned int);

// @f4 0x141229200  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x141229270  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x1412292e0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141229350  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathRequest(unsigned int);

// @f4 0x1412293c0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathRequest(unsigned int);

// @f4 0x141229430  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x1412294a0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141229510  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathRequest(unsigned int);

// @f4 0x141229580  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x1412295f0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathRequest(unsigned int);

// @f4 0x141229660  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x1412296d0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathRequest(unsigned int);

// @f4 0x141229740  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathRequest(unsigned int);

// @f4 0x1412297b0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathRequest(unsigned int);

// @f4 0x1412297f0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathRequest(unsigned int);

// @f4 0x141229860  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x1412298d0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathRequest(unsigned int);

// @f4 0x141229940  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x1412299b0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x141229a20  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141229a90  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathRequest(unsigned int);

// @f4 0x141229b00  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathRequest(unsigned int);

// @f4 0x141229b70  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141229be0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141229c50  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathRequest(unsigned int);

// @f4 0x141229cc0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141229d30  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathRequest(unsigned int);

// @f4 0x141229da0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141229e10  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathRequest(unsigned int);

// @f4 0x141229e80  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathRequest(unsigned int);

// @f4 0x141229ef0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathType() const;

// @f4 0x141229f00  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathType() const;

// @f4 0x141229f10  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141229f20  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathType() const;

// @f4 0x141229f30  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x141229f40  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x141229f50  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141229f60  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathType() const;

// @f4 0x141229f70  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathType() const;

// @f4 0x141229f80  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141229f90  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141229fa0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathType() const;

// @f4 0x141229fb0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141229fc0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathType() const;

// @f4 0x141229fd0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141229fe0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathType() const;

// @f4 0x141229ff0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathType() const;

// @f4 0x14122a000  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathType() const;

// @f4 0x14122a010  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathType() const;

// @f4 0x14122a020  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a030  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathType() const;

// @f4 0x14122a040  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14122a050  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14122a060  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a070  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathType() const;

// @f4 0x14122a080  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathType() const;

// @f4 0x14122a090  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a0a0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a0b0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathType() const;

// @f4 0x14122a0c0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a0d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathType() const;

// @f4 0x14122a0e0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a0f0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathType() const;

// @f4 0x14122a100  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathType() const;

// @f4 0x14122a110  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathType() const;

// @f4 0x14122a150  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathType() const;

// @f4 0x14122a190  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a1d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathType() const;

// @f4 0x14122a210  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14122a250  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14122a290  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a2d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathType() const;

// @f4 0x14122a310  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathType() const;

// @f4 0x14122a350  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a390  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a3d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathType() const;

// @f4 0x14122a410  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a450  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathType() const;

// @f4 0x14122a490  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a4d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathType() const;

// @f4 0x14122a510  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathType() const;

// @f4 0x14122a550  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathType() const;

// @f4 0x14122a590  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathType() const;

// @f4 0x14122a5d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a610  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathType() const;

// @f4 0x14122a650  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14122a690  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14122a6d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a710  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathType() const;

// @f4 0x14122a750  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathType() const;

// @f4 0x14122a790  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a7d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a810  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathType() const;

// @f4 0x14122a850  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a890  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathType() const;

// @f4 0x14122a8d0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14122a910  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathType() const;

// @f4 0x14122a950  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathType() const;

// @f4 0x14122aa10  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathingRequest() const;

// @f4 0x14122aa20  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathingRequest() const;

// @f4 0x14122aa30  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122aa40  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathingRequest() const;

// @f4 0x14122aa50  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14122aa60  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14122aa70  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122aa80  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathingRequest() const;

// @f4 0x14122aa90  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathingRequest() const;

// @f4 0x14122aaa0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122aab0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122aac0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathingRequest() const;

// @f4 0x14122aad0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122aae0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathingRequest() const;

// @f4 0x14122aaf0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ab00  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathingRequest() const;

// @f4 0x14122ab10  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathingRequest() const;

// @f4 0x14122ab20  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathingRequest() const;

// @f4 0x14122ab30  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathingRequest() const;

// @f4 0x14122ab40  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ab50  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathingRequest() const;

// @f4 0x14122ab60  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14122ab70  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14122ab80  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ab90  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathingRequest() const;

// @f4 0x14122aba0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathingRequest() const;

// @f4 0x14122abb0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122abc0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122abd0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathingRequest() const;

// @f4 0x14122abe0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122abf0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathingRequest() const;

// @f4 0x14122ac00  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ac10  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathingRequest() const;

// @f4 0x14122ac20  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathingRequest() const;

// @f4 0x14122ac30  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathingRequest() const;

// @f4 0x14122ac40  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathingRequest() const;

// @f4 0x14122ac50  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ac60  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathingRequest() const;

// @f4 0x14122ac70  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14122ac80  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14122ac90  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122aca0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathingRequest() const;

// @f4 0x14122acb0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathingRequest() const;

// @f4 0x14122acc0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122acd0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ace0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathingRequest() const;

// @f4 0x14122acf0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ad00  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathingRequest() const;

// @f4 0x14122ad10  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ad20  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathingRequest() const;

// @f4 0x14122ad30  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathingRequest() const;

// @f4 0x14122ad40  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetPathingRequest() const;

// @f4 0x14122ad50  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetPathingRequest() const;

// @f4 0x14122ad60  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ad70  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetPathingRequest() const;

// @f4 0x14122ad80  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14122ad90  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14122ada0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122adb0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetPathingRequest() const;

// @f4 0x14122adc0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetPathingRequest() const;

// @f4 0x14122add0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ade0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122adf0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetPathingRequest() const;

// @f4 0x14122ae00  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ae10  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetPathingRequest() const;

// @f4 0x14122ae20  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14122ae30  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetPathingRequest() const;

// @f4 0x14122ae40  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetPathingRequest() const;

// @f4 0x14122aee0  game/ai/combat/CombatPath.h:293
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>>::GetRequest() const;

// @f4 0x14122aef0  game/ai/combat/CombatPath.h:293
template CombatPathingRequestStandard* CombatPathRequest<CombatPathingRequestStandard>::GetRequest() const;

// @f4 0x14122af00  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetRequest() const;

// @f4 0x14122af10  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetRequest() const;

// @f4 0x14122af20  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122af30  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetRequest() const;

// @f4 0x14122af40  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14122af50  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14122af60  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122af70  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetRequest() const;

// @f4 0x14122af80  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetRequest() const;

// @f4 0x14122af90  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122afa0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122afb0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetRequest() const;

// @f4 0x14122afc0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122afd0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetRequest() const;

// @f4 0x14122afe0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122aff0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetRequest() const;

// @f4 0x14122b000  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetRequest() const;

// @f4 0x14122b010  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetRequest() const;

// @f4 0x14122b020  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetRequest() const;

// @f4 0x14122b030  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b040  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetRequest() const;

// @f4 0x14122b050  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14122b060  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14122b070  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b080  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetRequest() const;

// @f4 0x14122b090  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetRequest() const;

// @f4 0x14122b0a0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b0b0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b0c0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetRequest() const;

// @f4 0x14122b0d0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b0e0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetRequest() const;

// @f4 0x14122b0f0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b100  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetRequest() const;

// @f4 0x14122b110  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetRequest() const;

// @f4 0x14122b120  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetRequest() const;

// @f4 0x14122b130  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetRequest() const;

// @f4 0x14122b140  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b150  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetRequest() const;

// @f4 0x14122b160  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14122b170  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14122b180  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b190  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetRequest() const;

// @f4 0x14122b1a0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetRequest() const;

// @f4 0x14122b1b0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b1c0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b1d0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetRequest() const;

// @f4 0x14122b1e0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b1f0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetRequest() const;

// @f4 0x14122b200  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b210  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetRequest() const;

// @f4 0x14122b220  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetRequest() const;

// @f4 0x14122b230  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetRequest() const;

// @f4 0x14122b240  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetRequest() const;

// @f4 0x14122b250  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b260  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetRequest() const;

// @f4 0x14122b270  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14122b280  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14122b290  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b2a0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetRequest() const;

// @f4 0x14122b2b0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetRequest() const;

// @f4 0x14122b2c0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b2d0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b2e0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetRequest() const;

// @f4 0x14122b2f0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b300  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetRequest() const;

// @f4 0x14122b310  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14122b320  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetRequest() const;

// @f4 0x14122b330  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetRequest() const;

// @f4 0x14122b340  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetRequestType() const;

// @f4 0x14122b350  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetRequestType() const;

// @f4 0x14122b390  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b3d0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetRequestType() const;

// @f4 0x14122b410  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14122b450  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14122b490  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b4d0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetRequestType() const;

// @f4 0x14122b510  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetRequestType() const;

// @f4 0x14122b550  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b590  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b5d0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetRequestType() const;

// @f4 0x14122b610  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b650  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetRequestType() const;

// @f4 0x14122b690  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b6d0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetRequestType() const;

// @f4 0x14122b710  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetRequestType() const;

// @f4 0x14122b750  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetRequestType() const;

// @f4 0x14122b760  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::GetRequestType() const;

// @f4 0x14122b7a0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b7e0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::GetRequestType() const;

// @f4 0x14122b820  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14122b860  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14122b8a0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b8e0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetRequestType() const;

// @f4 0x14122b920  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetRequestType() const;

// @f4 0x14122b960  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b9a0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122b9e0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::GetRequestType() const;

// @f4 0x14122ba20  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122ba60  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::GetRequestType() const;

// @f4 0x14122baa0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122bae0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetRequestType() const;

// @f4 0x14122bb20  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetRequestType() const;

// @f4 0x14122bb60  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetRequestType() const;

// @f4 0x14122bb70  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetRequestType() const;

// @f4 0x14122bbb0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122bbf0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetRequestType() const;

// @f4 0x14122bc30  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14122bc70  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14122bcb0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122bcf0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetRequestType() const;

// @f4 0x14122bd30  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetRequestType() const;

// @f4 0x14122bd70  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122bdb0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122bdf0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetRequestType() const;

// @f4 0x14122be30  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122be70  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetRequestType() const;

// @f4 0x14122beb0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122bef0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetRequestType() const;

// @f4 0x14122bf30  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetRequestType() const;

// @f4 0x14122bf70  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::GetRequestType() const;

// @f4 0x14122bf80  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::GetRequestType() const;

// @f4 0x14122bfc0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122c000  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::GetRequestType() const;

// @f4 0x14122c040  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14122c080  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14122c0c0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122c100  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::GetRequestType() const;

// @f4 0x14122c140  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::GetRequestType() const;

// @f4 0x14122c180  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122c1c0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122c200  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::GetRequestType() const;

// @f4 0x14122c240  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122c280  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::GetRequestType() const;

// @f4 0x14122c2c0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14122c300  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::GetRequestType() const;

// @f4 0x14122c340  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::GetRequestType() const;

// @f4 0x14122c480  game/ai/combat/combatpathingrequestgeneric.h:71
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::GetType() const;

// @f4 0x14122c920  game/ai/combat/CombatPath.inl:207
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122c960  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122cae0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122cc50  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122cdc0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122cf30  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122d090  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122d1f0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122d360  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122d4d0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122d640  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122d7b0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122d920  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122da90  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122dc00  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122dd70  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122dee0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122e050  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122e1c0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122e340  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122e4b0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122e620  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::LoadGame(BGSLoadGameBuffer*);
