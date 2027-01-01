// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTERMOVE_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyFindAttackLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathRequest.inl"

// @f4 0x141110d50  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::Build(CombatPath*);

// @f4 0x141114b40  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141115bc0  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;
