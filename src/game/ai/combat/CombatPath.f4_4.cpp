// Functions of game/ai/combat/CombatPath in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTERMOVE_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingRequestAdapter.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingRequestMultiGoal.h"

// @f4 0x1411e1d30  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestAdapter>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1411e1dd0  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestMultiGoal>::LoadGame(BGSLoadGameBuffer*);
