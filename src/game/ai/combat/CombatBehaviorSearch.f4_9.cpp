// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyInvestigateLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingGoalPolicySearch.h"
#include "combat/CombatPathingGoalPolicySearchWander.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathDestinationLocation.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatPathingGoalPolicySearchWander.inl"

// @f4 0x1411b6890  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b68f0  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b6950  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b6a70  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b6b90  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b6c70  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b6d40  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b6e10  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b6ef0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b6fc0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b7090  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b7160  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b7230  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b7300  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b73d0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b74a0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b7570  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b75f0  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b7630  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411b8e10  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1411b8e20  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411b8e30  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411b8e40  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1411b8e50  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411b8e60  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411b8e70  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1411b8e80  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411b8e90  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411b8ea0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1411b8eb0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411b8ec0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411b8ed0  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x1411b8ee0  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x1411b8ef0  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x1411b8f00  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1411b8f10  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411b8f20  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411b8f30  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1411b8f40  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411b8f50  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411b8f60  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1411b8f70  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411b8f80  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411b8f90  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1411b8fa0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411b8fb0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411b93e0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x1411b93f0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411b9400  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411b9410  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x1411b9420  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411b9430  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411b9440  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x1411b9450  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411b9460  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411b9470  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x1411b9480  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411b9490  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411b9860  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x1411b9890  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1411b98c0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1411b98f0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x1411b9920  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1411b9950  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1411b9980  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x1411b99b0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1411b99e0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1411b9a10  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x1411b9a40  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1411b9a70  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
