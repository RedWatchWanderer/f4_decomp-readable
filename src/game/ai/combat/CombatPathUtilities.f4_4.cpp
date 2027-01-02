// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTERMOVE_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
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
#include "combat/CombatPathDestinationRef.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/CombatPathRequestLanding.h"
#include "combat/CombatPathRequestOrbit.h"
#include "combat/CombatPathRequestWeightedMultiGoal.h"
#include "combat/CombatPathDestinationLocations.h"
#include "combat/CombatPathRequestStraightPath.h"
#include "combat/CombatPathRequestFlyingAttack.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingRequestMultiGoal.h"
#include "combat/CombatPathingRequestStandard.h"
#include "combat/CombatPathingRequestAdapter.h"
#include "combat/CombatPathRequestMultiGoal.h"
#include "combat/CombatPathDestinationRefs.h"
#include "combat/CombatPathRequestRotatePath.h"
#include "combat/CombatPathRequestStandard.h"
#include "BSTArray.inl"
#include "CombatPathRequest.inl"

// @f4 0x141209520  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT();

// @f4 0x141209720  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT();

// @f4 0x141209970  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT();

// @f4 0x14120a690  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT();

// @f4 0x14120a890  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT();

// @f4 0x14120aae0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT();

// @f4 0x14120b7f0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT();

// @f4 0x14120b9f0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT();

// @f4 0x14120bc40  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT();

// @f4 0x14120c8f0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::CombatPathT();

// @f4 0x14120cb10  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::CombatPathT();

// @f4 0x14120cc40  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120cd80  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::CombatPathT();

// @f4 0x14120d060  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120d360  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT();

// @f4 0x14120d9f0  game/ai/combat/CombatPath.h:252
template CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::CombatPathT();

// @f4 0x1412100f0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141211320  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x14121bf00  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>>::Build(CombatPath*);

// @f4 0x14121c070  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestMultiGoal>::Build(CombatPath*);

// @f4 0x14121c1e0  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestStandard>::Build(CombatPath*);

// @f4 0x14121c350  game/ai/combat/CombatPath.inl:161
template bool CombatPathRequestAdapter<PathingRequestFly>::Build(CombatPath*);

// @f4 0x14121c4f0  game/ai/combat/CombatPath.inl:161
template bool CombatPathRequestAdapter<PathingRequestFlyAction>::Build(CombatPath*);

// @f4 0x14121c830  game/ai/combat/CombatPath.inl:161
template bool CombatPathRequestAdapter<PathingRequestFlyLand>::Build(CombatPath*);

// @f4 0x14121c9d0  game/ai/combat/CombatPath.inl:161
template bool CombatPathRequestAdapter<PathingRequestFlyOrbit>::Build(CombatPath*);

// @f4 0x1412206d0  game/ai/combat/CombatPath.h:317
template CombatPathingRequestAdapter* CombatPathRequestAdapter<PathingRequestFlyLand>::CreateRequest();

// @f4 0x14122c7e0  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122c880  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141234020  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234150  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234280  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234630  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234760  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234970  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234aa0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234bd0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234d00  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234e30  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235200  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235330  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235460  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235810  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235940  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235b50  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235c80  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235db0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235ee0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236010  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412363d0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236500  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236630  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412369d0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236b00  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236d00  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236e30  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236f60  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237090  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412371c0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237690  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412377b0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237b40  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237c60  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237e60  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237f80  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412380b0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412381d0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412382f0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;
