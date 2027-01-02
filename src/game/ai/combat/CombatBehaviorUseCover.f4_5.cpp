// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTERMOVE_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyFindFlankCover.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathRequest.inl"

// @f4 0x1411cef00  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::Build(CombatPath*);

// @f4 0x1411d46d0  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1411d57d0  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;
