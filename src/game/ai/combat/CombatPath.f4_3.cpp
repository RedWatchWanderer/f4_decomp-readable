// Functions of game/ai/combat/CombatPath in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingRequestAdapter.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingRequestMultiGoal.h"

// @f4 0x1411e1c20  game/ai/combat/CombatPath.h:293
template CombatPathingRequestAdapter* CombatPathRequest<CombatPathingRequestAdapter>::GetRequest() const;

// @f4 0x1411e1c30  game/ai/combat/CombatPath.h:293
template CombatPathingRequestMultiGoal* CombatPathRequest<CombatPathingRequestMultiGoal>::GetRequest() const;

// @f4 0x1411e2110  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestAdapter>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411e2170  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestMultiGoal>::SaveGame(BGSSaveGameBuffer*) const;
