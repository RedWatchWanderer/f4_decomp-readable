// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathRequestRotatePath.h"
#include "combat/CombatPathDestinationLocation.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/CombatPathRequestStandard.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/CombatPathDestinationRef.h"
#include "combat/CombatPathRequestStraightPath.h"
#include "combat/CombatPathRequestWeightedMultiGoal.h"
#include "combat/CombatPathDestinationLocations.h"
#include "combat/CombatPathDestinationRefs.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationFollowActor.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatPathingGoalPolicyRetreat.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathRequestFlight.h"
#include "combat/CombatPathRequestFlyingAttack.h"
#include "combat/CombatPathRequestHover.h"
#include "combat/CombatPathRequestLanding.h"
#include "combat/CombatPathRequestMultiGoal.h"
#include "combat/CombatPathRequestOrbit.h"
#include "CombatPathingRequestGeneric.h"
#include "BSTArray.inl"

// @f4 0x141209ec0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x141209f30  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x141209fb0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x14120a070  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT();

// @f4 0x14120a110  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120a180  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120a200  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT(Actor*, const CombatPathDestinationRef&, CombatFlagsT<__int64>);

// @f4 0x14120a2a0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT();

// @f4 0x14120a340  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120a3b0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120a430  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(Actor*, const CombatPathRequestWeightedMultiGoal&, const CombatPathDestinationLocations&, CombatFlagsT<__int64>);

// @f4 0x14120a4b0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT();

// @f4 0x14120a500  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(Actor*, const CombatPathRequestWeightedMultiGoal&, const CombatPathDestinationRefs&, CombatFlagsT<__int64>);

// @f4 0x14120a590  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT();

// @f4 0x14120a5e0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationFollowActor&, CombatFlagsT<__int64>);

// @f4 0x14120a740  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x14120a7d0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x14120a940  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120a9b0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120aa30  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT(Actor*, const CombatPathDestinationRef&, CombatFlagsT<__int64>);

// @f4 0x14120ab80  game/ai/combat/CombatPath.h:254
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestFlyingAttack&, CombatFlagsT<__int64>);

// @f4 0x14120abd0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CombatPathT();

// @f4 0x14120ac00  game/ai/combat/CombatPath.h:254
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestHover&, CombatFlagsT<__int64>);

// @f4 0x14120ac60  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::CombatPathT();

// @f4 0x14120ac90  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestLanding&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120ad40  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120adc0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT(Actor*, const CombatPathDestinationLocations&, CombatFlagsT<__int64>);

// @f4 0x14120ae10  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT();

// @f4 0x14120ae60  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CombatPathT(Actor*, const CombatPathDestinationRefs&, CombatFlagsT<__int64>);

// @f4 0x14120aed0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CombatPathT();

// @f4 0x14120af20  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestOrbit&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120afb0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120b030  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120b0a0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120b120  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x14120b1e0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT();

// @f4 0x14120b280  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120b2f0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120b370  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT(Actor*, const CombatPathDestinationRef&, CombatFlagsT<__int64>);

// @f4 0x14120b410  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT();

// @f4 0x14120b4b0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120b520  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120b5a0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(Actor*, const CombatPathRequestWeightedMultiGoal&, const CombatPathDestinationLocations&, CombatFlagsT<__int64>);

// @f4 0x14120b620  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT();

// @f4 0x14120b670  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(Actor*, const CombatPathRequestWeightedMultiGoal&, const CombatPathDestinationRefs&, CombatFlagsT<__int64>);

// @f4 0x14120b700  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT();

// @f4 0x14120b750  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationFollowActor&, CombatFlagsT<__int64>);

// @f4 0x14120b8a0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x14120b930  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x14120baa0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120bb10  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120bb90  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT(Actor*, const CombatPathDestinationRef&, CombatFlagsT<__int64>);

// @f4 0x14120bce0  game/ai/combat/CombatPath.h:254
template CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestFlyingAttack&, CombatFlagsT<__int64>);

// @f4 0x14120bd30  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CombatPathT();

// @f4 0x14120bd60  game/ai/combat/CombatPath.h:254
template CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestHover&, CombatFlagsT<__int64>);

// @f4 0x14120bdc0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::CombatPathT();

// @f4 0x14120bdf0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestLanding&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120bea0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120bf70  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT();

// @f4 0x14120bfc0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CombatPathT(Actor*, const CombatPathDestinationRefs&, CombatFlagsT<__int64>);

// @f4 0x14120c020  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CombatPathT();

// @f4 0x14120c070  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestOrbit&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120c100  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120c180  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120c1f0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120c260  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x14120c310  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT();

// @f4 0x14120c3b0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120c420  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120c490  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT(Actor*, const CombatPathDestinationRef&, CombatFlagsT<__int64>);

// @f4 0x14120c530  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT();

