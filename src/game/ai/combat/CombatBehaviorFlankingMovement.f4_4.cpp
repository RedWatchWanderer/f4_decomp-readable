// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTERMOVE_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyDistract.h"
#include "combat/CombatPathingSearchPolicyDistract.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingGoalPolicyFlank.h"
#include "combat/CombatPathingSearchPolicyFlank.h"
#include "combat/CombatPathingGoalPolicyFlankDistant.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathDestinationActor.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "CombatPathRequest.inl"

// @f4 0x14112b180  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>>::Build(CombatPath*);

// @f4 0x14112b2f0  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>>::Build(CombatPath*);

// @f4 0x14112b460  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>>::Build(CombatPath*);

// @f4 0x141134d60  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141134e00  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141134ea0  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141135080  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141135570  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141135a60  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141135f40  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141137340  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141137400  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;
