// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationFollowActor.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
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
#include "combat/CombatPathDestinationRefs.h"
#include "combat/CombatPathRequestOrbit.h"
#include "combat/CombatPathRequestRotatePath.h"
#include "combat/CombatPathRequestStandard.h"
#include "combat/CombatPathRequestStraightPath.h"
#include "combat/CombatPathRequestWeightedMultiGoal.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingRequestMultiGoal.h"
#include "combat/CombatPathingRequestStandard.h"
#include "combat/BSPathingRequest.h"
#include "BSTArray.inl"

// @f4 0x14121cd70  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::BuildPath();

// @f4 0x14121cd80  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::BuildPath();

// @f4 0x14121cd90  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121cda0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::BuildPath();

// @f4 0x14121cdb0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::BuildPath();

// @f4 0x14121cdc0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::BuildPath();

// @f4 0x14121cdd0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121cde0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::BuildPath();

// @f4 0x14121cdf0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::BuildPath();

// @f4 0x14121ce00  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121ce10  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121ce20  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::BuildPath();

// @f4 0x14121ce30  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121ce40  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::BuildPath();

// @f4 0x14121ce50  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121ce60  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::BuildPath();

// @f4 0x14121ce70  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::BuildPath();

// @f4 0x14121ce80  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::BuildPath();

// @f4 0x14121ce90  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::BuildPath();

// @f4 0x14121cea0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121ceb0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::BuildPath();

// @f4 0x14121cec0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::BuildPath();

// @f4 0x14121ced0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::BuildPath();

// @f4 0x14121cee0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121cef0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::BuildPath();

// @f4 0x14121cf00  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::BuildPath();

// @f4 0x14121cf10  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121cf20  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121cf30  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::BuildPath();

// @f4 0x14121cf40  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121cf50  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::BuildPath();

// @f4 0x14121cf60  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121cf70  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::BuildPath();

// @f4 0x14121cf80  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::BuildPath();

// @f4 0x14121cf90  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::BuildPath();

// @f4 0x14121cfa0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::BuildPath();

// @f4 0x14121cfb0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121cfc0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::BuildPath();

// @f4 0x14121cfd0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::BuildPath();

// @f4 0x14121cfe0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::BuildPath();

// @f4 0x14121cff0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d000  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::BuildPath();

// @f4 0x14121d010  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::BuildPath();

// @f4 0x14121d020  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d030  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d040  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::BuildPath();

// @f4 0x14121d050  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d060  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::BuildPath();

// @f4 0x14121d070  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d080  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::BuildPath();

// @f4 0x14121d090  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::BuildPath();

// @f4 0x14121d0a0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::BuildPath();

// @f4 0x14121d0b0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::BuildPath();

// @f4 0x14121d0c0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d0d0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::BuildPath();

// @f4 0x14121d0e0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::BuildPath();

// @f4 0x14121d0f0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::BuildPath();

// @f4 0x14121d100  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d110  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::BuildPath();

// @f4 0x14121d120  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::BuildPath();

// @f4 0x14121d130  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d140  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d150  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::BuildPath();

// @f4 0x14121d160  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d170  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::BuildPath();

// @f4 0x14121d180  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::BuildPath();

// @f4 0x14121d190  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::BuildPath();

// @f4 0x14121d1a0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::BuildPath();

// @f4 0x14121d260  game/ai/combat/CombatPath.h:295
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>>::CloneRequest();

// @f4 0x14121d3f0  game/ai/combat/CombatPath.h:295
template CombatPathingRequestMultiGoal* CombatPathRequest<CombatPathingRequestMultiGoal>::CloneRequest();

// @f4 0x14121d4b0  game/ai/combat/CombatPath.h:295
template CombatPathingRequestStandard* CombatPathRequest<CombatPathingRequestStandard>::CloneRequest();

// @f4 0x14121d5d0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CloneRequest();

// @f4 0x14121d5e0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d5f0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CloneRequest();

// @f4 0x14121d600  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CloneRequest();

// @f4 0x14121d610  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::CloneRequest();

// @f4 0x14121d620  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d630  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CloneRequest();

// @f4 0x14121d640  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CloneRequest();

// @f4 0x14121d650  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d660  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d670  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CloneRequest();

// @f4 0x14121d680  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d690  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CloneRequest();

// @f4 0x14121d6a0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d6b0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CloneRequest();

// @f4 0x14121d6c0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CloneRequest();

// @f4 0x14121d700  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CloneRequest();

// @f4 0x14121d710  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d720  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CloneRequest();

// @f4 0x14121d730  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CloneRequest();

// @f4 0x14121d740  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::CloneRequest();

// @f4 0x14121d750  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d760  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CloneRequest();

// @f4 0x14121d770  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CloneRequest();

// @f4 0x14121d780  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d790  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d7a0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CloneRequest();

// @f4 0x14121d7b0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d7c0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CloneRequest();

// @f4 0x14121d7d0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d7e0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CloneRequest();

// @f4 0x14121d7f0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CloneRequest();

// @f4 0x14121d830  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::CloneRequest();

// @f4 0x14121d840  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d850  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::CloneRequest();

// @f4 0x14121d860  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CloneRequest();

// @f4 0x14121d870  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::CloneRequest();

// @f4 0x14121d880  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d890  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CloneRequest();

// @f4 0x14121d8a0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CloneRequest();

// @f4 0x14121d8b0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d8c0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d8d0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::CloneRequest();

// @f4 0x14121d8e0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d8f0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::CloneRequest();

// @f4 0x14121d900  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d910  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CloneRequest();

// @f4 0x14121d920  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CloneRequest();

// @f4 0x14121d960  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::CloneRequest();

// @f4 0x14121d970  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d980  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::CloneRequest();

// @f4 0x14121d990  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CloneRequest();

// @f4 0x14121d9a0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::CloneRequest();

// @f4 0x14121d9b0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d9c0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CloneRequest();

// @f4 0x14121d9d0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CloneRequest();

// @f4 0x14121d9e0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121d9f0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121da00  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::CloneRequest();

// @f4 0x14121da10  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121da20  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::CloneRequest();

// @f4 0x14121da30  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x14121da40  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CloneRequest();

// @f4 0x14121da50  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CloneRequest();

// @f4 0x14121da60  game/ai/combat/combatpathingrequestgeneric.inl:14
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CopyTo(BSPathingRequest*) const;
