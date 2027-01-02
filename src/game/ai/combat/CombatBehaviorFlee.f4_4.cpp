// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTERMOVE_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyFlee.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "CombatPathRequest.inl"

// @f4 0x141147d20  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>>::Build(CombatPath*);

// @f4 0x14114c810  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer*);
