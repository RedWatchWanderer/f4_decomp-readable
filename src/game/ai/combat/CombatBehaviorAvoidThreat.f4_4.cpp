// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyAvoidThreat.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"

// @f4 0x1410f1210  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1410f1220  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1410f1230  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1410f1240  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1410f15b0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1410f15e0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1410f1610  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1410f1640  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
