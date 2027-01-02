// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/MovementMessage.h"
#include "BSTCreateFactory.h"
#include "combat/CombatObjectBase.h"
#include "types/BSPathingSolution.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationFollowActor.h"
#include "combat/CombatCoverSearch.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "combat/CombatPathingGoalPolicyRetreat.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathRequestFlight.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/PathingRequestFly.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/CombatPathDestinationRef.h"
#include "combat/CombatPathRequestFlyingAttack.h"
#include "combat/PathingRequestFlyAction.h"
#include "combat/CombatPathRequestHover.h"
#include "combat/PathingRequestFlyHover.h"
#include "combat/CombatPathRequestLanding.h"
#include "combat/PathingRequestFlyLand.h"
#include "combat/CombatPathRequestMultiGoal.h"
#include "combat/CombatPathDestinationLocations.h"
#include "combat/CombatPathDestinationRefs.h"
#include "combat/CombatPathRequestOrbit.h"
#include "combat/PathingRequestFlyOrbit.h"
#include "combat/CombatPathRequestRotatePath.h"
#include "combat/CombatPathRequestStandard.h"
#include "combat/CombatPathRequestStraightPath.h"
#include "combat/CombatPathRequestWeightedMultiGoal.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "combat/CombatApproachTargetPathController.h"
#include "combat/CombatFollowTargetPathController.h"
#include "combat/CombatPathingTweener.h"

// @f4 0x141220d80  bssystem/bstcreatefactory.h:111
class CombatPathTeleportEvent;
template<class T0> class CombatPathMovementMessageEvent;
template void BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, MovementMessage>::Destroy(const MovementMessage*) const;

// @f4 0x141220da0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220dc0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220de0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220e00  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220e20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220e40  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220e60  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220e80  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220ea0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220ec0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220ee0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220f00  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220f20  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220f40  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220f60  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220f80  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220fa0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220fc0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141220fe0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221000  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221020  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221040  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221060  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221080  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412210a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412210c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412210e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221100  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221120  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221140  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221160  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221180  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412211a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412211c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412211e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221200  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221220  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221240  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221260  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221280  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412212a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412212c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412212e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221300  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221320  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221340  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221360  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221380  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412213a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412213c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412213e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221400  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221420  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221440  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221460  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221480  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412214a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412214c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412214e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221500  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221520  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221540  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221560  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221580  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412215a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412215c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412215e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221600  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221620  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221640  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221660  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221680  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x1412216a0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x1412216c0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(const BSPathingRequest*) const;

// @f4 0x1412216e0  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221700  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>::Destroy(const CombatObjectBase*) const;

// @f4 0x141221720  bssystem/bstcreatefactory.h:111
template void BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>::Destroy(const CombatObjectBase*) const;