// @f4 0x14120c5d0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120c640  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120c6b0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(Actor*, const CombatPathRequestWeightedMultiGoal&, const CombatPathDestinationLocations&, CombatFlagsT<__int64>);

// @f4 0x14120c730  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT();

// @f4 0x14120c780  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(Actor*, const CombatPathRequestWeightedMultiGoal&, const CombatPathDestinationRefs&, CombatFlagsT<__int64>);

// @f4 0x14120c800  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT();

// @f4 0x14120c850  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationFollowActor&, CombatFlagsT<__int64>);

// @f4 0x14120ca70  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x14120cbe0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120ccf0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT(Actor*, const CombatPathDestinationRef&, CombatFlagsT<__int64>);

// @f4 0x14120ce50  game/ai/combat/CombatPath.h:254
template CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestFlyingAttack&, CombatFlagsT<__int64>);

// @f4 0x14120cea0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CombatPathT();

// @f4 0x14120cf10  game/ai/combat/CombatPath.h:254
template CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestHover&, CombatFlagsT<__int64>);

// @f4 0x14120cf60  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::CombatPathT();

// @f4 0x14120cfd0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestLanding&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120d110  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT(Actor*, const CombatPathDestinationLocations&, CombatFlagsT<__int64>);

// @f4 0x14120d160  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT();

// @f4 0x14120d1f0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CombatPathT(Actor*, const CombatPathDestinationRefs&, CombatFlagsT<__int64>);

// @f4 0x14120d250  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CombatPathT();

// @f4 0x14120d2e0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestOrbit&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120d410  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120d500  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x14120d5a0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::CombatPathT();

// @f4 0x14120d660  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120d750  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT(Actor*, const CombatPathDestinationRef&, CombatFlagsT<__int64>);

// @f4 0x14120d7e0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::CombatPathT();

// @f4 0x14120d890  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14120d980  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT(Actor*, const CombatPathRequestWeightedMultiGoal&, const CombatPathDestinationLocations&, CombatFlagsT<__int64>);

// @f4 0x14120da80  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT(Actor*, const CombatPathRequestWeightedMultiGoal&, const CombatPathDestinationRefs&, CombatFlagsT<__int64>);

// @f4 0x14120db00  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::CombatPathT();

// @f4 0x14120db90  game/ai/combat/combatpathingrequestgeneric.h:59
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(const CombatPathingGoalPolicyFollow&, const CombatPathingSearchPolicyStandard&);

// @f4 0x14120dc00  game/ai/combat/combatpathingrequestgeneric.h:58
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();

// @f4 0x14120fb90  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::~CombatPathT();

// @f4 0x14120fc00  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::~CombatPathT();

// @f4 0x14120fc60  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x14120fcb0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::~CombatPathT();

// @f4 0x14120fd10  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x14120fdc0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x14120fe10  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::~CombatPathT();

// @f4 0x14120fea0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::~CombatPathT();

// @f4 0x14120ff40  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x14120ff90  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x14120ffe0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::~CombatPathT();

// @f4 0x141210040  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210090  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::~CombatPathT();

// @f4 0x141210140  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::~CombatPathT();

// @f4 0x141210210  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::~CombatPathT();

// @f4 0x1412102f0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::~CombatPathT();

// @f4 0x141210360  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::~CombatPathT();

// @f4 0x1412103c0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210410  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::~CombatPathT();

// @f4 0x141210470  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x141210520  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210570  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::~CombatPathT();

// @f4 0x141210600  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::~CombatPathT();

// @f4 0x1412106a0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1412106f0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210740  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::~CombatPathT();

// @f4 0x1412107a0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1412107f0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::~CombatPathT();

// @f4 0x141210850  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1412108a0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::~CombatPathT();

// @f4 0x141210970  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::~CombatPathT();

// @f4 0x141210a50  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::~CombatPathT();

// @f4 0x141210ac0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::~CombatPathT();

// @f4 0x141210b20  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210b70  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::~CombatPathT();

// @f4 0x141210bd0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x141210c80  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210cd0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::~CombatPathT();

// @f4 0x141210d60  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::~CombatPathT();

// @f4 0x141210e00  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210e50  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210ea0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::~CombatPathT();

// @f4 0x141210f00  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141210f50  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::~CombatPathT();

// @f4 0x141210fb0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141211000  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::~CombatPathT();

// @f4 0x1412110d0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::~CombatPathT();

// @f4 0x1412111a0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::~CombatPathT();

// @f4 0x141211210  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::~CombatPathT();

// @f4 0x141211270  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1412112c0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::~CombatPathT();

// @f4 0x1412113d0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141211420  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::~CombatPathT();

// @f4 0x1412114a0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::~CombatPathT();

// @f4 0x141211530  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141211580  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x1412115d0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::~CombatPathT();

// @f4 0x141211630  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141211680  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::~CombatPathT();

// @f4 0x1412116e0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141211730  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::~CombatPathT();

// @f4 0x1412117e0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::~CombatPathT();
