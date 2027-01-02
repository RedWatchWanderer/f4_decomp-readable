// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTERMOVE_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingRequestCovered.h"
#include "combat/CombatCoverSearch.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathRequestCovered.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "CombatPathRequest.inl"

// @f4 0x1408b6af0  game/ai/combat/CombatPath.inl:120
template bool CombatPathRequest<CombatPathingRequestCovered>::Build(CombatPath*);

// @f4 0x1408bc4e0  game/ai/combat/CombatPath.inl:185
template void CombatPathRequest<CombatPathingRequestCovered>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1408bd300  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;
