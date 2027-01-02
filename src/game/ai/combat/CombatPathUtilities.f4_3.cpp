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
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathDestinationFollowActor.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/CombatPathingGoalPolicyRetreat.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathRequestFlight.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/CombatPathDestinationRef.h"
#include "combat/CombatPathRequestFlyingAttack.h"
#include "combat/CombatPathRequestHover.h"
#include "combat/CombatPathRequestLanding.h"
#include "combat/CombatPathRequestMultiGoal.h"
#include "combat/CombatPathDestinationLocations.h"
#include "combat/CombatPathDestinationRefs.h"
#include "combat/CombatPathRequestOrbit.h"
#include "BSTArray.inl"

// @f4 0x141209350  game/ai/combat/CombatPath.h:476
template CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(const CombatPathingGoalPolicyFollow&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1412093a0  game/ai/combat/CombatPath.h:475
template CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric();

// @f4 0x141209470  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationFollowActor&, CombatFlagsT<__int64>);

// @f4 0x1412095d0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();

// @f4 0x141209660  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x1412097d0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x141209840  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x1412098c0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT(Actor*, const CombatPathDestinationRef&, CombatFlagsT<__int64>);

// @f4 0x141209a10  game/ai/combat/CombatPath.h:254
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestFlyingAttack&, CombatFlagsT<__int64>);

// @f4 0x141209a60  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::CombatPathT();

// @f4 0x141209a90  game/ai/combat/CombatPath.h:254
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestHover&, CombatFlagsT<__int64>);

// @f4 0x141209af0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::CombatPathT();

// @f4 0x141209b20  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestLanding&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x141209bd0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x141209c50  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT(Actor*, const CombatPathDestinationLocations&, CombatFlagsT<__int64>);

// @f4 0x141209ca0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::CombatPathT();

// @f4 0x141209cf0  game/ai/combat/CombatPath.h:255
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CombatPathT(Actor*, const CombatPathDestinationRefs&, CombatFlagsT<__int64>);

// @f4 0x141209d60  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::CombatPathT();

// @f4 0x141209db0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestOrbit&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x141209e40  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT();
